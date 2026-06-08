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
#include "GameObjectAI.h"
#include "MoveSplineInit.h"
#include "ulduar.h"

enum
{
    ACTION_START_INTRO          = -1,
    ACTION_FINISH_INTRO         = -2,
    ACTION_ACTIVATE_STAR        = -3,
    ACTION_BIG_BANG             = -4,
    ACTION_ASCEND               = -5,
    ACTION_OUTRO                = -6,

    PHASE_NORMAL                = 0,
    PHASE_ROLE_PLAY             = 1,
    PHASE_BIG_BANG              = 2,

    EVENT_ID_SUPERMASSIVE_START = 21697,
    DATA_HAS_FED_ON_TEARS       = 30043005,

    TYPE_ACTIVE_CONSTELLATION   = 1,
};

Position const BrannIntroSP = { 1676.277f, -162.5308f, 427.3326f, 3.235537f };

Position const AlgalonSP = { 1632.531f, -304.8516f, 450.1123f, 1.530165f };

Position const AlgalonLandPos = { 1632.668f, -302.7656f, 417.3211f, 1.530165f };

Position const ConstellationSP[11] =
{
    { 1625.208f, -267.2771f, 446.4296f, 5.044002f },
    { 1658.279f, -262.5490f, 441.9073f, 4.188790f },
    { 1678.677f, -276.3280f, 427.7531f, 3.979351f },
    { 1593.389f, -299.4325f, 432.4636f, 6.073746f },
    { 1685.613f, -300.1219f, 443.2366f, 3.385939f },
    { 1591.706f, -263.8201f, 441.4153f, 5.253441f },
    { 1668.317f, -324.7676f, 457.9394f, 3.211406f },
    { 1592.242f, -325.5323f, 446.9508f, 0.226893f },
    { 1635.821f, -363.3442f, 424.3459f, 1.466077f },
    { 1672.188f, -357.2484f, 436.7337f, 2.338741f },
    { 1615.800f, -348.0065f, 442.9586f, 1.134464f },
};

Position const CollapsingStarSP[4] =
{
    { 1649.438f, -319.8127f, 418.3941f, 1.082104f },
    { 1647.005f, -288.6790f, 417.3955f, 3.490659f },
    { 1622.451f, -321.1563f, 417.6188f, 4.677482f },
    { 1615.060f, -291.6816f, 417.7796f, 3.490659f },
};

Position const AlgalonOutroPos = { 1633.64f, -317.78f, 417.3211f, 0.0f };

Position const BrannOutroPos[3] =
{
    { 1632.023f, -243.7434f, 417.9118f, 0.0f },
    { 1631.986f, -297.7831f, 417.3210f, 0.0f },
    { 1633.832f, -216.2948f, 417.0463f, 0.0f },
};

class ActivateLivingConstellation : public BasicEvent
{
    public:
        ActivateLivingConstellation(Unit* owner)
            : m_owner(owner)
        { }

        enum
        {
            SPELL_TRIGGER_3_ADDS = 62266,
        };

        bool Execute(uint64 execTime, uint32 /*diff*/)
        {
            if (InstanceScript* instance = m_owner->GetInstanceScript())
                if (instance->GetBossState(BOSS_ALGALON) != IN_PROGRESS)
                    return true;    // delete event

            m_owner->CastSpell((Unit*)NULL, SPELL_TRIGGER_3_ADDS, TRIGGERED_FULL_MASK);
            m_owner->m_Events.AddEvent(this, execTime + urand(45000, 50000));
            return false;
        }

    private:
        Unit* m_owner;
};

class SummonUnleashedDarkMatter : public BasicEvent
{
    public:
        SummonUnleashedDarkMatter(Unit* caster)
            : m_caster(caster)
        { }

        enum
        {
            SPELL_SUMMON_UNLEASHED_DARK_MATTER = 64450,
        };

        bool Execute(uint64 execTime, uint32 /*diff*/)
        {
            m_caster->CastSpell((Unit*)NULL, SPELL_SUMMON_UNLEASHED_DARK_MATTER, TRIGGERED_FULL_MASK);
            m_caster->m_Events.AddEvent(this, execTime + 30000);
            return false;
        }

    private:
        Unit* m_caster;
};

