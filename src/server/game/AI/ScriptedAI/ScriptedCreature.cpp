/* Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 *
 * Thanks to the original authors: ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
 *
 * This program is free software licensed under GPL version 2
 * Please see the included DOCS/LICENSE.TXT for more information */

#include "ScriptedCreature.h"
#include "Item.h"
#include "Spell.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Cell.h"
#include "ObjectMgr.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "ObjectVisitors.hpp"
#include "CreatureGroups.h"
#include "SpellAuraEffects.h"

// Spell summary for ScriptedAI::SelectSpell
struct TSpellSummary
{
    uint8 Targets;                                          // set of enum SelectTarget
    uint8 Effects;                                          // set of enum SelectEffect
} extern* SpellSummary;

void SummonList::DoZoneInCombat(uint32 entry)
{
    for (StorageType::iterator i = storage_.begin(); i != storage_.end();)
    {
        Creature* summon = Unit::GetCreature(*me, *i);
        ++i;
        if (summon && summon->IsAIEnabled()
                && (!entry || summon->GetEntry() == entry))
        {
            summon->AI()->DoZoneInCombat();
        }
    }
}

void SummonList::DespawnEntry(uint32 entry)
{
    despawnLock = true;

    for (StorageType::iterator i = storage_.begin(); i != storage_.end();)
    {
        Creature* summon = Unit::GetCreature(*me, *i);
        if (!summon)
            i = storage_.erase(i);
        else if (summon->GetEntry() == entry)
        {
            i = storage_.erase(i);
            summon->DespawnOrUnsummon();
        }
        else
            ++i;
    }

    despawnLock = false;
}

void SummonList::DespawnAll()
{
    despawnLock = true;

    while (!storage_.empty())
    {
        Creature* summon = Unit::GetCreature(*me, storage_.front());
        storage_.pop_front();
        if (summon)
            summon->DespawnOrUnsummon();
    }

    despawnLock = false;
}

void SummonList::RemoveNotExisting()
{
    for (StorageType::iterator i = storage_.begin(); i != storage_.end();)
    {
        if (Unit::GetCreature(*me, *i))
            ++i;
        else
            i = storage_.erase(i);
    }
}

bool SummonList::HasEntry(uint32 entry) const
{
    for (StorageType::const_iterator i = storage_.begin(); i != storage_.end(); ++i)
    {
        Creature* summon = Unit::GetCreature(*me, *i);
        if (summon && summon->GetEntry() == entry)
            return true;
    }

    return false;
}

ScriptedAI::ScriptedAI(Creature* creature) : CreatureAI(creature),
    me(creature),
    IsFleeing(false),
    _evadeCheckCooldown(2500),
    _isCombatMovementAllowed(true)
{
    _isHeroic = me->GetMap()->IsHeroic();
    _difficulty = Difficulty(me->GetMap()->GetSpawnMode());
}

void ScriptedAI::AttackStartNoMove(Unit* who)
{
    if (!who)
        return;

    if (me->Attack(who, true))
        me->StopMoving();
}

void ScriptedAI::AttackStart(Unit* who)
{
    if (IsCombatMovementAllowed())
        CreatureAI::AttackStart(who);
    else
        AttackStartNoMove(who);
}

void ScriptedAI::AttackStop()
{
    // Stop movement and chase movement generator
    me->StopMoving();
    me->GetMotionMaster()->Clear();
    // Update orientation of player's client
    me->SetFacingTo(me->GetOrientation());
    me->AttackStop();
}

void ScriptedAI::UpdateAI(uint32 /*diff*/)
{
    //Check if we have a current target
    if (!UpdateVictim())
        return;

    DoMeleeAttackIfReady();
}

void ScriptedAI::DoStartMovement(Unit* victim, float distance, float angle)
{
    if (victim)
        me->GetMotionMaster()->MoveChase(victim, distance, angle);
}

void ScriptedAI::DoStartNoMovement(Unit* victim)
{
    if (!victim)
        return;

    me->GetMotionMaster()->MoveIdle();
}

void ScriptedAI::DoStopAttack()
{
    if (me->GetVictim())
        me->AttackStop();
}

void ScriptedAI::DoCastSpell(Unit* target, SpellInfo const* spellInfo, bool triggered)
{
    if (!target || me->IsNonMeleeSpellCasted(false))
        return;

    me->StopMoving();
    me->CastSpell(target, spellInfo, triggered ? TRIGGERED_FULL_MASK : TRIGGERED_NONE);
}

