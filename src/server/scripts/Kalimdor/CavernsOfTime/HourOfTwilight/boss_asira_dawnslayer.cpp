#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "CreatureTextMgr.h"
#include "hour_of_twilight.h"
#include "ScriptedSmoothEscortAI.h"

enum
{
    ACTION_DRAKE_REVIVED    = -1,
    ACTION_THRALL_RIDE      = -2,
};

class boss_asira_dawnslayer : public CreatureScript
{
    public:
        boss_asira_dawnslayer() : CreatureScript("boss_asira_dawnslayer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_ASIRA_DAWNSLAYER) { }

            enum
            {
                ACTION_MUTILATE_VISUAL      = 1,
                ACTION_SAY_LIZARD           = 2,
                ACTION_SAY_PRE_FIGHT        = 3,
                ACTION_ENGAGE               = 4,
                ACTION_LOOK_AT_THRALL       = 5,

                EVENT_MARK_OF_SILENCE       = 1,
                EVENT_CHOKING_SMOKE_BOMB    = 2,

                SAY_LIZARD                  = 1,
                SAY_PRE_FIGHT               = 2,
                SAY_ENGAGE                  = 3,

                ASIRA_MULTILATE_EVENT_ID    = 1000000,
            };

            bool bladeBarrier;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                _Reset();
                bladeBarrier = false;
                instance->DoRemoveAurasDueToSpellOnPlayers(102726);
            }

