/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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
#include "Vehicle.h"
#include "trial_of_the_champion.h"
#include "MoveSplineInit.h"

float const Waypoints[3][4][3] =
{
    {
        { 760.14f, 639.67f, 411.75f },
        { 782.65f, 611.61f, 411.84f },
        { 785.99f, 599.41f, 411.92f },
        { 778.44f, 601.64f, 411.79f }
    },

    {
        { 747.35f, 634.07f, 411.57f },
        { 768.72f, 581.01f, 411.92f },
        { 763.55f, 590.52f, 411.71f },
        { 0.0000f, 0.0000f, 0.0000f }
    },

    {
        { 753.72f, 645.27f, 411.78f },
        { 784.02f, 645.33f, 412.39f },
        { 775.67f, 641.91f, 411.91f },
        { 0.0000f, 0.0000f, 0.0000f }
    }
};

enum GrandChampionActions
{
    ACTION_DISMOUNTED                       = 1,
    ACTION_MOVE_TO_VEHICLE_REPLACEMENT,
    ACTION_REACHED_VEHICLE_REPLACEMENT,
    ACTION_DEFEATED,
    ACTION_RESET_FOR_PHASE_2,
};

enum GrandChampionData
{
    DATA_LOOKING_FOR_MOUNT                  = 1
};

struct VehicleSelector : public std::unary_function<Unit*, bool>
{
public:
    VehicleSelector(Creature* me) : source(me) { }

    bool operator()(Unit const* target) const
    {
        return target->IsVehicle() && target->IsWithinDist2d(source, 25.0f) && !target->IsWithinDist2d(source, 8.0f);
    }

private:
    Creature* source;
};

class generic_vehicleAI_toc5 : public CreatureScript
{
public:
    generic_vehicleAI_toc5() : CreatureScript("generic_vehicleAI_toc5") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

        enum
        {
            SPELL_CHARGE            = 63010,
            SPELL_DEFEND            = 66482,
            SPELL_SHIELD_BREAKER    = 68504,
            SPELL_THRUST            = 68505,

            EVENT_SHIELD            = 1,
            EVENT_CHARGE,
            EVENT_SHIELD_BREAKER,
            EVENT_THRUST
        };

        void SetData(uint32 /*type*/, uint32 data) override
        {
            Movement::MoveSplineInit init(me);

            for (int i = 0; i < 4; i++)
            {
                if (Waypoints[data][i][0] == 0.0f)
                    break;

                G3D::Vector3 vertice(Waypoints[data][i][0], Waypoints[data][i][1], Waypoints[data][i][2]);
                init.Path().push_back(vertice);
            }

            init.SetVelocity(8.0f);
            init.Launch();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            instance->SetBossState(BOSS_GRAND_CHAMPIONS, IN_PROGRESS);
            DoCastSpellShield();
            events.ScheduleEvent(EVENT_CHARGE, urand(0, 4000));
            events.ScheduleEvent(EVENT_SHIELD, 20000);
            events.ScheduleEvent(EVENT_SHIELD_BREAKER, urand(4000, 10000));
            events.ScheduleEvent(EVENT_THRUST, 0);
        }

        Unit* RandomTarget()
        {
            return SelectTarget(SELECT_TARGET_RANDOM, 0, VehicleSelector(me));
        }

        Unit* GetRider()
        {
            if (Vehicle* vehicle = me->GetVehicleKit())
                return vehicle->GetPassenger(0);

            return nullptr;
        }

        void Cast(Unit* target, uint32 spellId, bool trig = false)
        {
            if (Unit* rider = GetRider())
                rider->CastSpell(target, spellId, trig);
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                case EVENT_CHARGE:
                    Cast(RandomTarget(), SPELL_CHARGE);
                    events.ScheduleEvent(EVENT_CHARGE, 10000);
                    break;
                case EVENT_SHIELD:
                    Cast(GetRider(), SPELL_DEFEND);
                    events.ScheduleEvent(EVENT_SHIELD, 20000);
                    break;
                case EVENT_SHIELD_BREAKER:
                    Cast(RandomTarget(), SPELL_SHIELD_BREAKER);
                    events.ScheduleEvent(EVENT_SHIELD_BREAKER, 8000);
                    break;
                case EVENT_THRUST:
                    Cast(me->GetVictim(), SPELL_THRUST);
                    events.ScheduleEvent(EVENT_THRUST, 3000);
                    break;
            }
        }

        void DoCastSpellShield()
        {
            for (uint8 i = 0; i < 3; ++i)
                Cast(GetRider(), SPELL_DEFEND, true);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);
        }

        void EnterEvadeMode() override
        {
            instance->SetBossState(BOSS_GRAND_CHAMPIONS, FAIL);
        }

    private:
        InstanceScript* instance;
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }
};

