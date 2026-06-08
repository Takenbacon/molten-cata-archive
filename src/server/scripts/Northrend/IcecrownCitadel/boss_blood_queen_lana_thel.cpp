/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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

#include "ScriptMgr.h"
#include "icecrown_citadel.h"

enum Texts
{
    SAY_AGGRO                   = 0,
    SAY_VAMPIRIC_BITE           = 1,
    SAY_MIND_CONTROL            = 2,
    EMOTE_BLOODTHIRST           = 3,
    SAY_SWARMING_SHADOWS        = 4,
    EMOTE_SWARMING_SHADOWS      = 5,
    SAY_PACT_OF_THE_DARKFALLEN  = 6,
    SAY_AIR_PHASE               = 7,
    SAY_KILL                    = 8,
    SAY_WIPE                    = 9,
    SAY_BERSERK                 = 10,
    SAY_DEATH                   = 11,
    EMOTE_BERSERK_RAID          = 12
};

enum Spells
{
    SPELL_SHROUD_OF_SORROW                  = 70986,
    SPELL_FRENZIED_BLOODTHIRST_VISUAL       = 71949,
    SPELL_VAMPIRIC_BITE                     = 71726,
    SPELL_VAMPIRIC_BITE_DUMMY               = 71837,
    SPELL_ESSENCE_OF_THE_BLOOD_QUEEN_PLR    = 70879,
    SPELL_ESSENCE_OF_THE_BLOOD_QUEEN_HEAL   = 70872,
    SPELL_FRENZIED_BLOODTHIRST              = 70877,
    SPELL_UNCONTROLLABLE_FRENZY             = 70923,
    SPELL_PRESENCE_OF_THE_DARKFALLEN        = 70994,
    SPELL_PRESENCE_OF_THE_DARKFALLEN_2      = 71952,
    SPELL_BLOOD_MIRROR_DAMAGE               = 70821,
    SPELL_BLOOD_MIRROR_VISUAL               = 71510,
    SPELL_BLOOD_MIRROR_DUMMY                = 70838,
    SPELL_DELIRIOUS_SLASH                   = 71623,
    SPELL_PACT_OF_THE_DARKFALLEN_TARGET     = 71336,
    SPELL_PACT_OF_THE_DARKFALLEN            = 71340,
    SPELL_PACT_OF_THE_DARKFALLEN_DAMAGE     = 71341,
    SPELL_SWARMING_SHADOWS                  = 71264,
    SPELL_TWILIGHT_BLOODBOLT_TARGET         = 71445,
    SPELL_TWILIGHT_BLOODBOLT                = 71446,
    SPELL_INCITE_TERROR                     = 73070,
    SPELL_BLOODBOLT_WHIRL                   = 71772,
    SPELL_ANNIHILATE                        = 71322,

    // Blood Infusion
    SPELL_BLOOD_INFUSION_CREDIT             = 72934
};

enum Shadowmourne
{
    QUEST_BLOOD_INFUSION                    = 24756,

    SPELL_GUSHING_WOUND                     = 72132,
    SPELL_THIRST_QUENCHED                   = 72154,
};

uint32 const vampireAuras[3][MAX_DIFFICULTY] =
{
    {70867, 71473, 71532, 71533},
    {70879, 71525, 71530, 71531},
    {70877, 71474, 70877, 71474},
};

#define ESSENCE_OF_BLOOD_QUEEN     RAID_MODE<uint32>(70867, 71473, 71532, 71533)

#define ESSENCE_OF_BLOOD_QUEEN_PLR RAID_MODE<uint32>(70879, 71525, 71530, 71531)

#define FRENZIED_BLOODTHIRST       RAID_MODE<uint32>(70877, 71474, 70877, 71474)

#define DELIRIOUS_SLASH            RAID_MODE<uint32>(71623, 71624, 71625, 71626)

#define PRESENCE_OF_THE_DARKFALLEN RAID_MODE<uint32>(70994, 71962, 71963, 71964)

