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

#include "onyxias_lair.h"

enum Yells
{
    // Say
    SAY_AGGRO                   = 0,
    SAY_KILL                    = 1,
    SAY_PHASE_2_TRANS           = 2,
    SAY_PHASE_3_TRANS           = 3,
    // Emote
    EMOTE_BREATH                = 4
};

enum Spells
{
    // Phase 1 spells
    SPELL_WING_BUFFET           = 18500,
    SPELL_FLAME_BREATH          = 18435,
    SPELL_CLEAVE                = 68868,
    SPELL_TAIL_SWEEP            = 68867,

    // Phase 2 spells
    SPELL_DEEP_BREATH           = 23461,
    SPELL_FIREBALL              = 18392,

    //Not much choise about these. We have to make own defintion on the direction/start-end point
    SPELL_BREATH_NORTH_TO_SOUTH = 17086,                    // 20x in "array"
    SPELL_BREATH_SOUTH_TO_NORTH = 18351,                    // 11x in "array"

    SPELL_BREATH_EAST_TO_WEST   = 18576,                    // 7x in "array"
    SPELL_BREATH_WEST_TO_EAST   = 18609,                    // 7x in "array"

    SPELL_BREATH_SE_TO_NW       = 18564,                    // 12x in "array"
    SPELL_BREATH_NW_TO_SE       = 18584,                    // 12x in "array"
    SPELL_BREATH_SW_TO_NE       = 18596,                    // 12x in "array"
    SPELL_BREATH_NE_TO_SW       = 18617,                    // 12x in "array"

    //SPELL_BREATH                = 21131,                  // 8x in "array", different initial cast than the other arrays

    // Phase 3 spells
    SPELL_BELLOWING_ROAR         = 18431
};

// Used to handle spells
enum Events
{
    EVENT_BELLOWING_ROAR            = 1,
    EVENT_FLAME_BREATH,
    EVENT_TAIL_SWEEP,
    EVENT_CLEAVE,
    EVENT_WING_BUFFET,
    EVENT_DEEP_BREATH,
    EVENT_FIREBALL,
    EVENT_LAIR_GUARD,
    EVENT_WHELP_SPAWN
};

// Used to handle Movement
enum Actions
{
    ACTION_P2_MOVE_TO_START         = -99,
    ACTION_P2_MOVE_UP,
    ACTION_P2_MOVE_TO_POINT,
    ACTION_P2_MOVE_DEEP_BREATH,
    ACTION_P2_REACHED_POINT,

    ACTION_P3_MOVE_TO_START,
    ACTION_P3_LAND,
    ACTION_P3_ATTACK
};

struct OnyxMove
{
    uint8 LocationEnd;
    uint32 SpellId;
    float X, Y, Z, O;
} MoveData[8]=
{
    {1, SPELL_BREATH_WEST_TO_EAST,   -33.5561f, -182.682f, -56.9457f, 5.3119f },
    {0, SPELL_BREATH_EAST_TO_WEST,   -31.4963f, -250.123f, -55.1278f, 1.5965f },
    {4, SPELL_BREATH_NW_TO_SE,         6.8951f, -180.246f, -55.8960f, 3.9045f },
    {5, SPELL_BREATH_NE_TO_SW,        10.2191f, -247.912f, -55.8960f, 2.3808f },
    {2, SPELL_BREATH_SE_TO_NW,       -63.5156f, -240.096f, -55.4770f, 0.8132f },
    {3, SPELL_BREATH_SW_TO_NE,       -58.2509f, -189.020f, -55.7900f, 5.4219f },
    {7, SPELL_BREATH_SOUTH_TO_NORTH, -65.8444f, -213.809f, -55.2985f, 0.0109f },
    {6, SPELL_BREATH_NORTH_TO_SOUTH,  22.8763f, -217.152f, -55.0548f, 3.0971f },
};

Position const Phase2Location = { -80.924f, -214.299f, -82.942f, 6.25867f };
Position const Phase2Floating = { -80.924f, -214.299f, -57.942f, 6.25867f };

Position const SpawnLocations[3]=
{
    //Whelps
    {-30.127f, -254.463f, -89.440f, 0.0f},
    {-30.817f, -177.106f, -89.258f, 0.0f},
    //Lair Guard
    {-145.950f, -212.831f, -68.659f, 0.0f}
};