struct GrandChampionsAI : ScriptedAI
{
    GrandChampionsAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript())
    {
        index = 0;
        phase = 0;
        lookingForMount = false;
        me->SetRegeneratingHealth(false);
    }

    enum
    {
        PHASE_MOUNTED                           = 1,
        PHASE_ON_FOOT                           = 2,

        SPELL_TRAMPLED                          = 67867
    };

    void SetData(uint32 /*type*/, uint32 data)
    {
        index = data;
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
    {
        if (phase == PHASE_MOUNTED && damage >= me->GetHealth())
        {
            if (Creature* vehicle = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_GRAND_CHAMPION_VEHICLE_1 + index)))
                attacker->Kill(vehicle);

            damage = 0;
            DoAction(ACTION_DISMOUNTED);
        }
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (phase == PHASE_MOUNTED && lookingForMount)
        {
            if (who->GetTypeId() == TYPEID_PLAYER && who->GetVehicle() && !me->HasAura(SPELL_TRAMPLED) && who->IsWithinDist2d(me, 5.0f))
            {
                me->StopMoving();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                DoCast(me, SPELL_TRAMPLED, true);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_VEHICLE_REPLACEMENT), me->m_Events.CalculateTime(15500), true, DEFAULT_BASIC_EVENT_ID);
            }
            
            return;
        }

        ScriptedAI::MoveInLineOfSight(who);
    }

    void AggroAllPlayers(Creature* creature)
    {
        creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_PACIFIED);
        creature->SetReactState(REACT_AGGRESSIVE);
        creature->AI()->DoZoneInCombat();
    }

    void InitializeAI() override
    {
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        phase = PHASE_MOUNTED;
    }

    uint32 GetData(uint32 type) const override
    {
        if (type == DATA_LOOKING_FOR_MOUNT)
            return lookingForMount;

        return 0;
    }

    bool AllChampionsOnFoot()
    {
        Creature* grandChampion1 = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_GRAND_CHAMPION_1));
        Creature* grandChampion2 = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_GRAND_CHAMPION_2));
        Creature* grandChampion3 = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_GRAND_CHAMPION_3));

        if (grandChampion1 && grandChampion2 && grandChampion3)
        {
            if (grandChampion1->AI()->GetData(DATA_LOOKING_FOR_MOUNT) != 0 &&
                grandChampion2->AI()->GetData(DATA_LOOKING_FOR_MOUNT) != 0 &&
                grandChampion3->AI()->GetData(DATA_LOOKING_FOR_MOUNT) != 0)
            {
                grandChampion1->AI()->DoAction(ACTION_DEFEATED);
                grandChampion2->AI()->DoAction(ACTION_DEFEATED);
                grandChampion3->AI()->DoAction(ACTION_DEFEATED);

                return true;
            }
        }

        return false;
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_DISMOUNTED:
                {
                    lookingForMount = true;
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_PACIFIED);

                    me->RemoveAllAurasOnEvade();
                    me->DeleteThreatList();
                    me->CombatStop(true);

                    if (!AllChampionsOnFoot())
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_VEHICLE_REPLACEMENT), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);
                }
                break;
            case ACTION_MOVE_TO_VEHICLE_REPLACEMENT:
                {
                    uint32 vehicleEntry = 0;

                    switch (instance->GetOwnerTeam())
                    {
                        case ALLIANCE:
                            vehicleEntry = VEHICLE_ARGENT_BATTLEWORG;
                            break;
                        case HORDE:
                            vehicleEntry = VEHICLE_ARGENT_WARHORSE;
                            break;
                    }

                    if (Creature* vehicle = me->FindNearestCreature(vehicleEntry, 150.0f))
                    {
                        me->GetMotionMaster()->MoveSplinePoint(vehicle->GetNearPosition(2.0f, vehicle->GetRelativeAngle(me)), 2.2f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_VEHICLE_REPLACEMENT), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                    }
                }
                break;
            case ACTION_REACHED_VEHICLE_REPLACEMENT:
                {
                    uint32 vehicleEntry = 0;

                    switch (me->GetEntry())
                    {
                        case NPC_MOKRA:
                            vehicleEntry = VEHICLE_MOKRA_SKILLCRUSHER_MOUNT;
                            break;
                        case NPC_ERESSEA:
                            vehicleEntry = VEHICLE_ERESSEA_DAWNSINGER_MOUNT;
                            break;
                        case NPC_RUNOK:
                            vehicleEntry = VEHICLE_RUNOK_WILDMANE_MOUNT;
                            break;
                        case NPC_ZULTORE:
                            vehicleEntry = VEHICLE_ZUL_TORE_MOUNT;
                            break;
                        case NPC_VISCERI:
                            vehicleEntry = VEHICLE_DEATHSTALKER_VESCERI_MOUNT;
                            break;
                        case NPC_JACOB:
                            vehicleEntry = VEHICLE_MARSHAL_JACOB_ALERIUS_MOUNT;
                            break;
                        case NPC_AMBROSE:
                            vehicleEntry = VEHICLE_AMBROSE_BOLTSPARK_MOUNT;
                            break;
                        case NPC_COLOSOS:
                            vehicleEntry = VEHICLE_COLOSOS_MOUNT;
                            break;
                        case NPC_JAELYNE:
                            vehicleEntry = VEHICLE_EVENSONG_MOUNT;
                            break;
                        case NPC_LANA:
                            vehicleEntry = VEHICLE_LANA_STOUTHAMMER_MOUNT;
                            break;
                    }

                    if (Creature* vehicle = me->SummonCreature(vehicleEntry, me->GetPosition()))
                    {
                        me->RemoveAllAurasOnEvade();
                        vehicle->HandleSpellClick(me, 0);
                        instance->SetGuidData(DATA_GRAND_CHAMPION_VEHICLE_1 + index, vehicle->GetGUID());
                        me->SetHealth(me->GetMaxHealth());
                        lookingForMount = false;
                        phase = PHASE_MOUNTED;
                        AggroAllPlayers(vehicle);
                        AggroAllPlayers(me);
                    }
                }
                break;
            case ACTION_DEFEATED:
                me->StopMoving();
                lookingForMount = false;
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET_FOR_PHASE_2), me->m_Events.CalculateTime(4000));
                break;
            case ACTION_RESET_FOR_PHASE_2:
                switch (index)
                {
                    case 0:
                        me->SetHomePosition(739.67f, 662.54f, 412.39f, 4.49f);
                        break;
                    case 1:
                        me->SetHomePosition(746.71f, 661.02f, 411.69f, 4.6f);
                        break;
                    case 2:
                        me->SetHomePosition(754.34f, 660.70f, 412.39f, 4.79f);
                        break;
                }

                me->SetRegeneratingHealth(true);
                me->SetHealth(me->GetMaxHealth());
                ScriptedAI::EnterEvadeMode();
                break;
        }
    }

    void JustReachedHome() override
    {
        phase = PHASE_ON_FOOT;
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_PACIFIED);
        me->SetReactState(REACT_AGGRESSIVE);
    }

    void EnterCombat(Unit* /*who*/) override
    {
        if (phase == PHASE_ON_FOOT)
        {
            DoZoneInCombat();
            instance->SetBossState(BOSS_GRAND_CHAMPIONS, IN_PROGRESS);
            ScheduleEvents();
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (phase == PHASE_MOUNTED || lookingForMount)
            return;

        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
            ExecuteEvent(eventId);

        DoMeleeAttackIfReady();
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SetBossState(BOSS_GRAND_CHAMPIONS, SPECIAL);
    }

    void EnterEvadeMode() override
    {
        if (!lookingForMount)
            instance->SetBossState(BOSS_GRAND_CHAMPIONS, FAIL);
    }

    virtual void ScheduleEvents() { }

    virtual void ExecuteEvent(uint32 eventId) { }

protected:
    EventMap events;

private:
    InstanceScript* instance;
    uint8 index;
    uint8 phase;
    bool lookingForMount;
};