enum Events
{
    EVENT_VAMPIRIC_BITE                     = 1,
    EVENT_BLOOD_MIRROR                      = 2,
    EVENT_DELIRIOUS_SLASH                   = 3,
    EVENT_PACT_OF_THE_DARKFALLEN            = 4,
    EVENT_SWARMING_SHADOWS                  = 5,
    EVENT_TWILIGHT_BLOODBOLT                = 6,
    EVENT_AIR_PHASE                         = 7,
    EVENT_AIR_START_FLYING                  = 8,
    EVENT_AIR_FLY_DOWN                      = 9,

    EVENT_GROUP_NORMAL                      = 1,
    EVENT_GROUP_CANCELLABLE                 = 2,
};

enum Guids
{
    GUID_VAMPIRE                            = 1,
    GUID_BLOODBOLT                          = 2,
};

enum Points
{
    ACTION_AT_POINT_CENTER                  = 1,
    ACTION_AT_POINT_AIR                     = 2,
    ACTION_AT_POINT_GROUND                  = 3,
    ACTION_AT_POINT_MINCHAR                 = 4,
    ACTION_BERSERK                          = 5,
};

const Position centerPos = { 4595.7090f, 2769.4190f, 400.6368f, 0.f };

const Position airPos = { 4595.7090f, 2769.4190f, 422.3893f, 0.f };

const Position mincharPos = { 4629.3711f, 2782.6089f, 424.6390f, 0.f };

bool IsVampire(Unit const* unit)
{
    for (uint8 i = 0; i < 3; ++i)
        if (unit->HasAura(vampireAuras[i][unit->GetMap()->GetSpawnMode()]))
            return true;

    return false;
}