class boss_algalon_the_observer : public CreatureScript
{
    public:
        boss_algalon_the_observer() : CreatureScript("boss_algalon_the_observer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, BOSS_ALGALON)
                , firstPull(true)
                , fedOnTears(false)
            { }

            enum
            {
                EVENT_INTRO_LANDING                 = 1,
                EVENT_INTRO_1                       = 6,
                EVENT_INTRO_2                       = 7,
                EVENT_INTRO_3                       = 8,
                EVENT_INTRO_FINISH                  = 9,
                EVENT_START_COMBAT                  = 10,
                EVENT_INTRO_TIMER_DONE              = 11,
                EVENT_QUANTUM_STRIKE                = 12,
                EVENT_PHASE_PUNCH                   = 13,
                EVENT_SUMMON_COLLAPSING_STAR        = 14,
                EVENT_BIG_BANG                      = 15,
                EVENT_RESUME_UPDATING               = 16,
                EVENT_ASCEND_TO_THE_HEAVENS         = 17,
                EVENT_EVADE                         = 18,
                EVENT_COSMIC_SMASH                  = 19,
                EVENT_UNLOCK_YELL                   = 20,
                EVENT_OUTRO_START                   = 21,
                EVENT_OUTRO_1                       = 22,
                EVENT_OUTRO_2                       = 23,
                EVENT_OUTRO_3                       = 24,
                EVENT_OUTRO_4                       = 25,
                EVENT_OUTRO_5                       = 26,
                EVENT_OUTRO_6                       = 27,
                EVENT_OUTRO_7                       = 28,
                EVENT_OUTRO_8                       = 29,
                EVENT_OUTRO_9                       = 30,
                EVENT_OUTRO_10                      = 31,
                EVENT_OUTRO_11                      = 32,
                EVENT_OUTRO_12                      = 33,
                EVENT_OUTRO_13                      = 34,
                EVENT_OUTRO_14                      = 35,
                EVENT_AT_OUTRO_POSITION             = 36,
                EVENT_DESPAWN_ALGALON_1             = 37,
                EVENT_DESPAWN_ALGALON_2             = 38,
                EVENT_DESPAWN_ALGALON_3             = 39,
                EVENT_SUMMON_CONSTELLATION          = 40,

                SPELL_ARRIVAL                       = 64997,
                SPELL_RIDE_THE_LIGHTNING            = 64986,
                SPELL_SUMMON_AZEROTH                = 64994,
                SPELL_REORIGINATION                 = 64996,
                SPELL_SUPERMASSIVE_FAIL             = 65311,
                SPELL_QUANTUM_STRIKE                = 64395,
                SPELL_PHASE_PUNCH                   = 64412,
                SPELL_BIG_BANG                      = 64443,
                SPELL_ASCEND_TO_THE_HEAVENS         = 64487,
                SPELL_COSMIC_SMASH                  = 62301,
                SPELL_COSMIC_SMASH_TRIGGERED        = 62304,
                SPELL_COSMIC_SMASH_VISUAL_STATE     = 62300,
                SPELL_SELF_STUN                     = 65256,
                SPELL_KILL_CREDIT                   = 65184,
                SPELL_TELEPORT                      = 62940,
                SPELL_COLLAPSE                      = 62018,
                SPELL_BLACK_HOLE_EXPLOSION          = 64122,
                SPELL_SUMMON_VOID_ZONE_VISUAL       = 64470,
                SPELL_VOID_ZONE_VISUAL              = 64469,
                SPELL_BLACK_HOLE_TRIGGER            = 62185,
                SPELL_CONSTELLATION_PHASE_TRIGGER   = 65508,
                SPELL_WORM_HOLE_TRIGGER             = 65251,

                NPC_DARK_MATTER                     = 33089,

                SAY_ALGALON_INTRO_1                 = 0,
                SAY_ALGALON_INTRO_2                 = 1,
                SAY_ALGALON_INTRO_3                 = 2,
                SAY_ALGALON_START_TIMER             = 3,
                SAY_ALGALON_AGGRO                   = 4,
                SAY_ALGALON_COLLAPSING_STAR         = 5,
                EMOTE_ALGALON_COLLAPSING_STAR       = 6,
                SAY_ALGALON_BIG_BANG                = 7,
                EMOTE_ALGALON_BIG_BANG              = 8,
                SAY_ALGALON_ASCEND                  = 9,
                EMOTE_ALGALON_COSMIC_SMASH          = 10,
                SAY_ALGALON_PHASE_TWO               = 11,
                SAY_ALGALON_OUTRO_1                 = 12,
                SAY_ALGALON_OUTRO_2                 = 13,
                SAY_ALGALON_OUTRO_3                 = 14,
                SAY_ALGALON_OUTRO_4                 = 15,
                SAY_ALGALON_OUTRO_5                 = 16,
                SAY_ALGALON_DESPAWN_1               = 17,
                SAY_ALGALON_DESPAWN_2               = 18,
                SAY_ALGALON_DESPAWN_3               = 19,
                SAY_ALGALON_KILL                    = 20,
            };

            bool firstPull;
            bool fedOnTears;
            bool phaseTwo;
            bool fightWon;
            bool hasYelled;

            void InitializeAI()
            {
                me->setActive(true);
                Reset();
                JustReachedHome();
            }

            void Reset() override
            {
                _Reset();
                phaseTwo = false;
                fightWon = false;
                hasYelled = false;
                me->SetReactState(REACT_PASSIVE);
            }

            void JustReachedHome() override
            {
                for (uint32 j = 0; j < 2; ++j)
                {
                    for (uint32 i = 0; i < 4; ++i)
                    {
                        if (Creature* matter = me->SummonCreature(NPC_DARK_MATTER, CollapsingStarSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 15000))
                        {
                            matter->SetPhaseMask(16, true);
                            matter->GetMotionMaster()->MoveRandom(20.f);
                        }
                    }
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_INTRO:
                        {
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                            me->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_INSTANTLY_APPEAR_MODEL);
                            me->SetDisableGravity(true);
                            DoCast(me, SPELL_ARRIVAL, true);
                            DoCast(me, SPELL_RIDE_THE_LIGHTNING, true);

                            me->SetHomePosition(AlgalonLandPos);
                            Movement::MoveSplineInit init(me);
                            init.MoveTo(AlgalonLandPos.GetPositionX(), AlgalonLandPos.GetPositionY(), AlgalonLandPos.GetPositionZ(), false);
                            init.SetOrientationFixed(true);
                            init.Launch();

                            events.Reset();
                            events.SetPhase(PHASE_ROLE_PLAY);
                            events.ScheduleEvent(EVENT_INTRO_LANDING, me->GetSplineDuration(), 0, PHASE_ROLE_PLAY);
                            events.ScheduleEvent(EVENT_INTRO_1, 5000, 0, PHASE_ROLE_PLAY);
                            events.ScheduleEvent(EVENT_INTRO_2, 15000, 0, PHASE_ROLE_PLAY);
                            events.ScheduleEvent(EVENT_INTRO_3, 23000, 0, PHASE_ROLE_PLAY);
                            events.ScheduleEvent(EVENT_INTRO_FINISH, 36000, 0, PHASE_ROLE_PLAY);
                        }
                        break;
                    case ACTION_ASCEND:
                        events.SetPhase(PHASE_BIG_BANG);
                        events.CancelEvent(EVENT_RESUME_UPDATING);
                        events.ScheduleEvent(EVENT_ASCEND_TO_THE_HEAVENS, 1500);
                        break;
                    case ACTION_DESPAWN_ALGALON:
                        {
                            events.Reset();
                            events.SetPhase(PHASE_ROLE_PLAY);

                            if (me->IsInCombat())
                                events.ScheduleEvent(EVENT_ASCEND_TO_THE_HEAVENS, 1);

                            events.ScheduleEvent(EVENT_DESPAWN_ALGALON_1, 5000);
                            events.ScheduleEvent(EVENT_DESPAWN_ALGALON_2, 17000);
                            events.ScheduleEvent(EVENT_DESPAWN_ALGALON_3, 26000);
                            me->DespawnOrUnsummon(34000);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_NPC);
                        }
                        break;
                    case ACTION_INIT_ALGALON:
                        firstPull = false;
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                return type == DATA_HAS_FED_ON_TEARS ? fedOnTears : 1;
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_AZEROTH:
                        DoCastAOE(SPELL_REORIGINATION, true);
                        break;
                    case NPC_COLLAPSING_STAR:
                        summoned->SetReactState(REACT_PASSIVE);
                        summoned->GetMotionMaster()->MoveRandom(20.0f);
                        summoned->CastSpell(summoned, SPELL_COLLAPSE, TRIGGERED_FULL_MASK);
                        break;
                    case NPC_BLACK_HOLE:
                        summoned->SetReactState(REACT_PASSIVE);
                        summoned->CastSpell((Unit*)NULL, SPELL_BLACK_HOLE_TRIGGER, TRIGGERED_FULL_MASK);
                        summoned->CastSpell((Unit*)NULL, SPELL_BLACK_HOLE_EXPLOSION);
                        summoned->CastSpell(summoned, SPELL_CONSTELLATION_PHASE_TRIGGER, TRIGGERED_FULL_MASK);
                        summoned->CastSpell(summoned, SPELL_SUMMON_VOID_ZONE_VISUAL, TRIGGERED_FULL_MASK);
                        break;
                    case NPC_ALGALON_VOID_ZONE_VISUAL_STALKER:
                        summoned->CastSpell(summoned, SPELL_VOID_ZONE_VISUAL, TRIGGERED_FULL_MASK);
                        break;
                    case NPC_ALGALON_STALKER_ASTEROID_TARGET_01:
                        summoned->CastSpell(summoned, SPELL_COSMIC_SMASH_VISUAL_STATE, TRIGGERED_FULL_MASK);
                        break;
                    case NPC_ALGALON_STALKER_ASTEROID_TARGET_02:
                        summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_COSMIC_SMASH_TRIGGERED), summoned->m_Events.CalculateTime(3250));
                        break;
                    case NPC_WORM_HOLE:
                        summoned->SetReactState(REACT_PASSIVE);
                        summoned->CastSpell(summoned, SPELL_WORM_HOLE_TRIGGER, TRIGGERED_FULL_MASK);
                        summoned->CastSpell(summoned, SPELL_SUMMON_VOID_ZONE_VISUAL, TRIGGERED_FULL_MASK);
                        break;
                    case NPC_UNLEASHED_DARK_MATTER:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, NonTankTargetSelector(me)))
                                if (summoned->Attack(target, true))
                                    summoned->GetMotionMaster()->MoveChase(target);
                        }
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterEvadeMode() override
            {
                me->SetSheath(SHEATH_STATE_UNARMED);
                BossAI::EnterEvadeMode();
            }

            void EnterCombat(Unit* /*target*/) override
            {
                uint32 introDelay = 0;
                events.Reset();
                events.SetPhase(PHASE_ROLE_PLAY);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_NPC);

                if (!firstPull)
                {
                    Talk(SAY_ALGALON_AGGRO, ObjectGuid::Empty, false, 350.f);
                    _EnterCombat();
                    introDelay = 8000;
                    me->SetReactState(REACT_AGGRESSIVE);
                }
                else
                {
                    firstPull = false;
                    Talk(SAY_ALGALON_START_TIMER, ObjectGuid::Empty, false, 350.f);

                    if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BRANN_BRONZEBEARD_ALG)))
                        brann->m_Events.AddEvent(new DelayEventDoAction(brann, ACTION_FINISH_INTRO), brann->m_Events.CalculateTime(12000));

                    introDelay = 26000;
                    me->SetInCombatWithZone();
                    summons.DespawnEntry(NPC_AZEROTH);
                    instance->SetBossState(BOSS_ALGALON, SPECIAL);
                    events.ScheduleEvent(EVENT_START_COMBAT, 18000);
                }

                events.ScheduleEvent(EVENT_INTRO_TIMER_DONE, introDelay);
                events.ScheduleEvent(EVENT_QUANTUM_STRIKE, 3500 + introDelay);
                events.ScheduleEvent(EVENT_PHASE_PUNCH, 15500 + introDelay);
                events.ScheduleEvent(EVENT_SUMMON_COLLAPSING_STAR, 18000 + introDelay);
                events.ScheduleEvent(EVENT_BIG_BANG, 90000 + introDelay);
                events.ScheduleEvent(EVENT_ASCEND_TO_THE_HEAVENS, 360000 + introDelay);
                events.ScheduleEvent(EVENT_COSMIC_SMASH, 25000 + introDelay);

                std::list<Creature*> stalkers;
                me->GetCreatureListWithEntryInGrid(stalkers, NPC_ALGALON_STALKER, 50.f);

                for (auto itr = stalkers.begin(); itr != stalkers.end(); ++itr)
                    (*itr)->m_Events.KillAllEvents(true);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_UNIT)
                {
                    fedOnTears = true;

                    if (!hasYelled)
                    {
                        hasYelled = true;
                        events.ScheduleEvent(EVENT_UNLOCK_YELL, 1000);
                        Talk(SAY_ALGALON_KILL, ObjectGuid::Empty, false, 350.f);
                    }
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (fightWon)
                {
                    damage = 0;
                    return;
                }

                if (!phaseTwo && me->HealthBelowPctDamaged(20, damage))
                {
                    phaseTwo = true;
                    Talk(SAY_ALGALON_PHASE_TWO, ObjectGuid::Empty, false, 350.f);
                    summons.DespawnEntry(NPC_LIVING_CONSTELLATION);
                    summons.DespawnEntry(NPC_COLLAPSING_STAR);
                    summons.DespawnEntry(NPC_BLACK_HOLE);
                    summons.DespawnEntry(NPC_ALGALON_VOID_ZONE_VISUAL_STALKER);
                    events.CancelEvent(EVENT_SUMMON_COLLAPSING_STAR);

                    std::list<Creature*> stalkers;
                    me->GetCreatureListWithEntryInGrid(stalkers, NPC_ALGALON_STALKER, 50.f);

                    for (auto itr = stalkers.begin(); itr != stalkers.end(); ++itr)
                        (*itr)->m_Events.KillAllEvents(true);

                    for (uint32 i = 0; i < 4; ++i)
                        if (Creature* wormhole = DoSummon(NPC_WORM_HOLE, CollapsingStarSP[i], TEMPSUMMON_MANUAL_DESPAWN))
                            wormhole->m_Events.AddEvent(new SummonUnleashedDarkMatter(wormhole), wormhole->m_Events.CalculateTime(i >= 2 ? 8000 : 6000));
                }
                else if ((int32(me->GetHealth()) - int32(damage)) < CalculatePct<int32>(int32(me->GetMaxHealth()), 2.5f) && !fightWon)
                {
                    fightWon = true;
                    damage = 0;
                    me->SetReactState(REACT_PASSIVE);
                    me->AttackStop();
                    me->setFaction(35);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    DoCast(me, SPELL_SELF_STUN);
                    events.Reset();
                    summons.DespawnAll();
                    events.SetPhase(PHASE_ROLE_PLAY);
                    events.ScheduleEvent(EVENT_OUTRO_START, 1500);
                    events.ScheduleEvent(EVENT_OUTRO_1, 7200);
                    events.ScheduleEvent(EVENT_OUTRO_2, 8700);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if ((!(events.IsInPhase(PHASE_ROLE_PLAY) || events.IsInPhase(PHASE_BIG_BANG)) && !UpdatePlayerVictim()) || !CheckInRoom())
                    return;

                events.Update(diff);

                if (!events.IsInPhase(PHASE_ROLE_PLAY) && me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INTRO_LANDING:
                            me->SetDisableGravity(false);
                            break;
                        case EVENT_INTRO_1:
                            me->RemoveAurasDueToSpell(SPELL_RIDE_THE_LIGHTNING);
                            Talk(SAY_ALGALON_INTRO_1, ObjectGuid::Empty, false, 350.f);
                            break;
                        case EVENT_INTRO_2:
                            DoCastAOE(SPELL_SUMMON_AZEROTH, true);
                            Talk(SAY_ALGALON_INTRO_2, ObjectGuid::Empty, false, 350.f);
                            break;
                        case EVENT_INTRO_3:
                            Talk(SAY_ALGALON_INTRO_3, ObjectGuid::Empty, false, 350.f);
                            break;
                        case EVENT_INTRO_FINISH:
                            events.Reset();
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                            break;
                        case EVENT_START_COMBAT:
                            _EnterCombat();
                            break;
                        case EVENT_INTRO_TIMER_DONE:
                            {
                                me->SetSheath(SHEATH_STATE_MELEE);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_NPC);
                                me->SetReactState(REACT_AGGRESSIVE);
                                DoCastAOE(SPELL_SUPERMASSIVE_FAIL, true);

                                if (Unit* victim = SelectPlayerVictim())
                                    AttackStart(victim);

                                for (uint32 i = 0; i < 11; ++i)
                                    DoSummon(NPC_LIVING_CONSTELLATION, ConstellationSP[i], 0, TEMPSUMMON_DEAD_DESPAWN);

                                std::list<Creature*> stalkers;
                                me->GetCreatureListWithEntryInGrid(stalkers, NPC_ALGALON_STALKER, 50.f);

                                if (!stalkers.empty())
                                {
                                    Unit* stalker = Trinity::Containers::SelectRandomContainerElement(stalkers);
                                    stalker->m_Events.AddEvent(new ActivateLivingConstellation(stalker), stalker->m_Events.CalculateTime(urand(45000, 50000)));
                                }

                                events.SetPhase(PHASE_NORMAL);
                                events.ScheduleEvent(EVENT_SUMMON_CONSTELLATION, 200000);
                            }
                            break;
                        case EVENT_SUMMON_CONSTELLATION:
                            {
                                for (uint32 i = 0; i < 11; ++i)
                                    DoSummon(NPC_LIVING_CONSTELLATION, ConstellationSP[i], 0, TEMPSUMMON_DEAD_DESPAWN);

                                events.ScheduleEvent(EVENT_SUMMON_CONSTELLATION, 200000);
                            }
                            break;
                        case EVENT_QUANTUM_STRIKE:
                            DoCastVictim(SPELL_QUANTUM_STRIKE);
                            events.ScheduleEvent(EVENT_QUANTUM_STRIKE, urand(3000, 5000));
                            break;
                        case EVENT_PHASE_PUNCH:
                            DoCastVictim(SPELL_PHASE_PUNCH);
                            events.ScheduleEvent(EVENT_PHASE_PUNCH, 15500);
                            break;
                        case EVENT_SUMMON_COLLAPSING_STAR:
                            {
                                Talk(SAY_ALGALON_COLLAPSING_STAR, ObjectGuid::Empty, false, 350.f);
                                Talk(EMOTE_ALGALON_COLLAPSING_STAR, ObjectGuid::Empty, false, 350.f);

                                for (uint32 i = 0; i < 4; ++i)
                                    me->SummonCreature(NPC_COLLAPSING_STAR, CollapsingStarSP[i], TEMPSUMMON_CORPSE_DESPAWN);

                                events.ScheduleEvent(EVENT_SUMMON_COLLAPSING_STAR, 60000);
                            }
                            break;
                        case EVENT_BIG_BANG:
                            {
                                Talk(SAY_ALGALON_BIG_BANG, ObjectGuid::Empty, false, 350.f);
                                Talk(EMOTE_ALGALON_BIG_BANG, ObjectGuid::Empty, false, 350.f);

                                std::list<Creature*> constellations;
                                me->GetCreatureListWithEntryInGrid(constellations, NPC_LIVING_CONSTELLATION, 50.f);

                                for (auto constellation : constellations)
                                    constellation->AI()->DoAction(ACTION_BIG_BANG);

                                DoCastAOE(SPELL_BIG_BANG);
                                events.SetPhase(PHASE_BIG_BANG);
                                events.ScheduleEvent(EVENT_BIG_BANG, 90500);
                                events.ScheduleEvent(EVENT_RESUME_UPDATING, 9500);
                            }
                            break;
                        case EVENT_RESUME_UPDATING:
                            events.SetPhase(0);
                            break;
                        case EVENT_ASCEND_TO_THE_HEAVENS:
                            Talk(SAY_ALGALON_ASCEND, ObjectGuid::Empty, false, 350.f);
                            DoCastAOE(SPELL_ASCEND_TO_THE_HEAVENS);
                            events.ScheduleEvent(EVENT_EVADE, 2500);
                            break;
                        case EVENT_EVADE:
                            EnterEvadeMode();
                            break;
                        case EVENT_COSMIC_SMASH:
                            Talk(EMOTE_ALGALON_COSMIC_SMASH, ObjectGuid::Empty, false, 350.f);
                            DoCastAOE(SPELL_COSMIC_SMASH);
                            events.ScheduleEvent(EVENT_COSMIC_SMASH, 25500);
                            break;
                        case EVENT_UNLOCK_YELL:
                            hasYelled = false;
                            break;
                        case EVENT_OUTRO_START:
                            instance->SetBossState(BOSS_ALGALON, DONE);
                            break;
                        case EVENT_OUTRO_1:
                            me->RemoveAllAurasOnEvade();
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_RENAME);
                            break;
                        case EVENT_OUTRO_2:
                            _EnterEvadeMode();
                            me->GetMotionMaster()->MoveSplinePoint(AlgalonOutroPos);
                            events.ScheduleEvent(EVENT_AT_OUTRO_POSITION, me->GetSplineDuration());
                            break;
                        case EVENT_AT_OUTRO_POSITION:
                            me->SetFacingTo(1.605703f);
                            events.ScheduleEvent(EVENT_OUTRO_3, 1200);
                            events.ScheduleEvent(EVENT_OUTRO_4, 2400);
                            events.ScheduleEvent(EVENT_OUTRO_5, 8500);
                            events.ScheduleEvent(EVENT_OUTRO_6, 15500);
                            events.ScheduleEvent(EVENT_OUTRO_7, 55500);
                            events.ScheduleEvent(EVENT_OUTRO_8, 73500);
                            events.ScheduleEvent(EVENT_OUTRO_9, 85500);
                            events.ScheduleEvent(EVENT_OUTRO_10, 108500);
                            events.ScheduleEvent(EVENT_OUTRO_11, 123500);
                            break;
                        case EVENT_OUTRO_3:
                            DoCastAOE(SPELL_KILL_CREDIT);
                            break;
                        case EVENT_OUTRO_4:
                            DoCastAOE(SPELL_SUPERMASSIVE_FAIL);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            break;
                        case EVENT_OUTRO_5:
                            {
                                if (Creature* brann = me->SummonCreature(NPC_BRANN_BRONZBEARD_ALG, BrannOutroPos[0], TEMPSUMMON_TIMED_DESPAWN, 131500))
                                    brann->AI()->DoAction(ACTION_OUTRO);
                            }
                            break;
                        case EVENT_OUTRO_6:
                            Talk(SAY_ALGALON_OUTRO_1, ObjectGuid::Empty, false, 350.f);
                            me->SetStandState(UNIT_STAND_STATE_KNEEL);
                            break;
                        case EVENT_OUTRO_7:
                            Talk(SAY_ALGALON_OUTRO_2, ObjectGuid::Empty, false, 350.f);
                            break;
                        case EVENT_OUTRO_8:
                            Talk(SAY_ALGALON_OUTRO_3, ObjectGuid::Empty, false, 350.f);
                            break;
                        case EVENT_OUTRO_9:
                            Talk(SAY_ALGALON_OUTRO_4, ObjectGuid::Empty, false, 350.f);
                            break;
                        case EVENT_OUTRO_10:
                            Talk(SAY_ALGALON_OUTRO_5, ObjectGuid::Empty, false, 350.f);
                            break;
                        case EVENT_OUTRO_11:
                            me->SetStandState(UNIT_STAND_STATE_STAND);
                            DoCast(me, SPELL_TELEPORT);
                            me->DespawnOrUnsummon(1500);
                            break;
                        case EVENT_DESPAWN_ALGALON_1:
                            Talk(SAY_ALGALON_DESPAWN_1, ObjectGuid::Empty, false, 350.f);
                            break;
                        case EVENT_DESPAWN_ALGALON_2:
                            Talk(SAY_ALGALON_DESPAWN_2, ObjectGuid::Empty, false, 350.f);
                            break;
                        case EVENT_DESPAWN_ALGALON_3:
                            Talk(SAY_ALGALON_DESPAWN_3, ObjectGuid::Empty, false, 350.f);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_algalon_living_constellation : public CreatureScript
{
    public:
        npc_algalon_living_constellation() : CreatureScript("npc_algalon_living_constellation") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public CreatureAI
        {
            creature_script_impl(Creature* creature) : CreatureAI(creature) { }

            enum
            {
                EVENT_RESUME_UPDATING               = 1,
                EVENT_ARCANE_BARRAGE                = 2,

                SPELL_ARCANE_BARRAGE                = 64599,
                SPELL_CONSTELLATION_PHASE_EFFECT    = 65509,
                SPELL_BLACK_HOLE_CREDIT             = 65312,
            };

            EventMap events;
            bool isActive;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                isActive = false;
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_ACTIVE_CONSTELLATION)
                    return isActive ? 1 : 0;

                return 0;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_ACTIVATE_STAR:
                        {
                            Unit* target = NULL;

                            if (me->IsSummon())
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                {
                                    DoublePredicateSelector<NonTankTargetSelector, DefaultTargetSelector> checker(NonTankTargetSelector(summoner), DefaultTargetSelector(summoner, 0.f, 0.f, true));
                                    target = summoner->GetAI()->SelectTarget(SELECT_TARGET_RANDOM, 0, checker);
                                }
                            }

                            if (!target)
                                target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true);

                            isActive = true;
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            AttackStart(target);
                            events.ScheduleEvent(EVENT_ARCANE_BARRAGE, 2500);
                        }
                        break;
                    case ACTION_BIG_BANG:
                        events.DelayEvents(9500);
                        break;
                }
            }

            void SpellHit(Unit* caster, SpellInfo const* spell) override
            {
                if (spell->Id != SPELL_CONSTELLATION_PHASE_EFFECT || caster->GetTypeId() != TYPEID_UNIT)
                    return;

                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, EVENT_ID_SUPERMASSIVE_START);

                caster->CastSpell((Unit*)NULL, SPELL_BLACK_HOLE_CREDIT, TRIGGERED_FULL_MASK);
                caster->ToCreature()->DespawnOrUnsummon(1);
                me->DespawnOrUnsummon(1);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ARCANE_BARRAGE)
                {
                    me->CastCustomSpell(SPELL_ARCANE_BARRAGE, SPELLVALUE_MAX_TARGETS, 1, (Unit*)NULL, true);
                    events.ScheduleEvent(EVENT_ARCANE_BARRAGE, 2500);
                }
            }
        };
};

