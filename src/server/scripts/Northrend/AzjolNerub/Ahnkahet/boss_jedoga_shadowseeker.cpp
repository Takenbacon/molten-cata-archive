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
#include "ahnkahet.h"

enum Yells
{
    SAY_AGGRO          = 0,
    SAY_SACRIFICE_1    = 1,
    SAY_SACRIFICE_2    = 2,
    SAY_SLAY           = 3,
    SAY_DEATH          = 4,
    SAY_PREACHING      = 5
};

enum Spells
{
    SPELL_SPHERE_VISUAL                           = 56075,
    SPELL_HOVER                                   = 56100,
    SPELL_RANDOM_LIGHTNING_VISUAL                 = 56327,
    SPELL_VOLUNTEER_SPHERE_VISUAL                 = 56102,
    SPELL_SACRIFICE_VISUAL                        = 56133,
    SPELL_PILLAR_OF_LIGHTNING                     = 56868,

    SPELL_SACRIFICE                               = 56150,
    SPELL_CYCLONE_STRIKE                          = 56855, // Self
    SPELL_LIGHTNING_BOLT                          = 56891, // 40Y
    SPELL_THUNDERSHOCK                            = 56926, // 30Y

    EVENT_CYCLONE_STRIKE                          = 1,
    EVENT_LIGHTNING_BOLT,
    EVENT_THUNDERSHOCK,
    EVENT_SACRIFICE,
    EVENT_CHECK_AREA
};

enum Misc
{
    ACTION_SUMMON_VOLUNTEERS                    = 1,
    ACTION_MOVE_DOWN                            = 2,
    ACTION_REACHED_FLOOR                        = 3,
    ACTION_CHOOSE_SACRIFICE                     = 4,
    ACTION_SACRIFICE                            = 5,
    ACTION_MOVE_UP                              = 6,
    ACTION_MOVED_UP                             = 7,
    ACTION_MOVE_SACRIFICE                       = 8,

    STATE_PRE                                   = 0,
    STATE_NOT_STARTED                           = 1,
    STATE_SACRIFICING                           = 2,
    STATE_COMBAT                                = 3,

    DATA_VOLUNTEER_WORK                         = 2,

    GAME_EVENT_WINTER_VEIL                      = 2,
    SPELL_WEAR_CHRISTMAS_HAT                    = 61400
};

const Position JedogaPosition[2] =
{
    { 372.330994f, -705.278015f, -16.0964f, 5.427970f },    // Floor
    { 372.330994f, -705.278015f, -0.62417f, 5.427970f }     // Air
};

Position const startIntiatesSP[15] =
{
    { 362.458f, -714.166f, -16.0964f, 0.97738f },
    { 368.781f, -713.932f, -16.0964f, 1.46608f },
    { 364.937f, -716.110f, -16.0964f, 1.25664f },
    { 362.020f, -719.828f, -16.0964f, 1.20428f },
    { 368.151f, -719.763f, -16.0964f, 1.53589f },
    { 392.276f, -695.895f, -16.0964f, 3.40339f },
    { 387.224f, -698.006f, -16.0964f, 3.36848f },
    { 389.626f, -702.300f, -16.0964f, 3.07178f },
    { 383.812f, -700.410f, -16.0964f, 3.15905f },
    { 385.693f, -694.376f, -16.0964f, 3.59538f },
    { 379.204f, -716.697f, -16.0964f, 2.12930f },
    { 375.400f, -711.434f, -16.0964f, 2.09439f },
    { 382.583f, -711.713f, -16.0964f, 2.53073f },
    { 379.049f, -712.899f, -16.0964f, 2.28638f },
    { 378.424f, -708.388f, -16.0964f, 2.58309f }
};

Position const volunteerSP[2] =
{
    { 373.4296f, -752.5222f, -18.3599f, 1.7047f },  // The stairs to her right
    { 419.3004f, -701.9934f, -18.4001f, 2.9040f }   // The stairs to her right left
};

