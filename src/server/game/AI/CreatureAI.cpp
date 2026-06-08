/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2009 MaNGOS <http://getmangos.com/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "CreatureAI.h"
#include "Creature.h"
#include "World.h"
#include "SpellMgr.h"
#include "Vehicle.h"
#include "Log.h"
#include "MapReference.h"
#include "Player.h"
#include "CreatureTextMgr.h"
#include "SpellAuras.h"
#include "SpellAuraEffects.h"

//Disable CreatureAI when charmed
void CreatureAI::OnCharmed(bool /*apply*/)
{
    me->AddAIState(AI_STATE_NEED_CHANGE);
    me->ClearAIState(AI_STATE_ENABLED);
}

bool CreatureAI::IsImmunedToSpell(SpellInfo const* spellInfo) const
{
    // Creature is immune to main mechanic of the spell
    if (!me->IsHunterPet() && me->GetCreatureTemplate()->MechanicImmuneMask & (1 << (spellInfo->Mechanic - 1)))
        return true;

    return me->Unit::IsImmunedToSpell(spellInfo);
}

bool CreatureAI::IsImmunedToDamage(SpellInfo const* spellInfo) const
{
    return me->Unit::IsImmunedToDamage(spellInfo);
}

bool CreatureAI::IsImmunedToSpellEffect(SpellInfo const* spellInfo, uint32 index) const
{
    if (!me->IsHunterPet() && me->GetCreatureTemplate()->MechanicImmuneMask & (1 << (spellInfo->Effects[index].Mechanic - 1)))
        return true;

    if (me->GetCreatureTemplate()->type == CREATURE_TYPE_MECHANICAL && spellInfo->Effects[index].Effect == SPELL_EFFECT_HEAL)
        return true;

    return me->Unit::IsImmunedToSpellEffect(spellInfo, index);
}

void CreatureAI::ClearBossEmotes()
{
    WorldPacket data(SMSG_CLEAR_BOSS_EMOTES, 0);
    me->SendMessageToSet(&data, false);
}

void CreatureAI::Talk(uint8 id, ObjectGuid WhisperGuid, bool personal, float range) const
{
    sCreatureTextMgr->SendChat(me, id, WhisperGuid, CHAT_MSG_ADDON, LANG_ADDON, range ? TEXT_RANGE_CUSTOM : TEXT_RANGE_NORMAL, 0, TEAM_OTHER, false, NULL, personal, range);
}

void CreatureAI::DoZoneInCombat(Creature* creature /*= NULL*/, float maxRangeToNearestTarget /* = 50.0f*/)
{
    if (!creature)
        creature = me;

    if (!creature->CanHaveThreatList())
        return;

    Map* map = creature->GetMap();
    if (!map->IsDungeon())                                  //use IsDungeon instead of Instanceable, in case battlegrounds will be instantiated
    {
        TC_LOG_ERROR("misc", "DoZoneInCombat call for map that isn't an instance (creature entry = %d)", creature->GetTypeId() == TYPEID_UNIT ? creature->ToCreature()->GetEntry() : 0);
        return;
    }

    if (!creature->HasReactState(REACT_PASSIVE) && !creature->GetVictim())
    {
        if (Unit* nearTarget = creature->SelectNearestTarget(maxRangeToNearestTarget))
            creature->AI()->AttackStart(nearTarget);
        else if (creature->IsSummon())
        {
            if (Unit* summoner = creature->ToTempSummon()->GetSummoner())
            {
                Unit* target = summoner->getAttackerForHelper();
                if (!target && summoner->CanHaveThreatList() && !summoner->getThreatManager().isThreatListEmpty())
                    target = summoner->getThreatManager().getHostilTarget();
                if (target && (creature->IsFriendlyTo(summoner) || creature->IsHostileTo(target)))
                    creature->AI()->AttackStart(target);
            }
        }
    }

    // Intended duplicated check, the code above this should select a victim
    // If it can't find a suitable attack target then we should error out.
    if (!creature->HasReactState(REACT_PASSIVE) && !creature->GetVictim())
    {
        TC_LOG_ERROR("misc", "DoZoneInCombat called for creature that has empty threat list (creature entry = %u)", creature->GetEntry());
        return;
    }

    Map::PlayerList const& playerList = map->GetPlayers();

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
                creature->SetInCombatWith(player);
                player->SetInCombatWith(creature);
                creature->AddThreat(player, 0.0f);
            }

            /* Causes certain things to never leave the threat list (Priest Lightwell, etc):
            for (Unit::ControlList::const_iterator itr = player->m_Controlled.begin(); itr != player->m_Controlled.end(); ++itr)
            {
                creature->SetInCombatWith(*itr);
                (*itr)->SetInCombatWith(creature);
                creature->AddThreat(*itr, 0.0f);
            }*/
        }
    }
}