void ScriptedAI::DoPlaySoundToSet(WorldObject* source, uint32 soundId)
{
    if (!source)
        return;

    if (!sSoundEntriesStore.LookupEntry(soundId))
    {
        TC_LOG_ERROR("scripts", "Invalid soundId %u used in DoPlaySoundToSet (Source: TypeId %u, GUID %u)", soundId, source->GetTypeId(), source->GetGUID().GetCounter());
        return;
    }

    source->PlayDirectSound(soundId);
}

Creature* ScriptedAI::DoSpawnCreature(uint32 entry, float offsetX, float offsetY, float offsetZ, float angle, uint32 type, uint32 despawntime)
{
    return me->SummonCreature(entry, me->GetPositionX() + offsetX, me->GetPositionY() + offsetY, me->GetPositionZ() + offsetZ, angle, TempSummonType(type), despawntime);
}

void ScriptedAI::SetImmuneToPullPushEffects(bool immune)
{
    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, immune);
    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, immune);
    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL, immune);
    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL_TOWARDS, immune);
    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_PULL_TOWARDS_DEST, immune);
}

SpellInfo const* ScriptedAI::SelectSpell(Unit* target, uint32 school, uint32 mechanic, SelectTargetType targets, uint32 powerCostMin, uint32 powerCostMax, float rangeMin, float rangeMax, SelectEffect effects)
{
    //No target so we can't cast
    if (!target)
        return NULL;

    //Silenced so we can't cast
    if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_SILENCED))
        return NULL;

    //Using the extended script system we first create a list of viable spells
    SpellInfo const* apSpell[CREATURE_MAX_SPELLS];
    memset(apSpell, 0, CREATURE_MAX_SPELLS * sizeof(SpellInfo*));

    uint32 spellCount = 0;

    SpellInfo const* tempSpell = NULL;

    //Check if each spell is viable(set it to null if not)
    for (uint32 i = 0; i < CREATURE_MAX_SPELLS; i++)
    {
        tempSpell = sSpellMgr->GetSpellInfo(me->m_spells[i]);

        //This spell doesn't exist
        if (!tempSpell)
            continue;

        // Targets and Effects checked first as most used restrictions
        //Check the spell targets if specified
        if (targets && !(SpellSummary[me->m_spells[i]].Targets & (1 << (targets-1))))
            continue;

        //Check the type of spell if we are looking for a specific spell type
        if (effects && !(SpellSummary[me->m_spells[i]].Effects & (1 << (effects-1))))
            continue;

        //Check for school if specified
        if (school && (tempSpell->SchoolMask & school) == 0)
            continue;

        //Check for spell mechanic if specified
        if (mechanic && tempSpell->Mechanic != mechanic)
            continue;

        //Make sure that the spell uses the requested amount of power
        if (powerCostMin && tempSpell->ManaCost < powerCostMin)
            continue;

        if (powerCostMax && tempSpell->ManaCost > powerCostMax)
            continue;

        //Continue if we don't have the mana to actually cast this spell
        if (tempSpell->ManaCost > (uint32)me->GetPower(Powers(tempSpell->PowerType)))
            continue;

        float min = (float)me->GetSpellMinRangeForTarget(target, tempSpell);
        float max = (float)me->GetSpellMaxRangeForTarget(target, tempSpell);

        //Check if the spell meets our range requirements
        if (rangeMin && min < rangeMin)
            continue;
        if (rangeMax && max > rangeMax)
            continue;

        //Check if our target is in range
        if ((min && me->IsWithinCombatRange(target, min)) || (max && !me->IsWithinCombatRange(target, max)))
            continue;

        //All good so lets add it to the spell list
        apSpell[spellCount] = tempSpell;
        ++spellCount;
    }

    //We got our usable spells so now lets randomly pick one
    if (!spellCount)
        return NULL;

    return apSpell[urand(0, spellCount - 1)];
}

void ScriptedAI::DoResetThreat()
{
    if (!me->CanHaveThreatList() || me->getThreatManager().isThreatListEmpty())
    {
        TC_LOG_ERROR("scripts", "DoResetThreat called for creature that either cannot have threat list or has empty threat list (me entry = %d)", me->GetEntry());
        return;
    }

    ThreatContainer::StorageType threatlist = me->getThreatManager().getThreatList();

    for (ThreatContainer::StorageType::const_iterator itr = threatlist.begin(); itr != threatlist.end(); ++itr)
    {
        Unit* unit = Unit::GetUnit(*me, (*itr)->getUnitGuid());
        if (unit && DoGetThreat(unit))
            DoModifyThreatPercent(unit, -100);
    }
}

