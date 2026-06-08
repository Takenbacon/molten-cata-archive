#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "hour_of_twilight.h"
#include <array>
#include "ScriptedSmoothEscortAI.h"
#include "CreatureTextMgr.h"
#include "MoveSpline.h"

enum
{
    TYPE_ATTACKER                   = 1,

    ACTION_SUMMON_BLOOD             = -1,
    ACTION_INTRO                    = -2,
    ACTION_THRALL_MOVE_TO_TEMPLE    = -3,
    ACTION_THRALL_SAY_ARCHBISHOP_1  = -4,
    ACTION_THRALL_SAY_ARCHBISHOP_2  = -5,
    ACTION_PURIFYING_LIGHT          = -6,
    ACTION_RIGHTEOUS_SHEAR          = -7,
    ACTION_TWILIGHT_EPIPHANY        = -8,
};

const Position EarthenShellSP = { 3546.417f, 272.741f, -115.882f, 0.f };

const Position SparkSP[55]=
{
    { 3520.503f, 204.995f, -79.7510f, 0.000f },
    { 3558.087f, 209.139f, -103.909f, 0.000f },
    { 3541.892f, 250.287f, -52.8090f, 0.000f },
    { 3673.695f, 297.641f, -114.694f, 0.000f },
    { 3590.210f, 195.927f, -106.245f, 0.000f },
    { 3521.927f, 217.024f, -59.3910f, 0.000f },
    { 3705.938f, 296.691f, -98.6810f, 0.000f },
    { 3594.221f, 232.017f, -119.966f, 0.000f },
    { 3499.279f, 235.290f, -55.3260f, 0.000f },
    { 3617.406f, 245.964f, -101.917f, 0.000f },
    { 3599.555f, 208.035f, -89.1300f, 0.000f },
    { 3582.161f, 347.017f, -103.266f, 0.000f },
    { 3505.040f, 217.790f, -94.9080f, 0.000f },
    { 3492.693f, 328.587f, -106.538f, 0.000f },
    { 3587.463f, 276.425f, -115.628f, 0.000f },
    { 3598.683f, 306.648f, -80.4850f, 0.000f },
    { 3537.407f, 235.601f, -112.540f, 0.000f },
    { 3548.882f, 329.049f, -120.062f, 0.000f },
    { 3503.765f, 316.200f, -120.056f, 1.849f },
    { 3558.378f, 243.214f, -82.2210f, 0.000f },
    { 3525.107f, 338.846f, -105.341f, 0.000f },
    { 3516.707f, 320.299f, -74.2920f, 0.000f },
    { 3504.145f, 269.363f, -115.227f, 0.000f },
    { 3583.090f, 318.521f, -90.5990f, 0.000f },
    { 3559.381f, 310.168f, -112.844f, 0.000f },
    { 3567.516f, 238.826f, -110.127f, 0.000f },
    { 3526.161f, 307.196f, -112.540f, 0.000f },
    { 3555.947f, 322.846f, -83.6870f, 0.000f },
    { 3563.151f, 304.613f, -67.6210f, 0.000f },
    { 3578.839f, 246.309f, -82.3890f, 0.000f },
    { 3536.733f, 329.964f, -83.5420f, 0.000f },
    { 3567.423f, 264.861f, -83.1480f, 0.000f },
    { 3606.719f, 278.965f, -120.066f, 0.000f },
    { 3586.220f, 309.804f, -120.063f, 0.000f },
    { 3454.995f, 263.380f, -84.0480f, 0.000f },
    { 3558.394f, 218.519f, -119.972f, 0.000f },
    { 3712.707f, 279.667f, -101.811f, 0.000f },
    { 3499.632f, 294.160f, -45.8370f, 0.000f },
    { 3490.370f, 236.514f, -86.9640f, 0.000f },
    { 3475.728f, 284.866f, -99.8380f, 0.000f },
    { 3541.425f, 205.905f, -86.0310f, 0.000f },
    { 3512.046f, 224.635f, -120.064f, 0.000f },
    { 3483.068f, 264.760f, -59.5230f, 0.000f },
    { 3607.753f, 278.908f, -93.2820f, 0.000f },
    { 3522.991f, 282.682f, -44.5290f, 0.000f },
    { 3518.570f, 213.663f, -98.4860f, 0.000f },
    { 3496.333f, 345.441f, -78.1770f, 3.142f },
    { 3557.027f, 266.382f, -83.5520f, 0.000f },
    { 3513.292f, 253.806f, -112.540f, 0.000f },
    { 3567.516f, 238.826f, -110.127f, 0.000f },
    { 3488.352f, 266.622f, -120.061f, 0.000f },
    { 3592.080f, 238.804f, -87.0630f, 0.000f },
    { 3650.376f, 283.247f, -120.069f, 0.000f },
    { 3677.234f, 277.703f, -118.382f, 0.000f },
    { 3547.855f, 285.762f, -82.9030f, 0.000f },
};