            void EnterEvadeMode()
            {
                instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_FAIL);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ENCOUNTER_FAIL:
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                        break;
                    case ACTION_SAY_LIZARD:
                        sCreatureTextMgr->SendChat(me, SAY_LIZARD, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_MUTILATE_VISUAL:
                        me->CastSpell((Unit*)NULL, 103655, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MUTILATE_VISUAL), me->m_Events.CalculateTime(1000), true, ASIRA_MULTILATE_EVENT_ID);
                        break;
                    case ACTION_LOOK_AT_THRALL:
                        {
                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                                me->SetFacingToObject(thrall);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_PRE_FIGHT), me->m_Events.CalculateTime(1000));
                        }
                        break;
                    case ACTION_SAY_PRE_FIGHT:
                        sCreatureTextMgr->SendChat(me, SAY_PRE_FIGHT, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENGAGE), me->m_Events.CalculateTime(12000));
                        break;
                    case ACTION_ENGAGE:
                        {
                            instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_ASIRA);
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->SetInCombatWithZone();
                            me->CastSpell((Unit*)NULL, 110289, false);
                            sCreatureTextMgr->SendChat(me, SAY_ENGAGE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_MARK_OF_SILENCE, urand(3500, 7000));
                            events.ScheduleEvent(EVENT_CHOKING_SMOKE_BOMB, urand(7000, 14000));

                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                            {
                                thrall->CombatStart(me, true);
                                thrall->AddThreat(me, 0.f);
                                me->AddThreat(thrall, 0.f);
                            }
                        }
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ASIRA_EVENT && data == ASIRA_EVENT_DRAKE_NEAR_ASIRA)
                {
                    me->CastSpell((Unit*)NULL, 103646, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_LIZARD), me->m_Events.CalculateTime(1000));
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MUTILATE_VISUAL), me->m_Events.CalculateTime(1000), true, ASIRA_MULTILATE_EVENT_ID);
                }
            }

            void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->m_Events.DeleteEventId(ASIRA_MULTILATE_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_LOOK_AT_THRALL), me->m_Events.CalculateTime(2000));
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!bladeBarrier && me->HealthBelowPctDamaged(30, damage))
                {
                    bladeBarrier = true;
                    me->CastSpell(me, 103419, false);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_DONE);
                instance->DoRemoveAurasDueToSpellOnPlayers(102726);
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
                        case EVENT_MARK_OF_SILENCE:
                            me->CastSpell((Unit*)NULL, 102726, false);
                            events.ScheduleEvent(EVENT_MARK_OF_SILENCE, urand(7000, 14000));
                            break;
                        case EVENT_CHOKING_SMOKE_BOMB:
                            me->CastSpell(me, 103558, false);
                            events.ScheduleEvent(EVENT_CHOKING_SMOKE_BOMB, urand(24000, 28000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

const float ThrallWP[50][3]=
{
    { 4405.803f, 455.960f, 36.359f },
    { 4404.119f, 450.135f, 33.634f },
    { 4401.387f, 443.313f, 29.623f },
    { 4397.672f, 435.481f, 24.660f },
    { 4393.911f, 430.874f, 21.113f },
    { 4390.334f, 426.565f, 17.701f },
    { 4386.812f, 422.516f, 14.416f },
    { 4380.531f, 417.194f, 9.8220f },
    { 4374.545f, 412.947f, 5.7930f },
    { 4369.213f, 409.598f, 2.1230f },
    { 4364.147f, 407.219f, -1.038f },
    { 4359.469f, 405.405f, -3.350f },
    { 4352.539f, 403.355f, -5.578f },
    { 4345.844f, 402.456f, -7.007f },
    { 4338.869f, 401.973f, -8.083f },
    { 4332.463f, 402.269f, -8.083f },
    { 4326.622f, 404.305f, -8.083f }, // First ambush

    { 4328.513f, 410.680f, -8.083f },
    { 4332.131f, 415.552f, -8.083f },
    { 4336.066f, 421.350f, -8.099f },
    { 4339.438f, 426.805f, -7.987f },
    { 4341.933f, 432.823f, -7.656f },
    { 4343.733f, 440.416f, -7.707f },
    { 4343.732f, 447.060f, -7.782f },
    { 4343.143f, 453.905f, -7.869f },
    { 4341.954f, 460.444f, -7.897f },
    { 4340.485f, 467.402f, -7.837f },
    { 4338.836f, 473.602f, -7.906f },
    { 4334.555f, 481.715f, -8.564f },
    { 4329.117f, 489.691f, -9.057f }, // Second ambush

    { 4325.186f, 497.279f, -8.895f },
    { 4322.690f, 504.934f, -8.829f },
    { 4321.169f, 512.484f, -9.330f },
    { 4320.111f, 521.162f, -9.258f },
    { 4319.141f, 529.854f, -9.038f },
    { 4319.076f, 537.778f, -8.623f }, // Third ambush

    { 4316.596f, 546.548f, -8.215f },
    { 4312.991f, 555.320f, -8.310f },
    { 4308.313f, 560.020f, -8.027f },
    { 4303.250f, 562.137f, -7.775f },
    { 4296.353f, 564.624f, -7.500f },
    { 4288.311f, 566.594f, -7.157f },
    { 4280.906f, 567.532f, -6.806f }, // Fourth ambush & Boss

    { 4282.441f, 572.548f, -6.572f },
    { 4284.852f, 577.952f, -6.395f },
    { 4287.059f, 583.020f, -6.366f },
    { 4288.773f, 587.613f, -6.427f },
    { 4288.031f, 592.939f, -6.707f },
    { 4286.792f, 597.161f, -6.909f },
    { 4286.521f, 599.859f, -6.899f },
};

class npc_asira_thrall : public CreatureScript
{
    public:
        npc_asira_thrall() : CreatureScript("npc_asira_thrall") { }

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
                    if (instance->GetData(TYPE_ASIRA_EVENT) == ASIRA_EVENT_NOT_STARTED)
                    {
                        instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_START);
                        instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_INITIALIZE);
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
                MENU_ID_ASIRA_INTRO = 13063,

                OPTION_START_EVENT  = 1,
            };

            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(TYPE_ASIRA_EVENT) == ASIRA_EVENT_NOT_STARTED)
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_ASIRA_INTRO, OPTION_START_EVENT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            player->PrepareQuestMenu(creature->GetGUID());
            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }

        struct creature_script_impl : public SmoothEscortAI
        {
            creature_script_impl(Creature* creature)
                : SmoothEscortAI(creature)
                , instance(creature->GetInstanceScript())
                , reload(false)
            { }

            enum
            {
                EVENT_LAVA_BURST            = 1,
                EVENT_RISING_FIRE_TOTEM     = 2,
                EVENT_HEALING_WAVE          = 3,

                EVENT_SAY_AMBUSH_1          = 1,
                EVENT_SAY_AMBUSH_2          = 2,
                EVENT_SAY_AMBUSH_3          = 3,
                EVENT_SAY_AMBUSH_4          = 4,
                EVENT_FACING_AMBUSH_1       = 5,
                EVENT_FACING_AMBUSH_2       = 6,
                EVENT_FACING_AMBUSH_3       = 7,
                EVENT_FACING_AMBUSH_4       = 8,
                EVENT_SAY_ASSASSIN          = 9,
                EVENT_SAY_HAVENT_COME       = 10,
                EVENT_REVIVE_DRAKE          = 11,
                EVENT_ENTER_ON_DRAKE        = 12,
                EVENT_SAY_REST_OF_DRAKES    = 13,

                SAY_AMBUSH_1                = 1,
                SAY_AMBUSH_2                = 2,
                SAY_AMBUSH_3                = 3,
                SAY_AMBUSH_4                = 4,
                SAY_DRAKES                  = 5,
                SAY_ABOVE_US                = 6,
                SAY_ASSASSIN                = 7,
                SAY_HAVENT_COME             = 8,
                SAY_WELL_DONE               = 9,
                SAY_REST_OF_DRAKES          = 10,
            };

            InstanceScript* instance;
            EventMap commonEvents;
            EventMap events;
            bool reload;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetReactDistance(30.f);
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                events.Reset();
                me->CastSpell(me, 107455, false);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ASIRA_EVENT)
                {
                    switch (data)
                    {
                        case ASIRA_EVENT_START:
                            {
                                for (uint8 i = 0; i < 50; ++i)
                                    AddWaypoint(i, ThrallWP[i][0], ThrallWP[i][1], ThrallWP[i][2]);

                                Start(true);
                                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                            }
                            break;
                        case ASIRA_EVENT_AMBUSH_1_DONE:
                        case ASIRA_EVENT_AMBUSH_2_DONE:
                        case ASIRA_EVENT_AMBUSH_3_DONE:
                        case ASIRA_EVENT_AMBUSH_4_DONE:
                            SetEscortPaused(false);
                            break;
                        case ASIRA_EVENT_DRAKE_NEAR_ASIRA:
                            commonEvents.ScheduleEvent(EVENT_SAY_ASSASSIN, 5000);
                            break;
                        case ASIRA_EVENT_ASIRA:
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                            commonEvents.ScheduleEvent(EVENT_SAY_HAVENT_COME, 7000);
                            break;
                        case ASIRA_EVENT_DONE:
                            SetEscortPaused(false);
                            break;
                    }
                }
            }

            void WaypointReached(uint32 point)
            {
                switch (point)
                {
                    case 16:
                        SetEscortPaused(true);
                        commonEvents.ScheduleEvent(EVENT_FACING_AMBUSH_1, 500);
                        break;
                    case 29:
                        SetEscortPaused(true);
                        commonEvents.ScheduleEvent(EVENT_FACING_AMBUSH_2, 500);
                        break;
                    case 35:
                        SetEscortPaused(true);
                        commonEvents.ScheduleEvent(EVENT_FACING_AMBUSH_3, 500);
                        break;
                    case 38:
                        SetEscortPaused(true);
                        commonEvents.ScheduleEvent(EVENT_FACING_AMBUSH_4, 500);
                        break;
                    case 39:
                        sCreatureTextMgr->SendChat(me, SAY_DRAKES, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_DRAKE_FLY);
                        SetRun(false);
                        break;
                    case 42:
                        SetRun(true);
                        SetEscortPaused(true);
                        sCreatureTextMgr->SendChat(me, SAY_ABOVE_US, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case 43:
                        SetRun(false);
                        sCreatureTextMgr->SendChat(me, SAY_WELL_DONE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case 49:
                        commonEvents.ScheduleEvent(EVENT_REVIVE_DRAKE, 1000);
                        break;
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_THRALL_RELOAD)
                {
                    reload = true;
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                }
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (!(who->GetEntry() == 55106 && who->HasAuraType(SPELL_AURA_MOD_STEALTH)))
                    SmoothEscortAI::MoveInLineOfSight(who);

                if (reload && !me->IsInCombat() && who->GetTypeId() == TYPEID_PLAYER && me->GetExactDist2dSq(who) < 25.f && !who->ToPlayer()->IsGameMaster())
                {
                    reload = false;
                    instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_INITIALIZE);

                    switch (instance->GetData(TYPE_ASIRA_EVENT))
                    {
                        case ASIRA_EVENT_AMBUSH_1_DONE:
                            {
                                for (uint8 i = 17; i < 50; ++i)
                                    AddWaypoint(i, ThrallWP[i][0], ThrallWP[i][1], ThrallWP[i][2]);

                                Start(true);
                            }
                            break;
                        case ASIRA_EVENT_AMBUSH_2_DONE:
                            {
                                for (uint8 i = 30; i < 50; ++i)
                                    AddWaypoint(i, ThrallWP[i][0], ThrallWP[i][1], ThrallWP[i][2]);

                                Start(true);
                            }
                            break;
                        case ASIRA_EVENT_AMBUSH_3_DONE:
                            {
                                for (uint8 i = 36; i < 50; ++i)
                                    AddWaypoint(i, ThrallWP[i][0], ThrallWP[i][1], ThrallWP[i][2]);

                                Start(true);
                            }
                            break;
                        case ASIRA_EVENT_AMBUSH_4_DONE:
                            {
                                for (uint8 i = 40; i < 50; ++i)
                                    AddWaypoint(i, ThrallWP[i][0], ThrallWP[i][1], ThrallWP[i][2]);

                                Start();
                                me->SetReactState(REACT_PASSIVE);
                                sCreatureTextMgr->SendChat(me, SAY_DRAKES, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_DRAKE_FLY);
                            }
                            break;
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, 99203, false);
                events.ScheduleEvent(EVENT_HEALING_WAVE, 1000);
                events.ScheduleEvent(EVENT_LAVA_BURST, urand(1500, 3000));
                events.ScheduleEvent(EVENT_RISING_FIRE_TOTEM, urand(1500, 3000));
            }

            void JustDied(Unit* /*killer*/)
            {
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
                        case EVENT_SAY_AMBUSH_1:
                            sCreatureTextMgr->SendChat(me, SAY_AMBUSH_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_SAY_AMBUSH_2:
                            sCreatureTextMgr->SendChat(me, SAY_AMBUSH_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_SAY_AMBUSH_3:
                            sCreatureTextMgr->SendChat(me, SAY_AMBUSH_3, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_SAY_AMBUSH_4:
                            sCreatureTextMgr->SendChat(me, SAY_AMBUSH_4, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_FACING_AMBUSH_1:
                            me->SetFacingTo(3.647f);
                            instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_AMBUSH_1_SUMMONED);
                            commonEvents.ScheduleEvent(EVENT_SAY_AMBUSH_1, 500);
                            break;
                        case EVENT_FACING_AMBUSH_2:
                            me->SetFacingTo(3.247f);
                            instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_AMBUSH_2_SUMMONED);
                            commonEvents.ScheduleEvent(EVENT_SAY_AMBUSH_2, 500);
                            break;
                        case EVENT_FACING_AMBUSH_3:
                            me->SetFacingTo(1.096f);
                            instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_AMBUSH_3_SUMMONED);
                            commonEvents.ScheduleEvent(EVENT_SAY_AMBUSH_3, 500);
                            break;
                        case EVENT_FACING_AMBUSH_4:
                            me->SetFacingTo(3.338f);
                            instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_AMBUSH_4_SUMMONED);
                            commonEvents.ScheduleEvent(EVENT_SAY_AMBUSH_4, 500);
                            break;
                        case EVENT_SAY_ASSASSIN:
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
                            sCreatureTextMgr->SendChat(me, SAY_ASSASSIN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_SAY_HAVENT_COME:
                            sCreatureTextMgr->SendChat(me, SAY_HAVENT_COME, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_REVIVE_DRAKE:
                            me->CastSpell((Unit*)NULL, 103947, false);
                            commonEvents.ScheduleEvent(EVENT_ENTER_ON_DRAKE, 6000);
                            break;
                        case EVENT_ENTER_ON_DRAKE:
                            {
                                if (Creature* drake = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ASIRA_DRAKE)))
                                {
                                    me->EnterVehicle(drake, 0);

                                    if (drake->IsAIEnabled())
                                        drake->AI()->DoAction(ACTION_THRALL_RIDE);
                                }

                                commonEvents.ScheduleEvent(EVENT_SAY_REST_OF_DRAKES, 3000);
                            }
                            break;
                        case EVENT_SAY_REST_OF_DRAKES:
                            me->DespawnOrUnsummon(30000);
                            instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_SUMMON_DRAKES);
                            sCreatureTextMgr->SendChat(me, SAY_REST_OF_DRAKES, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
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
                        case EVENT_HEALING_WAVE:
                            {
                                if (me->GetHealthPct() < 50.f)
                                    me->CastSpell(me, 119575, false);

                                events.ScheduleEvent(EVENT_HEALING_WAVE, 1000);
                            }
                            break;
                        case EVENT_LAVA_BURST:
                            me->CastSpell(me->GetVictim(), 107980, false);
                            events.ScheduleEvent(EVENT_LAVA_BURST, urand(5000, 10000));
                            break;
                        case EVENT_RISING_FIRE_TOTEM:
                            me->CastSpell((Unit*)NULL, 103819, false);
                            events.ScheduleEvent(EVENT_RISING_FIRE_TOTEM, urand(10000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_asira_intro_twilight_assassin : public CreatureScript
{
    public:
        npc_asira_intro_twilight_assassin() : CreatureScript("npc_asira_intro_twilight_assassin") { }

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
                EVENT_EVISCERATE    = 1,
                EVENT_TAUNT_THRALL  = 2,
                EVENT_GARROTE       = 3,

                ACTION_START_ATTACK = 1,
                ASSASSIN_EVENT_ID   = 1055106,
            };

            EventMap events;
            bool passive;
            bool attack;

            void Reset()
            {
                attack = false;
                passive = true;
                events.Reset();
                me->CastSpell(me, 102921, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_ATTACK)
                    me->SetInCombatWithZone();
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (!passive)
                    ScriptedAI::MoveInLineOfSight(who);

                if (!attack && who->GetTypeId() == TYPEID_PLAYER && me->GetExactDistSq(who) < 100.f && me->canCreatureAttack(who) && me->IsValidAttackTarget(who))
                {
                    attack = true;
                    me->StopMoving();

                    float x, y, z;
                    who->GetNearPoint2D(x, y, 1.f, who->GetOrientation() + M_PI, false);
                    z = who->GetMap()->GetHeight(x, y, who->GetPositionZ());

                    Movement::MoveSplineInit init(me);
                    init.MoveTo(x, y, z);
                    init.SetFacing(who);
                    init.SetVelocity(15.0f);
                    init.Launch();

                    me->m_Events.AddEvent(new DelayEventCastSpell(me, 102925, who->GetGUID()), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, ASSASSIN_EVENT_ID);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_ATTACK), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, ASSASSIN_EVENT_ID);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                attack = true;
                passive = false;
                me->m_Events.DeleteEventId(ASSASSIN_EVENT_ID);
                events.ScheduleEvent(EVENT_EVISCERATE, urand(2500, 5000));
                events.ScheduleEvent(EVENT_TAUNT_THRALL, urand(2500, 5000));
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_EVISCERATE:
                            me->CastSpell(me->GetVictim(), 102967, false);
                            events.ScheduleEvent(EVENT_EVISCERATE, urand(2500, 5000));
                            break;
                        case EVENT_TAUNT_THRALL:
                            me->CastSpell((Unit*)NULL, 110289, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

struct asira_minion_ai : public ScriptedAI
{
    asira_minion_ai(Creature* creature)
        : ScriptedAI(creature)
        , instance(creature->GetInstanceScript())
    { }

    enum
    {
        ACTION_START_ATTACK         = 1,
        ACTION_START_ATTACK_SPECIAL = 2,

        SAY_DEATH_TO_ALL_WHO_OPPOSE = 1,
    };

    InstanceScript* instance;
    EventMap events;

    void InitializeAI()
    {
        ASSERT(instance);
        ASSERT(me->IsSummon());
        me->SetReactState(REACT_PASSIVE);
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        Reset();
    }

    void Reset()
    {
        events.Reset();
    }

    void DoAction(int32 action)
    {
        switch (action)
        {
            case ACTION_START_ATTACK:
                {
                    Talk(SAY_DEATH_TO_ALL_WHO_OPPOSE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetInCombatWithZone();

                    if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                    {
                        thrall->CombatStart(me, true);
                        thrall->AddThreat(me, 0.f);
                        me->AddThreat(thrall, 0.f);
                    }
                }
                break;
            case ACTION_START_ATTACK_SPECIAL:
                {
                    float x, y, z;
                    me->GetNearPoint2D(x, y, frand(20.f, 30.f), me->GetOrientation());
                    z = me->GetMap()->GetHeight(x, y, me->GetPositionZ());
                    me->GetMotionMaster()->MoveJump(x, y, z, 20.f, 20.f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_ATTACK), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
                }
                break;
        }
    }

    void SetData(uint32 type, uint32 data)
    {
        if (type == TYPE_SUMMONED_TRASH_ID)
        {
            switch (data)
            {
                case 1:
                case 2:
                case 3:
                    me->CastSpell(me, 83369, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_ATTACK), me->m_Events.CalculateTime(1000));
                    break;
                case 4:
                    me->CastSpell(me, 83369, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_ATTACK_SPECIAL), me->m_Events.CalculateTime(1000));
                    break;
            }
        }
    }

    void JustDied(Unit* /*killer*/)
    {
        events.Reset();
        instance->SetData(TYPE_ASIRA_MINION, DONE);
    }
};

class npc_asira_intro_twilight_ranger : public CreatureScript
{
    public:
        npc_asira_intro_twilight_ranger() : CreatureScript("npc_asira_intro_twilight_ranger") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public asira_minion_ai
        {
            creature_script_impl(Creature* creature) : asira_minion_ai(creature) { }

            enum
            {
                EVENT_CHASE_VICTIM          = 1,
                EVENT_SHOOT                 = 2,
                EVENT_ICE_ARROW             = 3,
            };

            uint32 disengageTimer;

            void InitializeAI()
            {
                asira_minion_ai::InitializeAI();
                SetCombatMovement(false);
            }

            void Reset()
            {
                disengageTimer = 0;
                events.Reset();
            }

            void AttackStart(Unit* who)
            {
                me->Attack(who, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                events.ScheduleEvent(EVENT_SHOOT, 500);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (disengageTimer >= diff)
                    disengageTimer -= diff;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CHASE_VICTIM:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 0.f, true, -43415))
                                {
                                    if (me->GetExactDist2dSq(target) > 1600.f)
                                    {
                                        float x, y, z;
                                        target->GetNearPoint(target, x, y, z, 0.f, 30.f, target->GetAngle(me));
                                        me->GetMotionMaster()->MovePointSmooth(x, y, z, false, false);
                                        events.DelayEvents(me->GetSplineDuration() + 1000);
                                        events.ScheduleEvent(EVENT_CHASE_VICTIM, me->GetSplineDuration());
                                        return;
                                    }
                                    else if (disengageTimer < diff && me->GetExactDist2dSq(target) < 100.f)
                                    {
                                        disengageTimer = urand(15000, 30000);
                                        me->CastSpell(me, 102975, false);
                                        events.DelayEvents(2000);
                                        events.ScheduleEvent(EVENT_CHASE_VICTIM, 2000);
                                        return;
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHASE_VICTIM, 1000);
                            }
                            break;
                        case EVENT_SHOOT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 40.f, false, -43415))
                                    me->CastSpell(target, 102978, false);

                                events.ScheduleEvent(EVENT_SHOOT, 2000);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_asira_intro_twilight_shadow_walker : public CreatureScript
{
    public:
        npc_asira_intro_twilight_shadow_walker() : CreatureScript("npc_asira_intro_twilight_shadow_walker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public asira_minion_ai
        {
            creature_script_impl(Creature* creature) : asira_minion_ai(creature) { }

            enum
            {
                EVENT_MIND_FLAY         = 1,
                EVENT_HUNGERING_SHADOWS = 2,
            };

            void Reset()
            {
                events.Reset();
                me->CastSpell(me, 37816, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_MIND_FLAY, urand(3500, 7000));
                events.ScheduleEvent(EVENT_HUNGERING_SHADOWS, urand(7000, 14000));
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
                        case EVENT_MIND_FLAY:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 10.f, true, -43415))
                                    me->CastSpell(target, 103024, false);

                                events.ScheduleEvent(EVENT_MIND_FLAY, urand(7000, 14000));
                            }
                            break;
                        case EVENT_HUNGERING_SHADOWS:
                            me->CastSpell((Unit*)NULL, 103021, false);
                            events.ScheduleEvent(EVENT_HUNGERING_SHADOWS, urand(7000, 14000));
                            break;
                    }
                }

                if (me->isAttackReady() && me->GetVictim() && !me->GetVictim()->HasAura(43415))
                    DoMeleeAttackIfReady();
            }
        };
};

class npc_asira_intro_twilight_thug : public CreatureScript
{
    public:
        npc_asira_intro_twilight_thug() : CreatureScript("npc_asira_intro_twilight_thug") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public asira_minion_ai
        {
            creature_script_impl(Creature* creature) : asira_minion_ai(creature) { }

            enum
            {
                EVENT_BEATDOWN      = 1,
                EVENT_BASH          = 2,
            };

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_BEATDOWN, urand(2500, 5000));
                events.ScheduleEvent(EVENT_BASH, urand(3500, 7000));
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
                        case EVENT_BEATDOWN:
                            me->CastSpell(me, 102989, false);
                            events.ScheduleEvent(EVENT_BEATDOWN, urand(7000, 14000));
                            break;
                        case EVENT_BASH:
                            {
                                if (me->GetVictim() && !me->GetVictim()->HasAura(43415))
                                    me->CastSpell(me->GetVictim(), 102990, false);

                                events.ScheduleEvent(EVENT_BASH, urand(5000, 10000));
                            }
                            break;
                    }
                }

                if (me->isAttackReady() && me->GetVictim() && !me->GetVictim()->HasAura(43415))
                    DoMeleeAttackIfReady();
            }
        };
};