float ScriptedAI::DoGetThreat(Unit* unit)
{
    if (!unit)
        return 0.0f;
    return me->getThreatManager().getThreat(unit);
}

void ScriptedAI::DoModifyThreatPercent(Unit* unit, int32 pct)
{
    if (!unit)
        return;
    me->getThreatManager().modifyThreatPercent(unit, pct);
}

void ScriptedAI::DoTeleportTo(float x, float y, float z, uint32 time)
{
    me->Relocate(x, y, z);
    float speed = me->GetDistance(x, y, z) / ((float)time * 0.001f);
    me->MonsterMoveWithSpeed(x, y, z, speed);
}

void ScriptedAI::DoTeleportTo(const float position[4])
{
    me->NearTeleportTo(position[0], position[1], position[2], position[3]);
}

void ScriptedAI::DoTeleportPlayer(Unit* unit, float x, float y, float z, float o)
{
    if (!unit)
        return;

    if (Player* player = unit->ToPlayer())
        player->TeleportTo(unit->GetMapId(), x, y, z, o, TELE_TO_NOT_LEAVE_COMBAT);
    else
        TC_LOG_ERROR("scripts", "Creature %" PRIu64 " (Entry: %u) Tried to teleport non-player unit (Type: %u GUID: %" PRIu64 ") to x: %f y:%f z: %f o: %f. Aborted.",
            me->GetGUID(), me->GetEntry(), unit->GetTypeId(), unit->GetGUID(), x, y, z, o);
}

void ScriptedAI::DoTeleportAll(float x, float y, float z, float o)
{
    Map* map = me->GetMap();
    if (!map->IsDungeon())
        return;

    Map::PlayerList const& PlayerList = map->GetPlayers();
    for (Map::PlayerList::const_iterator itr = PlayerList.begin(); itr != PlayerList.end(); ++itr)
        if (Player* player = itr->GetSource())
            if (player->IsAlive())
                player->TeleportTo(me->GetMapId(), x, y, z, o, TELE_TO_NOT_LEAVE_COMBAT);
}

Unit* ScriptedAI::DoSelectLowestHpFriendly(float range, uint32 minHPDiff, int32 auraEntry)
{
    Unit* unit = NULL;
    Trinity::MostHPMissingInRange u_check(me, range, minHPDiff, auraEntry);
    Trinity::UnitLastSearcher<Trinity::MostHPMissingInRange> searcher(me, unit, u_check);
    Trinity::VisitAllNearbyObjects(me, range, searcher);

    return unit;
}

std::list<Creature*> ScriptedAI::DoFindFriendlyCC(float range)
{
    std::list<Creature*> list;
    Trinity::FriendlyCCedInRange u_check(me, range);
    Trinity::CreatureListSearcher<Trinity::FriendlyCCedInRange> searcher(me, list, u_check);
    Trinity::VisitAllNearbyObjects(me, range, searcher);

    return list;
}

std::list<Creature*> ScriptedAI::DoFindFriendlyMissingBuff(float range, uint32 uiSpellid)
{
    std::list<Creature*> list;
    Trinity::FriendlyMissingBuffInRange u_check(me, range, uiSpellid);
    Trinity::CreatureListSearcher<Trinity::FriendlyMissingBuffInRange> searcher(me, list, u_check);
    Trinity::VisitAllNearbyObjects(me, range, searcher);

    return list;
}

void ScriptedAI::SetEquipmentSlots(bool loadDefault, int32 mainHand /*= EQUIP_NO_CHANGE*/, int32 offHand /*= EQUIP_NO_CHANGE*/, int32 ranged /*= EQUIP_NO_CHANGE*/)
{
    if (loadDefault)
    {
        me->LoadEquipment(me->GetOriginalEquipmentId(), true);
        return;
    }

    if (mainHand >= 0)
        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 0, uint32(mainHand));

    if (offHand >= 0)
        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, uint32(offHand));

    if (ranged >= 0)
        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 2, uint32(ranged));
}

void ScriptedAI::SetCombatMovement(bool allowMovement)
{
    _isCombatMovementAllowed = allowMovement;
}