class boss_archbishop_benedictus : public CreatureScript
{
    public:
        boss_archbishop_benedictus() : CreatureScript("boss_archbishop_benedictus") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_ARCHBISHOP_BENEDICTUS) { }

            enum
            {
                EVENT_PURIFYING_LIGHT           = 1,
                EVENT_WAVE_OF_VIRTUE            = 2,
                EVENT_RIGHTEOUS_SHEAR           = 3,
                EVENT_SMITE                     = 4,
                EVENT_ENABLE_TWILIGHT           = 5,
                EVENT_CORRUPTING_TWILIGHT       = 6,
                EVENT_WAVE_OF_TWILIGHT          = 7,
                EVENT_TWILIGHT_SHEAR            = 8,
                EVENT_TWILIGHT_BLAST            = 9,

                ACTION_SAY_GET_INSIDE           = 1,
                ACTION_ACTIVATE_DOOR            = 2,
                ACTION_MOVE_TO_TEMPLE_DOOR      = 3,
                ACTION_MOVE_TO_HOME             = 4,
                ACTION_SAY_NOW_SHAMAN           = 5,
                ACTION_SAY_I_SUPPOSE            = 6,
                ACTION_SAY_THERE_IS_NO_GOOD     = 7,
                ACTION_SAY_TRUE_MASTERS         = 8,
                ACTION_SAY_WE_WILL              = 9,
                ACTION_ENTER_ENGAGE             = 10,
                ACTION_AT_HOME                  = 11,
                ACTION_FACING_TO_DOOR           = 12,

                SAY_GET_INSIDE                  = 1,
                SAY_NOW_SHAMAN                  = 2,
                SAY_I_SUPPOSE                   = 3,
                SAY_THERE_IS_NO_GOOD            = 4,
                SAY_TRUE_MASTERS                = 5,
                SAY_WE_WILL                     = 6,
                WARNING_TWILIGHT_EPIPHANY       = 7,
                SAY_TWILIGHT_EPIPHANY           = 8,
                WARNING_WAVE_OF_TWILIGHT        = 9,
                SAY_WAVE_OF_TWILIGHT            = 10,
                SAY_DEATH                       = 11,
                SAY_KILL_PLAYER                 = 12,
                WARNING_WAVE_OF_VIRTUE          = 13,
                SAY_WAVE_OF_VIRTUE              = 14,

                FACTION_FRIENDLY                = 35,
                FACTION_AGGRESSIVE              = 14,

                ARCHBISHOP_DEFAULT_EVENT_ID     = 1000000,
            };

            ObjectGuid earthenShellGUID;
            bool twilight;

            void InitializeAI()
            {
                Reset();
                me->setActive(true);

                if (Creature* shell = me->SummonCreature(55445, EarthenShellSP))
                    earthenShellGUID = shell->GetGUID();
            }

            void Reset()
            {
                _Reset();
                instance->DoRemoveAurasDueToSpellOnPlayers(103755);
                instance->DoRemoveAurasDueToSpellOnPlayers(103363);
                instance->DoRemoveAurasDueToSpellOnPlayers(103151);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 14092);
                me->setFaction(FACTION_FRIENDLY);
                me->m_Events.DeleteEventId(ARCHBISHOP_DEFAULT_EVENT_ID);
                twilight = false;

                if (Creature* shell = ObjectAccessor::GetCreature(*me, earthenShellGUID))
                    shell->RemoveAllAuras();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_INTRO:
                        me->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_GET_INSIDE), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
                        break;
                    case ACTION_SAY_GET_INSIDE:
                        sCreatureTextMgr->SendChat(me, SAY_GET_INSIDE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_TEMPLE_DOOR), me->m_Events.CalculateTime(5000));
                        break;
                    case ACTION_MOVE_TO_TEMPLE_DOOR:
                        {
                            me->GetMotionMaster()->MoveSplinePath(2, false, false, 0.f, false, false);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FACING_TO_DOOR), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));

                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                                if (thrall->IsAIEnabled())
                                    thrall->GetAI()->DoAction(ACTION_THRALL_MOVE_TO_TEMPLE);
                        }
                        break;
                    case ACTION_FACING_TO_DOOR:
                        me->SetFacingTo(0.097f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ACTIVATE_DOOR), me->m_Events.CalculateTime(3000));
                        break;
                    case ACTION_ACTIVATE_DOOR:
                        me->CastSpell((Unit*)NULL, 102629, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_HOME), me->m_Events.CalculateTime(3000));
                        break;
                    case ACTION_MOVE_TO_HOME:
                        me->GetMotionMaster()->MoveSplinePath(3, false, false, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_HOME), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        break;
                    case ACTION_AT_HOME:
                        me->SetFacingTo(0.057f);
                        instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_INITIALIZE);
                        instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_ARCHBISHOP);
                        break;
                    case ACTION_SAY_NOW_SHAMAN:
                        sCreatureTextMgr->SendChat(me, SAY_NOW_SHAMAN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THRALL_SAY_ARCHBISHOP_1), me->m_Events.CalculateTime(6000), true, ARCHBISHOP_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_THRALL_SAY_ARCHBISHOP_1:
                        {
                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                                if (thrall->IsAIEnabled())
                                    thrall->GetAI()->DoAction(ACTION_THRALL_SAY_ARCHBISHOP_1);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_I_SUPPOSE), me->m_Events.CalculateTime(9000), true, ARCHBISHOP_DEFAULT_EVENT_ID);
                        }
                        break;
                    case ACTION_SAY_I_SUPPOSE:
                        sCreatureTextMgr->SendChat(me, SAY_I_SUPPOSE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THRALL_SAY_ARCHBISHOP_2), me->m_Events.CalculateTime(10000), true, ARCHBISHOP_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_THRALL_SAY_ARCHBISHOP_2:
                        {
                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                                if (thrall->IsAIEnabled())
                                    thrall->GetAI()->DoAction(ACTION_THRALL_SAY_ARCHBISHOP_2);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_TRUE_MASTERS), me->m_Events.CalculateTime(9000), true, ARCHBISHOP_DEFAULT_EVENT_ID);
                        }
                        break;
                    case ACTION_SAY_TRUE_MASTERS:
                        sCreatureTextMgr->SendChat(me, SAY_TRUE_MASTERS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_WE_WILL), me->m_Events.CalculateTime(10000), true, ARCHBISHOP_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_SAY_WE_WILL:
                        sCreatureTextMgr->SendChat(me, SAY_WE_WILL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENTER_ENGAGE), me->m_Events.CalculateTime(3000), true, ARCHBISHOP_DEFAULT_EVENT_ID);
                        break;
                    case ACTION_ENTER_ENGAGE:
                        {
                            me->setFaction(FACTION_AGGRESSIVE);
                            me->SetInCombatWithZone();

                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                            {
                                me->CombatStart(thrall, true);
                                me->AddThreat(thrall, 0.0f);
                                thrall->AddThreat(me, 0.0f);
                            }
                        }
                        break;
                    case ACTION_ENCOUNTER_FAIL:
                        {
                            if (!me->IsInEvadeMode())
                                EnterEvadeMode();
                        }
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 55445:
                        return;
                    case 55377:
                        summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, 103578, summoned->GetGUID()), summoned->m_Events.CalculateTime(1000));
                        summoned->CastSpell(summoned, 103579, false);
                        summoned->EnterVehicle(me);
                        break;
                    case 55427:
                        summoned->CastSpell(summoned, 103654, false);
                        break;
                    case 55467:
                        summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, 103769, summoned->GetGUID()), summoned->m_Events.CalculateTime(1000));
                        summoned->CastSpell(summoned, 103773, false);
                        summoned->EnterVehicle(me);
                        break;
                    case 55468:
                        summoned->CastSpell(summoned, 103774, false);
                        break;
                    case 55447:
                        {
                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                                thrall->CastSpell(summoned, 103688, false, NULL, NULL, summoned->GetGUID());
                        }
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ARCHBISHOP_EVENT && data == ARCHBISHOP_EVENT_ARCHBISHOP)
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_NOW_SHAMAN), me->m_Events.CalculateTime(1000), true, ARCHBISHOP_DEFAULT_EVENT_ID);
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                switch (seatId)
                {
                    case 0:
                        passenger->m_movementInfo.transport.pos.Relocate(0.f, 0.f, 9.8f);
                        enterPos.Relocate(0.f, 0.f, 9.8f);
                        break;
                    case 3:
                        passenger->m_movementInfo.transport.pos.Relocate(0.f, 4.2f, 8.4f);
                        enterPos.Relocate(0.f, 4.2f, 8.4f);
                        break;
                    case 4:
                        passenger->m_movementInfo.transport.pos.Relocate(0.f, -4.2f, 8.4f);
                        enterPos.Relocate(0.f, -4.2f, 8.4f);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_SMITE, urand(2500, 5000));
                events.ScheduleEvent(EVENT_RIGHTEOUS_SHEAR, urand(5000, 10000));
                events.ScheduleEvent(EVENT_PURIFYING_LIGHT, urand(15000, 30000));
                events.ScheduleEvent(EVENT_WAVE_OF_VIRTUE, urand(30000, 60000));

                if (Creature* shell = ObjectAccessor::GetCreature(*me, earthenShellGUID))
                    shell->CastSpell(shell, 104516, false);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->DoRemoveAurasDueToSpellOnPlayers(103755);
                instance->DoRemoveAurasDueToSpellOnPlayers(103363);
                instance->DoRemoveAurasDueToSpellOnPlayers(103151);
                instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_DONE);
                sCreatureTextMgr->SendChat(me, SAY_DEATH, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                if (Creature* shell = ObjectAccessor::GetCreature(*me, earthenShellGUID))
                    shell->RemoveAllAuras();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (!twilight && me->GetHealthPct() <= 60.f)
                {
                    twilight = true;
                    me->StopMoving();
                    me->CastSpell(me, 103754, false);
                    events.Reset();
                    events.ScheduleEvent(EVENT_ENABLE_TWILIGHT, 5000);
                    sCreatureTextMgr->SendChat(me, WARNING_TWILIGHT_EPIPHANY, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                    sCreatureTextMgr->SendChat(me, SAY_TWILIGHT_EPIPHANY, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                    return;
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_PURIFYING_LIGHT:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                                    thrall->m_Events.AddEvent(new DelayEventDoAction(thrall, ACTION_PURIFYING_LIGHT), thrall->m_Events.CalculateTime(3000));

                                me->StopMoving();
                                me->CastSpell(me, 103586, false);
                                me->CastSpell(me, 103585, false);
                                me->CastSpell(me, 103584, false);
                                me->CastSpell(me, 103565, false);
                                events.ScheduleEvent(EVENT_PURIFYING_LIGHT, urand(20000, 40000));
                            }
                            return;
                        case EVENT_WAVE_OF_VIRTUE:
                            {
                                me->CastSpell(me, 103676, false);
                                events.ScheduleEvent(EVENT_WAVE_OF_VIRTUE, urand(30000, 60000));
                                sCreatureTextMgr->SendChat(me, WARNING_WAVE_OF_VIRTUE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                sCreatureTextMgr->SendChat(me, SAY_WAVE_OF_VIRTUE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                                if (Creature* shell = ObjectAccessor::GetCreature(*me, earthenShellGUID))
                                    shell->CastSpell((Unit*)NULL, 103686, false, NULL, NULL, me->GetGUID());
                            }
                            return;
                        case EVENT_RIGHTEOUS_SHEAR:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                                    if (thrall->IsAIEnabled())
                                        thrall->GetAI()->DoAction(ACTION_RIGHTEOUS_SHEAR);

                                me->CastSpell((Unit*)NULL, 103149, false);
                                events.ScheduleEvent(EVENT_RIGHTEOUS_SHEAR, urand(10000, 20000));
                            }
                            return;
                        case EVENT_SMITE:
                            me->CastSpell(me->GetVictim(), 104503, false);
                            events.ScheduleEvent(EVENT_SMITE, urand(3500, 7000));
                            break;
                        case EVENT_ENABLE_TWILIGHT:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                                    if (thrall->IsAIEnabled())
                                        thrall->GetAI()->DoAction(ACTION_TWILIGHT_EPIPHANY);

                                for (uint8 i = 0; i < 55; ++i)
                                    me->SummonCreature(55466, SparkSP[i]);

                                if (Creature* shell = ObjectAccessor::GetCreature(*me, earthenShellGUID))
                                {
                                    shell->RemoveAllAuras();
                                    shell->CastSpell(shell, 104534, false);
                                }

                                me->CastSpell((Unit*)NULL, 110260, false);
                                me->CastSpell(me, 103765, false);
                                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 28739);
                                events.ScheduleEvent(EVENT_TWILIGHT_BLAST, urand(2500, 5000));
                                events.ScheduleEvent(EVENT_TWILIGHT_SHEAR, urand(5000, 10000));
                                events.ScheduleEvent(EVENT_CORRUPTING_TWILIGHT, urand(15000, 30000));
                                events.ScheduleEvent(EVENT_WAVE_OF_TWILIGHT, urand(30000, 60000));
                            }
                            break;
                        case EVENT_CORRUPTING_TWILIGHT:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                                    thrall->m_Events.AddEvent(new DelayEventDoAction(thrall, ACTION_PURIFYING_LIGHT), thrall->m_Events.CalculateTime(3000));

                                me->StopMoving();
                                me->CastSpell(me, 103770, false);
                                me->CastSpell(me, 103771, false);
                                me->CastSpell(me, 103772, false);
                                me->CastSpell(me, 103767, false);
                                events.ScheduleEvent(EVENT_CORRUPTING_TWILIGHT, urand(20000, 40000));
                            }
                            return;
                        case EVENT_WAVE_OF_TWILIGHT:
                            {
                                me->CastSpell(me, 103778, false);
                                events.ScheduleEvent(EVENT_WAVE_OF_TWILIGHT, urand(30000, 60000));
                                sCreatureTextMgr->SendChat(me, WARNING_WAVE_OF_TWILIGHT, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                sCreatureTextMgr->SendChat(me, SAY_WAVE_OF_TWILIGHT, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                                if (Creature* shell = ObjectAccessor::GetCreature(*me, earthenShellGUID))
                                    shell->CastSpell((Unit*)NULL, 103686, false, NULL, NULL, me->GetGUID());
                            }
                            return;
                        case EVENT_TWILIGHT_SHEAR:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                                    if (thrall->IsAIEnabled())
                                        thrall->GetAI()->DoAction(ACTION_RIGHTEOUS_SHEAR);

                                me->CastSpell((Unit*)NULL, 103362, false);
                                events.ScheduleEvent(EVENT_TWILIGHT_SHEAR, urand(10000, 20000));
                            }
                            return;
                        case EVENT_TWILIGHT_BLAST:
                            me->CastSpell(me->GetVictim(), 104504, false);
                            events.ScheduleEvent(EVENT_TWILIGHT_BLAST, urand(3500, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_archbishop_thrall : public CreatureScript
{
    public:
        npc_archbishop_thrall() : CreatureScript("npc_archbishop_thrall") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , reload(false)
            { }

            enum
            {
                SAY_ARCHBISHOP_1    = 1,
                SAY_ARCHBISHOP_2    = 2,
            };

            InstanceScript* instance;
            bool reload;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
                me->setActive(true);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ARCHBISHOP_EVENT && data == ARCHBISHOP_EVENT_DONE)
                {
                    me->RemoveAllAuras();
                    me->DeleteThreatList();
                    me->CombatStop(true);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_THRALL_SAY_ARCHBISHOP_1:
                        sCreatureTextMgr->SendChat(me, SAY_ARCHBISHOP_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_THRALL_SAY_ARCHBISHOP_2:
                        sCreatureTextMgr->SendChat(me, SAY_ARCHBISHOP_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_THRALL_RELOAD:
                        reload = true;
                        break;
                    case ACTION_PURIFYING_LIGHT:
                        me->CastStop();
                        me->CastSpell((Unit*)NULL, 103638, false);
                        break;
                    case ACTION_RIGHTEOUS_SHEAR:
                        me->CastSpell(me, 103551, false);
                        break;
                    case ACTION_TWILIGHT_EPIPHANY:
                        me->CastStop();
                        me->RemoveAura(108437);
                        me->RemoveAura(103551);
                        break;
                }
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (reload && !me->IsInCombat() && who->GetTypeId() == TYPEID_PLAYER && me->GetExactDist2dSq(who) < 25.f && !who->ToPlayer()->IsGameMaster())
                {
                    reload = false;
                    instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_INITIALIZE);
                    instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_ARCHBISHOP);
                }
            }

            void AttackStart(Unit* who)
            {
                me->Attack(who, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, 108437, false);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
            }

            void UpdateAI(uint32 diff) { }
        };
};

const float WavePathCoord[3][3] =
{
    { 3577.955f, 278.8517f, -119.1085f },
    { 3578.621f, 302.1275f, -119.1831f },
    { 3579.201f, 258.0545f, -119.0627f },
};

class npc_archbishop_wave_of_energy : public CreatureScript
{
    public:
        npc_archbishop_wave_of_energy() : CreatureScript("npc_archbishop_wave_of_energy") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_MOVE = 1,
            };

            void IsSummonedBy(Unit* summoner)
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE), me->m_Events.CalculateTime(1500));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_MOVE)
                {
                    uint8 pathId;

                    switch (me->GetUInt32Value(UNIT_CREATED_BY_SPELL))
                    {
                        case 103677:
                        case 103782:
                            pathId = 0;
                            break;
                        case 103680:
                        case 103783:
                            pathId = 1;
                            break;
                        case 103681:
                        case 103784:
                            pathId = 2;
                            break;
                    }

                    float dist = me->GetExactDist(WavePathCoord[pathId][0], WavePathCoord[pathId][1], WavePathCoord[pathId][2]);
                    float speed = dist / 10;
                    me->GetMotionMaster()->MoveSplinePoint(WavePathCoord[pathId][0], WavePathCoord[pathId][1], WavePathCoord[pathId][2], speed, false, true);
                    me->DespawnOrUnsummon(me->GetSplineDuration());
                }
            }
        };
};

