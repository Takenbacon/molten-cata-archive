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

#include "ScriptedCreature.h"
#include "utgarde_pinnacle.h"

enum Spells
{
    SPELL_ARCING_SMASH                          = 48260,
    SPELL_IMPALE                                = 48261,
    H_SPELL_IMPALE                              = 59268,
    SPELL_WITHERING_ROAR                        = 48256,
    H_SPELL_WITHERING_ROAR                      = 59267,
    SPELL_FREEZE                                = 16245,

    EVENT_ARCING_SMASH                          = 1,
    EVENT_IMPALE                                = 2,
    EVENT_WITHERING_ROAR                        = 3
};

//Orb spells
enum OrbSpells
{
    SPELL_ORB_VISUAL                            = 48044,
    SPELL_ORB_CHANNEL                           = 48048,
    SPELL_AWAKEN_SUBBOSS                        = 47669
};

enum Yells
{
    SAY_AGGRO                                = 0,
    SAY_SLAY                                 = 1,
    SAY_DEATH                                = 2
};

enum Creatures
{
    NPC_STASIS_CONTROLLER                       = 26688
};

Position const moveLocs[] =
{
    { 261.6f, -449.3f, 112.5f, 0.0f },
    { 263.3f, -454.0f, 112.5f, 0.0f },
    { 291.5f, -450.4f, 112.5f, 0.0f },
    { 291.5f, -454.0f, 112.5f, 0.0f },
    { 310.0f, -453.4f, 112.5f, 0.0f },
    { 238.6f, -460.7f, 109.5f, 0.0f }
};

enum Phase
{
    PHASE_FRENZIED_WORGEN,
    PHASE_RAVENOUS_FURLBORG,
    PHASE_MASSIVE_JORMUNGAR,
    PHASE_FEROCIOUS_RHINO,
    PHASE_GORTOK_PALEHOOF,
    PHASE_NONE
};

enum Misc
{
    ACTION_RESET,
    ACTION_NEXT_PHASE,
};

class DelayEventWakeBeast : public BasicEvent
{
public:
    DelayEventWakeBeast(Creature* orb, ObjectGuid beastGuid) : me(orb), m_beastGuid(beastGuid) { }

private:
    bool Execute(uint64 /*time*/, uint32 /*diff*/)
    {
        Creature* beast = ObjectAccessor::GetCreature(*me, m_beastGuid);

        if (!beast || beast->isDead())
            return true;

        me->InterruptNonMeleeSpells(false);

        beast->RemoveAurasDueToSpell(SPELL_FREEZE);
        beast->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        beast->SetStandState(UNIT_STAND_STATE_STAND);
        beast->SetInCombatWithZone();

        if (Unit* target = beast->SelectNearestTarget(100.0f, true))
            beast->AI()->AttackStart(target);

        return true;
    }

    Creature* me;
    ObjectGuid m_beastGuid;
};

class boss_palehoof : public CreatureScript
{
public:
    boss_palehoof() : CreatureScript("boss_palehoof") { }

    struct boss_palehoofAI : public BossAI
    {
        boss_palehoofAI(Creature* creature) : BossAI(creature, DATA_GORTOK_PALEHOOF)
        {
            Initialize();
        }

        void Initialize()
        {
            for (uint32 i = PHASE_FRENZIED_WORGEN; i < PHASE_GORTOK_PALEHOOF; ++i)
                Sequence[i] = Phase(i);

            /// This ensures a random order and only executes each phase once.
            std::random_shuffle(Sequence, Sequence + PHASE_GORTOK_PALEHOOF);

            beastsReleaased = 0;
            currentPhase = PHASE_NONE;
        }

        Phase currentPhase;
        uint8 beastsReleaased;
        Phase Sequence[4];

        void InitializeAI() override
        {
            Reset();
            JustReachedHome();
        }