enum NPCs
{
    NPC_BROODLORD   = 12017,
    NPC_VOID_REAVER = 19516,
    NPC_SARTHARION  = 28860
};

// Hacklike storage used for misc creatures that are expected to evade of outside of a certain area.
// It is assumed the information is found elswehere and can be handled by the core. So far no luck finding such information/way to extract it.
bool ScriptedAI::EnterEvadeIfOutOfCombatArea(uint32 const diff, const float distance)
{
    if (_evadeCheckCooldown <= diff)
        _evadeCheckCooldown = 2500;
    else
    {
        _evadeCheckCooldown -= diff;
        return false;
    }

    if (me->IsInEvadeMode() || !me->GetVictim())
        return false;

    float x = me->GetPositionX();
    float y = me->GetPositionY();
    float z = me->GetPositionZ();

    switch (me->GetEntry())
    {
        case NPC_BROODLORD:                                         // broodlord (not move down stairs)
            if (z > 448.60f)
                return false;
            break;
        case NPC_VOID_REAVER:                                         // void reaver (calculate from center of room)
            if (me->GetDistance2d(432.59f, 371.93f) < 105.0f)
                return false;
            break;
        case NPC_SARTHARION:                                         // sartharion (calculate box)
            if (x > 3218.86f && x < 3275.69f && y < 572.40f && y > 484.68f)
                return false;
            break;
        default: // For most of creatures that certain area is their home area.
            //TC_LOG_INFO("misc", "TSCR: EnterEvadeIfOutOfCombatArea used for creature entry %u, but does not have any definition. Using the default one.", me->GetEntry());
            uint32 homeAreaId = me->GetMap()->GetAreaId(me->GetHomePosition().GetPositionX(), me->GetHomePosition().GetPositionY(), me->GetHomePosition().GetPositionZ());
            if (me->GetAreaId() == homeAreaId && me->GetDistance(me->GetHomePosition()) <= distance)
                return false;
    }

    EnterEvadeMode();
    return true;
}

void ScriptedAI::SendEncounterFrame(Player* player, uint32 type, uint8 param1 /*= 0*/, uint8 param2 /*= 0*/)
{
    // size of this packet is at most 15 (usually less)
    WorldPacket data(SMSG_UPDATE_INSTANCE_ENCOUNTER_UNIT, 15);
    data << uint32(type);

    switch (type)
    {
        case ENCOUNTER_FRAME_ENGAGE:
        case ENCOUNTER_FRAME_DISENGAGE:
        case ENCOUNTER_FRAME_UPDATE_PRIORITY:
            data << me->GetPackGUID();
            data << uint8(param1);
            break;
        case ENCOUNTER_FRAME_ADD_TIMER:
        case ENCOUNTER_FRAME_ENABLE_OBJECTIVE:
        case ENCOUNTER_FRAME_DISABLE_OBJECTIVE:
        case ENCOUNTER_FRAME_SET_COMBAT_RES_LIMIT:
            data << uint8(param1);
            break;
        case ENCOUNTER_FRAME_UPDATE_OBJECTIVE:
            data << uint8(param1);
            data << uint8(param2);
            break;
        case ENCOUNTER_FRAME_UNK7:
        case ENCOUNTER_FRAME_ADD_COMBAT_RES_LIMIT:
        case ENCOUNTER_FRAME_RESET_COMBAT_RES_LIMIT:
        default:
            break;
    }

    player->GetSession()->SendPacket(&data);
}

RangeAttackerAI::RangeAttackerAI(Creature* creature, float dist)
    : ScriptedAI(creature)
    , maxAttackDist(dist)
{ }

void RangeAttackerAI::InitializeAI()
{
    SetCombatMovement(false);
    Reset();
}

void RangeAttackerAI::Reset()
{
    _Reset();
}

void RangeAttackerAI::_Reset()
{
    chaseTimer = 250;
}

void RangeAttackerAI::AttackStart(Unit* who)
{
    bool melee = me->IsWithinMeleeRange(who);
    me->Attack(who, melee);
}