class npc_archbishop_twilight_spark : public CreatureScript
{
    public:
        npc_archbishop_twilight_spark() : CreatureScript("npc_archbishop_twilight_spark") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_RANDOM_MOVEMENT   = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SendSetPlayHoverAnim(true);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                me->SendMovementSetSplineAnim(Movement::FlyToGround);
                me->SetPhaseMask(2, true);
                me->SetReactState(REACT_PASSIVE);
                events.ScheduleEvent(EVENT_RANDOM_MOVEMENT, 0);
            }

            void Reset()
            {
                me->CastSpell(me, 103766, false);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_RANDOM_MOVEMENT)
                {
                    float x, y, x_, y_, z_;
                    float dist = frand(5.f, 10.f);
                    float angle = frand(-M_PI, M_PI);
                    me->GetHomePosition().GetPosition(x, y);
                    x_ = x + dist * std::cos(angle);
                    y_ = y + dist * std::sin(angle);
                    z_ = me->GetPositionZ();

                    me->GetMotionMaster()->MoveSplinePoint(x_, y_, z_, 0.f, false, true);
                    events.ScheduleEvent(EVENT_RANDOM_MOVEMENT, me->GetSplineDuration() + urand(500, 2000));
                }
            }
        };
};

const float ThrallWP[42][3]=
{
    { 3939.972f, 289.590f, 12.5640f },
    { 3935.208f, 288.444f, 10.5730f },
    { 3930.730f, 286.735f, 10.2290f },
    { 3927.375f, 284.328f, 10.1390f },
    { 3923.953f, 281.702f, 10.0830f },
    { 3919.658f, 279.974f, 8.76500f },
    { 3916.040f, 279.816f, 7.43700f },
    { 3912.179f, 280.399f, 6.39000f }, // First Faceless ambush

    { 3903.801f, 282.120f, 3.99300f },
    { 3899.260f, 283.064f, 3.59900f },
    { 3896.813f, 283.619f, 2.26900f },
    { 3891.959f, 284.384f, 0.07900f },
    { 3888.229f, 284.987f, -1.5000f },
    { 3881.688f, 285.386f, -4.4480f },
    { 3876.639f, 285.466f, -6.5000f },
    { 3871.847f, 285.352f, -8.2050f },
    { 3865.551f, 285.242f, -10.367f },
    { 3860.512f, 285.406f, -12.249f },
    { 3854.738f, 285.997f, -14.545f },
    { 3849.372f, 286.652f, -16.772f },
    { 3844.618f, 287.118f, -18.814f },
    { 3839.457f, 287.447f, -21.081f },
    { 3835.688f, 287.731f, -22.673f },
    { 3831.554f, 287.471f, -25.413f },
    { 3827.701f, 286.860f, -29.204f },
    { 3823.684f, 285.838f, -32.183f },
    { 3819.253f, 284.401f, -34.940f }, // Second Faceless ambush

    { 3814.877f, 283.938f, -37.211f },
    { 3811.597f, 283.954f, -37.745f },
    { 3805.998f, 284.832f, -39.265f },
    { 3801.326f, 285.870f, -41.966f },
    { 3797.133f, 286.759f, -44.115f },
    { 3792.562f, 287.605f, -46.755f },
    { 3788.101f, 288.381f, -49.305f },
    { 3781.863f, 289.166f, -53.362f },
    { 3776.699f, 289.569f, -56.244f },
    { 3770.658f, 289.855f, -59.601f },
    { 3765.632f, 289.899f, -62.676f },
    { 3761.106f, 290.189f, -65.446f },
    { 3756.359f, 290.772f, -69.381f },
    { 3753.151f, 291.415f, -72.236f }, // Third Faceless ambush

    { 3748.539f, 291.324f, -76.229f }, // Archbishop intro
};