class npc_algalon_collapsing_star : public CreatureScript
{
    public:
        npc_algalon_collapsing_star() : CreatureScript("npc_algalon_collapsing_star") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public PassiveAI
        {
            creature_script_impl(Creature* creature)
                : PassiveAI(creature)
                , dying(false)
            { }

            enum
            {
                SPELL_BLACK_HOLE_SPAWN_VISUAL   = 62003,
                SPELL_SUMMON_BLACK_HOLE         = 62189,
            };

            bool dying;

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() != NPC_BLACK_HOLE)
                    return;

                if (TempSummon* summ = me->ToTempSummon())
                    if (Creature* algalon = ObjectAccessor::GetCreature(*me, summ->GetSummonerGUID()))
                        algalon->AI()->JustSummoned(summoned);

                me->DespawnOrUnsummon(1);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (dying)
                {
                    damage = 0;
                    return;
                }

                if (damage >= me->GetHealth())
                {
                    dying = true;
                    damage = 0;
                    DoCast(me, SPELL_BLACK_HOLE_SPAWN_VISUAL, true);
                    DoCast(me, SPELL_SUMMON_BLACK_HOLE, true);
                }
            }
        };
};

class npc_algalon_brann_bronzebeard : public CreatureScript
{
    public:
        npc_algalon_brann_bronzebeard() : CreatureScript("npc_algalon_brann_bronzebeard") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_MOVE_TO_PLANETARIUM  = 1,
                ACTION_IN_PLANETARIUM       = 2,
                ACTION_SUMMON_ALGALON       = 3,
                ACTION_BRANN_OUTRO_1        = 4,
                ACTION_BRANN_OUTRO_2        = 5,