Position const volunteerMP[22] =
{
    { 356.6837f, -733.2989f, -15.9866f, 1.0824f },
    { 355.2218f, -726.4973f, -16.1797f, 0.7487f },
    { 365.5358f, -736.1277f, -16.1797f, 1.0824f },
    { 356.7882f, -718.7567f, -16.1796f, 0.9859f },
    { 360.0043f, -722.1596f, -16.1796f, 1.0117f },
    { 365.2127f, -721.2219f, -16.1796f, 0.9153f },
    { 370.1094f, -725.4840f, -16.1813f, 1.0518f },
    { 375.0136f, -728.3505f, -16.1795f, 1.5684f },
    { 377.4498f, -723.4075f, -16.1796f, 1.9918f },
    { 382.8104f, -722.5703f, -16.1796f, 2.4454f },
    { 388.8560f, -719.3658f, -15.9972f, 2.4454f },
    { 387.7686f, -712.1193f, -16.1797f, 2.4399f },
    { 394.0176f, -710.4754f, -16.1691f, 2.4454f },
    { 394.2417f, -704.0955f, -16.1796f, 3.4656f },
    { 402.6067f, -698.3737f, -16.1864f, 3.5613f },
    { 395.0501f, -697.8320f, -16.1769f, 3.4687f },
    { 391.7414f, -695.3151f, -16.1796f, 3.8622f },
    { 386.8267f, -692.6878f, -16.1796f, 3.8622f },
    { 385.4014f, -688.5748f, -16.1796f, 3.8622f },
    { 381.7652f, -688.5962f, -16.1796f, 3.8622f },
    { 395.7718f, -684.3813f, -16.1796f, 4.0749f },
    { 388.4045f, -679.6521f, -16.1796f, 4.0749f },
};

class DelayEventCastSphereAndKneel : public BasicEvent
{
public:
    DelayEventCastSphereAndKneel(Creature* me) : m_me(me) { }

    bool Execute(uint64, uint32) override
    {
        m_me->CastSpell(m_me, SPELL_VOLUNTEER_SPHERE_VISUAL, true);
        m_me->SetStandState(UNIT_STAND_STATE_KNEEL);

        return true;
    }

private:
    Creature* m_me;
};

class DelayEventSummonAndMoveVolunteer : public BasicEvent
{
public:
    DelayEventSummonAndMoveVolunteer(Creature* me, Position summonPos, Position movePos) : m_me(me), m_summonPos(summonPos), m_movePos(movePos) { }

    bool Execute(uint64, uint32) override
    {
        if (Creature* volunteer = m_me->SummonCreature(NPC_VOLUNTEER, m_summonPos, TEMPSUMMON_CORPSE_DESPAWN))
        {
            volunteer->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);
            volunteer->GetMotionMaster()->MoveSplinePoint(m_movePos, 0.0f, false, false, (Unit*)0, m_movePos.GetOrientation(), false, true);
            volunteer->m_Events.AddEvent(new DelayEventCastSphereAndKneel(volunteer), volunteer->m_Events.CalculateTime(volunteer->GetSplineDuration() + 250));
        }

        return true;
    }

private:
    Creature* m_me;
    Position m_summonPos;
    Position m_movePos;
};

class boss_jedoga_shadowseeker : public CreatureScript
{
public:
    boss_jedoga_shadowseeker() : CreatureScript("boss_jedoga_shadowseeker") { }

    struct boss_jedoga_shadowseekerAI : public BossAI
    {
        boss_jedoga_shadowseekerAI(Creature* creature) : BossAI(creature, DATA_JEDOGA_SHADOWSEEKER)
        {
            volunteerWork = true;
            state = STATE_PRE;
            deadInitiatesCount = 0;
        }

        bool volunteerWork;
        uint8 state;
        uint8 deadInitiatesCount;
        ObjectGuid sacrificeGUID;

        void Reset() override
        {
            _Reset();

            volunteerWork = true;
            deadInitiatesCount = 0;

            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);

            me->SetDisableGravity(true);
            DoCast(me, SPELL_HOVER, true);
            me->GetMotionMaster()->MoveSplinePoint(JedogaPosition[1], 10.0f, false, true, (Unit*)0, JedogaPosition[1].GetOrientation());

            if (Creature* controller = me->FindNearestCreature(NPC_JEDOGA_CONTROLLER, 20.0f))
                controller->RemoveAurasDueToSpell(SPELL_SACRIFICE_VISUAL);

            if (state != STATE_PRE)
                state = STATE_NOT_STARTED;