// Marshal Jacob Alerius / Mokra the Skullcrusher
class boss_warrior_toc5 : public CreatureScript
{
public:
    boss_warrior_toc5() : CreatureScript("boss_warrior_toc5") { }

    struct boss_warrior_toc5AI : public GrandChampionsAI
    {
        boss_warrior_toc5AI(Creature* creature) : GrandChampionsAI(creature) { }

        enum
        {
            EVENT_BLADE_STORM               = 1,
            EVENT_INTERCEPT,
            EVENT_MORTAL_STRIKE,
            EVENT_ROLLING_THROW,

            SPELL_MORTAL_STRIKE             = 68783,
            SPELL_BLADESTORM                = 63784,
            SPELL_INTERCEPT                 = 67540,
            SPELL_ROLLING_THROW_LEAP        = 67546,
            SPELL_ROLLING_THROW_RIDE        = 67550
        };

        void ScheduleEvents() override
        {
            events.ScheduleEvent(EVENT_BLADE_STORM, urand(15000, 20000));
            events.ScheduleEvent(EVENT_INTERCEPT, 7000);
            events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(8000, 12000));
            events.ScheduleEvent(EVENT_ROLLING_THROW, 25000);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_BLADE_STORM:
                    DoCastVictim(SPELL_BLADESTORM);
                    events.ScheduleEvent(EVENT_BLADE_STORM, urand(15000, 20000));
                    break;
                case EVENT_INTERCEPT:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 25.0f, true, -8.0f), SPELL_INTERCEPT);
                    events.ScheduleEvent(EVENT_INTERCEPT, 7000);
                    break;
                case EVENT_MORTAL_STRIKE:
                    DoCastVictim(SPELL_MORTAL_STRIKE);
                    events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(8000, 12000));
                    break;
                case EVENT_ROLLING_THROW:
                    if (Unit* victim = me->GetVictim())
                        victim->CastSpell(me, SPELL_ROLLING_THROW_RIDE, true);

                    DoCast(SPELL_ROLLING_THROW_LEAP);
                    events.ScheduleEvent(EVENT_ROLLING_THROW, 25000);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_warrior_toc5AI>(creature);
    }
};