class npc_asira_intro_twilight_bruiser : public CreatureScript
{
    public:
        npc_asira_intro_twilight_bruiser() : CreatureScript("npc_asira_intro_twilight_bruiser") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public asira_minion_ai
        {
            creature_script_impl(Creature* creature) : asira_minion_ai(creature) { }

            enum
            {
                EVENT_CLEAVE            = 1,
                EVENT_MORTAL_STRIKE     = 2,
                EVENT_STAGGERING_BLOW   = 3,
            };

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(1500, 3000));
                events.ScheduleEvent(EVENT_CLEAVE, urand(2500, 5000));
                events.ScheduleEvent(EVENT_STAGGERING_BLOW, urand(3500, 7000));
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
                        case EVENT_MORTAL_STRIKE:
                            {
                                if (me->GetVictim() && !me->GetVictim()->HasAura(43415))
                                    me->CastSpell(me->GetVictim(), 103002, false);

                                events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(3500, 7000));
                            }
                            break;
                        case EVENT_CLEAVE:
                            {
                                if (me->isAttackReady() && me->GetVictim() && !me->GetVictim()->HasAura(43415))
                                    me->CastSpell(me->GetVictim(), 103001, false);

                                events.ScheduleEvent(EVENT_CLEAVE, urand(3500, 7000));
                            }
                            break;
                        case EVENT_STAGGERING_BLOW:
                            {
                                if (me->isAttackReady() && me->GetVictim() && !me->GetVictim()->HasAura(43415))
                                    me->CastSpell(me->GetVictim(), 103000, false);

                                events.ScheduleEvent(EVENT_STAGGERING_BLOW, urand(7000, 14000));
                            }
                            break;
                    }
                }

                if (me->isAttackReady() && me->GetVictim() && !me->GetVictim()->HasAura(43415))
                    DoMeleeAttackIfReady();
            }
        };
};