            for (uint8 i = 0; i < 15; i++)
                me->SummonCreature(NPC_INITIATE, startIntiatesSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

            if (IsHeroic() && sGameEventMgr->IsActiveEvent(GAME_EVENT_WINTER_VEIL) && !me->HasAura(SPELL_WEAR_CHRISTMAS_HAT))
                me->AddAura(SPELL_WEAR_CHRISTMAS_HAT, me);

            sacrificeGUID.Clear();
        }

        void EnterCombat(Unit* who) override
        {
            Talk(SAY_AGGRO);

            ScheduleEvents();
            events.ScheduleEvent(EVENT_SACRIFICE, urand(15000, 20000));

            instance->SetBossState(DATA_JEDOGA_SHADOWSEEKER, IN_PROGRESS);
        }

        void ScheduleEvents()
        {
            events.ScheduleEvent(EVENT_CYCLONE_STRIKE, 3000);
            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 7000);
            events.ScheduleEvent(EVENT_THUNDERSHOCK, 12000);
            events.ScheduleEvent(EVENT_CHECK_AREA, 1000);
        }

        void KilledUnit(Unit* victim) override
        {
            if (!victim || victim->GetTypeId() != TYPEID_PLAYER)
                return;

            Talk(SAY_SLAY);
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);
            _JustDied();
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_SUMMON_VOLUNTEERS:
                    for (uint8 i = 0; i < 22; i++)
                        me->m_Events.AddEvent(new DelayEventSummonAndMoveVolunteer(me, volunteerSP[i < 11 ? 0 : 1], volunteerMP[i]), me->m_Events.CalculateTime(i * 300));