        void Reset() override
        {
            _Reset();
            Initialize();

            for (uint8 i = DATA_FRENZIED_WORGEN; i <= DATA_FEROCIOUS_RHINO; ++i)
                if (Creature* beast = ObjectAccessor::GetCreature(*me, instance->GetGuidData(i)))
                    if (!beast->IsAlive())
                        beast->Respawn();

            if (GameObject* go = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_GORTOK_PALEHOOF_SPHERE)))
            {
                go->SetGoState(GO_STATE_READY);
                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            Talk(SAY_AGGRO);

            events.ScheduleEvent(EVENT_ARCING_SMASH, 15000);
            events.ScheduleEvent(EVENT_IMPALE, 12000);
            events.ScheduleEvent(EVENT_WITHERING_ROAR, 10000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_ARCING_SMASH:
                    DoCast(SPELL_ARCING_SMASH);
                    events.ScheduleEvent(EVENT_ARCING_SMASH, urand(13000, 17000));
                    break;
                case EVENT_IMPALE:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true), SPELL_IMPALE);
                    events.ScheduleEvent(EVENT_IMPALE, urand(8000, 12000));
                    break;
                case EVENT_WITHERING_ROAR:
                    DoCast(SPELL_WITHERING_ROAR);
                    events.ScheduleEvent(EVENT_WITHERING_ROAR, urand(8000, 12000));
                    break;
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            _JustDied();
            Talk(SAY_DEATH);
        }

        void KilledUnit(Unit* who) override
        {
            if (who->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_SLAY);
        }

        void DoAction(int32 action) override
        {
            if (action != ACTION_NEXT_PHASE)
                return;

            if (currentPhase == PHASE_NONE)
                instance->SetBossState(DATA_GORTOK_PALEHOOF, IN_PROGRESS);

            if (beastsReleaased >= DUNGEON_MODE(2, 4))
                currentPhase = PHASE_GORTOK_PALEHOOF;
            else
            {
                currentPhase = Sequence[beastsReleaased];
                ++beastsReleaased;
            }

            // send orb to summon spot
            if (Creature* orb = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_GORTOK_ORB)))
                if (orb->IsAlive())
                {
                    uint8 nextBossId = 0;

                    switch (currentPhase)
                    {
                        case PHASE_FRENZIED_WORGEN:
                            nextBossId = DATA_FRENZIED_WORGEN;
                            break;
                        case PHASE_RAVENOUS_FURLBORG:
                            nextBossId = DATA_RAVENOUS_FURBOLG;
                            break;
                        case PHASE_MASSIVE_JORMUNGAR:
                            nextBossId = DATA_MASSIVE_JORMUNGAR;
                            break;
                        case PHASE_FEROCIOUS_RHINO:
                            nextBossId = DATA_FEROCIOUS_RHINO;
                            break;
                        case PHASE_GORTOK_PALEHOOF:
                            nextBossId = DATA_GORTOK_PALEHOOF;
                            break;
                    }

                    orb->GetMotionMaster()->MoveSplinePoint(moveLocs[currentPhase], 0.0f, false);
                    orb->m_Events.AddEvent(new DelayEventCastSpell(orb, SPELL_AWAKEN_SUBBOSS, instance->GetGuidData(nextBossId)), orb->m_Events.CalculateTime(orb->GetSplineDuration() + 2000));
                    orb->m_Events.AddEvent(new DelayEventWakeBeast(orb, instance->GetGuidData(nextBossId)), orb->m_Events.CalculateTime(orb->GetSplineDuration() + 7000));

                    if (nextBossId == DATA_GORTOK_PALEHOOF)
                        orb->DespawnOrUnsummon(orb->GetSplineDuration() + 10000);
                }
        }

        void MoveInLineOfSight(Unit* /*who*/) override { }

        void JustReachedHome() override
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
            me->SetStandState(UNIT_STAND_STATE_STAND);
            me->AddAura(SPELL_FREEZE, me);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetUtgardePinnacleAI<boss_palehoofAI>(creature);
    }
};

struct CommonBeastAI : public ScriptedAI
{
    CommonBeastAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

    void InitializeAI() override
    {
        JustReachedHome();
    }

    void Reset() override
    {
        events.Reset();

        if (instance && instance->GetBossState(DATA_GORTOK_PALEHOOF) == IN_PROGRESS)
            if (Creature* palehoof = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_GORTOK_PALEHOOF)))
                palehoof->AI()->Reset();
    }

    void JustDied(Unit* /*killer*/) override
    {
        events.Reset();

        if (instance && instance->GetBossState(DATA_GORTOK_PALEHOOF) == IN_PROGRESS)
            if (Creature* palehoof = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_GORTOK_PALEHOOF)))
                palehoof->AI()->DoAction(ACTION_NEXT_PHASE);
    }

    void JustReachedHome() override
    {
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->AddAura(SPELL_FREEZE, me);
    }

    void MoveInLineOfSight(Unit* /*who*/) override { }

    virtual void ExecuteEvent(uint32 eventId) { }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
            ExecuteEvent(eventId);

        DoMeleeAttackIfReady();
    }

    InstanceScript* instance;
    EventMap events;
};