bool RangeAttackerAI::UpdateRangeAI(uint32 diff)
{
    if (!UpdateVictim())
        return false;

    if (chaseTimer >= diff)
        chaseTimer -= diff;
    else
    {
        chaseTimer = 500;

        if (Unit* victim = me->GetVictim())
        {
            if (!me->IsWithinMeleeRange(victim))
            {
                if (me->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
                {
                    me->ClearUnitState(UNIT_STATE_MELEE_ATTACKING);
                    me->SendMeleeAttackStop(victim->GetGUID());
                }
            }
            else
            {
                if (!me->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
                {
                    me->AddUnitState(UNIT_STATE_MELEE_ATTACKING);
                    me->SendMeleeAttackStart(victim->GetGUID());
                }

                // Do not update movement if already in melee range from victim
                return true;
            }

            bool needUpdatePosition = false;
            float x, y, z;
            victim->GetPosition(x, y, z);

            if (victim->CanFly())
            {
                bool inLos = me->IsWithinLOSInMap(victim);

                if (me->GetExactDist(victim) > maxAttackDist || !inLos)
                {
                    needUpdatePosition = true;

                    if (inLos)
                    {
                        float dist2D = 20.f;
                        float victimGroundZ = victim->GetMap()->GetHeight(x, y, z, true, 50.0f, me->GetTerrainswap());
                        float victimHeight = z - victimGroundZ;

                        if (victimHeight < maxAttackDist && victimHeight > -maxAttackDist)
                        {
                            dist2D = sqrt(maxAttackDist * maxAttackDist - victimHeight * victimHeight);

                            if (dist2D > 10.f)
                                dist2D -= 5.f;

                            victim->GetNearPoint2D(x, y, dist2D, victim->GetAngle(me), false);
                        }
                    }

                    z = victim->GetMap()->GetHeight(x, y, z, true, 50.0f, me->GetTerrainswap());
                }
            }
            else if (me->GetExactDist(victim) > maxAttackDist)
            {
                needUpdatePosition = false;
                float dist2D = 20.f;
                victim->GetNearPoint2D(x, y, dist2D, victim->GetAngle(me), false);
                z = victim->GetMap()->GetHeight(x, y, z);
            }

            if (needUpdatePosition)
                me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, false, victim, 0.f, false, true);
            else if (me->isMoving())
                me->StopMoving();
        }
    }

    return true;
}

void LandAttackerAI::AttackStart(Unit* target)
{
    if (!target->CanFly())
        ScriptedAI::AttackStart(target);
}

Unit* LandAttackerAI::SelectVictim()
{
    bool targetFound = false;

    auto const& tauntAuras = me->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT);

    if (!tauntAuras.empty())
    {
        // Auras are pushed_back, last caster will be on the end
        for (auto aura = tauntAuras.rbegin(); aura != tauntAuras.rend(); ++aura)
        {
            Unit* caster = (*aura)->GetCaster();

            if (caster && caster->IsAlive() && me->IsHostileTo(caster) && me->IsValidAttackTarget(caster))
                return caster;
        }
    }

    auto const& threatlist = me->getThreatManager().getThreatList();

    float threat = std::numeric_limits<float>::lowest();
    Unit* target = NULL;

    for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
    {
        if (Unit* currTarget = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
        {
            if (currTarget->IsAlive() && me->IsHostileTo(currTarget) && me->IsValidAttackTarget(currTarget))
            {
                if (!targetFound)
                    targetFound = true;

                if ((*i)->getThreat() > threat && !currTarget->CanFly())
                {
                    threat = (*i)->getThreat();
                    target = currTarget;
                }
            }
        }
    }

    if (target)
    {
        ScriptedAI::AttackStart(target);
        return target;
    }

    if (!targetFound)
        EnterEvadeMode();

    return NULL;
}

bool LandAttackerAI::UpdateVictim()
{
    if (!me->IsInCombat())
        return false;

    return SelectVictim();
}

void LandAttackerAI::UpdateAI(uint32 diff)
{
    if (!UpdateVictim())
        return;

    DoMeleeAttackIfReady();
}

// BossAI - for instanced bosses
BossAI::BossAI(Creature* creature, uint32 bossId) : ScriptedAI(creature),
    instance(creature->GetInstanceScript()),
    summons(creature),
    _boundary(instance ? instance->GetBossBoundary(bossId) : NULL),
    _bossId(bossId)
{
}

class RespawnEvent : public BasicEvent
{
    public:
        RespawnEvent(Creature* creature) : me(creature) { }

    private:
        bool Execute(uint64 /*time*/, uint32 /*diff*/)
        {
            me->SetHealth(me->GetMaxHealth());
            me->SetVisible(true);
            me->ClearUnitState(UNIT_STATE_EVADE);
            me->LoadCreaturesAddon();

            if (CreatureGroup* formation = me->GetFormation())
                formation->InitDefaults();

            if (me->IsAIEnabled())
                me->AI()->JustReachedHome();

            return true;
        }

    private:
        Creature* me;
};

void BossAI::EnterEvadeMode()
{
    if (!_EnterEvadeMode())
        return;

    TC_LOG_DEBUG("entities.unit", "Boss %u enters evade mode.", me->GetEntry());

    if (!me->GetVehicle()) // otherwise me will be in evade mode forever
    {
        me->AddUnitState(UNIT_STATE_EVADE);
        me->StopMoving();
        me->GetMotionMaster()->MoveIdle();
        me->GetMotionMaster()->Clear();
        me->InterruptNonMeleeSpells(true);
        me->SetVisible(false);
        float x, y, z, o;
        me->GetHomePosition(x, y, z, o);
        me->NearTeleportTo(x, y, z, o);
        me->m_Events.AddEvent(new RespawnEvent(me), me->m_Events.CalculateTime(5000));
    }

    Reset();

    if (me->IsVehicle()) // use the same sequence of addtoworld, aireset may remove all summons!
        me->GetVehicleKit()->Reset(true);

    me->SetLastHitLocation(me->GetHomePosition());
}

void BossAI::_Reset()
{
    if (!me->IsAlive())
        return;

    me->ResetLootMode();
    events.Reset();
    summons.DespawnAll();
    me->m_Events.DeleteEventId(COMBAT_PULSE_EVENT_ID);
    if (instance)
        instance->SetBossState(_bossId, NOT_STARTED);
}

void BossAI::_JustDied()
{
    events.Reset();
    summons.DespawnAll();
    me->m_Events.DeleteEventId(COMBAT_PULSE_EVENT_ID);
    if (instance)
    {
        instance->SetBossState(_bossId, DONE);
        instance->SaveToDB();
    }
}

class EvadeEvent : public BasicEvent
{
    public:
        EvadeEvent(Creature* creature)
            : me(creature)
        { }

    private:
        bool Execute(uint64 /*time*/, uint32 /*diff*/)
        {
            if (me->IsAIEnabled())
                me->AI()->EnterEvadeMode();

            return true;
        }

    private:
        Creature* me;
};

void BossAI::_EnterCombat()
{
    if (instance)
    {
        Map::PlayerList const& playerList = me->GetMap()->GetPlayers();

        if (playerList.isEmpty())
            return;

        for (Map::PlayerList::const_iterator itr = playerList.begin(); itr != playerList.end(); ++itr)
        {
            if (Player* player = itr->GetSource())
            {
                if (player->IsGameMaster())
                    continue;

                if (player->IsAlive())
                {
                    player->Dismount();
                    player->RemoveAurasByType(SPELL_AURA_FLY);
                    player->RemoveAurasByType(SPELL_AURA_MOD_INCREASE_MOUNTED_FLIGHT_SPEED);
                    player->RemoveAurasByType(SPELL_AURA_MOUNTED);
                    player->SetCanFly(false);
                    me->SetInCombatWith(player);
                    player->SetInCombatWith(me);
                    me->AddThreat(player, 0.0f);
                }
            }
        }

        // bosses do not respawn, check only on enter combat
        if (!instance->CheckRequiredBosses(_bossId))
        {
            me->m_Events.AddEvent(new EvadeEvent(me), me->m_Events.CalculateTime(5000));
            return;
        }
        instance->SetBossState(_bossId, IN_PROGRESS);
    }

    ScheduleTasks();
    me->m_Events.AddEvent(new CombatPulseEvent(me), me->m_Events.CalculateTime(500), true, COMBAT_PULSE_EVENT_ID);
}

void BossAI::TeleportCheaters()
{
    float x, y, z;
    me->GetPosition(x, y, z);

    ThreatContainer::StorageType threatList = me->getThreatManager().getThreatList();
    for (ThreatContainer::StorageType::const_iterator itr = threatList.begin(); itr != threatList.end(); ++itr)
        if (Unit* target = (*itr)->getTarget())
            if (target->GetTypeId() == TYPEID_PLAYER && !CheckBoundary(target))
                target->NearTeleportTo(x, y, z, 0);
}

bool BossAI::CheckBoundary(Unit* who)
{
    if (!GetBoundary() || !who)
        return true;

    for (BossBoundaryMap::const_iterator itr = GetBoundary()->begin(); itr != GetBoundary()->end(); ++itr)
    {
        switch (itr->first)
        {
            case BOUNDARY_N:
                if (who->GetPositionX() > itr->second)
                    return false;
                break;
            case BOUNDARY_S:
                if (who->GetPositionX() < itr->second)
                    return false;
                break;
            case BOUNDARY_E:
                if (who->GetPositionY() < itr->second)
                    return false;
                break;
            case BOUNDARY_W:
                if (who->GetPositionY() > itr->second)
                    return false;
                break;
            case BOUNDARY_NW:
                if (who->GetPositionX() + who->GetPositionY() > itr->second)
                    return false;
                break;
            case BOUNDARY_SE:
                if (who->GetPositionX() + who->GetPositionY() < itr->second)
                    return false;
                break;
            case BOUNDARY_NE:
                if (who->GetPositionX() - who->GetPositionY() > itr->second)
                    return false;
                break;
            case BOUNDARY_SW:
                if (who->GetPositionX() - who->GetPositionY() < itr->second)
                    return false;
                break;
            default:
                break;
        }
    }

    return true;
}

void BossAI::JustSummoned(Creature* summon)
{
    summons.Summon(summon);
    if (me->IsInCombat())
        DoZoneInCombat(summon);
}

void BossAI::SummonedCreatureDespawn(Creature* summon)
{
    summons.Despawn(summon);
}

void BossAI::UpdateAI(uint32 diff)
{
    if (!UpdateVictim())
        return;

    events.Update(diff);

    if (me->HasUnitState(UNIT_STATE_CASTING))
        return;

    while (uint32 eventId = events.ExecuteEvent())
        ExecuteEvent(eventId);

    DoMeleeAttackIfReady();
}

void BossAI::_DespawnAtEvade()
{
    uint32 corpseDelay = me->GetCorpseDelay();
    uint32 respawnDelay = me->GetRespawnDelay();

    me->SetCorpseDelay(1);
    me->SetRespawnDelay(29);

    me->DespawnOrUnsummon();

    me->SetCorpseDelay(corpseDelay);
    me->SetRespawnDelay(respawnDelay);
}

// WorldBossAI - for non-instanced bosses

WorldBossAI::WorldBossAI(Creature* creature) :
    ScriptedAI(creature),
    summons(creature)
{
}

void WorldBossAI::_Reset()
{
    if (!me->IsAlive())
        return;

    events.Reset();
    summons.DespawnAll();
}

void WorldBossAI::_JustDied()
{
    events.Reset();
    summons.DespawnAll();
}

void WorldBossAI::_EnterCombat()
{
    Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true);
    if (target)
        AttackStart(target);
}