// Ambrose Boltspark / Eressea Dawnsinger
class boss_mage_toc5 : public CreatureScript
{
public:
    boss_mage_toc5() : CreatureScript("boss_mage_toc5") { }

    struct boss_mage_toc5AI : public GrandChampionsAI
    {
        boss_mage_toc5AI(Creature* creature) : GrandChampionsAI(creature) { }

        enum
        {
            EVENT_FIREBALL          = 1,
            EVENT_POLYMORPH,
            EVENT_BLASTWAVE,
            EVENT_HASTE,

            SPELL_FIREBALL                  = 66042,
            SPELL_BLAST_WAVE                = 66044,
            SPELL_HASTE                     = 66045,
            SPELL_POLYMORPH                 = 66043
        };

        void ScheduleEvents() override
        {
            events.ScheduleEvent(EVENT_FIREBALL, 1000);
            events.ScheduleEvent(EVENT_POLYMORPH, 8000);
            events.ScheduleEvent(EVENT_BLASTWAVE, 12000);
            events.ScheduleEvent(EVENT_HASTE, 22000);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_FIREBALL:
                    if (me->GetVictim()->IsWithinDist(me, 35.0f) && me->GetPower(POWER_MANA) >= 90)
                    {
                        SetCombatMovement(false);
                        DoCastVictim(SPELL_FIREBALL);
                    }
                    else
                        SetCombatMovement(true);

                    events.ScheduleEvent(EVENT_FIREBALL, 3000);
                    break;
                case EVENT_POLYMORPH:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_POLYMORPH);
                    events.ScheduleEvent(EVENT_POLYMORPH, 8000);
                    break;
                case EVENT_BLASTWAVE:
                    if (SelectTarget(SELECT_TARGET_NEAREST, 0, 10.0f))
                        DoCast(SPELL_BLAST_WAVE);