class npc_ravenous_furbolg : public CreatureScript
{
public:
    npc_ravenous_furbolg() : CreatureScript("npc_ravenous_furbolg") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }

    struct creature_script_impl : public CommonBeastAI
    {
        creature_script_impl(Creature* creature) : CommonBeastAI(creature) { }

        enum
        {
            SPELL_CHAIN_LIGHTNING                       = 48140,
            H_SPELL_CHAIN_LIGHTNING                     = 59273,
            SPELL_CRAZED                                = 48139,
            SPELL_TERRIFYING_ROAR                       = 48144,

            EVENT_CHAIN_LIGHTNING                       = 1,
            EVENT_CRAZED,
            EVENT_TERRYIFYING_ROAR
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 5000);
            events.ScheduleEvent(EVENT_CRAZED, 10000);
            events.ScheduleEvent(EVENT_TERRYIFYING_ROAR, 15000);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_CHAIN_LIGHTNING:
                    DoCastVictim(IsHeroic() ? H_SPELL_CHAIN_LIGHTNING : SPELL_CHAIN_LIGHTNING);
                    events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(5000, 10000));
                    break;
                case EVENT_CRAZED:
                    DoCast(SPELL_CRAZED);
                    events.ScheduleEvent(EVENT_CRAZED, urand(8000, 12000));
                    break;
                case EVENT_TERRYIFYING_ROAR:
                    DoCast(SPELL_TERRIFYING_ROAR);
                    events.ScheduleEvent(EVENT_TERRYIFYING_ROAR, urand(10000, 20000));
                    break;
            }
        }
    };
};

class npc_frenzied_worgen : public CreatureScript
{
public:
    npc_frenzied_worgen() : CreatureScript("npc_frenzied_worgen") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }

    struct creature_script_impl : public CommonBeastAI
    {
        creature_script_impl(Creature* creature) : CommonBeastAI(creature) { }

        enum
        {
            SPELL_MORTAL_WOUND                          = 48137,
            H_SPELL_MORTAL_WOUND                        = 59265,
            SPELL_ENRAGE_1                              = 48138,
            SPELL_ENRAGE_2                              = 48142,

            EVENT_MORTAL_WOUND                          = 1,
            EVENT_ENRAGE_1                              = 2,
            EVENT_ENRAGE_2
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_MORTAL_WOUND, 5000);
            events.ScheduleEvent(EVENT_ENRAGE_1, 15000);
            events.ScheduleEvent(EVENT_ENRAGE_2, 10000);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_MORTAL_WOUND:
                    DoCastVictim(IsHeroic() ? H_SPELL_MORTAL_WOUND : SPELL_MORTAL_WOUND);
                    events.ScheduleEvent(EVENT_MORTAL_WOUND, urand(3000, 7000));
                    break;
                case EVENT_ENRAGE_1:
                    DoCast(SPELL_ENRAGE_1);
                    events.ScheduleEvent(EVENT_ENRAGE_1, 15000);
                    break;
                case EVENT_ENRAGE_2:
                    DoCast(SPELL_ENRAGE_2);
                    events.ScheduleEvent(EVENT_ENRAGE_2, 10000);
                    break;
            }
        }
    };
};

//ferocious rhino's spells
enum FerociousSpells
{
    SPELL_GORE                                  = 48130,
    H_SPELL_GORE                                = 59264,
    SPELL_GRIEVOUS_WOUND                        = 48105,
    H_SPELL_GRIEVOUS_WOUND                      = 59263,
    SPELL_STOMP                                 = 48131
};