class boss_onyxia : public CreatureScript
{
public:
    boss_onyxia() : CreatureScript("boss_onyxia") { }

    struct boss_onyxiaAI : public BossAI
    {
        boss_onyxiaAI(Creature* creature) : BossAI(creature, DATA_ONYXIA)
        {
            Initialize();
            SetImmuneToPullPushEffects(true);
        }

        void Initialize()
        {
            SummonWhelpCount = 0;
            IsMoving = false;
        }

        void Reset() override
        {
            Initialize();
            tankGUID.Clear();
            CancelActions();
            SetCombatMovement(true);
            me->SetCanFly(false);
            me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
            _Reset();
            me->SetReactState(REACT_AGGRESSIVE);
            instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            _EnterCombat();
            Talk(SAY_AGGRO);
            instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
            events.SetPhase(PHASE_ONE);
            StartPhaseOne();
        }

        void StartPhaseOne()
        {
            events.ScheduleEvent(EVENT_FLAME_BREATH, urand(10000, 20000), 0, PHASE_ONE);
            events.ScheduleEvent(EVENT_TAIL_SWEEP, urand(15000, 20000), 0, PHASE_ONE);
            events.ScheduleEvent(EVENT_CLEAVE, urand(2000, 5000), 0, PHASE_ONE);
            events.ScheduleEvent(EVENT_WING_BUFFET, urand(10000, 20000), 0, PHASE_ONE);
        }

        void StartPhaseTwo()
        {
            events.ScheduleEvent(EVENT_WHELP_SPAWN, 5000, 0, PHASE_TWO);
            events.ScheduleEvent(EVENT_LAIR_GUARD, 15000, 0, PHASE_TWO);
            events.ScheduleEvent(EVENT_DEEP_BREATH, 75000, 0, PHASE_TWO);
            events.ScheduleEvent(EVENT_FIREBALL, 8000, 0, PHASE_TWO);
        }

        void StartPhaseThree()
        {
            events.ScheduleEvent(EVENT_FLAME_BREATH, urand(10000, 20000), 0, PHASE_THREE);
            events.ScheduleEvent(EVENT_TAIL_SWEEP, urand(15000, 20000), 0, PHASE_THREE);
            events.ScheduleEvent(EVENT_CLEAVE, urand(2000, 5000), 0, PHASE_THREE);
            events.ScheduleEvent(EVENT_WING_BUFFET, urand(10000, 20000), 0, PHASE_THREE);
            events.ScheduleEvent(EVENT_BELLOWING_ROAR, 30000, 0, PHASE_THREE);
        }

        uint8 NewRandomPoint()
        {
            return (MovePoint + urand(0, 7)) % 8;
        }

        void ScheduleAction(int32 action, uint32 time)
        {
            me->m_Events.AddEvent(new DelayEventDoAction(me, action), me->m_Events.CalculateTime(time), 0, DEFAULT_BASIC_EVENT_ID);
        }