                    events.ScheduleEvent(EVENT_BLASTWAVE, 13000);
                    break;
                case EVENT_HASTE:
                    DoCast(SPELL_HASTE);
                    events.ScheduleEvent(EVENT_HASTE, 22000);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_mage_toc5AI>(creature);
    }
};

// Colosos / Runok Wildmane
class boss_shaman_toc5 : public CreatureScript
{
public:
    boss_shaman_toc5() : CreatureScript("boss_shaman_toc5") { }

    struct boss_shaman_toc5AI : public GrandChampionsAI
    {
        boss_shaman_toc5AI(Creature* creature) : GrandChampionsAI(creature) { }

        enum
        {
            EVENT_CHAIN_LIGHTNING           = 1,
            EVENT_HEALING_WAVE,
            EVENT_EARTH_SHIELD,
            EVENT_HEX_OF_MENDING,

            SPELL_CHAIN_LIGHTNING           = 67529,
            SPELL_EARTH_SHIELD              = 67530,
            SPELL_HEALING_WAVE              = 67528,
            SPELL_HEX_OF_MENDING            = 67534
        };

        void ScheduleEvents() override
        {
            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 8000);
            events.ScheduleEvent(EVENT_HEALING_WAVE, 12000);
            events.ScheduleEvent(EVENT_EARTH_SHIELD, 0);
            events.ScheduleEvent(EVENT_HEX_OF_MENDING, 1000);
        };

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_CHAIN_LIGHTNING:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_CHAIN_LIGHTNING);
                    events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 14000);
                    break;
                case EVENT_HEALING_WAVE:
                    if (Unit* friendly = DoSelectLowestHpFriendly(40))
                        DoCast(friendly, SPELL_HEALING_WAVE);

                    events.ScheduleEvent(EVENT_HEALING_WAVE, 12000);
                    break;
                case EVENT_EARTH_SHIELD:
                    DoCast(SPELL_EARTH_SHIELD);
                    events.ScheduleEvent(EVENT_EARTH_SHIELD, 30000);
                    break;
                case EVENT_HEX_OF_MENDING:
                    DoCastVictim(SPELL_HEX_OF_MENDING);
                    events.ScheduleEvent(EVENT_HEX_OF_MENDING, 25000);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_shaman_toc5AI>(creature);
    }
};

// Jaelyne Evensong / Zul'tore
class boss_hunter_toc5 : public CreatureScript
{
public:
    boss_hunter_toc5() : CreatureScript("boss_hunter_toc5") { }

    struct boss_hunter_toc5AI : public GrandChampionsAI
    {
        boss_hunter_toc5AI(Creature* creature) : GrandChampionsAI(creature) { }

        enum
        {
            EVENT_NORMAL_SHOOT              = 1,
            EVENT_SHOOT,
            EVENT_MULTI_SHOT,
            EVENT_LIGHTNING_ARROWS,
            EVENT_DISENGAGE,

            SPELL_NORMAL_SHOOT              = 3018,
            SPELL_SHOOT                     = 65868,
            SPELL_MULTI_SHOT                = 66081,
            SPELL_LIGHTNING_ARROWS          = 66083,
            SPELL_DISENGAGE                 = 68339
        };

        void ScheduleEvents() override
        {
            events.ScheduleEvent(EVENT_NORMAL_SHOOT, 0);
            events.ScheduleEvent(EVENT_SHOOT, 12000);
            events.ScheduleEvent(EVENT_LIGHTNING_ARROWS, 7000);
            events.ScheduleEvent(EVENT_DISENGAGE, 3000);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_NORMAL_SHOOT:
                    if (me->GetVictim()->IsWithinDist(me, 30.0f))
                    {
                        SetCombatMovement(false);
                        me->StopMoving();
                        DoCastVictim(SPELL_NORMAL_SHOOT);
                    }
                    else
                        SetCombatMovement(true);

                    events.ScheduleEvent(EVENT_NORMAL_SHOOT, 3500);
                    break;
                case EVENT_SHOOT:
                    if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 30.0f))
                    {
                        DoResetThreat();
                        me->AddThreat(target, 30000);
                        DoCast(target, SPELL_SHOOT);
                    }