class npc_ferocious_rhino : public CreatureScript
{
public:
    npc_ferocious_rhino() : CreatureScript("npc_ferocious_rhino") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }

    struct creature_script_impl : public CommonBeastAI
    {
        creature_script_impl(Creature* creature) : CommonBeastAI(creature) { }

        enum
        {
            SPELL_GORE                                  = 48130,
            H_SPELL_GORE                                = 59264,
            SPELL_GRIEVOUS_WOUND                        = 48105,
            H_SPELL_GRIEVOUS_WOUND                      = 59263,
            SPELL_STOMP                                 = 48131,

            EVENT_STOMP                                 = 1,
            EVENT_GORE                                  = 2,
            EVENT_GRIEVOUS_WOUND                        = 3
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_STOMP, 10000);
            events.ScheduleEvent(EVENT_GORE, 15000);
            events.ScheduleEvent(EVENT_GRIEVOUS_WOUND, 20000);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_STOMP:
                    DoCastVictim(SPELL_STOMP);
                    events.ScheduleEvent(EVENT_STOMP, urand(8000, 12000));
                    break;
                case EVENT_GORE:
                    DoCastVictim(IsHeroic() ? H_SPELL_GORE : SPELL_GORE);
                    events.ScheduleEvent(EVENT_GORE, urand(13000, 17000));
                    break;
                case EVENT_GRIEVOUS_WOUND:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true), IsHeroic() ? H_SPELL_GRIEVOUS_WOUND : SPELL_GRIEVOUS_WOUND);
                    events.ScheduleEvent(EVENT_GRIEVOUS_WOUND, urand(18000, 22000));
                    break;
            }
        }
    };
};

class npc_massive_jormungar : public CreatureScript
{
public:
    npc_massive_jormungar() : CreatureScript("npc_massive_jormungar") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }

    struct creature_script_impl : public CommonBeastAI
    {
        creature_script_impl(Creature* creature) : CommonBeastAI(creature) { }

        enum
        {
            SPELL_ACID_SPIT                             = 48132,
            SPELL_ACID_SPLATTER                         = 48136,
            H_SPELL_ACID_SPLATTER                       = 59272,
            SPELL_POISON_BREATH                         = 48133,
            H_SPELL_POISON_BREATH                       = 59271,

            EVENT_ACID_SPIT                             = 1,
            EVENT_ACID_SPLATTER                         = 2,
            EVENT_POISON_BREATH                         = 3
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_ACID_SPIT, 3000);
            events.ScheduleEvent(EVENT_ACID_SPLATTER, 12000);
            events.ScheduleEvent(EVENT_POISON_BREATH, 10000);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_ACID_SPIT:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true), SPELL_ACID_SPIT);
                    events.ScheduleEvent(EVENT_ACID_SPIT, urand(2000, 4000));
                    break;
                case EVENT_ACID_SPLATTER:
                    DoCast(IsHeroic() ? H_SPELL_ACID_SPLATTER : SPELL_ACID_SPLATTER);
                    events.ScheduleEvent(EVENT_ACID_SPLATTER, urand(10000, 14000));
                    break;
                case EVENT_POISON_BREATH:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true), IsHeroic() ? H_SPELL_POISON_BREATH : SPELL_POISON_BREATH);
                    events.ScheduleEvent(EVENT_POISON_BREATH, urand(8000, 12000));
                    break;
            }
        }
    };
};

class go_palehoof_sphere : public GameObjectScript
{
    public:
        go_palehoof_sphere() : GameObjectScript("go_palehoof_sphere") { }

        bool OnGossipHello(Player* player, GameObject* go) override
        {
            InstanceScript* instance = go->GetInstanceScript();

            if (!instance)
                return false;

            Creature* palehoof = ObjectAccessor::GetCreature(*go, instance->GetGuidData(DATA_GORTOK_PALEHOOF));

            if (palehoof && palehoof->IsAlive())
                if (Creature* orb = palehoof->SummonCreature(NPC_STASIS_CONTROLLER, moveLocs[5], TEMPSUMMON_CORPSE_DESPAWN))
                {
                    player->CastSpell(player, 48048, true);

                    go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    go->SetGoState(GO_STATE_ACTIVE);

                    orb->SetDisableGravity(true);
                    orb->SetCanFly(true);
                    orb->CastSpell(orb, SPELL_ORB_VISUAL, true);
                    orb->NearTeleportTo(moveLocs[5]);

                    orb->GetMotionMaster()->MoveTakeoff(0, orb->GetPositionX(), orb->GetPositionY(), orb->GetPositionZ() + 3.0f, 0.7f);
                    palehoof->m_Events.AddEvent(new DelayEventDoAction(palehoof, ACTION_NEXT_PHASE), palehoof->m_Events.CalculateTime(orb->GetSplineDuration()));
                }

            return true;
        }
};

void AddSC_boss_palehoof()
{
    new boss_palehoof();
    new npc_ravenous_furbolg();
    new npc_frenzied_worgen();
    new npc_ferocious_rhino();
    new npc_massive_jormungar();
    new go_palehoof_sphere();
}