                SAY_BRANN_ALGALON_INTRO_1   = 0,
                SAY_BRANN_ALGALON_INTRO_2   = 1,
                SAY_BRANN_ALGALON_OUTRO     = 2,
            };

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_INTRO:
                        me->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_PLANETARIUM), me->m_Events.CalculateTime(me->GetSplineDuration() + 7000));
                        break;
                    case ACTION_MOVE_TO_PLANETARIUM:
                        me->GetMotionMaster()->MoveSplinePath(2, false, true, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_IN_PLANETARIUM), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_IN_PLANETARIUM:
                        Talk(SAY_BRANN_ALGALON_INTRO_1, ObjectGuid::Empty, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_ALGALON), me->m_Events.CalculateTime(7500));
                        break;
                    case ACTION_SUMMON_ALGALON:
                        {
                            if (Creature* algalon = me->GetMap()->SummonCreature(NPC_ALGALON, AlgalonSP))
                                algalon->AI()->DoAction(ACTION_START_INTRO);
                        }
                        break;
                    case ACTION_FINISH_INTRO:
                        Talk(SAY_BRANN_ALGALON_INTRO_2, ObjectGuid::Empty, false, 350.f);
                        me->GetMotionMaster()->MoveSplinePath(3, false, false, 0.f, false, false);
                        me->DespawnOrUnsummon(me->GetSplineDuration());
                        break;
                    case ACTION_OUTRO:
                        me->GetMotionMaster()->MoveSplinePoint(BrannOutroPos[1], 0.f, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BRANN_OUTRO_1), me->m_Events.CalculateTime(90000));
                        break;
                    case ACTION_BRANN_OUTRO_1:
                        Talk(SAY_BRANN_ALGALON_OUTRO, ObjectGuid::Empty, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BRANN_OUTRO_2), me->m_Events.CalculateTime(27000));
                        break;
                    case ACTION_BRANN_OUTRO_2:
                        me->GetMotionMaster()->MoveSplinePoint(BrannOutroPos[2], 0.f, false);
                        break;
                }
            }
        };
};