// scripts does not take care about MoveInLineOfSight loops
// MoveInLineOfSight can be called inside another MoveInLineOfSight and cause stack overflow
void CreatureAI::MoveInLineOfSight_Safe(Unit* who)
{
    if (m_MoveInLineOfSight_locked == true)
        return;
    m_MoveInLineOfSight_locked = true;
    MoveInLineOfSight(who);
    m_MoveInLineOfSight_locked = false;
}

void CreatureAI::MoveInLineOfSight(Unit* who)
{
    if (me->GetVictim())
        return;

    if (me->GetCreatureType() == CREATURE_TYPE_NON_COMBAT_PET) // non-combat pets should just stand there and look good;)
        return;

    if (me->IsControlledByPlayer() && who->HasBreakableByDamageCrowdControlAura(me))
        return;

    if (me->HasReactState(REACT_AGGRESSIVE) && me->CanStartAttack(who, false))
        AttackStart(who);
    //else if (who->GetVictim() && me->IsFriendlyTo(who)
    //    && me->IsWithinDistInMap(who, sWorld->getIntConfig(CONFIG_CREATURE_FAMILY_ASSISTANCE_RADIUS))
    //    && me->CanStartAttack(who->GetVictim(), true)) /// @todo if we use true, it will not attack it when it arrives
    //    me->GetMotionMaster()->MoveChase(who->GetVictim());
}

void CreatureAI::EnterEvadeMode()
{
    if (!_EnterEvadeMode())
        return;

    TC_LOG_DEBUG("entities.unit", "Creature %u enters evade mode.", me->GetEntry());

    if (!me->GetVehicle()) // otherwise me will be in evade mode forever
    {
        if (Unit* owner = me->GetCharmerOrOwner())
        {
            me->GetMotionMaster()->Clear(false);
            me->GetMotionMaster()->MoveFollow(owner, PET_FOLLOW_DIST, me->GetFollowAngle(), MOTION_SLOT_ACTIVE);
        }
        else
        {
            // Required to prevent attacking creatures that are evading and cause them to reenter combat
            // Does not apply to MoveFollow
            me->AddUnitState(UNIT_STATE_EVADE);
            me->GetMotionMaster()->MoveTargetedHome();
            me->m_Events.AddEvent(new FinishEvadeEvent(me), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
        }
    }

    Reset();

    if (me->IsVehicle()) // use the same sequence of addtoworld, aireset may remove all summons!
        me->GetVehicleKit()->Reset(true);

    me->SetLastHitLocation(me->GetHomePosition());
}

/*void CreatureAI::AttackedBy(Unit* attacker)
{
    if (!me->GetVictim())
        AttackStart(attacker);
}*/

void CreatureAI::SetGazeOn(Unit* target)
{
    if (me->IsValidAttackTarget(target))
    {
        AttackStart(target);
        me->SetReactState(REACT_PASSIVE);
    }
}

bool CreatureAI::UpdateVictimWithGaze()
{
    if (!me->IsInCombat())
        return false;

    if (me->HasReactState(REACT_PASSIVE))
    {
        if (me->GetVictim())
            return true;
        else
            me->SetReactState(REACT_AGGRESSIVE);
    }

    if (Unit* victim = me->SelectVictim())
    {
        if (victim->GetTransport() != me->GetTransport())
        {
            EnterEvadeMode();
            return false;
        }

        AttackStart(victim);
    }
    return me->GetVictim();
}

bool CreatureAI::UpdateVictim(bool checkCombat)
{
    if (checkCombat && !me->IsInCombat() && !me->IsCasterPet())
        return false;

    if (!me->HasReactState(REACT_PASSIVE))
    {
        if (Unit* victim = me->SelectVictim())
        {
            if (victim->GetTransport() != me->GetTransport())
            {
                EnterEvadeMode();
                return false;
            }

            AttackStart(victim);
        }
        return me->GetVictim();
    }
    else if (me->getThreatManager().isThreatListEmpty())
    {
        EnterEvadeMode();
        return false;
    }

    return true;
}

Unit* CreatureAI::SelectPlayerVictim()
{
    Unit* target = me->GetVictim();

    if (target && target->IsAlive() && target->HasAuraTypeWithCaster(SPELL_AURA_FIXATE_TARGET, GetGUID()))
        return target;

    Unit::AuraEffectList const& tauntAuras = me->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT);
    for (Unit::AuraEffectList::const_reverse_iterator aura = tauntAuras.rbegin(); aura != tauntAuras.rend(); aura++)
    {
        Unit* caster = (*aura)->GetCaster();

        if (caster && caster->GetTypeId() == TYPEID_PLAYER && me->CanSeeOrDetect(caster, true)
            && me->IsValidAttackTarget(caster) && caster->isInAccessiblePlaceFor(me))
            return caster;
    }

    return SelectTarget(SELECT_TARGET_TOPAGGRO, 0, 0.f, true);
}