class boss_blood_queen_lana_thel : public CreatureScript
{
    public:
        boss_blood_queen_lana_thel() : CreatureScript("boss_blood_queen_lana_thel") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetIcecrownCitadelAI<creature_script_impl>(creature);
        }

    public:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_BLOOD_QUEEN_LANA_THEL) { }

        public:
            bool WasVampire(ObjectGuid guid) const
            {
                return vampires.count(guid) != 0;
            }

            bool WasBloodbolted(ObjectGuid guid) const
            {
                return bloodboltedPlayers.count(guid) != 0;
            }

        private:
            // offtank for this encounter is the player standing closest to main tank
            Player* SelectRandomTarget(bool includeOfftank, std::list<Player*>* targetList = NULL)
            {
                std::list<HostileReference*> const& threatlist = me->getThreatManager().getThreatList();
                std::list<Player*> tempTargets;

                if (threatlist.empty())
                    return NULL;

                for (std::list<HostileReference*>::const_iterator itr = threatlist.begin(); itr != threatlist.end(); ++itr)
                    if (Unit* refTarget = (*itr)->getTarget())
                        if (refTarget != me->GetVictim() && refTarget->GetTypeId() == TYPEID_PLAYER && (includeOfftank || (refTarget->GetGUID() != offtankGUID)))
                            tempTargets.push_back(refTarget->ToPlayer());

                if (tempTargets.empty())
                    return NULL;

                if (targetList)
                {
                    *targetList = tempTargets;
                    return NULL;
                }

                if (includeOfftank)
                {
                    tempTargets.sort(Trinity::ObjectDistanceOrderPred(me->GetVictim()));
                    return tempTargets.front();
                }

                return Trinity::Containers::SelectRandomContainerElement(tempTargets);
            }

            GuidSet vampires;
            GuidSet bloodboltedPlayers;
            ObjectGuid offtankGUID;
            bool creditBloodQuickening;
            bool killMinchar;

            void Reset() override
            {
                _Reset();
                CleanAuras();
                vampires.clear();
                offtankGUID.Clear();
                killMinchar = false;
                creditBloodQuickening = false;
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void CleanAuras()
            {
                instance->DoRemoveAurasDueToSpellOnPlayers(ESSENCE_OF_BLOOD_QUEEN);
                instance->DoRemoveAurasDueToSpellOnPlayers(ESSENCE_OF_BLOOD_QUEEN_PLR);
                instance->DoRemoveAurasDueToSpellOnPlayers(FRENZIED_BLOODTHIRST);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_UNCONTROLLABLE_FRENZY);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BLOOD_MIRROR_DAMAGE);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BLOOD_MIRROR_VISUAL);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BLOOD_MIRROR_DUMMY);
                instance->DoRemoveAurasDueToSpellOnPlayers(DELIRIOUS_SLASH);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_PACT_OF_THE_DARKFALLEN);
                instance->DoRemoveAurasDueToSpellOnPlayers(PRESENCE_OF_THE_DARKFALLEN);
            }

            void JustReachedHome() override
            {
                Talk(SAY_WIPE);
                me->SetDisableGravity(false);
                me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND);
                me->SetReactState(REACT_AGGRESSIVE);
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(DATA_BLOOD_QUEEN_LANA_THEL, FAIL);

                if (killMinchar)
                {
                    _EnterEvadeMode();
                    CleanAuras();
                    killMinchar = false;
                    me->SetDisableGravity(true);
                    me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND);
                    me->GetMotionMaster()->MoveSplinePoint(mincharPos, 0.f, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_MINCHAR), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                }
                else
                    BossAI::EnterEvadeMode();
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_KILL_MINCHAR:
                        {
                            if (instance->GetBossState(DATA_BLOOD_QUEEN_LANA_THEL) == IN_PROGRESS)
                                killMinchar = true;
                            else
                            {
                                me->SetDisableGravity(true);
                                me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND);
                                me->GetMotionMaster()->MoveSplinePoint(mincharPos, 0.f, false);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_MINCHAR), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_AT_POINT_CENTER:
                        DoCast(me, SPELL_INCITE_TERROR);
                        events.ScheduleEvent(EVENT_AIR_PHASE, 100000 + uint32(Is25ManRaid() ? 0 : 20000));
                        events.RescheduleEvent(EVENT_SWARMING_SHADOWS, 30500, EVENT_GROUP_NORMAL);
                        events.RescheduleEvent(EVENT_PACT_OF_THE_DARKFALLEN, 25500, EVENT_GROUP_NORMAL);
                        events.ScheduleEvent(EVENT_AIR_START_FLYING, 5000);
                        break;
                    case ACTION_AT_POINT_AIR:
                        bloodboltedPlayers.clear();
                        DoCast(me, SPELL_BLOODBOLT_WHIRL);
                        Talk(SAY_AIR_PHASE);
                        events.ScheduleEvent(EVENT_AIR_FLY_DOWN, 10000);
                        break;
                    case ACTION_AT_POINT_GROUND:
                        {
                            me->SetDisableGravity(false);
                            me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND);
                            me->SetReactState(REACT_AGGRESSIVE);

                            if (Unit* victim = me->SelectVictim())
                                AttackStart(victim);

                            events.ScheduleEvent(EVENT_BLOOD_MIRROR, 2500, EVENT_GROUP_CANCELLABLE);
                        }
                        break;
                    case ACTION_AT_POINT_MINCHAR:
                        DoCast(me, SPELL_ANNIHILATE, true);
                        // already in evade mode
                        me->GetMotionMaster()->MoveTargetedHome();
                        Reset();
                        break;
                    case ACTION_BERSERK:
                        Talk(EMOTE_BERSERK_RAID);
                        Talk(SAY_BERSERK);
                        DoCast(me, SPELL_BERSERK, true);
                        break;
                }
            }

            void SetGUID(ObjectGuid guid, int32 type = 0) override
            {
                switch (type)
                {
                    case GUID_VAMPIRE:
                        vampires.insert(guid);
                        break;
                    case GUID_BLOODBOLT:
                        bloodboltedPlayers.insert(guid);
                        break;
                }
            }

            void EnterCombat(Unit* who) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                CleanAuras();

                DoCast(me, SPELL_SHROUD_OF_SORROW, true);
                DoCast(me, SPELL_FRENZIED_BLOODTHIRST_VISUAL, true);

                creditBloodQuickening = instance->GetData(DATA_BLOOD_QUICKENING_STATE) == IN_PROGRESS;

                if (creditBloodQuickening)
                {
                    instance->SetData(DATA_BLOOD_QUICKENING_STATE, DONE);

                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                        target->ToPlayer()->RewardPlayerAndGroupAtEvent(NPC_INFILTRATOR_MINCHAR_BQ, target->ToPlayer());
                }

                events.ScheduleEvent(EVENT_BLOOD_MIRROR, 2500, EVENT_GROUP_CANCELLABLE);
                events.ScheduleEvent(EVENT_VAMPIRIC_BITE, 15000);
                events.ScheduleEvent(EVENT_PACT_OF_THE_DARKFALLEN, 15000, EVENT_GROUP_NORMAL);
                events.ScheduleEvent(EVENT_DELIRIOUS_SLASH, urand(20000, 24000), EVENT_GROUP_NORMAL);
                events.ScheduleEvent(EVENT_TWILIGHT_BLOODBOLT, urand(20000, 25000), EVENT_GROUP_NORMAL);
                events.ScheduleEvent(EVENT_SWARMING_SHADOWS, 30500, EVENT_GROUP_NORMAL);
                events.ScheduleEvent(EVENT_AIR_PHASE, 124000 + uint32(Is25ManRaid() ? 3000 : 0));
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(330000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL);
            }

            void JustDied(Unit* killer) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                if (Is25ManRaid() && me->HasAura(SPELL_SHADOWS_FATE))
                    DoCastAOE(SPELL_BLOOD_INFUSION_CREDIT, true);

                CleanAuras();

                // Blah, credit the quest
                if (creditBloodQuickening)
                {
                    if (Creature* minchar = me->FindNearestCreature(NPC_INFILTRATOR_MINCHAR_BQ, 200.0f))
                    {
                        minchar->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                        minchar->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND);
                        minchar->SetCanFly(false);
                        minchar->RemoveAllAurasOnEvade();
                        minchar->GetMotionMaster()->MoveCharge(4629.3711f, 2782.6089f, 401.5301f, SPEED_CHARGE / 3.0f);
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_VAMPIRIC_BITE:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 1, 0.f, true, -SPELL_BLOOD_MIRROR_DUMMY);

                                if (!target)
                                    target = ObjectAccessor::GetPlayer(*me, offtankGUID);

                                if (!target)
                                    target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0, 0.f, true);

                                if (target)
                                {
                                    Talk(SAY_VAMPIRIC_BITE);
                                    vampires.insert(target->GetGUID());
                                    DoCast(target, SPELL_VAMPIRIC_BITE);
                                    DoCastAOE(SPELL_VAMPIRIC_BITE_DUMMY, true);
                                    target->CastSpell(target, SPELL_PRESENCE_OF_THE_DARKFALLEN, TRIGGERED_FULL_MASK);
                                    target->CastSpell(target, SPELL_PRESENCE_OF_THE_DARKFALLEN_2, TRIGGERED_FULL_MASK);
                                }
                            }
                            break;
                        case EVENT_BLOOD_MIRROR:
                            {
                                // victim can be NULL when this is processed in the same update tick as EVENT_AIR_PHASE
                                if (me->GetVictim())
                                {
                                    Player* newOfftank = SelectRandomTarget(true);

                                    if (newOfftank)
                                    {
                                        if (offtankGUID != newOfftank->GetGUID())
                                        { 
                                            offtankGUID = newOfftank->GetGUID();

                                            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BLOOD_MIRROR_DAMAGE);
                                            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BLOOD_MIRROR_VISUAL);
                                            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_BLOOD_MIRROR_DUMMY);

                                            // both spells have SPELL_ATTR5_SINGLE_TARGET_SPELL, no manual removal needed
                                            newOfftank->CastSpell(me->GetVictim(), SPELL_BLOOD_MIRROR_DAMAGE, true);
                                            me->EnsureVictim()->CastSpell(newOfftank, SPELL_BLOOD_MIRROR_DUMMY, true);
                                            DoCastVictim(SPELL_BLOOD_MIRROR_VISUAL);

                                            if (Is25ManRaid() && newOfftank->GetQuestStatus(QUEST_BLOOD_INFUSION) == QUEST_STATUS_INCOMPLETE &&
                                                newOfftank->HasAura(SPELL_UNSATED_CRAVING) && !newOfftank->HasAura(SPELL_THIRST_QUENCHED) &&
                                                !newOfftank->HasAura(SPELL_GUSHING_WOUND))
                                                newOfftank->CastSpell(newOfftank, SPELL_GUSHING_WOUND, TRIGGERED_FULL_MASK);

                                        }
                                    }
                                    else
                                        offtankGUID.Clear();
                                }

                                events.ScheduleEvent(EVENT_BLOOD_MIRROR, 2500, EVENT_GROUP_CANCELLABLE);
                            }
                            break;
                        case EVENT_DELIRIOUS_SLASH:
                            {
                                if (offtankGUID && !me->HasByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER))
                                    if (Player* _offtank = ObjectAccessor::GetPlayer(*me, offtankGUID))
                                        DoCast(_offtank, SPELL_DELIRIOUS_SLASH);

                                events.ScheduleEvent(EVENT_DELIRIOUS_SLASH, urand(20000, 24000), EVENT_GROUP_NORMAL);
                            }
                            break;
                        case EVENT_PACT_OF_THE_DARKFALLEN:
                            {
                                std::list<Player*> targets;
                                SelectRandomTarget(false, &targets);
                                Trinity::Containers::RandomResizeList(targets, Is25ManRaid() ? 3 : 2);

                                if (targets.size() > 1)
                                {
                                    Talk(SAY_PACT_OF_THE_DARKFALLEN);

                                    for (auto target : targets)
                                        DoCast(target, SPELL_PACT_OF_THE_DARKFALLEN);
                                }

                                events.ScheduleEvent(EVENT_PACT_OF_THE_DARKFALLEN, 30500, EVENT_GROUP_NORMAL);
                            }
                            break;
                        case EVENT_SWARMING_SHADOWS:
                            {
                                if (Player* target = SelectRandomTarget(false))
                                {
                                    Talk(EMOTE_SWARMING_SHADOWS, target);
                                    Talk(SAY_SWARMING_SHADOWS);
                                    DoCast(target, SPELL_SWARMING_SHADOWS);
                                }

                                events.ScheduleEvent(EVENT_SWARMING_SHADOWS, 30500, EVENT_GROUP_NORMAL);
                            }
                            break;
                        case EVENT_TWILIGHT_BLOODBOLT:
                            {
                                std::list<Player*> targets;
                                SelectRandomTarget(false, &targets);
                                Trinity::Containers::RandomResizeList<Player*>(targets, uint32(Is25ManRaid() ? 4 : 2));

                                for (std::list<Player*>::iterator itr = targets.begin(); itr != targets.end(); ++itr)
                                    DoCast(*itr, SPELL_TWILIGHT_BLOODBOLT);

                                DoCast(me, SPELL_TWILIGHT_BLOODBOLT_TARGET);
                                events.ScheduleEvent(EVENT_TWILIGHT_BLOODBOLT, urand(10000, 15000), EVENT_GROUP_NORMAL);
                            }
                            break;
                        case EVENT_AIR_PHASE:
                            DoStopAttack();
                            me->SetReactState(REACT_PASSIVE);
                            events.DelayEvents(10000, EVENT_GROUP_NORMAL);
                            events.CancelEventGroup(EVENT_GROUP_CANCELLABLE);
                            me->GetMotionMaster()->MoveSplinePoint(centerPos, 0.f, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_CENTER), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            break;
                        case EVENT_AIR_START_FLYING:
                            me->SetDisableGravity(true);
                            me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND);
                            me->GetMotionMaster()->MoveSplinePoint(airPos, 0.f, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_AIR), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            break;
                        case EVENT_AIR_FLY_DOWN:
                            me->GetMotionMaster()->MoveSplinePoint(centerPos, 0.f, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_GROUND), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