                    events.ScheduleEvent(EVENT_SHOOT, 15000);
                    events.ScheduleEvent(EVENT_MULTI_SHOT, 3000);
                    break;
                case EVENT_MULTI_SHOT:
                    DoCastVictim(SPELL_MULTI_SHOT);
                    break;
                case EVENT_LIGHTNING_ARROWS:
                    DoCast(SPELL_LIGHTNING_ARROWS);
                    events.ScheduleEvent(EVENT_LIGHTNING_ARROWS, 22000);
                    break;
                case EVENT_DISENGAGE:
                    if (SelectTarget(SELECT_TARGET_NEAREST, 0, 5.0f))
                    {
                        DoCast(SPELL_DISENGAGE);
                        events.ScheduleEvent(EVENT_DISENGAGE, 15000);
                    }
                    else
                        events.ScheduleEvent(EVENT_DISENGAGE, 3000);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_hunter_toc5AI>(creature);
    }
};

// Lana Stouthammer Evensong // Deathstalker Visceri
class boss_rouge_toc5 : public CreatureScript
{
public:
    boss_rouge_toc5() : CreatureScript("boss_rouge_toc5") { }

    struct boss_rouge_toc5AI : public GrandChampionsAI
    {
        boss_rouge_toc5AI(Creature* creature) : GrandChampionsAI(creature) { }

        enum
        {
            EVENT_EVISECRATE                = 1,
            EVENT_FAN_OF_KNIVES,
            EVENT_POISON_BOTTLE,

            SPELL_EVISCERATE                = 67709,
            SPELL_FAN_OF_KNIVES             = 67706,
            SPELL_POISON_BOTTLE             = 67701
        };

        void ScheduleEvents() override
        {
            events.ScheduleEvent(EVENT_EVISECRATE, 6000);
            events.ScheduleEvent(EVENT_FAN_OF_KNIVES, 10000);
            events.ScheduleEvent(EVENT_POISON_BOTTLE, 15000);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_EVISECRATE:
                    DoCastVictim(SPELL_EVISCERATE);
                    events.ScheduleEvent(EVENT_EVISECRATE, 8000);
                    break;
                case EVENT_FAN_OF_KNIVES:
                    DoCast(SPELL_FAN_OF_KNIVES);
                    events.ScheduleEvent(EVENT_FAN_OF_KNIVES, 14000);
                    break;
                case EVENT_POISON_BOTTLE:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_POISON_BOTTLE);
                    events.ScheduleEvent(EVENT_POISON_BOTTLE, 20000);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_rouge_toc5AI>(creature);
    }
};

class generic_toc_mounted_ai : public CreatureScript
{
public:
    generic_toc_mounted_ai() : CreatureScript("generic_toc_mounted_ai") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature)
        {
            instance = creature->GetInstanceScript();
        }

        enum
        {
            SPELL_CHARGE            = 63010,
            SPELL_DEFEND            = 66482,
            SPELL_DEFEND_AURA       = 64223,
            SPELL_SHIELD_BREAKER    = 68504,
            SPELL_THRUST            = 68505,

            EVENT_CHARGE            = 1,
            EVENT_SHIELD_BREAKER,
            EVENT_THRUST
        };

        void EnterCombat(Unit* /*who*/) override
        {
            instance->SetBossState(BOSS_GRAND_CHAMPIONS, IN_PROGRESS);
            DoCastSpellShield();
            DoCast(SPELL_DEFEND_AURA);
            events.ScheduleEvent(EVENT_CHARGE, urand(0, 3000));
            events.ScheduleEvent(EVENT_SHIELD_BREAKER, urand(4000, 10000));
            events.ScheduleEvent(EVENT_THRUST, 0);
        }

        Unit* RandomTarget()
        {
            return SelectTarget(SELECT_TARGET_RANDOM, 0, VehicleSelector(me));
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
            case EVENT_CHARGE:
                DoCast(RandomTarget(), SPELL_CHARGE);
                events.ScheduleEvent(EVENT_CHARGE, urand(8000, 12000));
                break;
            case EVENT_SHIELD_BREAKER:
                DoCast(RandomTarget(), SPELL_SHIELD_BREAKER);
                events.ScheduleEvent(EVENT_SHIELD_BREAKER, 8000);
                break;
            case EVENT_THRUST:
                DoCastVictim(SPELL_THRUST);
                events.ScheduleEvent(EVENT_THRUST, 3000);
                break;
            }
        }

        void DoCastSpellShield()
        {
            for (uint8 i = 0; i < 3; ++i)
                DoCast(me, SPELL_DEFEND, true);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);
        }

        void EnterEvadeMode() override
        {
            instance->SetBossState(BOSS_GRAND_CHAMPIONS, FAIL);
        }

        void JustDied(Unit* /*killer*/) override
        {
            me->DespawnOrUnsummon(10000);
        }

    private:
        InstanceScript* instance;
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }
};