class go_celestial_planetarium_access : public GameObjectScript
{
    public:
        go_celestial_planetarium_access() : GameObjectScript("go_celestial_planetarium_access") { }

    private:
        GameObjectAI* GetAI(GameObject* go) const override
        {
            return GetUlduarAI<go_script_impl>(go);
        }

        struct go_script_impl : public GameObjectAI
        {
            go_script_impl(GameObject* go) : GameObjectAI(go) { }

            enum
            {
                ITEM_KEY_NORMAL = 45796,
                ITEM_KEY_HEROIC = 45798,
            };

            bool GossipHello(Player* player) override
            {
                if (go->HasFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE))
                    return false;

                if (InstanceScript* instance = go->GetInstanceScript())
                { 
                    if (instance->GetBossState(BOSS_YOGG_SARON) != DONE)
                        return false;

                    uint32 keyEntry = player->GetMap()->GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL ? ITEM_KEY_NORMAL : ITEM_KEY_HEROIC;

                    if (!player->HasItemCount(keyEntry))
                        return false;

                    // Start Algalon event
                    go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE);

                    if (Creature* brann = go->SummonCreature(NPC_BRANN_BRONZBEARD_ALG, BrannIntroSP))
                        brann->AI()->DoAction(ACTION_START_INTRO);