                    break;
                case ACTION_MOVE_UP:
                {
                    DoCast(SPELL_SPHERE_VISUAL);

                    if (Creature* controller = me->FindNearestCreature(NPC_JEDOGA_CONTROLLER, 10.0f))
                        controller->CastSpell(controller, SPELL_SACRIFICE_VISUAL, true);

                    me->SetDisableGravity(true);
                    DoCast(me, SPELL_HOVER, true);
                    me->GetMotionMaster()->MoveSplinePoint(JedogaPosition[1], 10.0f, false, true, (Unit*)0, JedogaPosition[1].GetOrientation(), true);

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVED_UP), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000));
                    break;
                }
                case ACTION_MOVED_UP:
                {
                    Talk(SAY_SACRIFICE_1);

                    std::list<Creature*> volunteers;
                    me->GetCreatureListWithEntryInGrid(volunteers, NPC_VOLUNTEER, 100.0f);
                    if (!volunteers.empty())
                        if (Creature* volunteer = Trinity::Containers::SelectRandomContainerElement(volunteers))
                        {
                            sacrificeGUID = volunteer->GetGUID();
                            volunteer->RemoveAurasDueToSpell(SPELL_VOLUNTEER_SPHERE_VISUAL);
                            volunteer->CastSpell(volunteer, SPELL_PILLAR_OF_LIGHTNING, true);
                            volunteer->SetStandState(UNIT_STAND_STATE_STAND);
                        }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_SACRIFICE), me->m_Events.CalculateTime(3000));
                    break;
                }
                case ACTION_MOVE_SACRIFICE:
                    if (sacrificeGUID)
                        if (Creature* volunteer = ObjectAccessor::GetCreature(*me, sacrificeGUID))
                        {
                            volunteer->AI()->Talk(0);
                            volunteer->GetMotionMaster()->MoveSplinePoint(JedogaPosition[0], 1.5f);

                            volunteer->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SACRIFICE), me->m_Events.CalculateTime(volunteer->GetSplineDuration()));
                            me->m_Events.AddEvent(new DelayEventSummonAndMoveVolunteer(me, volunteerSP[urand(0, 1)], volunteer->GetPosition()), me->m_Events.CalculateTime(volunteer->GetSplineDuration() + 1000));
                        }
                    break;
                case ACTION_SACRIFICE:
                    if (state == STATE_SACRIFICING && sacrificeGUID && !me->GetSplineDuration())
                        if (Creature* volunteer = ObjectAccessor::GetCreature(*me, sacrificeGUID))
                        {
                            Talk(SAY_SACRIFICE_2);
                            me->InterruptNonMeleeSpells(false);
                            DoCast(volunteer, SPELL_SACRIFICE);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_DOWN), me->m_Events.CalculateTime(3200));
                            volunteer->DespawnOrUnsummon(3200);
                        }
                    break;
                case ACTION_MOVE_DOWN:
                {
                    if (Creature* controller = me->FindNearestCreature(NPC_JEDOGA_CONTROLLER, 20.0f))
                        controller->RemoveAurasDueToSpell(SPELL_SACRIFICE_VISUAL);

                    DoCast(me, SPELL_HOVER, true);
                    me->GetMotionMaster()->MoveSplinePoint(JedogaPosition[0], 5.0f, false, true, (Unit*)0, JedogaPosition[0].GetOrientation(), true);

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_FLOOR), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    break;
                }
                case ACTION_REACHED_FLOOR:
                    me->SetDisableGravity(false);
                    me->RemoveAurasDueToSpell(SPELL_HOVER);
                    me->RemoveAurasDueToSpell(SPELL_SPHERE_VISUAL);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactDistance(REACT_AGGRESSIVE);

                    if (Unit* target = me->SelectNearbyTarget((Unit*)0, 40.0f))
                        AttackStart(target);

                    if (state == STATE_SACRIFICING)
                    {
                        events.ScheduleEvent(EVENT_SACRIFICE, urand(30000, 40000));
                        ScheduleEvents();
                    }

                    state = STATE_COMBAT;
                    break;
            }
        }

        void JustSummoned(Creature* summoned) override
        {
            summons.Summon(summoned);
        }

        void SummonedCreatureDies(Creature* creature, Unit* /*killer*/) override
        {
            if (creature->GetEntry() == NPC_INITIATE)
            {
                if (++deadInitiatesCount == 15)
                {
                    me->RemoveAurasDueToSpell(SPELL_RANDOM_LIGHTNING_VISUAL);
                    DoAction(ACTION_SUMMON_VOLUNTEERS);
                    DoAction(ACTION_MOVE_DOWN);
                }
            }
            else if (creature->GetEntry() == NPC_VOLUNTEER)
            {
                volunteerWork = false;
                sacrificeGUID.Clear();
                me->InterruptNonMeleeSpells(false);
                DoAction(ACTION_MOVE_DOWN);
            }
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_VOLUNTEER_WORK)
                return volunteerWork;

            return 0;
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (state == STATE_PRE && who->GetTypeId() == TYPEID_PLAYER && me->GetDistance(who) < 100.0f)
            {
                Talk(SAY_PREACHING);
                state = STATE_NOT_STARTED;
            }

            BossAI::MoveInLineOfSight(who);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_SACRIFICE:
                    state = STATE_SACRIFICING;
                    me->AttackStop();
                    me->RemoveAllAurasOnEvade();
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    me->GetMotionMaster()->MoveSplinePoint(JedogaPosition[0], 0.0f, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_UP), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    events.Reset();
                    break;
                case EVENT_CYCLONE_STRIKE:
                    DoCast(me, SPELL_CYCLONE_STRIKE, false);
                    events.ScheduleEvent(EVENT_CYCLONE_STRIKE, urand(15000, 30000));
                    break;
                case EVENT_LIGHTNING_BOLT:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true), SPELL_LIGHTNING_BOLT);
                    events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(15000, 30000));
                    break;
                case EVENT_THUNDERSHOCK:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true), SPELL_THUNDERSHOCK);
                    events.ScheduleEvent(EVENT_THUNDERSHOCK, urand(15000, 30000));
                    break;
                case EVENT_CHECK_AREA:
                    if (me->GetPositionZ() < -17.45f)
                        EnterEvadeMode();
                    else
                        events.ScheduleEvent(EVENT_CHECK_AREA, 1000);
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_jedoga_shadowseekerAI>(creature);
    }
};

class achievement_volunteer_work : public AchievementCriteriaScript
{
public:
    achievement_volunteer_work() : AchievementCriteriaScript("achievement_volunteer_work") { }

    bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
    {
        if (!target)
            return false;

        if (Creature* Jedoga = target->ToCreature())
            return Jedoga->AI()->GetData(DATA_VOLUNTEER_WORK);

        return false;
    }
};

void AddSC_boss_jedoga_shadowseeker()
{
    new boss_jedoga_shadowseeker();
    new achievement_volunteer_work();
}