// helper for shortened code
typedef boss_blood_queen_lana_thel::creature_script_impl LanaThelAI;

class spell_blood_queen_vampiric_bite : public SpellScriptLoader
{
    public:
        spell_blood_queen_vampiric_bite() : SpellScriptLoader("spell_blood_queen_vampiric_bite") { }

    public:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            SpellCastResult CheckTarget()
            {
                if (IsVampire(GetExplTargetUnit()))
                {
                    SetCustomCastResultMessage(SPELL_CUSTOM_ERROR_CANT_TARGET_VAMPIRES);
                    return SPELL_FAILED_CUSTOM_ERROR;
                }

                return SPELL_CAST_OK;
            }

            void OnCast()
            {
                if (GetCaster()->GetTypeId() != TYPEID_PLAYER)
                    return;

                uint32 spellId = sSpellMgr->GetSpellIdForDifficulty(SPELL_FRENZIED_BLOODTHIRST, GetCaster());
                GetCaster()->RemoveAura(spellId, ObjectGuid::Empty, 0, AURA_REMOVE_BY_ENEMY_SPELL);
                GetCaster()->CastSpell(GetCaster(), SPELL_ESSENCE_OF_THE_BLOOD_QUEEN_PLR, TRIGGERED_FULL_MASK);

                // Shadowmourne questline
                if (Aura* aura = GetCaster()->GetAura(SPELL_GUSHING_WOUND))
                {
                    if (aura->GetStackAmount() == 3)
                    {
                        GetCaster()->CastSpell(GetCaster(), SPELL_THIRST_QUENCHED, TRIGGERED_FULL_MASK);
                        GetCaster()->RemoveAura(aura);
                    }
                    else
                        GetCaster()->CastSpell(GetCaster(), SPELL_GUSHING_WOUND, TRIGGERED_FULL_MASK);
                }

                if (InstanceScript* instance = GetCaster()->GetInstanceScript())
                    if (Creature* bloodQueen = ObjectAccessor::GetCreature(*GetCaster(), instance->GetGuidData(DATA_BLOOD_QUEEN_LANA_THEL)))
                        bloodQueen->AI()->SetGUID(GetHitUnit()->GetGUID(), GUID_VAMPIRE);
            }