class npc_archbishop_intro_thrall : public CreatureScript
{
    public:
        npc_archbishop_intro_thrall() : CreatureScript("npc_archbishop_intro_thrall") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action) override
        {
            if (action == GOSSIP_ACTION_INFO_DEF + 1)
            {
                if (InstanceScript* instance = player->GetInstanceScript())
                {
                    if (instance->GetData(TYPE_ARCHBISHOP_EVENT) == ARCHBISHOP_EVENT_NOT_STARTED)
                    {
                        instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_START);
                        instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_INITIALIZE);
                    }
                }
            }

            player->CLOSE_GOSSIP_MENU();
            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            enum
            {
                MENU_ID_ARCHBISHOP_INTRO    = 13022,

                OPTION_START_EVENT          = 1,
            };

            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(TYPE_ARCHBISHOP_EVENT) == ARCHBISHOP_EVENT_NOT_STARTED)
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_ARCHBISHOP_INTRO, OPTION_START_EVENT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            player->PrepareQuestMenu(creature->GetGUID());
            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }

        struct creature_script_impl : public SmoothEscortAI
        {
            creature_script_impl(Creature* creature)
                : SmoothEscortAI(creature)
                , instance(creature->GetInstanceScript())
                , allyGUID()
                , reload(false)
            { }

            enum
            {
                EVENT_FACE_TO_HAZE              = 1,
                EVENT_SPAWN_TENTACLE_TRIGGER_1  = 2,
                EVENT_SPAWN_TENTACLE_TRIGGER_2  = 3,
                EVENT_SPAWN_TENTACLE_TRIGGER_3  = 4,
                EVENT_SPAWN_TENTACLE_TRIGGER_4  = 5,
                EVENT_UPDATE_ENTRY              = 6,

                EVENT_HEAL                      = 1,
                EVENT_LAVA_BURST                = 2,
            };

            InstanceScript* instance;
            EventMap commonEvents;
            EventMap events;
            std::array<ObjectGuid, 4> allyGUID;
            bool reload;
            bool passive;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                Reset();
                me->SetReactDistance(20.f);
                me->setActive(true);

                static const float angle[4] = 
                {
                    -M_PI / 2,
                    -M_PI / 4,
                     M_PI / 2,
                     M_PI / 4,
                };

                static const uint32 allyEntry[4]=
                {
                    54663,
                    54664,
                    54665,
                    54666,
                };

                float x, y, z, o;
                me->GetPosition(x, y, z, o);

                uint8 index;

                if (instance->GetData(TYPE_ARCHBISHOP_EVENT) < ARCHBISHOP_EVENT_AMBUSH_1_DONE)
                    index = 0;
                else if (instance->GetData(TYPE_ARCHBISHOP_EVENT) < ARCHBISHOP_EVENT_AMBUSH_2_DONE)
                    index = 1;
                else if (instance->GetData(TYPE_ARCHBISHOP_EVENT) < ARCHBISHOP_EVENT_AMBUSH_3_DONE)
                    index = 2;
                else
                    index = 3;

                for (index; index < 4; ++index)
                {
                    float x_ = x + std::cos(o + angle[index]) * 5.f;
                    float y_ = y + std::sin(o + angle[index]) * 5.f;
                    float z_ = me->GetMap()->GetHeight(x_, y_, z + 10.f);

                    if (Creature* ally = me->SummonCreature(allyEntry[index], x_, y_, z_, o))
                        allyGUID[index] = ally->GetGUID();
                }
            }

            void Reset()
            {
                if (instance->GetData(TYPE_ARCHBISHOP_EVENT) == ARCHBISHOP_EVENT_NOT_STARTED || reload)
                {
                    passive = true;
                    me->CastSpell(me, 102550, false);
                }

                me->CastSpell(me, 102232, false);
                events.Reset();
            }

            void EnterEvadeMode()
            {
                for (uint8 i = 0; i < 4; ++i)
                {
                    if (Creature* ally = ObjectAccessor::GetCreature(*me, allyGUID[i]))
                    {
                        if (ally->IsInCombat())
                        {
                            if (Unit* victim = ally->GetVictim())
                            {
                                AttackStart(victim);
                                return;
                            }
                        }
                    }
                }

                SmoothEscortAI::EnterEvadeMode();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ENCOUNTER_FAIL:
                        {
                            for (uint8 i = 0; i < 4; ++i)
                                if (Creature* ally = ObjectAccessor::GetCreature(*me, allyGUID[i]))
                                    ally->DespawnOrUnsummon();
                        }
                        break;
                    case ACTION_THRALL_RELOAD:
                        reload = true;
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                        break;
                    case ACTION_THRALL_MOVE_TO_TEMPLE:
                        me->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                        commonEvents.ScheduleEvent(EVENT_UPDATE_ENTRY, me->GetSplineDuration() + 250);
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ARCHBISHOP_EVENT)
                {
                    switch (data)
                    {
                        case ARCHBISHOP_EVENT_START:
                            {
                                for (uint8 i = 0; i < 42; ++i)
                                    AddWaypoint(i, ThrallWP[i][0], ThrallWP[i][1], ThrallWP[i][2]);

                                StartEncounter();
                                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                            }
                            break;
                        case ARCHBISHOP_EVENT_AMBUSH_1_DONE:
                            SetEscortPaused(false);
                            break;
                        case ARCHBISHOP_EVENT_AMBUSH_2_DONE:
                            SetEscortPaused(false);
                            break;
                        case ARCHBISHOP_EVENT_AMBUSH_3_DONE:
                            SetEscortPaused(false);
                            break;
                    }
                }
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (type == TYPE_ATTACKER)
                {
                    if (Unit* target = ObjectAccessor::GetUnit(*me, guid))
                    {
                        EngageGroup(target);

                        if (!passive)
                        {
                            me->CombatStart(target, !me->IsInCombat());
                            me->AddThreat(target, 0.0f);
                            target->AddThreat(me, 0.0f);
                        }
                    }
                }
            }

            void EngageGroup(Unit* target)
            {
                for (uint8 i = 0; i < 4; ++i)
                {
                    if (Creature* ally = ObjectAccessor::GetCreature(*me, allyGUID[i]))
                    {
                        if (ally->IsAlive())
                        {
                            ally->CombatStart(target, !ally->IsInCombat());
                            ally->AddThreat(target, 0.0f);
                            target->AddThreat(ally, 0.0f);
                        }
                    }
                }
            }

            void WaypointReached(uint32 point)
            {
                switch (point)
                {
                    case 7:
                        commonEvents.ScheduleEvent(EVENT_SPAWN_TENTACLE_TRIGGER_1, 3500);
                        instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_AMBUSH_1);
                        commonEvents.ScheduleEvent(EVENT_FACE_TO_HAZE, 500);
                        SetEscortPaused(true);
                        break;
                    case 26:
                        commonEvents.ScheduleEvent(EVENT_SPAWN_TENTACLE_TRIGGER_2, 3500);
                        instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_AMBUSH_2);
                        commonEvents.ScheduleEvent(EVENT_FACE_TO_HAZE, 500);
                        SetEscortPaused(true);
                        break;
                    case 40:
                        commonEvents.ScheduleEvent(EVENT_SPAWN_TENTACLE_TRIGGER_3, 3500);
                        instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_AMBUSH_3);
                        commonEvents.ScheduleEvent(EVENT_FACE_TO_HAZE, 500);
                        SetEscortPaused(true);
                        break;
                    case 41:
                        {
                            commonEvents.ScheduleEvent(EVENT_SPAWN_TENTACLE_TRIGGER_4, 0);
                            SetEscortPaused(true);

                            if (Creature* archbishop = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ARCHBISHOP_BENEDICTUS)))
                                if (archbishop->IsAIEnabled())
                                    archbishop->AI()->DoAction(ACTION_INTRO);
                        }
                        break;
                }
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (!passive)
                    SmoothEscortAI::MoveInLineOfSight(who);

                if (reload && !me->IsInCombat() && who->GetTypeId() == TYPEID_PLAYER && me->GetExactDist2dSq(who) < 25.f && !who->ToPlayer()->IsGameMaster())
                {
                    reload = false;

                    switch (instance->GetData(TYPE_ARCHBISHOP_EVENT))
                    {
                        case ARCHBISHOP_EVENT_AMBUSH_1_DONE:
                            {
                                for (uint8 i = 8; i < 42; ++i)
                                    AddWaypoint(i, ThrallWP[i][0], ThrallWP[i][1], ThrallWP[i][2]);

                                instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_INITIALIZE);
                                StartEncounter();
                            }
                            break;
                        case ARCHBISHOP_EVENT_AMBUSH_2_DONE:
                            {
                                for (uint8 i = 27; i < 42; ++i)
                                    AddWaypoint(i, ThrallWP[i][0], ThrallWP[i][1], ThrallWP[i][2]);

                                instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_INITIALIZE);
                                StartEncounter();
                            }
                            break;
                        case ARCHBISHOP_EVENT_AMBUSH_3_DONE:
                            {
                                for (uint8 i = 41; i < 42; ++i)
                                    AddWaypoint(i, ThrallWP[i][0], ThrallWP[i][1], ThrallWP[i][2]);

                                me->RemoveAura(102550);
                                Start(true);
                            }
                            break;
                    }
                }
            }

            void StartEncounter()
            {
                me->RemoveAura(102550);
                passive = false;
                Start(true);
            }

            void StartMoveTo(float x, float y, float z)
            {
                static const float angle[4] =
                {
                     M_PI / 4,
                     M_PI / 2,
                    -M_PI / 4,
                    -M_PI / 2,
                };

                float pathangle = atan2(me->GetPositionY() - y, me->GetPositionX() - x);

                for (uint8 i = 0; i < 4; ++i)
                {
                    if (Creature* ally = ObjectAccessor::GetCreature(*me, allyGUID[i]))
                    {
                        if (!ally->IsAlive() || ally->GetVictim() || !ally->CanFreeMove() || ally->HasUnitState(UNIT_STATE_CASTING))
                            continue;

                        float x_ = x + std::cos(angle[i] + pathangle) * 5.f;
                        float y_ = y + std::sin(angle[i] + pathangle) * 5.f;
                        float z_ = ally->GetMap()->GetHeight(x_, y_, z + 10.f);

                        Trinity::NormalizeMapCoord(x_);
                        Trinity::NormalizeMapCoord(y_);

                        ally->UpdateGroundPositionZ(x_, y_, z_);

                        // ally current position
                        Movement::Location real_position(ally->GetPositionX(), ally->GetPositionY(), ally->GetPositionZMinusOffset(), ally->GetOrientation());

                        // current position may differ if ally is moving
                        if (!ally->movespline->Finalized())
                            real_position = ally->movespline->ComputePosition();

                        //float _dist = ally->GetExactDist(dx, dy, dz);
                        float dx = real_position.x - x_;
                        float dy = real_position.y - y_;
                        float dz = real_position.z - z_;

                        float _dist = sqrt(dx * dx + dy * dy + dz * dz);
                        float _time = me->GetSplineDuration();
                        float velocity = _dist / _time * IN_MILLISECONDS;

                        if (velocity > 0.1f)
                        {
                            if (velocity > 10.f)
                                velocity = 10.f;

                            PathGenerator i_path(ally);
                            i_path.CalculatePath(x_, y_, z_);
                            Movement::MoveSplineInit init(ally);
                            init.MovebyPath(i_path.GetPath());
                            init.SetVelocity(velocity);
                            init.Launch();
                        }

                        ally->SetHomePosition(x_, y_, z_, M_PI + pathangle);
                    }
                }
            }

            void EnterCombat(Unit* who)
            {
                events.ScheduleEvent(EVENT_HEAL, 1000);
                events.ScheduleEvent(EVENT_LAVA_BURST, urand(1500, 3000));
            }

            void JustDied(Unit* killer)
            {
                for (uint8 i = 0; i < 4; ++i)
                    if (Creature* ally = ObjectAccessor::GetCreature(*me, allyGUID[i]))
                        ally->DespawnOrUnsummon();

                instance->SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_FAIL);
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                SmoothEscortAI::UpdateAI(diff);

                commonEvents.Update(diff);

                if (me->IsInEvadeMode())
                    return;

                if (uint32 eventId = commonEvents.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FACE_TO_HAZE:
                            {
                                if (Creature* haze = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_DARK_HAZE)))
                                {
                                    me->SetFacingTo(me->GetAngle(haze));

                                    for (uint8 i = 0; i < 4; ++i)
                                        if (Creature* ally = ObjectAccessor::GetCreature(*me, allyGUID[i]))
                                            if (ally->IsAlive())
                                                ally->SetFacingTo(ally->GetAngle(haze));
                                }
                            }
                            break;
                        case EVENT_SPAWN_TENTACLE_TRIGGER_1:
                            {
                                if (Creature* ally = ObjectAccessor::GetCreature(*me, allyGUID[0]))
                                {
                                    allyGUID[0].Clear();
                                    me->CastSpell(ally, 102360, false);
                                }
                            }
                            break;
                        case EVENT_SPAWN_TENTACLE_TRIGGER_2:
                            {
                                if (Creature* ally = ObjectAccessor::GetCreature(*me, allyGUID[1]))
                                {
                                    allyGUID[1].Clear();
                                    me->CastSpell(ally, 102360, false);
                                }
                            }
                            break;
                        case EVENT_SPAWN_TENTACLE_TRIGGER_3:
                            {
                                if (Creature* ally = ObjectAccessor::GetCreature(*me, allyGUID[2]))
                                {
                                    allyGUID[2].Clear();
                                    me->CastSpell(ally, 102360, false);
                                }
                            }
                            break;
                        case EVENT_SPAWN_TENTACLE_TRIGGER_4:
                            {
                                if (Creature* ally = ObjectAccessor::GetCreature(*me, allyGUID[3]))
                                {
                                    allyGUID[3].Clear();
                                    me->CastSpell(ally, 102360, false);
                                }
                            }
                            break;
                        case EVENT_UPDATE_ENTRY:
                            me->SetFacingTo(3.316f);
                            me->UpdateEntry(54971);
                            me->SetOriginalEntry(54971);
                            me->AddAIState(AI_STATE_NEED_RELOAD);
                            break;
                    }
                }

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HEAL:
                            {
                                if (me->GetHealthPct() < 20.f)
                                    me->CastSpell(me, 17683, false);

                                events.ScheduleEvent(EVENT_HEAL, 1000);
                            }
                            break;
                        case EVENT_LAVA_BURST:
                            me->CastSpell(me->GetVictim(), 107980, false);
                            events.ScheduleEvent(EVENT_LAVA_BURST, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

struct thrall_ally_ai : public ScriptedAI
{
    thrall_ally_ai(Creature* creature)
        : ScriptedAI(creature)
        , instance(creature->GetInstanceScript())
    { }

    enum
    {
        ACTION_DIE  = 1,
    };

    InstanceScript* instance;

    void InitializeAI()
    {
        ASSERT(instance);
        ASSERT(me->IsSummon());
        me->SetReactDistance(20.f);
        me->setActive(true);
        Reset();
    }

    void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
    {
        if (!apply)
        {
            me->CastSpell((Unit*)NULL, 102336, false);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DIE), me->m_Events.CalculateTime(me->GetSplineDuration()));
        }
        else
        {
            me->DeleteThreatList();
            me->CombatStop(true);
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        }
    }

    void DoAction(int32 action)
    {
        if (action == ACTION_DIE)
        {
            me->Kill(me);
            me->DespawnOrUnsummon(15000);
        }
    }

    void AttackStart(Unit* target)
    {
        if (target->IsAlive() && !target->HasUnitState(UNIT_STATE_DIED) &&
            me->canCreatureAttack(target) && me->IsValidAttackTarget(target))
            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                if (summoner->GetExactDistSq(target) < 400.f || summoner->getThreatManager().getOnlineContainer().getReferenceByTarget(target))
                    ScriptedAI::AttackStart(target);
    }

    Unit* SelectVictim()
    {
        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
        {
            ThreatContainer::StorageType const &threatlist = me->getThreatManager().getThreatList();

            for (auto itr = threatlist.cbegin(); itr != threatlist.cend(); ++itr)
            {
                Unit* target = target = (*itr)->getTarget();

                if (target->IsAlive() && !target->HasUnitState(UNIT_STATE_DIED) &&
                    me->canCreatureAttack(target) && me->IsValidAttackTarget(target) &&
                    (summoner->GetExactDistSq(target) < 400.f || summoner->getThreatManager().getOnlineContainer().getReferenceByTarget(target)))
                    return target;
            }
        }

        return NULL;
    }

    bool UpdateVictim()
    {
        if (!me->IsInCombat() || me->IsInEvadeMode())
            return false;

        if (me->GetReactState() == REACT_PASSIVE)
            return UpdatePlayerVictim();

        Unit* target = SelectVictim();

        if (!target)
        {
            EnterEvadeMode();
            return false;
        }

        AttackStart(target);
        return true;
    }

    void UpdateAI(uint32 diff)
    {
        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }
};