        void CancelActions()
        {
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_P2_MOVE_TO_START:
                    me->GetMotionMaster()->MoveSplinePoint(Phase2Location, 12.0f, false, false, (Unit*)0, Phase2Location.GetOrientation(), false, true);
                    ScheduleAction(ACTION_P2_MOVE_UP, me->GetSplineDuration() + 800);
                    break;
                case ACTION_P2_MOVE_UP:
                    instance->SetData(DATA_ONYXIA_PHASE, PHASE_TWO);
                    Talk(SAY_PHASE_2_TRANS);
                    me->SetCanFly(true);
                    me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                    me->GetMotionMaster()->MoveTakeoff(0, Phase2Floating, 5.0f);
                    StartPhaseTwo();
                    ScheduleAction(ACTION_P2_MOVE_TO_POINT, me->GetSplineDuration() + 10000);
                    break;
                case ACTION_P2_MOVE_TO_POINT:
                    if (!me->IsNonMeleeSpellCasted(false))
                    {
                        IsMoving = true;
                        events.CancelEvent(EVENT_FIREBALL);
                        MovePoint = NewRandomPoint();
                        me->GetMotionMaster()->MoveSplinePoint(MoveData[MovePoint].X, MoveData[MovePoint].Y, MoveData[MovePoint].Z, 16.0f, false, true, (Unit*)0, MoveData[MovePoint].O);
                        ScheduleAction(ACTION_P2_REACHED_POINT, me->GetSplineDuration());
                    }
                    else
                        ScheduleAction(ACTION_P2_MOVE_TO_POINT, 3000);
                    break;
                case ACTION_P2_MOVE_DEEP_BREATH:
                    IsMoving = true;
                    events.CancelEvent(EVENT_FIREBALL);
                    MovePoint = MoveData[MovePoint].LocationEnd;
                    me->GetMotionMaster()->MoveSplinePoint(MoveData[MovePoint].X, MoveData[MovePoint].Y, MoveData[MovePoint].Z, 27.0f, false, true, (Unit*)0, MoveData[MovePoint].O);
                    ScheduleAction(ACTION_P2_REACHED_POINT, me->GetSplineDuration());
                    break;
                case ACTION_P2_REACHED_POINT:
                    IsMoving = false;
                    events.ScheduleEvent(EVENT_FIREBALL, 3000);
                    ScheduleAction(ACTION_P2_MOVE_TO_POINT, 30000);
                    break;
                case ACTION_P3_MOVE_TO_START:
                    IsMoving = false;
                    me->GetMotionMaster()->MoveSplinePoint(me->GetHomePosition().GetPositionX(), me->GetHomePosition().GetPositionY(), me->GetHomePosition().GetPositionZ() + 12.0f, 12.0f, false, true, (Unit*)0, me->GetHomePosition().GetOrientation());
                    CancelActions();
                    ScheduleAction(ACTION_P3_LAND, me->GetSplineDuration() + 1000);
                    break;
                case ACTION_P3_LAND:
                    me->SetCanFly(false);
                    me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                    me->GetMotionMaster()->MoveLand(0, me->GetHomePosition());
                    ScheduleAction(ACTION_P3_ATTACK, 4000);
                    break;
                case ACTION_P3_ATTACK:
                    me->SetReactState(REACT_AGGRESSIVE);
                    SetCombatMovement(true);
                    SetTauntImmune(false);

                    if (Unit* tank = ObjectAccessor::GetUnit(*me, tankGUID))
                    {
                        me->GetMotionMaster()->MoveChase(tank);
                        AttackStart(tank);
                    }
                    else if (Unit* newtarget = SelectTarget(SELECT_TARGET_NEAREST))
                    {
                        me->GetMotionMaster()->MoveChase(tank);
                        AttackStart(newtarget);
                    }

                    StartPhaseThree();
                    break;
            }
        }