                    instance->SetData(DATA_ALGALON_SUMMON_STATE, 1);

                    if (GameObject* sigil = ObjectAccessor::GetGameObject(*go, instance->GetGuidData(DATA_SIGILDOOR_01)))
                        sigil->SetGoState(GO_STATE_ACTIVE);

                    if (GameObject* sigil = ObjectAccessor::GetGameObject(*go, instance->GetGuidData(DATA_SIGILDOOR_02)))
                        sigil->SetGoState(GO_STATE_ACTIVE);
                }

                return false;
            }
        };
};

uint32 const PhasePunchAlphaId[5]= 
{
    64435,
    64434,
    64428,
    64421,
    64417
};

class spell_algalon_phase_punch : public SpellScriptLoader
{
    public:
        spell_algalon_phase_punch() : SpellScriptLoader("spell_algalon_phase_punch") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandlePeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (GetStackAmount() != 1)
                    GetTarget()->RemoveAurasDueToSpell(PhasePunchAlphaId[GetStackAmount() - 2]);

                GetTarget()->CastSpell(GetTarget(), PhasePunchAlphaId[GetStackAmount() - 1], TRIGGERED_FULL_MASK);

                if (GetStackAmount() == 5)
                    Remove(AURA_REMOVE_BY_DEFAULT);
            }

            void OnRemove(AuraEffect const*, AuraEffectHandleModes)
            {
                if (GetStackAmount() != 5)
                    GetTarget()->RemoveAurasDueToSpell(PhasePunchAlphaId[GetStackAmount() - 1]);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_algalon_arcane_barrage : public SpellScriptLoader
{
    public:
        spell_algalon_arcane_barrage() : SpellScriptLoader("spell_algalon_arcane_barrage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void SelectTarget(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(ExcludeTargetCheck(caster->GetVictim()));
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::SelectTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_algalon_trigger_3_adds : public SpellScriptLoader
{
    public:
        spell_algalon_trigger_3_adds() : SpellScriptLoader("spell_algalon_trigger_3_adds") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class ActiveConstellationFilter
            {
                public:
                    bool operator()(WorldObject* target) const
                    {
                        return target->ToUnit() && target->ToUnit()->GetAI() && target->ToUnit()->GetAI()->GetData(TYPE_ACTIVE_CONSTELLATION);
                    }
            };

            void SelectTarget(WorldObjectList& targets)
            {
                targets.remove_if(ActiveConstellationFilter());
            }

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* target = GetHitCreature())
                    target->AI()->DoAction(ACTION_ACTIVATE_STAR);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::SelectTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_algalon_collapse : public SpellScriptLoader
{
    public:
        spell_algalon_collapse() : SpellScriptLoader("spell_algalon_collapse") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandlePeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                GetTarget()->DealDamage(GetTarget(), GetTarget()->CountPctFromMaxHealth(1), NULL, NODAMAGE);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_algalon_big_bang : public SpellScriptLoader
{
    public:
        spell_algalon_big_bang() : SpellScriptLoader("spell_algalon_big_bang") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
            {
                _targetCount = 0;
            }

        private:
            bool Load() override
            {
                return GetCaster()->GetTypeId() == TYPEID_UNIT && GetCaster()->IsAIEnabled();
            }

            void CountTargets(WorldObjectList& targets)
            {
                _targetCount = targets.size();
            }

            void CheckTargets()
            {
                if (!_targetCount)
                    GetCaster()->GetAI()->DoAction(ACTION_ASCEND);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::CountTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                AfterCast += SpellCastFn(spell_script_impl::CheckTargets);
            }

            uint32 _targetCount;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_algalon_remove_phase : public SpellScriptLoader
{
    public:
        spell_algalon_remove_phase() : SpellScriptLoader("spell_algalon_remove_phase") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandlePeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                GetTarget()->RemoveAurasByType(SPELL_AURA_PHASE);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

// 62295 - Cosmic Smash
class spell_algalon_cosmic_smash : public SpellScriptLoader
{
    public:
        spell_algalon_cosmic_smash() : SpellScriptLoader("spell_algalon_cosmic_smash") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellDestination& dest)
            {
                Position const offset = { 0.0f, 0.0f, 65.0f, 0.0f };
                dest.RelocateOffset(offset);
            }

            void Register() override
            {
                OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_script_impl::ModDestHeight, EFFECT_0, TARGET_DEST_CASTER_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_algalon_cosmic_smash_damage : public SpellScriptLoader
{
    public:
        spell_algalon_cosmic_smash_damage() : SpellScriptLoader("spell_algalon_cosmic_smash_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void RecalculateDamage()
            {
                if (!GetExplTargetDest() || !GetHitUnit())
                    return;

                float distance = GetHitUnit()->GetDistance2d(GetExplTargetDest()->GetPositionX(), GetExplTargetDest()->GetPositionY());
                if (distance > 6.0f)
                    SetHitDamage(int32(float(GetHitDamage()) / distance) * 2);
            }

            void Register() override
            {
                OnHit += SpellHitFn(spell_script_impl::RecalculateDamage);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_algalon_supermassive_fail : public SpellScriptLoader
{
    public:
        spell_algalon_supermassive_fail() : SpellScriptLoader("spell_algalon_supermassive_fail") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void RecalculateDamage()
            {
                if (!GetHitPlayer())
                    return;

                GetHitPlayer()->ResetAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, ACHIEVEMENT_CRITERIA_CONDITION_NO_SPELL_HIT, GetSpellInfo()->Id, true);
            }

            void Register() override
            {
                OnHit += SpellHitFn(spell_script_impl::RecalculateDamage);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_algalon_black_hole : public SpellScriptLoader
{
    public:
        spell_algalon_black_hole() : SpellScriptLoader("spell_algalon_black_hole") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_BLACK_HOLE_DAMAGE = 62169,
            };

            void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->CastSpell(target, SPELL_BLACK_HOLE_DAMAGE, true);
            }

            void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->RemoveAura(SPELL_BLACK_HOLE_DAMAGE);
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_PHASE, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_PHASE, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class achievement_he_feeds_on_your_tears : public AchievementCriteriaScript
{
    public:
        achievement_he_feeds_on_your_tears() : AchievementCriteriaScript("achievement_he_feeds_on_your_tears") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return (target && target->IsAIEnabled() && !target->GetAI()->GetData(DATA_HAS_FED_ON_TEARS));
        }
};

void AddSC_boss_algalon_the_observer()
{
    new boss_algalon_the_observer();
    new npc_algalon_living_constellation();
    new npc_algalon_collapsing_star();
    new npc_algalon_brann_bronzebeard();

    new go_celestial_planetarium_access();

    new spell_algalon_phase_punch();
    new spell_algalon_arcane_barrage();
    new spell_algalon_trigger_3_adds();
    new spell_algalon_collapse();
    new spell_algalon_big_bang();
    new spell_algalon_remove_phase();
    new spell_algalon_cosmic_smash();
    new spell_algalon_cosmic_smash_damage();
    new spell_algalon_supermassive_fail();
    new spell_algalon_black_hole();

    new achievement_he_feeds_on_your_tears();
}