class npc_archbishop_intro_tawn_winterbluff : public CreatureScript
{
    public:
        npc_archbishop_intro_tawn_winterbluff() : CreatureScript("npc_archbishop_intro_tawn_winterbluff") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public thrall_ally_ai
        {
            creature_script_impl(Creature* creature) : thrall_ally_ai(creature) { }

            enum
            {
                EVENT_LIGHTNING_BOLT            = 1,
                EVENT_LAVA_BURST                = 2,
                EVENT_THUNDERSTORM              = 3,
                EVENT_WATER_SHIELD              = 4,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
                me->CastSpell(me, 107773, true);

                if (!me->HasAura(79949))
                    me->CastSpell(me, 79949, true);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 0);
                events.ScheduleEvent(EVENT_WATER_SHIELD, urand(2500, 5000));
                events.ScheduleEvent(EVENT_LAVA_BURST, urand(3500, 7000));
                events.ScheduleEvent(EVENT_THUNDERSTORM, urand(15000, 20000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING | UNIT_STATE_STUNNED))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_LIGHTNING_BOLT:
                            me->CastSpell(me->GetVictim(), 79884, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(3500, 7000));
                            break;
                        case EVENT_WATER_SHIELD:
                            {
                                if (!me->HasAura(79949))
                                    me->CastSpell(me, 79949, true);

                                events.ScheduleEvent(EVENT_WATER_SHIELD, 10000);
                            }
                            break;
                        case EVENT_LAVA_BURST:
                            me->CastSpell(me->GetVictim(), 79886, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(5000, 10000));
                            break;
                        case EVENT_THUNDERSTORM:
                            me->CastSpell((Unit*)NULL, 79797, false);
                            events.ScheduleEvent(EVENT_THUNDERSTORM, urand(20000, 40000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_archbishop_intro_earthen_ring_creature : public CreatureScript
{
    public:
        npc_archbishop_intro_earthen_ring_creature() : CreatureScript("npc_archbishop_intro_earthen_ring_creature") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new thrall_ally_ai(creature);
        }
};

class npc_archbishop_intro_dark_haze : public CreatureScript
{
    public:
        npc_archbishop_intro_dark_haze() : CreatureScript("npc_archbishop_intro_dark_haze") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SAY_SPAWN       = 1,

                ACTION_DESPAWN  = 1,
            };

            void Reset()
            {
                me->CastSpell(me, 102254, false);
                me->CastSpell(me, 102255, false);
                me->CastSpell(me, 102287, false);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_FACELESS_AMBUSH:
                        sCreatureTextMgr->SendChat(me, SAY_SPAWN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->RemoveAura(102255);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESPAWN), me->m_Events.CalculateTime(2000));
                        break;
                    case ACTION_DESPAWN:
                        me->RemoveAllAuras();
                        me->DespawnOrUnsummon(2000);
                        break;
                }
            }
        };
};