class npc_toc5_player_mount : public CreatureScript
{
public:
    npc_toc5_player_mount() : CreatureScript("npc_toc5_player_mount") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void PassengerBoarded(Unit* passenger, int8 seatId, bool apply) override
        {
            if (!apply)
            {
                me->RemoveAllAurasOnEvade();
                me->AddUnitState(UNIT_STATE_EVADE);
                me->GetMotionMaster()->MoveTargetedHome();
                me->m_Events.AddEvent(new FinishEvadeEvent(me), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }
};

class spell_rolling_throw : public SpellScriptLoader
{
public:
    spell_rolling_throw() : SpellScriptLoader("spell_rolling_throw") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void OverrideEffect(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            Unit* target = GetHitUnit();

            if (!target)
                return;

            float x, y, z;

            float speedXY = 150 / 10.0f;
            float speedZ = 75 / 10.0f;

            float moveTimeHalf = speedZ / Movement::gravity;
            float dist = 2 * moveTimeHalf * speedXY;
            float max_height = -Movement::computeFallElevation(moveTimeHalf, false, -speedZ);

            target->GetClosePoint(x, y, z, target->GetObjectSize(), dist, float(M_PI));

            Movement::MoveSplineInit init(target);
            init.MoveTo(x, y, z, false);
            init.SetOrientationFixed(true);
            init.SetParabolic(max_height, 0);
            init.SetVelocity(speedXY);
            init.Launch();
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::OverrideEffect, EFFECT_0, SPELL_EFFECT_LEAP_BACK);
        }
    };

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void HandleTick(AuraEffect const* aurEff)
        {
            PreventDefaultAction();

            if (Unit* caster = GetCaster())
                if (Vehicle* vehicle = caster->GetVehicleKit())
                    if (Unit* passenger = vehicle->GetPassenger(0))
                    {
                        passenger->ExitVehicle();
                        passenger->JumpTo(20.0f, 7.5f, false);
                    }
        }

        void Register() override
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }

    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};

struct TrampleFilter
{
    TrampleFilter() { }

    bool operator()(WorldObject* target)
    {
        return !target || target->GetTypeId() != TYPEID_PLAYER || target->ToPlayer()->GetVehicle() || target->ToPlayer()->HasAura(67868);
    }
};

class spell_toc5_trample : public SpellScriptLoader
{
public:
    spell_toc5_trample() : SpellScriptLoader("spell_toc5_trample") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void FilterTargets(WorldObjectList& targets)
        {
            if (!targets.empty())
            {
                targets.remove_if(TrampleFilter());
            }
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

void AddSC_boss_grand_champions()
{
    new generic_vehicleAI_toc5();
    new boss_warrior_toc5();
    new boss_mage_toc5();
    new boss_shaman_toc5();
    new boss_hunter_toc5();
    new boss_rouge_toc5();
    new generic_toc_mounted_ai();
    new npc_toc5_player_mount();
    new spell_rolling_throw();
    new spell_toc5_trample();
}