        void KilledUnit(Unit* victim) override
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(SAY_KILL);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->HealthBelowPctDamaged(65, damage) && events.IsInPhase(PHASE_ONE))
            {
                if (Unit* target = me->GetVictim())
                    tankGUID = target->GetGUID();
                
                SetTauntImmune(true);
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                me->AttackStop();
                events.Reset();
                events.SetPhase(PHASE_TWO);
                DoAction(ACTION_P2_MOVE_TO_START);
                return;
            }

            if (me->HealthBelowPctDamaged(40, damage) && events.IsInPhase(PHASE_TWO))
            {
                events.SetPhase(PHASE_THREE);
                Talk(SAY_PHASE_3_TRANS);
                me->InterruptNonMeleeSpells(false);
                CancelActions();
                events.Reset();
                DoAction(ACTION_P3_MOVE_TO_START);
                return;
            }
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                // PHASE_ONE || PHASE_THREE
                case EVENT_FLAME_BREATH:
                    DoCastVictim(SPELL_FLAME_BREATH);
                    events.ScheduleEvent(EVENT_FLAME_BREATH, urand(10000, 20000));
                    break;
                case EVENT_TAIL_SWEEP:
                    DoCastAOE(SPELL_TAIL_SWEEP);
                    events.ScheduleEvent(EVENT_TAIL_SWEEP, urand(15000, 20000));
                    break;
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    events.ScheduleEvent(EVENT_CLEAVE, urand(2000, 5000));
                    break;
                case EVENT_WING_BUFFET:
                    DoCastVictim(SPELL_WING_BUFFET);
                    events.ScheduleEvent(EVENT_WING_BUFFET, urand(15000, 30000));
                    break;
                // PHASE_TWO
                case EVENT_DEEP_BREATH:
                    if (!IsMoving && !me->IsNonMeleeSpellCasted(false))
                    {
                        uint8 LocEnd = MoveData[MovePoint].LocationEnd;
                        me->SetFacingTo(me->GetAngle(MoveData[LocEnd].X, MoveData[LocEnd].Y));
                        Talk(EMOTE_BREATH);
                        DoCast(me, MoveData[MovePoint].SpellId);
                        CancelActions();
                        events.CancelEvent(EVENT_FIREBALL);
                        ScheduleAction(ACTION_P2_MOVE_DEEP_BREATH, 8050);
                        events.ScheduleEvent(EVENT_DEEP_BREATH, 75000, 0, PHASE_TWO);
                    }
                    else
                        events.ScheduleEvent(EVENT_DEEP_BREATH, 2000, 0, PHASE_TWO);
                    break;
                case EVENT_FIREBALL:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                    {
                        me->SetFacingToObject(target);
                        DoCast(target, SPELL_FIREBALL);
                    }

                    events.ScheduleEvent(EVENT_FIREBALL, 8000, 0, PHASE_TWO);
                    break;
                case EVENT_LAIR_GUARD:
                    me->SummonCreature(NPC_LAIRGUARD, SpawnLocations[2], TEMPSUMMON_CORPSE_DESPAWN);
                    events.ScheduleEvent(EVENT_LAIR_GUARD, 30000, 0, PHASE_TWO);
                    break;
                case EVENT_WHELP_SPAWN:
                    ++SummonWhelpCount;
                    me->SummonCreature(NPC_WHELP, SpawnLocations[0], TEMPSUMMON_CORPSE_DESPAWN);
                    me->SummonCreature(NPC_WHELP, SpawnLocations[1], TEMPSUMMON_CORPSE_DESPAWN);
                    if (SummonWhelpCount >= RAID_MODE(20, 40))
                    {
                        SummonWhelpCount = 0;
                        events.ScheduleEvent(EVENT_WHELP_SPAWN, 90000, 0, PHASE_TWO);
                    }
                    else
                        events.ScheduleEvent(EVENT_WHELP_SPAWN, 500, 0, PHASE_TWO);
                    break;
                // PHASE_3
                case EVENT_BELLOWING_ROAR:
                    DoCastVictim(SPELL_BELLOWING_ROAR);
                    instance->SetData(DATA_ONYXIA_ERUPTION, IN_PROGRESS);
                    events.ScheduleEvent(EVENT_BELLOWING_ROAR, 30000, PHASE_THREE);
                    break;
            }
        }

        void DoMeleeAttackIfReady() override
        {
            if (!events.IsInPhase(PHASE_TWO))
                BossAI::DoMeleeAttackIfReady();
        }

        void SpellHitTarget(Unit* target, const SpellInfo* Spell) override
        {
            if (((Spell->Id >= 17086 && Spell->Id <= 17095) ||
                (Spell->Id == 17097) ||
                (Spell->Id >= 18351 && Spell->Id <= 18361) ||
                (Spell->Id >= 18564 && Spell->Id <= 18576) ||
                (Spell->Id >= 18578 && Spell->Id <= 18607) ||
                (Spell->Id == 18609) ||
                (Spell->Id >= 18611 && Spell->Id <= 18628) ||
                (Spell->Id >= 21132 && Spell->Id <= 21133) ||
                (Spell->Id >= 21135 && Spell->Id <= 21139) ||
                (Spell->Id >= 22191 && Spell->Id <= 22202) ||
                (Spell->Id >= 22267 && Spell->Id <= 22268)) &&
                (target->GetTypeId() == TYPEID_PLAYER))
            {
                instance->SetData(DATA_SHE_DEEP_BREATH_MORE, FAIL);
            }
        }

        bool CheckInRoom() override
        {
            if (me->GetDistance2d(me->GetHomePosition().GetPositionX(), me->GetHomePosition().GetPositionY()) > 95.0f)
            {
                EnterEvadeMode();
                return false;
            }

            return true;
        }

        private:
            uint8 MovePoint;
            uint8 SummonWhelpCount;
            ObjectGuid tankGUID;
            bool IsMoving;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_onyxiaAI>(creature);
    }
};

void AddSC_boss_onyxia()
{
    new boss_onyxia();
}