class npc_archbishop_intro_shadow_borer : public CreatureScript
{
    public:
        npc_archbishop_intro_shadow_borer() : CreatureScript("npc_archbishop_intro_shadow_borer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_SHADOW_BORE   = 1,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                SetImmuneToPullPushEffects(true);
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            }

            void Reset()
            {
                events.Reset();
                me->CastSpell(me, 102231, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FACELESS_AMBUSH)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    me->SetInCombatWithZone();
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                    if (thrall->IsAIEnabled())
                        thrall->GetAI()->SetGUID(me->GetGUID(), TYPE_ATTACKER);

                events.ScheduleEvent(EVENT_SHADOW_BORE, 0);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                instance->SetData(TYPE_ARCHBISHOP_FACELESS, DONE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (events.ExecuteEvent() == EVENT_SHADOW_BORE)
                {
                    me->CastSpell((Unit*)NULL, 102997, false);
                    events.ScheduleEvent(EVENT_SHADOW_BORE, 250);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_archbishop_intro_faceless_brute : public CreatureScript
{
    public:
        npc_archbishop_intro_faceless_brute() : CreatureScript("npc_archbishop_intro_faceless_brute") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_SQUEEZE_LIFELESS  = 1,
                EVENT_TENTACLE_SMASH    = 2,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            }

            void Reset()
            {
                events.Reset();
                me->CastSpell(me, 102231, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FACELESS_AMBUSH)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    me->SetInCombatWithZone();
                }
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                {
                    me->CastStop();
                    events.ScheduleEvent(EVENT_SQUEEZE_LIFELESS, urand(15000, 30000));
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                    if (thrall->IsAIEnabled())
                        thrall->GetAI()->SetGUID(me->GetGUID(), TYPE_ATTACKER);

                events.ScheduleEvent(EVENT_TENTACLE_SMASH, urand(2500, 5000));
                events.ScheduleEvent(EVENT_SQUEEZE_LIFELESS, urand(5000, 10000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                instance->SetData(TYPE_ARCHBISHOP_FACELESS, DONE);
            }

            void UpdateAI(uint32 diff)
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
                        case EVENT_TENTACLE_SMASH:
                            me->CastSpell(me->GetVictim(), 102848, false);
                            events.ScheduleEvent(EVENT_TENTACLE_SMASH, urand(3500, 7000));
                            break;
                        case EVENT_SQUEEZE_LIFELESS:
                            {
                                if (Unit* victim = me->GetVictim())
                                {
                                    if (victim->GetTypeId() == TYPEID_PLAYER)
                                    {
                                        victim->CastSpell(me, 102860, false);
                                        me->CastSpell(victim, 102861, false);
                                    }
                                }
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_archbishop_intro_faceless_shadow_weaver : public CreatureScript
{
    public:
        npc_archbishop_intro_faceless_shadow_weaver() : CreatureScript("npc_archbishop_intro_faceless_shadow_weaver") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_SHADOW_VOLLEY     = 1,
                EVENT_SEEKING_SHADOWS   = 2,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            }

            void Reset()
            {
                events.Reset();
                me->CastSpell(me, 102231, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FACELESS_AMBUSH)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    me->SetInCombatWithZone();
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                    if (thrall->IsAIEnabled())
                        thrall->GetAI()->SetGUID(me->GetGUID(), TYPE_ATTACKER);

                events.ScheduleEvent(EVENT_SHADOW_VOLLEY, urand(2500, 5000));
                events.ScheduleEvent(EVENT_SEEKING_SHADOWS, urand(5000, 10000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                instance->SetData(TYPE_ARCHBISHOP_FACELESS, DONE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHADOW_VOLLEY:
                            me->CastSpell((Unit*)NULL, 102992, false);
                            events.ScheduleEvent(EVENT_SHADOW_VOLLEY, urand(5000, 10000));
                            break;
                        case EVENT_SEEKING_SHADOWS:
                            me->CastSpell((Unit*)NULL, 102983, false);
                            events.ScheduleEvent(EVENT_SHADOW_VOLLEY, urand(3500, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_archbishop_intro_blood_stalker : public CreatureScript
{
    public:
        npc_archbishop_intro_blood_stalker() : CreatureScript("npc_archbishop_intro_blood_stalker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , bloodType(0)
            { }

            uint8 bloodType;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->setActive(true);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_SUMMON_BLOOD)
                    bloodType = BLOOD_TYPE_TARGET_DISABLED;
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_SUMMONED_TRASH_ID)
                {
                    bloodType = data;

                    if (bloodType == BLOOD_TYPE_SPAWNER)
                        me->m_Events.AddEvent(new DelayEventCastSpell(me, 102213, me->GetGUID()), me->m_Events.CalculateTime(urand(1000, 10000)));
                }
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_SUMMONED_TRASH_ID)
                    return bloodType;

                return 0;
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                if (summoned->GetEntry() == 54646)
                    bloodType = BLOOD_TYPE_TARGET;
            }
        };
};

class npc_archbishop_intro_blood : public CreatureScript
{
    public:
        npc_archbishop_intro_blood() : CreatureScript("npc_archbishop_intro_blood") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->setActive(true);
                JustReachedHome();
            }

            void JustReachedHome()
            {
                me->GetMotionMaster()->MoveRandom(10.f);
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                    if (thrall->IsAIEnabled())
                        thrall->GetAI()->SetGUID(me->GetGUID(), TYPE_ATTACKER);
            }

            void JustDied(Unit* /*killer*/)
            {
                me->DespawnOrUnsummon(10000);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_archbishop_intro_flailing_tentacle : public CreatureScript
{
    public:
        npc_archbishop_intro_flailing_tentacle() : CreatureScript("npc_archbishop_intro_flailing_tentacle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                ACTION_GRAB_SUMMONER    = 1,
                ACTION_THROW            = 2,
                ACTION_KILL_PASSENGER   = 3,
            };

            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void IsSummonedBy(Unit* summoner)
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_GRAB_SUMMONER), me->m_Events.CalculateTime(1500));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_GRAB_SUMMONER:
                        {
                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            {
                                me->CastSpell(summoner, 102302, false);
                                me->SetFacingToObject(summoner);
                            }

                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                                if (thrall->IsAIEnabled())
                                    thrall->GetAI()->SetGUID(me->GetGUID(), TYPE_ATTACKER);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THROW), me->m_Events.CalculateTime(13000));
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_KILL_PASSENGER), me->m_Events.CalculateTime(14000));
                        }
                        break;
                    case ACTION_THROW:
                        me->CastSpell(me, 83371, false);
                        break;
                    case ACTION_KILL_PASSENGER:
                        me->CastSpell(me, 50630, false);
                        break;
                }
            }
        };
};

class spell_archbishop_intro_summon_blood_selector : public SpellScriptLoader
{
    public:
        spell_archbishop_intro_summon_blood_selector() : SpellScriptLoader("spell_archbishop_intro_summon_blood_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class TypeFilter
            {
                public:
                    TypeFilter() { }

                    bool operator()(WorldObject* object)
                    {
                        if (Unit* target = object->ToUnit())
                            if (target->IsAIEnabled())
                                return target->GetAI()->GetData(TYPE_SUMMONED_TRASH_ID) != BLOOD_TYPE_TARGET;

                        return true;
                    }
            };

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(TypeFilter());

                if (targets.size() > 1)
                    Trinity::Containers::RandomResizeList(targets, 1);
                else if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true, NULL, NULL, target->GetGUID());

                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_SUMMON_BLOOD);
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_intro_earthen_ring_instakill_proc : public SpellScriptLoader
{
    public:
        spell_archbishop_intro_earthen_ring_instakill_proc() : SpellScriptLoader("spell_archbishop_intro_earthen_ring_instakill_proc") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool CheckProc(ProcEventInfo &eventInfo)
            {
                if (Unit* target = eventInfo.GetActionTarget())
                    if (target->GetEntry() == 54646)
                        return true;

                return false;
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(aura_script_impl::CheckProc);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_archbishop_intro_corrupted_bite_proc : public SpellScriptLoader
{
    public:
        spell_archbishop_intro_corrupted_bite_proc() : SpellScriptLoader("spell_archbishop_intro_corrupted_bite_proc") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool CheckProc(ProcEventInfo &eventInfo)
            {
                if (Unit* target = eventInfo.GetActionTarget())
                    return target->GetEntry() == 54634;

                return false;
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(aura_script_impl::CheckProc);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_archbishop_intro_tentacle_script : public SpellScriptLoader
{
    public:
        spell_archbishop_intro_tentacle_script() : SpellScriptLoader("spell_archbishop_intro_tentacle_script") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell(caster, 102322, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_intro_earthen_ring_exit : public SpellScriptLoader
{
    public:
        spell_archbishop_intro_earthen_ring_exit() : SpellScriptLoader("spell_archbishop_intro_earthen_ring_exit") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class ExitFilter
            {
                public:
                    ExitFilter(Unit* caster)
                        : m_caster(caster)
                    { }

                    bool operator()(WorldObject* object)
                    {
                        return m_caster->GetExactDistSq(object) < 400.f || m_caster->GetExactDistSq(object) > 900.f;
                    }

                private:
                    Unit* m_caster;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (!targets.empty())
                {
                    WorldObject* tempTarget = targets.front();

                    if (Unit* caster = GetCaster())
                        targets.remove_if(ExitFilter(caster));

                    if (targets.size() > 1)
                        Trinity::Containers::RandomResizeList(targets, 1);
                    else if (targets.empty())
                        targets.push_back(tempTarget);
                }
                else
                    FinishCast(SPELL_FAILED_DONT_REPORT);
            }

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true, NULL, NULL, target->GetGUID());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_intro_dummy_selector : public SpellScriptLoader
{
    public:
        spell_archbishop_intro_dummy_selector() : SpellScriptLoader("spell_archbishop_intro_dummy_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_intro_seeking_shadows : public SpellScriptLoader
{
    public:
        spell_archbishop_intro_seeking_shadows() : SpellScriptLoader("spell_archbishop_intro_seeking_shadows") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (targets.size() > 1)
                    Trinity::Containers::RandomResizeList(targets, 1);

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_earthen_shell_selector : public SpellScriptLoader
{
    public:
        spell_archbishop_earthen_shell_selector() : SpellScriptLoader("spell_archbishop_earthen_shell_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class ShellFilter
            {
                public:
                    ShellFilter() { }

                    bool operator()(WorldObject* object)
                    {
                        return object->GetPositionZ() > -116.5f;
                    }
            };

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(ShellFilter());
                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_purifying_light_or_corrupting_twilight_selector : public SpellScriptLoader
{
    public:
        spell_archbishop_purifying_light_or_corrupting_twilight_selector() : SpellScriptLoader("spell_archbishop_purifying_light_or_corrupting_twilight_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class PlayerFilter
            {
                public:
                    PlayerFilter() { }

                    bool operator()(WorldObject* object)
                    {
                        return object->GetTypeId() != TYPEID_PLAYER;
                    }
            };

            WorldObjectList players;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (!targets.empty())
                    targets.remove_if(PlayerFilter());

                if (targets.size() > 3)
                    Trinity::Containers::RandomResizeList(targets, 3);

                players.swap(targets);
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                if (players.size() > 0)
                {
                    Unit* caster = GetCaster();
                    auto player = players.begin();
                    auto target = targets.begin();

                    while (target != targets.end())
                    {
                        if (Unit* unit = (*target)->ToUnit())
                        {
                            unit->setVehicleEjectPos(unit);
                            unit->ExitVehicle();
                            unit->CastSpell((*player)->ToUnit(), 103648, false, NULL, NULL, caster ? caster->GetGUID() : ObjectGuid::Empty);
                        }

                        ++target;
                        ++player;

                        if (player == players.end())
                            player = players.begin();
                    }
                }
                else
                {
                    for (auto itr = targets.begin(); itr != targets.end(); ++itr)
                        if (Creature* creature = (*itr)->ToCreature())
                            creature->DespawnOrUnsummon();
                }

                FinishCast(SPELL_FAILED_DONT_REPORT);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_purifying_blast_or_twilight_bolt : public SpellScriptLoader
{
    public:
        spell_archbishop_purifying_blast_or_twilight_bolt() : SpellScriptLoader("spell_archbishop_purifying_blast_or_twilight_bolt") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void HandleAfterCast()
            {
                if (Unit* caster = GetCaster())
                    caster->RemoveAllAuras();
            }

            void Register()
            {
                AfterCast += SpellCastFn(spell_script_impl::HandleAfterCast);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_wave_of_virtue_trigger : public SpellScriptLoader
{
    public:
        spell_archbishop_wave_of_virtue_trigger() : SpellScriptLoader("spell_archbishop_wave_of_virtue_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();

                static const uint32 spellEtntry[3] =
                {
                    103677,
                    103680,
                    103681,
                };

                if (Unit* caster = GetCaster())
                    caster->CastSpell((Unit*)NULL, spellEtntry[urand(0, 2)], false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_wave_of_twilight_trigger : public SpellScriptLoader
{
    public:
        spell_archbishop_wave_of_twilight_trigger() : SpellScriptLoader("spell_archbishop_wave_of_twilight_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                static const uint32 spellEtntry[3] =
                {
                    103782,
                    103783,
                    103784,
                };

                if (Unit* caster = GetCaster())
                    caster->CastSpell((Unit*)NULL, spellEtntry[urand(0, 3)], false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_wave_of_energy_damage : public SpellScriptLoader
{
    public:
        spell_archbishop_wave_of_energy_damage() : SpellScriptLoader("spell_archbishop_wave_of_energy_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class WaveFilter
            {
                public:
                    WaveFilter(Unit* caster)
                        : m_caster(caster)
                    { }

                    bool operator()(WorldObject* object)
                    {
                        float angle = m_caster->GetAngle(object);
                        float hypotenuse = m_caster->GetExactDist2d(object);
                        float cathetus = abs(hypotenuse * cos(angle));
                        return cathetus > 3.5f;
                    }

                private:
                    Unit* m_caster;
            };

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(WaveFilter(caster));

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_thrall_dummy_trigger : public SpellScriptLoader
{
    public:
        spell_archbishop_thrall_dummy_trigger() : SpellScriptLoader("spell_archbishop_thrall_dummy_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && !caster->HasUnitState(UNIT_STATE_CASTING) && target)
                {
                    caster->SetFacingToObject(target);
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_cleanse_spirit : public SpellScriptLoader
{
    public:
        spell_archbishop_cleanse_spirit() : SpellScriptLoader("spell_archbishop_cleanse_spirit") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            enum
            {
                CLEANSE_SPIRIT_EMOTE    = 1,
            };

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target && caster->GetTypeId() == TYPEID_UNIT)
                    sCreatureTextMgr->SendChat(caster->ToCreature(), CLEANSE_SPIRIT_EMOTE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_archbishop_achievement_reset : public SpellScriptLoader
{
    public:
        spell_archbishop_achievement_reset() : SpellScriptLoader("spell_archbishop_achievement_reset") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Player* player = GetHitPlayer())
                {
                    player->ResetAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_KILL_CREATURE, ACHIEVEMENT_CRITERIA_CONDITION_NO_SPELL_HIT, GetSpellInfo()->Id);
                    player->SaveToDB();
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_archbishop_benedictus()
{
    new boss_archbishop_benedictus();
    new npc_archbishop_thrall();
    new npc_archbishop_wave_of_energy();
    new npc_archbishop_twilight_spark();
    new npc_archbishop_intro_thrall();
    new npc_archbishop_intro_tawn_winterbluff();
    new npc_archbishop_intro_earthen_ring_creature();
    new npc_archbishop_intro_dark_haze();
    new npc_archbishop_intro_shadow_borer();
    new npc_archbishop_intro_faceless_brute();
    new npc_archbishop_intro_faceless_shadow_weaver();
    new npc_archbishop_intro_blood_stalker();
    new npc_archbishop_intro_blood();
    new npc_archbishop_intro_flailing_tentacle();

    new spell_archbishop_intro_summon_blood_selector();
    new spell_archbishop_intro_earthen_ring_instakill_proc();
    new spell_archbishop_intro_corrupted_bite_proc();
    new spell_archbishop_intro_tentacle_script();
    new spell_archbishop_intro_earthen_ring_exit();
    new spell_archbishop_intro_dummy_selector();
    new spell_archbishop_intro_seeking_shadows();
    new spell_archbishop_earthen_shell_selector();
    new spell_archbishop_purifying_light_or_corrupting_twilight_selector();
    new spell_archbishop_purifying_blast_or_twilight_bolt();
    new spell_archbishop_wave_of_virtue_trigger();
    new spell_archbishop_wave_of_twilight_trigger();
    new spell_archbishop_wave_of_energy_damage();
    new spell_archbishop_thrall_dummy_trigger();
    new spell_archbishop_cleanse_spirit();
    new spell_archbishop_achievement_reset();
}