bool CreatureAI::UpdatePlayerVictim()
{
    if (!me->IsInCombat())
        return false;

    if (!me->HasReactState(REACT_PASSIVE))
    {
        if (Unit* victim = SelectPlayerVictim())
        {
            if (victim->GetTransport() != me->GetTransport())
            {
                EnterEvadeMode();
                return false;
            }

            me->SetInFront(victim);
            AttackStart(victim);
            return me->GetVictim();
        }

        EnterEvadeMode();
    }
    else
    {
        if (me->getThreatManager().isThreatListEmpty())
        {
            EnterEvadeMode();
            return false;
        }

        ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

        for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
            if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                if (target->GetTypeId() == TYPEID_PLAYER && target->IsAlive() && me->IsHostileTo(target))
                    return true;

        EnterEvadeMode();
        return false;
    }

    return false;
}

bool CreatureAI::_EnterEvadeMode()
{
    if (!me->IsAlive())
        return false;

    me->RemoveAllAurasOnEvade();
    // sometimes bosses stuck in combat?
    me->DeleteThreatList();
    me->CombatStop(true);
    me->SetLootRecipient(NULL);
    me->ResetPlayerDamageReq();
    me->SetLastHitLocation(me->GetHomePosition());

    if (me->IsInEvadeMode() && !me->GetEvadeTimer())
        return false;

    return true;
}

Creature* CreatureAI::DoSummon(uint32 entry, const Position& pos, uint32 despawnTime, TempSummonType summonType)
{
    return me->SummonCreature(entry, pos, summonType, despawnTime);
}

Creature* CreatureAI::DoSummon(uint32 entry, WorldObject* obj, float radius, uint32 despawnTime, TempSummonType summonType)
{
    Position pos;
    obj->GetRandomNearPosition(pos, radius);
    return me->SummonCreature(entry, pos, summonType, despawnTime);
}

Creature* CreatureAI::DoSummonFlyer(uint32 entry, WorldObject* obj, float flightZ, float radius, uint32 despawnTime, TempSummonType summonType)
{
    Position pos;
    obj->GetRandomNearPosition(pos, radius);
    pos.m_positionZ += flightZ;
    return me->SummonCreature(entry, pos, summonType, despawnTime);
}

void CreatureAI::DespawnCreature(ObjectGuid & guid)
{
    if (guid.IsEmpty())
        return;

    if (Creature* creature = ObjectAccessor::GetCreature(*me, guid))
        creature->DespawnOrUnsummon();

    guid.Clear();
}

void CreatureAI::DespawnGO(ObjectGuid & guid)
{
    if (guid.IsEmpty())
        return;

    if (GameObject* go = ObjectAccessor::GetGameObject(*me, guid))
        go->Delete();

    guid.Clear();
}

bool CreatureAI::CanCastSpell(Unit* target, uint32 spellId) const
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
    if (!spellInfo)
        return false;

    int32 power = me->GetPower(Powers(spellInfo->PowerType));

    if (me->GetDistance(target) > spellInfo->GetMaxRange(true) ||
        me->GetDistance(target) < spellInfo->GetMinRange(true) ||
        !me->IsWithinLOSInMap(target) ||
        power < spellInfo->CalcPowerCost(me, spellInfo->GetSchoolMask()) ||
        me->HasSpellCooldown(spellInfo->Id) || me->HasCategoryCooldown(spellInfo->Id) ||
        (spellInfo->PreventionType == SPELL_PREVENTION_TYPE_SILENCE && me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_SILENCED)))
        return false;

    if (spellInfo->EquippedItemSubClassMask & ITEM_SUBCLASS_MASK_WEAPON_RANGED)
        if (!me->GetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 2))
            return false;

    return true;
}