void WorldBossAI::JustSummoned(Creature* summon)
{
    summons.Summon(summon);
    Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true);
    if (target)
        summon->AI()->AttackStart(target);
}

void WorldBossAI::SummonedCreatureDespawn(Creature* summon)
{
    summons.Despawn(summon);
}

void WorldBossAI::UpdateAI(uint32 diff)
{
    if (!UpdateVictim())
        return;

    events.Update(diff);

    if (me->HasUnitState(UNIT_STATE_CASTING))
        return;

    while (uint32 eventId = events.ExecuteEvent())
        ExecuteEvent(eventId);

    DoMeleeAttackIfReady();
}

// SD2 grid searchers.
Creature* GetClosestCreatureWithEntry(WorldObject const *source, uint32 entry, float maxSearchRange, bool alive /*= true*/)
{
    return source->FindNearestCreature(entry, maxSearchRange, alive);
}

GameObject* GetClosestGameObjectWithEntry(WorldObject const *source, uint32 entry, float maxSearchRange)
{
    return source->FindNearestGameObject(entry, maxSearchRange);
}

void GetCreatureListWithEntryInGrid(std::list<Creature*>& list, WorldObject const *source, uint32 entry, float maxSearchRange)
{
    source->GetCreatureListWithEntryInGrid(list, entry, maxSearchRange);
}

void GetPlayerListInGrid(std::list<Player*>& list, WorldObject* source, float maxSearchRange)
{
    source->GetPlayerListInGrid(list, maxSearchRange);
}

void GetGameObjectListWithEntryInGrid(std::list<GameObject*>& list, WorldObject const *source, uint32 entry, float maxSearchRange)
{
    source->GetGameObjectListWithEntryInGrid(list, entry, maxSearchRange);
}