class npc_asira_intro_life_warden : public CreatureScript
{
    public:
        npc_asira_intro_life_warden() : CreatureScript("npc_asira_intro_life_warden") { }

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
                ACTION_TO_ASIRA_STRIKE_POINT    = 1,
                ACTION_DIE                      = 2,
                ACTION_TAKE_OFF                 = 3,
                ACTION_TAKE_OFF_COMPLETE        = 4,
                ACTION_FLY_TO_TEMPLE            = 5,
            };

            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->setActive(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SendSetPlayHoverAnim(true);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                me->SendMovementSetSplineAnim(Movement::FlyToGround);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ASIRA_EVENT && data == ASIRA_EVENT_DRAKE_FLY)
                {
                    me->GetMotionMaster()->MoveSplinePath(1, true, true, 10.f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TO_ASIRA_STRIKE_POINT), me->m_Events.CalculateTime(me->GetSplineDuration() - 250));
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_TO_ASIRA_STRIKE_POINT:
                        instance->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_DRAKE_NEAR_ASIRA);
                        me->GetMotionMaster()->MoveSplinePath(2, true, true, 10.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DIE), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_DIE:
                        me->StopMoving();
                        me->RemoveAllAuras();
                        me->CastSpell((Unit*)NULL, 103719, false);
                        me->CastSpell(me, 29266, false);
                        me->SetCanFly(false);
                        me->SetDisableGravity(false);
                        me->SendSetPlayHoverAnim(false);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                        me->SendMovementSetSplineAnim(Movement::ToGround);
                        me->GetMotionMaster()->MoveFall();
                        break;
                    case ACTION_DRAKE_REVIVED:
                        me->RemoveAllAuras();
                        me->SetVehicleId(25);
                        me->SetFacingTo(4.703f);
                        break;
                    case ACTION_THRALL_RIDE:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TAKE_OFF), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_TAKE_OFF:
                        {
                            me->SendMovementUpdate();
                            me->SetCanFly(true);
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);

                            float x, y, z;
                            me->GetPosition(x, y, z);
                            me->GetMotionMaster()->MoveTakeoff(0, x, y, z + 5.f, 5.f);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TAKE_OFF_COMPLETE), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        }
                        break;
                    case ACTION_TAKE_OFF_COMPLETE:
                        me->SetDisableGravity(true);
                        me->SendSetPlayHoverAnim(true);
                        me->SendMovementSetSplineAnim(Movement::FlyToGround);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FLY_TO_TEMPLE), me->m_Events.CalculateTime(7000));
                        break;
                    case ACTION_FLY_TO_TEMPLE:
                        me->GetMotionMaster()->MoveSplinePath(3, true, true, 10.f);
                        me->DespawnOrUnsummon(me->GetSplineDuration());
                        break;
                }
            }
        };
};

