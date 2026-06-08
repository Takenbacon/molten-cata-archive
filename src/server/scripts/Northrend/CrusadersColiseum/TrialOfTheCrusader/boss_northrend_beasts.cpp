/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2010 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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
#include "Vehicle.h"
#include "trial_of_the_crusader.h"

enum Yells
{
    // Acidmaw & Dreadscale
    EMOTE_ENRAGE                    = 0,

    // Icehowl
    EMOTE_TRAMPLE_START             = 0,
    EMOTE_TRAMPLE_CRASH             = 1,
    EMOTE_TRAMPLE_FAIL              = 2,
};

enum Equipment
{
    EQUIP_MAIN                      = 50760,
    EQUIP_OFFHAND                   = 48040,
    EQUIP_RANGED                    = 47267,
    EQUIP_DONE                      = EQUIP_NO_CHANGE,
};

enum Model
{
    MODEL_ACIDMAW_STATIONARY        = 29815,
    MODEL_ACIDMAW_MOBILE            = 29816,
    MODEL_DREADSCALE_STATIONARY     = 26935,
    MODEL_DREADSCALE_MOBILE         = 24564,
};

enum BeastSummons
{
    NPC_SNOBOLD_VASSAL              = 34800,
    NPC_FIRE_BOMB                   = 34854,
    NPC_SLIME_POOL                  = 35176,
    MAX_SNOBOLDS                    = 4,
};

enum BossSpells
{
    //Gormok
    SPELL_IMPALE                    = 66331,
    SPELL_STAGGERING_STOMP          = 67648,
    SPELL_RISING_ANGER              = 66636,
    //Snobold
    SPELL_SNOBOLLED                 = 66406,
    SPELL_BATTER                    = 66408,
    SPELL_FIRE_BOMB                 = 66313,
    SPELL_FIRE_BOMB_1               = 66317,
    SPELL_FIRE_BOMB_DOT             = 66318,
    SPELL_HEAD_CRACK                = 66407,

    //Acidmaw & Dreadscale
    SPELL_ACID_SPIT                 = 66880,
    SPELL_PARALYTIC_SPRAY           = 66901,
    SPELL_ACID_SPEW                 = 66819,
    SPELL_PARALYTIC_BITE            = 66824,
    SPELL_SWEEP_0                   = 66794,
    SUMMON_SLIME_POOL               = 66883,
    SPELL_FIRE_SPIT                 = 66796,
    SPELL_MOLTEN_SPEW               = 66821,
    SPELL_BURNING_BITE              = 66879,
    SPELL_BURNING_SPRAY             = 66902,
    SPELL_SWEEP_1                   = 67646,
    SPELL_EMERGE_0                  = 66947,
    SPELL_SUBMERGE_0                = 66948,
    SPELL_ENRAGE                    = 68335,
    SPELL_SLIME_POOL_EFFECT         = 66882, //In 60s it diameter grows from 10y to 40y (r=r+0.25 per second)

    //Icehowl
    SPELL_FEROCIOUS_BUTT            = 66770,
    SPELL_MASSIVE_CRASH             = 66683,
    SPELL_WHIRL                     = 67345,
    SPELL_ARCTIC_BREATH             = 66689,
    SPELL_TRAMPLE                   = 66734,
    SPELL_FROTHING_RAGE             = 66759,
    SPELL_STAGGERED_DAZE            = 66758,
};

enum Events
{
    // Gormok
    EVENT_IMPALE                    = 1,
    EVENT_STAGGERING_STOMP          = 2,
    EVENT_THROW                     = 3,

    // Acidmaw & Dreadscale
    EVENT_BITE                      = 7,
    EVENT_SPEW                      = 8,
    EVENT_SLIME_POOL                = 9,
    EVENT_SPIT                      = 10,
    EVENT_SPRAY                     = 11,
    EVENT_SWEEP                     = 12,
    EVENT_SUBMERGE                  = 13,
    EVENT_EMERGE                    = 14,