            void HandlePresence(SpellEffIndex /*effIndex*/)
            {
                GetHitUnit()->CastSpell(GetHitUnit(), SPELL_PRESENCE_OF_THE_DARKFALLEN, TRIGGERED_FULL_MASK);
                GetHitUnit()->CastSpell(GetHitUnit(), SPELL_PRESENCE_OF_THE_DARKFALLEN_2, TRIGGERED_FULL_MASK);
            }

            void Register() override
            {
                OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckTarget);
                BeforeHit += SpellHitFn(spell_script_impl::OnCast);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandlePresence, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_blood_queen_frenzied_bloodthirst : public SpellScriptLoader
{
    public:
        spell_blood_queen_frenzied_bloodthirst() : SpellScriptLoader("spell_blood_queen_frenzied_bloodthirst") { }

    public:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (InstanceScript* instance = GetTarget()->GetInstanceScript())
                    if (Creature* bloodQueen = ObjectAccessor::GetCreature(*GetTarget(), instance->GetGuidData(DATA_BLOOD_QUEEN_LANA_THEL)))
                        bloodQueen->AI()->Talk(EMOTE_BLOODTHIRST, GetTarget());
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();

                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                {
                    if (InstanceScript* instance = target->GetInstanceScript())
                    {
                        if (Creature* bloodQueen = ObjectAccessor::GetCreature(*target, instance->GetGuidData(DATA_BLOOD_QUEEN_LANA_THEL)))
                        {
                            // this needs to be done BEFORE charm aura or we hit an assert in Unit::SetCharmedBy
                            if (target->GetVehicleKit())
                                target->RemoveVehicleKit();

                            bloodQueen->AI()->Talk(SAY_MIND_CONTROL);
                            bloodQueen->CastSpell(target, SPELL_UNCONTROLLABLE_FRENZY, true);
                        }
                    }
                }
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_OVERRIDE_SPELLS, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_OVERRIDE_SPELLS, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_blood_queen_bloodbolt : public SpellScriptLoader
{
    public:
        spell_blood_queen_bloodbolt() : SpellScriptLoader("spell_blood_queen_bloodbolt") { }

    public:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class BloodboltHitCheck
            {
                public:
                    explicit BloodboltHitCheck(LanaThelAI* ai, bool isTrue)
                        : m_ai(ai)
                        , m_isTrue(isTrue)
                    { }

                    bool operator()(WorldObject* object) const
                    {
                        return m_ai->WasBloodbolted(object->GetGUID()) == m_isTrue;
                    }

                private:
                    LanaThelAI* m_ai;
                    bool m_isTrue;
            };

            bool Load() override
            {
                return GetCaster()->GetEntry() == NPC_BLOOD_QUEEN_LANA_THEL;
            }

            void FilterTargets(WorldObjectList& targets)
            {
                if (LanaThelAI* lanathel = dynamic_cast<LanaThelAI*>(GetCaster()->GetAI()))
                {
                    uint32 targetCount = targets.size();

                    if (targetCount > 3)
                        targetCount /= 3;
                    else
                        targetCount = 1;

                    WorldObjectList tempTargets = targets;

                    targets.remove_if(BloodboltHitCheck(lanathel, true));

                    if (targets.size() > targetCount)
                        Trinity::Containers::RandomResizeList(targets, targetCount);
                    else if (targets.size() < targetCount)
                    {
                        uint32 lackingTargetsCount = targetCount - targets.size();
                        tempTargets.remove_if(BloodboltHitCheck(lanathel, false));
                        Trinity::Containers::RandomResizeList(tempTargets, lackingTargetsCount);
                        targets.merge(tempTargets);
                    }

                    // mark targets now, effect hook has missile travel time delay (might cast next in that time)
                    for (auto target : targets)
                        GetCaster()->GetAI()->SetGUID(target->GetGUID(), GUID_BLOODBOLT);
                }
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetCaster()->CastSpell(GetHitUnit(), SPELL_TWILIGHT_BLOODBOLT, true);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

// 70871 - Essence of the Blood Queen
class spell_blood_queen_essence_of_the_blood_queen : public SpellScriptLoader
{
    public:
        spell_blood_queen_essence_of_the_blood_queen() : SpellScriptLoader("spell_blood_queen_essence_of_the_blood_queen") { }

    public:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                int32 heal = CalculatePct(int32(eventInfo.GetDamageInfo()->GetDamage()), aurEff->GetAmount());
                GetTarget()->CastCustomSpell(SPELL_ESSENCE_OF_THE_BLOOD_QUEEN_HEAL, SPELLVALUE_BASE_POINT0, heal, GetTarget(), TRIGGERED_FULL_MASK, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(aura_script_impl::OnProc, EFFECT_1, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_blood_queen_pact_of_the_darkfallen : public SpellScriptLoader
{
    public:
        spell_blood_queen_pact_of_the_darkfallen() : SpellScriptLoader("spell_blood_queen_pact_of_the_darkfallen") { }

    public:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(Trinity::UnitAuraCheck(false, SPELL_PACT_OF_THE_DARKFALLEN));

                bool remove = true;
                WorldObjectList::const_iterator itrEnd = targets.end(), itr, itr2;
                // we can do this, unitList is MAX 4 in size
                for (itr = targets.begin(); itr != itrEnd && remove; ++itr)
                {
                    if (!GetCaster()->IsWithinDist(*itr, 5.0f, false))
                        remove = false;

                    for (itr2 = targets.begin(); itr2 != itrEnd && remove; ++itr2)
                        if (itr != itr2 && !(*itr2)->IsWithinDist(*itr, 5.0f, false))
                            remove = false;
                }

                if (remove)
                {
                    if (InstanceScript* instance = GetCaster()->GetInstanceScript())
                    {
                        instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_PACT_OF_THE_DARKFALLEN);
                        targets.clear();
                    }
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_blood_queen_pact_of_the_darkfallen_dmg : public SpellScriptLoader
{
    public:
        spell_blood_queen_pact_of_the_darkfallen_dmg() : SpellScriptLoader("spell_blood_queen_pact_of_the_darkfallen_dmg") { }

    public:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            // this is an additional effect to be executed
            void PeriodicTick(AuraEffect const* aurEff)
            {
                SpellInfo const* damageSpell = sSpellMgr->GetSpellInfo(SPELL_PACT_OF_THE_DARKFALLEN_DAMAGE);
                int32 damage = damageSpell->Effects[EFFECT_0].CalcValue();
                float multiplier = 0.3375f + 0.1f * uint32(aurEff->GetTickNumber()/10); // do not convert to 0.01f - we need tick number/10 as INT (damage increases every 10 ticks)
                damage = int32(damage * multiplier);
                GetTarget()->CastCustomSpell(SPELL_PACT_OF_THE_DARKFALLEN_DAMAGE, SPELLVALUE_BASE_POINT0, damage, GetTarget(), true);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_blood_queen_pact_of_the_darkfallen_dmg_target : public SpellScriptLoader
{
    public:
        spell_blood_queen_pact_of_the_darkfallen_dmg_target() : SpellScriptLoader("spell_blood_queen_pact_of_the_darkfallen_dmg_target") { }

    public:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& unitList)
            {
                unitList.remove_if(Trinity::UnitAuraCheck(true, SPELL_PACT_OF_THE_DARKFALLEN));
                unitList.push_back(GetCaster());
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class achievement_once_bitten_twice_shy_n : public AchievementCriteriaScript
{
    public:
        achievement_once_bitten_twice_shy_n() : AchievementCriteriaScript("achievement_once_bitten_twice_shy_n") { }

    public:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* source, Unit* target) override
        {
            if (!target)
                return false;

            if (LanaThelAI* lanaThelAI = CAST_AI(LanaThelAI, target->GetAI()))
                return !lanaThelAI->WasVampire(source->GetGUID());

            return false;
        }
};

class achievement_once_bitten_twice_shy_v : public AchievementCriteriaScript
{
    public:
        achievement_once_bitten_twice_shy_v() : AchievementCriteriaScript("achievement_once_bitten_twice_shy_v") { }

    public:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* source, Unit* target) override
        {
            if (!target)
                return false;

            if (LanaThelAI* lanaThelAI = CAST_AI(LanaThelAI, target->GetAI()))
                return lanaThelAI->WasVampire(source->GetGUID());

            return false;
        }
};

void AddSC_boss_blood_queen_lana_thel()
{
    new boss_blood_queen_lana_thel();

    new spell_blood_queen_vampiric_bite();
    new spell_blood_queen_frenzied_bloodthirst();
    new spell_blood_queen_bloodbolt();
    new spell_blood_queen_essence_of_the_blood_queen();
    new spell_blood_queen_pact_of_the_darkfallen();
    new spell_blood_queen_pact_of_the_darkfallen_dmg();
    new spell_blood_queen_pact_of_the_darkfallen_dmg_target();

    new achievement_once_bitten_twice_shy_n();
    new achievement_once_bitten_twice_shy_v();
}