class spell_asira_rising_fire_totem_selector : public SpellScriptLoader
{
    public:
        spell_asira_rising_fire_totem_selector() : SpellScriptLoader("spell_asira_rising_fire_totem_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class PlayerFilter
            {
                public:
                    PlayerFilter() { }

                    bool operator()(WorldObject* target)
                    {
                        return target->GetTypeId() != TYPEID_PLAYER;
                    }
            };

            WorldObject* selectedTarget;

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(PlayerFilter());

                if (!targets.empty())
                    selectedTarget = Trinity::Containers::SelectRandomContainerElement(targets);
                else
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void CheckTarget(WorldObject*& target)
            {
                if (selectedTarget)
                    target = selectedTarget;
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_script_impl::CheckTarget, EFFECT_1, TARGET_UNIT_TARGET_ANY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_asira_ice_arrow_selector : public SpellScriptLoader
{
    public:
        spell_asira_ice_arrow_selector() : SpellScriptLoader("spell_asira_ice_arrow_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            struct HealerFilter
            {
                public:
                    HealerFilter() { }

                    bool operator()(WorldObject* target)
                    {
                        if (Player* player = target->ToPlayer())
                            return !player->IsHealSpec();

                        return true;
                    }
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);

                WorldObjectList tempTargets = targets;

                targets.remove_if(HealerFilter());

                if (targets.empty())
                    targets.swap(tempTargets);

                if (targets.size() > 1)
                    Trinity::Containers::RandomResizeList(targets, 1);
            }

            void ExtraEffectHit(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffectHit, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_asira_mark_of_silence : public SpellScriptLoader
{
    public:
        spell_asira_mark_of_silence() : SpellScriptLoader("spell_asira_mark_of_silence") { }

    private:
        class CasterFilter
        {
            public:
                CasterFilter() { }

                bool operator()(WorldObject* target)
                {
                    if (Player* player = target->ToPlayer())
                    {
                        switch (player->GetActiveTalentTree())
                        {
                            case TALENT_TREE_PALADIN_HOLY:
                            case TALENT_TREE_PRIEST_DISCIPLINE:
                            case TALENT_TREE_PRIEST_HOLY:
                            case TALENT_TREE_PRIEST_SHADOW:
                            case TALENT_TREE_SHAMAN_ELEMENTAL:
                            case TALENT_TREE_SHAMAN_RESTORATION:
                            case TALENT_TREE_MAGE_ARCANE:
                            case TALENT_TREE_MAGE_FIRE:
                            case TALENT_TREE_MAGE_FROST:
                            case TALENT_TREE_WARLOCK_AFFLICTION:
                            case TALENT_TREE_WARLOCK_DEMONOLOGY:
                            case TALENT_TREE_WARLOCK_DESTRUCTION:
                            case TALENT_TREE_DRUID_BALANCE:
                            case TALENT_TREE_DRUID_RESTORATION:
                                return false;
                            default:
                                return true;
                        }
                    }

                    return true;
                }
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(CasterFilter());

                if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                {
                    caster->CastSpell(target, 103597, false);
                    target->RemoveAura(GetSpellInfo()->Id);
                }
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(aura_script_impl::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_asira_throw_knife : public SpellScriptLoader
{
    public:
        spell_asira_throw_knife() : SpellScriptLoader("spell_asira_throw_knife") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            class ThrowKnifeFilter
            {
                public:
                    ThrowKnifeFilter(Unit* caster)
                        : m_caster(caster)
                    { }

                    bool operator()(WorldObject* target)
                    {
                        if (!m_caster->HasInArc(M_PI, target))
                            return true;

                        if (Unit* unit = target->ToUnit())
                            if (unit->HasAura(76577))
                                return true;

                        float angle = m_caster->GetRelativeAngle(target);
                        return fabs(sin(angle)) * m_caster->GetExactDist2d(target->GetPositionX(), target->GetPositionY()) > 1.f;
                    }

                private:
                    Unit* m_caster;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    targets.remove_if(ThrowKnifeFilter(caster));

                    if (targets.size() > 1)
                    {
                        targets.sort(Trinity::ObjectDistanceOrderPred(caster));
                        targets.resize(1);
                    }
                }

                if (targets.front() != GetExplTargetUnit())
                    GetSpell()->getUniqueTargetInfo().clear();
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_1, TARGET_UNIT_CONE_ENEMY_24);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_asira_choking_smoke_bomb : public SpellScriptLoader
{
    public:
        spell_asira_choking_smoke_bomb() : SpellScriptLoader("spell_asira_choking_smoke_bomb") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                    if (target->HasAuraEffect(GetSpellInfo()->Id, EFFECT_0))
                        target->CastSpell(target, 103790, true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_asira_blade_barrier : public SpellScriptLoader
{
    public:
        spell_asira_blade_barrier() : SpellScriptLoader("spell_asira_blade_barrier") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void Absorb(AuraEffect* aurEff, DamageInfo &dmgInfo, uint32& absorbAmount)
            {
                if (Unit* target = GetTarget())
                {
                    uint32 damage = dmgInfo.GetDamage();

                    if (damage > static_cast<uint32>(aurEff->GetBaseAmount()) && target->GetTypeId() != TYPEID_PLAYER)
                    {
                        target->CastSpell(target, GetSpellInfo()->Effects[EFFECT_1].BasePoints, false);
                        PreventDefaultAction();
                        Remove(AURA_REMOVE_BY_DEFAULT);
                    }
                    else
                    {
                        absorbAmount = 0;
                        dmgInfo.AbsorbDamage(--damage);
                    }
                }
            }

            void Register()
            {
                OnEffectAbsorb += AuraEffectAbsorbFn(aura_script_impl::Absorb, EFFECT_0);
            }
        };

        AuraScript * GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_asira_lesser_blade_barrier : public SpellScriptLoader
{
    public:
        spell_asira_lesser_blade_barrier() : SpellScriptLoader("spell_asira_lesser_blade_barrier") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void Absorb(AuraEffect* aurEff, DamageInfo &dmgInfo, uint32& absorbAmount)
            {
                if (Unit* target = GetTarget())
                {
                    uint32 damage = dmgInfo.GetDamage();

                    if (damage > static_cast<uint32>(aurEff->GetBaseAmount()) && target->GetTypeId() != TYPEID_PLAYER)
                    {
                        PreventDefaultAction();
                        Remove(AURA_REMOVE_BY_DEFAULT);
                    }
                    else
                    {
                        absorbAmount = 0;
                        dmgInfo.AbsorbDamage(--damage);
                    }
                }
            }

            void Register()
            {
                OnEffectAbsorb += AuraEffectAbsorbFn(aura_script_impl::Absorb, EFFECT_0);
            }
        };

        AuraScript * GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_asira_ancestral_spirit : public SpellScriptLoader
{
    public:
        spell_asira_ancestral_spirit() : SpellScriptLoader("spell_asira_ancestral_spirit") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void HandleAfterHit()
            {
                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_DRAKE_REVIVED);
            }

            void Register()
            {
                AfterHit += SpellHitFn(spell_script_impl::HandleAfterHit);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_asira_dawnslayer()
{
    new boss_asira_dawnslayer();
    new npc_asira_thrall();
    new npc_asira_intro_twilight_assassin();
    new npc_asira_intro_twilight_ranger();
    new npc_asira_intro_twilight_shadow_walker();
    new npc_asira_intro_twilight_thug();
    new npc_asira_intro_twilight_bruiser();
    new npc_asira_intro_life_warden();

    new spell_asira_rising_fire_totem_selector();
    new spell_asira_ice_arrow_selector();
    new spell_asira_mark_of_silence();
    new spell_asira_throw_knife();
    new spell_asira_choking_smoke_bomb();
    new spell_asira_blade_barrier();
    new spell_asira_lesser_blade_barrier();
    new spell_asira_ancestral_spirit();
}