    // Icehowl
    EVENT_FEROCIOUS_BUTT            = 16,
    EVENT_MASSIVE_CRASH             = 17,
    EVENT_WHIRL                     = 18,
    EVENT_ARCTIC_BREATH             = 19,
    EVENT_TRAMPLE                   = 20,
};

enum Phases
{
    PHASE_MOBILE                    = 1,
    PHASE_STATIONARY                = 2,
    PHASE_SUBMERGED                 = 3,
};

class boss_gormok : public CreatureScript
{
    public:
        boss_gormok() : CreatureScript("boss_gormok") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_BEASTS) { }

            void InitializeAI()
            {
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_READY_TO_FIGHT)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->SetInCombatWithZone();

                    instance->DoUseDoorOrButton(instance->GetGuidData(GO_MAIN_GATE_DOOR));
                }
            }

            void EnterEvadeMode() override
            {
                instance->SetData(TYPE_NORTHREND_BEASTS, FAIL);

                summons.DespawnAll();
                me->DespawnOrUnsummon();
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                switch (seatId)
                {
                    case 0:
                        passenger->m_movementInfo.transport.pos.Relocate(-0.06334998f, 0.80675f, 9.670151f, 0.6981325f);
                        enterPos.Relocate(-0.06334998f, 0.80675f, 9.670151f, 0.6981325f);
                        break;
                    case 1:
                        passenger->m_movementInfo.transport.pos.Relocate(-0.06334998f, -0.9432499f, 9.670151f, 5.585053f);
                        enterPos.Relocate(-0.06334998f, -0.9432499f, 9.670151f, 5.585053f);
                        break;
                    case 2:
                        passenger->m_movementInfo.transport.pos.Relocate(-1.46335f, 0.80675f, 9.32015f, 0.6981325f);
                        enterPos.Relocate(-1.46335f, 0.80675f, 9.32015f, 0.6981325f);
                        break;
                    case 3:
                        passenger->m_movementInfo.transport.pos.Relocate(-1.46335f, -0.9432499f, 9.32015f, 5.585053f);
                        enterPos.Relocate(-1.46335f, -0.9432499f, 9.32015f, 5.585053f);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                me->SetInCombatWithZone();
                instance->SetData(TYPE_NORTHREND_BEASTS, GORMOK_IN_PROGRESS);

                for (uint8 i = 0; i < MAX_SNOBOLDS; i++)
                {
                    if (Creature* snobold = DoSpawnCreature(NPC_SNOBOLD_VASSAL, 0, 0, 0, 0, TEMPSUMMON_CORPSE_DESPAWN, 0))
                    {
                        snobold->EnterVehicle(me, i);
                        snobold->SetInCombatWithZone();
                    }
                }

                auto const& players = me->GetMap()->GetPlayers();

                for (auto itr = players.begin(); itr != players.end(); ++itr)
                    if (Player* player = itr->GetSource())
                        player->SetVehicleId(RAND(443, 444, 445));

                events.ScheduleEvent(EVENT_IMPALE, urand(8000, 10000));
                events.ScheduleEvent(EVENT_STAGGERING_STOMP, 15000);
                events.ScheduleEvent(EVENT_THROW, urand(15000, 30000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                instance->SetData(TYPE_NORTHREND_BEASTS, GORMOK_DONE);

                auto const& players = me->GetMap()->GetPlayers();

                for (auto itr = players.begin(); itr != players.end(); ++itr)
                    if (Player* player = itr->GetSource())
                        player->SetVehicleId(0);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_IMPALE:
                            DoCastVictim(SPELL_IMPALE);
                            events.ScheduleEvent(EVENT_IMPALE, urand(8000, 10000));
                            return;
                        case EVENT_STAGGERING_STOMP:
                            DoCastVictim(SPELL_STAGGERING_STOMP);
                            events.ScheduleEvent(EVENT_STAGGERING_STOMP, 20000);
                            return;
                        case EVENT_THROW:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true, -SPELL_SNOBOLLED))
                                {
                                    for (uint8 i = 0; i < MAX_SNOBOLDS; ++i)
                                    {
                                        if (Unit* snobold = me->GetVehicleKit()->GetPassenger(i))
                                        {
                                            snobold->ExitVehicle();
                                            break;
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_THROW, urand(15000, 30000));
                            }
                            return;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

const Position ArenaCenterPos = { 563.672974f, 139.570999f, 393.837006f, 4.71062f };

struct boss_jormungarAI : public BossAI
{
    boss_jormungarAI(Creature* creature) : BossAI(creature, BOSS_BEASTS)
    {
        OtherWormEntry = 0;
        ModelStationary = 0;
        ModelMobile = 0;

        BiteSpell = 0;
        SpewSpell = 0;
        SpitSpell = 0;
        SpraySpell = 0;

        Phase = PHASE_MOBILE;
        Enraged = false;
        WasMobile = false;
    }

    uint32 OtherWormEntry;
    uint32 ModelStationary;
    uint32 ModelMobile;

    uint32 BiteSpell;
    uint32 SpewSpell;
    uint32 SpitSpell;
    uint32 SpraySpell;

    Phases Phase;
    bool Enraged;
    bool WasMobile;

    void Reset() override
    {
        Enraged = false;

        events.ScheduleEvent(EVENT_SPIT, urand(15000, 30000), 0, PHASE_STATIONARY);
        events.ScheduleEvent(EVENT_SPRAY, urand(15000, 30000), 0, PHASE_STATIONARY);
        events.ScheduleEvent(EVENT_SWEEP, urand(15000, 30000), 0, PHASE_STATIONARY);
        events.ScheduleEvent(EVENT_BITE, urand(15000, 30000), 0, PHASE_MOBILE);
        events.ScheduleEvent(EVENT_SPEW, urand(15000, 30000), 0, PHASE_MOBILE);
        events.ScheduleEvent(EVENT_SLIME_POOL, 15000, 0, PHASE_MOBILE);
    }

    void Submerge()
    {
        DoCast(me, SPELL_SUBMERGE_0);
        me->RemoveAurasDueToSpell(SPELL_EMERGE_0);
        me->SetInCombatWithZone();
        events.SetPhase(PHASE_SUBMERGED);
        events.ScheduleEvent(EVENT_EMERGE, 5000, 0, PHASE_SUBMERGED);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);

        Position movePos = ArenaCenterPos;
        float dist = frand(10.f, 40.f);
        float angle = frand(float(-M_PI / 2), float(M_PI / 2));
        me->MovePosition(movePos, dist, angle);
        me->GetMotionMaster()->MoveSplinePoint(movePos, 0.f, false);
        WasMobile = !WasMobile;
    }

    void Emerge()
    {
        DoCast(me, SPELL_EMERGE_0);
        me->SetDisplayId(ModelMobile);
        me->RemoveAurasDueToSpell(SPELL_SUBMERGE_0);
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);

        // if the worm was mobile before submerging, make him stationary now
        if (WasMobile)
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
            SetCombatMovement(false);
            me->SetDisplayId(ModelStationary);
            events.SetPhase(PHASE_STATIONARY);
            events.ScheduleEvent(EVENT_SUBMERGE, 45000, 0, PHASE_STATIONARY);
            events.ScheduleEvent(EVENT_SPIT, urand(15000, 30000), 0, PHASE_STATIONARY);
            events.ScheduleEvent(EVENT_SPRAY, urand(15000, 30000), 0, PHASE_STATIONARY);
            events.ScheduleEvent(EVENT_SWEEP, urand(15000, 30000), 0, PHASE_STATIONARY);
        }
        else
        {
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
            SetCombatMovement(true);
            me->GetMotionMaster()->MoveChase(me->GetVictim());
            me->SetDisplayId(ModelMobile);
            events.SetPhase(PHASE_MOBILE);
            events.ScheduleEvent(EVENT_SUBMERGE, 45000, 0, PHASE_MOBILE);
            events.ScheduleEvent(EVENT_BITE, urand(15000, 30000), 0, PHASE_MOBILE);
            events.ScheduleEvent(EVENT_SPEW, urand(15000, 30000), 0, PHASE_MOBILE);
            events.ScheduleEvent(EVENT_SLIME_POOL, 15000, 0, PHASE_MOBILE);
        }
    }

    void EnterEvadeMode() override
    {
        // prevent losing 2 attempts at once on heroics
        if (instance->GetData(TYPE_NORTHREND_BEASTS) != FAIL)
            instance->SetData(TYPE_NORTHREND_BEASTS, FAIL);

        me->DespawnOrUnsummon();
    }

    void EnterCombat(Unit* /*who*/) override
    {
        me->SetInCombatWithZone();
        instance->SetData(TYPE_NORTHREND_BEASTS, SNAKES_IN_PROGRESS);
        me->m_Events.AddEvent(new CombatPulseEvent(me), me->m_Events.CalculateTime(500), true, COMBAT_PULSE_EVENT_ID);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* otherWorm = ObjectAccessor::GetCreature(*me, instance->GetGuidData(OtherWormEntry)))
        {
            if (!otherWorm->IsAlive())
            {
                instance->SetData(TYPE_NORTHREND_BEASTS, SNAKES_DONE);

                me->DespawnOrUnsummon(5000);
                otherWorm->DespawnOrUnsummon(5000);
            }
            else
                instance->SetData(TYPE_NORTHREND_BEASTS, SNAKES_SPECIAL);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!Enraged && instance->GetData(TYPE_NORTHREND_BEASTS) == SNAKES_SPECIAL)
        {
            me->RemoveAurasDueToSpell(SPELL_SUBMERGE_0);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            DoCast(SPELL_ENRAGE);
            Enraged = true;
            Talk(EMOTE_ENRAGE);
        }

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_EMERGE:
                    Emerge();
                    return;
                case EVENT_SUBMERGE:
                    Submerge();
                    return;
                case EVENT_BITE:
                    DoCastVictim(BiteSpell);
                    events.ScheduleEvent(EVENT_BITE, urand(15000, 30000), 0, PHASE_MOBILE);
                    return;
                case EVENT_SPEW:
                    DoCastAOE(SpewSpell);
                    events.ScheduleEvent(EVENT_SPEW, urand(15000, 30000), 0, PHASE_MOBILE);
                    return;
                case EVENT_SLIME_POOL:
                    DoCast(me, SUMMON_SLIME_POOL);
                    events.ScheduleEvent(EVENT_SLIME_POOL, 30000, 0, PHASE_MOBILE);
                    return;
                case EVENT_SPRAY:
                    {
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                            DoCast(target, SpraySpell);

                        events.ScheduleEvent(EVENT_SPRAY, urand(15000, 30000), 0, PHASE_STATIONARY);
                    }
                    return;
                case EVENT_SWEEP:
                    DoCastAOE(SPELL_SWEEP_0);
                    events.ScheduleEvent(EVENT_SWEEP, urand(15000, 30000), 0, PHASE_STATIONARY);
                    return;
            }
        }

        if (events.IsInPhase(PHASE_MOBILE))
            DoMeleeAttackIfReady();

        if (events.IsInPhase(PHASE_STATIONARY))
            DoSpellAttackIfReady(SpitSpell);
    }
};

class boss_acidmaw : public CreatureScript
{
    public:
        boss_acidmaw() : CreatureScript("boss_acidmaw") { }

        struct creature_script_impl : public boss_jormungarAI
        {
            creature_script_impl(Creature* creature) : boss_jormungarAI(creature) { }

            void Reset() override
            {
                boss_jormungarAI::Reset();
                BiteSpell = SPELL_PARALYTIC_BITE;
                SpewSpell = SPELL_ACID_SPEW;
                SpitSpell = SPELL_ACID_SPIT;
                SpraySpell = SPELL_PARALYTIC_SPRAY;
                ModelStationary = MODEL_ACIDMAW_STATIONARY;
                ModelMobile = MODEL_ACIDMAW_MOBILE;
                OtherWormEntry = NPC_DREADSCALE;

                WasMobile = true;
                Emerge();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class boss_dreadscale : public CreatureScript
{
    public:
        boss_dreadscale() : CreatureScript("boss_dreadscale") { }

        struct creature_script_impl : public boss_jormungarAI
        {
            creature_script_impl(Creature* creature) : boss_jormungarAI(creature) { }

            void InitializeAI()
            {
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            }

            void Reset() override
            {
                boss_jormungarAI::Reset();
                BiteSpell = SPELL_BURNING_BITE;
                SpewSpell = SPELL_MOLTEN_SPEW;
                SpitSpell = SPELL_FIRE_SPIT;
                SpraySpell = SPELL_BURNING_SPRAY;
                ModelStationary = MODEL_DREADSCALE_STATIONARY;
                ModelMobile = MODEL_DREADSCALE_MOBILE;
                OtherWormEntry = NPC_ACIDMAW;

                events.SetPhase(PHASE_MOBILE);
                events.ScheduleEvent(EVENT_SUBMERGE, 45000, 0, PHASE_MOBILE);
                WasMobile = false;
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_READY_TO_FIGHT)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->SetInCombatWithZone();

                    instance->DoUseDoorOrButton(instance->GetGuidData(GO_MAIN_GATE_DOOR));
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class boss_icehowl : public CreatureScript
{
    public:
        boss_icehowl() : CreatureScript("boss_icehowl") { }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_BEASTS) { }

            enum
            {
                ACTION_TRAMPLE_JUMP = 1,
                ACTION_TRAMPLE_DONE = 2,
            };

            float  trampleTargetX, trampleTargetY, trampleTargetZ;
            ObjectGuid trampleTargetGUID;
            bool movementStarted;
            bool movementFinish;
            bool trampleCast;
            uint8 stage;

            void Reset() override
            {
                movementStarted = false;
                movementFinish = false;
                trampleCast = false;
                trampleTargetGUID.Clear();
                trampleTargetX = 0;
                trampleTargetY = 0;
                trampleTargetZ = 0;
                stage = 0;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_READY_TO_FIGHT:
                        {
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->SetInCombatWithZone();

                            instance->DoUseDoorOrButton(instance->GetGuidData(GO_MAIN_GATE_DOOR));
                        }
                        break;
                    case ACTION_TRAMPLE_JUMP:
                        {
                            if (stage != 0)
                            {
                                if (me->GetDistance2d(ArenaCenterPos.GetPositionX(), ArenaCenterPos.GetPositionY()) < 6.0f)
                                    // Middle of the room
                                    stage = 1;
                                else
                                {
                                    // Landed from Hop backwards (start trample)
                                    if (ObjectAccessor::GetPlayer(*me, trampleTargetGUID))
                                        stage = 4;
                                    else
                                        stage = 6;
                                }
                            }
                        }
                        break;
                    case ACTION_TRAMPLE_DONE: // Finish trample
                        movementFinish = true;
                        break;
                }
            }

            void EnterEvadeMode() override
            {
                instance->SetData(TYPE_NORTHREND_BEASTS, FAIL);
                me->DespawnOrUnsummon();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                instance->SetData(TYPE_NORTHREND_BEASTS, ICEHOWL_IN_PROGRESS);
                events.ScheduleEvent(EVENT_FEROCIOUS_BUTT, urand(10000, 20000));
                events.ScheduleEvent(EVENT_ARCTIC_BREATH, urand(15000, 25000));
                events.ScheduleEvent(EVENT_WHIRL, urand(15000, 20000));
                events.ScheduleEvent(EVENT_MASSIVE_CRASH, 30000);
                me->m_Events.AddEvent(new CombatPulseEvent(me), me->m_Events.CalculateTime(500), true, COMBAT_PULSE_EVENT_ID);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                instance->SetData(TYPE_NORTHREND_BEASTS, ICEHOWL_DONE);
            }

            void SpellHitTarget(Unit* target, SpellInfo const* spell) override
            {
                if (spell->Id == SPELL_TRAMPLE && target->GetTypeId() == TYPEID_PLAYER)
                {
                    if (!trampleCast)
                    {
                        DoCast(me, SPELL_FROTHING_RAGE, true);
                        trampleCast = true;
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                switch (stage)
                {
                    case 0:
                    {
                        if (uint32 eventId = events.ExecuteEvent())
                        {
                            switch (eventId)
                            {
                                case EVENT_FEROCIOUS_BUTT:
                                    DoCastVictim(SPELL_FEROCIOUS_BUTT);
                                    events.ScheduleEvent(EVENT_FEROCIOUS_BUTT, urand(15000, 30000));
                                    return;
                                case EVENT_ARCTIC_BREATH:
                                    {
                                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                                            DoCast(target, SPELL_ARCTIC_BREATH);
                                    }
                                    return;
                                case EVENT_WHIRL:
                                    DoCastAOE(SPELL_WHIRL);
                                    events.ScheduleEvent(EVENT_WHIRL, urand(15000, 20000));
                                    return;
                                case EVENT_MASSIVE_CRASH:
                                    SetCombatMovement(false);
                                    AttackStop();
                                    stage = 7; //Invalid (Do nothing more than move)
                                    me->GetMotionMaster()->MoveJump(ArenaCenterPos, 20.0f, 20.0f, ACTION_TRAMPLE_JUMP); // 1: Middle of the room
                                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TRAMPLE_JUMP), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                                    return;
                            }
                        }

                        DoMeleeAttackIfReady();
                        break;
                    }
                    case 1:
                        DoCastAOE(SPELL_MASSIVE_CRASH);
                        me->StopMoving();
                        me->AttackStop();
                        stage = 2;
                        break;
                    case 2:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true))
                            {
                                me->StopMoving();
                                me->AttackStop();
                                trampleTargetGUID = target->GetGUID();
                                me->SetTarget(trampleTargetGUID);
                                trampleCast = false;
                                SetCombatMovement(false);
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE);
                                me->GetMotionMaster()->Clear();
                                me->GetMotionMaster()->MoveIdle();
                                events.ScheduleEvent(EVENT_TRAMPLE, 4000);
                                stage = 3;
                            }
                            else
                                stage = 6;
                        }
                        break;
                    case 3:
                        {
                            if (uint32 eventId = events.ExecuteEvent())
                            {
                                if (eventId == EVENT_TRAMPLE)
                                {
                                    if (Unit* target = ObjectAccessor::GetPlayer(*me, trampleTargetGUID))
                                    {
                                        me->StopMoving();
                                        me->AttackStop();
                                        trampleCast = false;
                                        movementStarted = true;
                                        trampleTargetX = target->GetPositionX();
                                        trampleTargetY = target->GetPositionY();
                                        trampleTargetZ = target->GetPositionZ();
                                        stage = 7; //Invalid (Do nothing more than move)
                                        // 2: Hop Backwards
                                        me->GetMotionMaster()->MoveJump(2 * me->GetPositionX() - trampleTargetX, 2 * me->GetPositionY() - trampleTargetY, me->GetPositionZ(), 30.0f, 20.0f, ACTION_TRAMPLE_JUMP);
                                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TRAMPLE_JUMP), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                                    }
                                    else
                                        stage = 6;
                                }
                            }
                        }
                        break;
                    case 4:
                        {
                            if (Player* target = ObjectAccessor::GetPlayer(*me, trampleTargetGUID))
                                Talk(EMOTE_TRAMPLE_START, target);

                            stage = 5;
                            AttackStop();
                            me->GetMotionMaster()->MoveCharge(trampleTargetX, trampleTargetY, trampleTargetZ, 42, ACTION_TRAMPLE_DONE);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TRAMPLE_DONE), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        }
                        break;
                    case 5:
                        {
                            if (movementFinish)
                            {
                                DoCastAOE(SPELL_TRAMPLE);
                                movementFinish = false;
                                stage = 6;
                                return;
                            }

                            if (events.ExecuteEvent() == EVENT_TRAMPLE)
                            {
                                if (SelectTarget(SELECT_TARGET_NEAREST, 0, 6.f, true))
                                {
                                    DoCastAOE(SPELL_TRAMPLE);
                                    events.ScheduleEvent(EVENT_TRAMPLE, 4000);
                                }
                            }
                        }
                        break;
                    case 6:
                        {
                            if (!trampleCast)
                            {
                                DoCast(me, SPELL_STAGGERED_DAZE);
                                Talk(EMOTE_TRAMPLE_CRASH);
                            }
                            else
                            {
                                DoCast(me, SPELL_FROTHING_RAGE, true);
                                Talk(EMOTE_TRAMPLE_FAIL);
                            }

                            movementStarted = false;
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE);
                            SetCombatMovement(true);
                            me->GetMotionMaster()->MovementExpired();
                            me->GetMotionMaster()->Clear();
                            me->GetMotionMaster()->MoveChase(me->GetVictim());
                            AttackStart(me->GetVictim());
                            events.ScheduleEvent(EVENT_MASSIVE_CRASH, 40000);
                            events.ScheduleEvent(EVENT_ARCTIC_BREATH, urand(15000, 25000));
                            stage = 0;
                        }
                        break;
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_northrend_beasts_snobold_vassal : public CreatureScript
{
    public:
        npc_northrend_beasts_snobold_vassal() : CreatureScript("npc_northrend_beasts_snobold_vassal") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_FIRE_BOMB     = 1,
                EVENT_BATTER        = 2,
                EVENT_HEAD_CRACK    = 3,
                EVENT_BOARD_PLAYER  = 4,
                EVENT_SNOBOLLED     = 5,
            };

            EventMap events;
            InstanceScript* instance;

            void InitializeAI()
            {
                Reset();
                instance->SetData(DATA_SNOBOLD_COUNT, INCREASE);
            }

            void Reset() override
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            }

            void WillEnterVehicle(Unit* vehicle, Position& enterPos, int8 /*seatId*/)
            {
                if (vehicle->GetTypeId() == TYPEID_PLAYER)
                {
                    me->m_movementInfo.transport.pos.Relocate(-1.522669f, 0.f, 2.886039f);
                    enterPos.Relocate(-1.522669f, 0.f, 2.886039f);
                }
            }

            void OnControlVehicle(Unit* base, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                {
                    if (base->GetTypeId() == TYPEID_PLAYER)
                    {
                        base->RemoveAurasDueToSpell(SPELL_SNOBOLLED);

                        events.Reset();
                        events.ScheduleEvent(EVENT_BOARD_PLAYER, 2000);
                    }
                    else
                    {
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                        me->CastSpell(me, SPELL_RISING_ANGER, true);

                        events.Reset();
                        events.ScheduleEvent(EVENT_BOARD_PLAYER, 2000);
                    }
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_FIRE_BOMB, urand(5000, 10000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                instance->SetData(DATA_SNOBOLD_COUNT, DECREASE);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!me->GetVehicleBase() && !UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FIRE_BOMB:
                            {
                                Unit* target = NULL;

                                if (me->GetVehicleBase())
                                    target = SelectTarget(SELECT_TARGET_RANDOM, 0, -me->GetVehicleBase()->GetCombatReach(), true);

                                if (!target)
                                    target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true);

                                if (target)
                                    me->CastSpell(target, SPELL_FIRE_BOMB, false);

                                events.ScheduleEvent(EVENT_FIRE_BOMB, 20000);
                            }
                            return;
                        case EVENT_HEAD_CRACK:
                            {
                                if (Unit* target = me->GetVehicleBase())
                                    DoCast(target, SPELL_HEAD_CRACK);

                                events.ScheduleEvent(EVENT_HEAD_CRACK, 30000);
                            }
                            return;
                        case EVENT_BATTER:
                            {
                                if (Unit* target = me->GetVehicleBase())
                                    DoCast(target, SPELL_BATTER);

                                events.ScheduleEvent(EVENT_BATTER, 10000);
                            }
                            return;
                        case EVENT_BOARD_PLAYER:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 0.f, true, -SPELL_SNOBOLLED))
                                {
                                    me->EnterVehicle(target);
                                    events.ScheduleEvent(EVENT_SNOBOLLED, 500);
                                    events.ScheduleEvent(EVENT_BATTER, 5000);
                                    events.ScheduleEvent(EVENT_HEAD_CRACK, 25000);
                                }
                                else
                                {
                                    if (me->IsSummon())
                                    {
                                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                        {
                                            if (summoner->IsAlive())
                                            {
                                                me->EnterVehicle(summoner);
                                                events.ScheduleEvent(EVENT_FIRE_BOMB, urand(5000, 10000));
                                                return;
                                            }
                                        }
                                    }

                                    events.ScheduleEvent(EVENT_BOARD_PLAYER, 2000);
                                    return;
                                }
                            }
                            break;
                        case EVENT_SNOBOLLED:
                            {
                                if (Unit* target = me->GetVehicleBase())
                                {
                                    DoCast(target, SPELL_SNOBOLLED);
                                    me->Attack(target, true);
                                }
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_northrend_beasts_firebomb : public CreatureScript
{
    public:
        npc_northrend_beasts_firebomb() : CreatureScript("npc_northrend_beasts_firebomb") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            InstanceScript* instance;

            void Reset() override
            {
                DoCast(me, SPELL_FIRE_BOMB_DOT, true);
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetDisplayId(me->GetCreatureTemplate()->Modelid2);
            }

            void UpdateAI(uint32 /*diff*/) override
            {
                if (instance->GetData(TYPE_NORTHREND_BEASTS) != GORMOK_IN_PROGRESS)
                    me->DespawnOrUnsummon();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class npc_northrend_beasts_slime_pool : public CreatureScript
{
    public:
        npc_northrend_beasts_slime_pool() : CreatureScript("npc_northrend_beasts_slime_pool") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            InstanceScript* instance;
            bool _cast;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
                Reset();
            }

            void Reset() override
            {
                _cast = false;
            }

            void UpdateAI(uint32 /*diff*/) override
            {
                if (!_cast)
                {
                    _cast = true;
                    DoCast(me, SPELL_SLIME_POOL_EFFECT);
                }

                if (instance->GetData(TYPE_NORTHREND_BEASTS) != SNAKES_IN_PROGRESS && instance->GetData(TYPE_NORTHREND_BEASTS) != SNAKES_SPECIAL)
                    me->DespawnOrUnsummon();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }
};

class spell_gormok_fire_bomb : public SpellScriptLoader
{
    public:
        spell_gormok_fire_bomb() : SpellScriptLoader("spell_gormok_fire_bomb") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void TriggerFireBomb(SpellEffIndex /*effIndex*/)
            {
                if (const WorldLocation* pos = GetExplTargetDest())
                {
                    if (Unit* caster = GetCaster())
                        caster->SummonCreature(NPC_FIRE_BOMB, pos->GetPositionX(), pos->GetPositionY(), pos->GetPositionZ(), 0, TEMPSUMMON_TIMED_DESPAWN, 30000);
                }
            }

            void Register() override
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::TriggerFireBomb, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_northrend_beasts_spray_spell : public SpellScriptLoader
{
    public:
        spell_northrend_beasts_spray_spell(char const* scriptName, uint32 spell)
            : SpellScriptLoader(scriptName)
            , m_spellID(spell)
        { }

    private:
        uint32 m_spellID;

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(uint32 spellID)
                : SpellScript()
                , m_spellID(spellID)
            { }

        private:
            uint32 m_spellID;

            void TriggerSpray(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, m_spellID, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpray, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl(m_spellID);
        }
};

void AddSC_boss_northrend_beasts()
{
    new boss_gormok();
    new boss_acidmaw();
    new boss_dreadscale();
    new boss_icehowl();
    new npc_northrend_beasts_snobold_vassal();
    new npc_northrend_beasts_firebomb();
    new npc_northrend_beasts_slime_pool();

    new spell_gormok_fire_bomb();
    new spell_northrend_beasts_spray_spell("spell_acidmaw_paralytic_spray", 66823);
    new spell_northrend_beasts_spray_spell("spell_dreadscale_burning_spray", 66869);
}
