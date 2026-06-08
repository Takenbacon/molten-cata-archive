#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "shadowfang_keep.h"
#include "ScriptedSmoothEscortAI.h"

class npc_shadowfang_deathstalker_commander_belmont : public CreatureScript
{
    public:
        npc_shadowfang_deathstalker_commander_belmont() : CreatureScript("npc_shadowfang_deathstalker_commander_belmont") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetShadowfangAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }
            
            enum
            {
                // Ashbury
                EVENT_ASHBURY_OUTRO_JUMP_TO_ROOM                        = 1,
                EVENT_ASHBURY_OUTRO_SAY_SKILLED                         = 2,
                EVENT_ASHBURY_OUTRO_SAY_COURTYARD                       = 3,
                EVENT_ASHBURY_OUTRO_MOVE_TO_DOOR                        = 4,
                EVENT_ASHBURY_OUTRO_SAY_PATHETIC_LOCK                    = 5,
                EVENT_ASHBURY_OUTRO_START_PICKING                       = 6,
                EVENT_ASHBURY_OUTRO_OPEN_THE_DOOR                       = 7,
                // Silverlaine
                EVENT_SILVERLAINE_OUTRO_SAY_EXCELLENT                   = 8,
                EVENT_SILVERLAINE_OUTRO_CROMUSH_TELEPORTED              = 9,
                EVENT_SILVERLAINE_OUTRO_SAY_CROMUSH                     = 10,
                EVENT_SILVERLAINE_OUTRO_SAY_DILUTED_PLAGUE              = 11,
                EVENT_SILVERLAINE_OUTRO_SAY_COMPLETELY_HARMLESS         = 12,
                EVENT_SILVERLAINE_OUTRO_SAY_INTERESTS                   = 13,
                EVENT_SILVERLAINE_OUTRO_CROMUSH_SAY_KILL_SILVERLAINE    = 14,
                EVENT_SILVERLAINE_OUTRO_CROMUSH_SAY_ACCOMPANY_YOU       = 15,
                EVENT_SILVERLAINE_OUTRO_CROMUSH_SAY_BE_WARNED           = 16,
                EVENT_SILVERLAINE_OUTRO_CROMUSH_SAY_WARCHIEFS_WRATH     = 17,
                // Springvale
                EVENT_SPRINGVALE_OUTRO_SAY_SPECIAL_PLAGUE               = 18,
                EVENT_SPRINGVALE_OUTRO_SAY_SMALL_ARMY                   = 19,
                // Walden
                EVENT_WALDEN_OUTRO_CROMUSH_SAY_FOR_THE_HORDE            = 20,
                EVENT_WALDEN_OUTRO_CROMUSH_START_ATTACK                 = 21,
                EVENT_WALDEN_OUTRO_SAY_THE_TIME                         = 22,
                EVENT_WALDEN_OUTRO_MOVE_TO_DOOR                         = 23,
                EVENT_WALDEN_OUTRO_START_PICKING                        = 24,
                EVENT_WALDEN_OUTRO_OPEN_DOOR                            = 25,
                // Godfrey
                EVENT_GODFREY_INTRO_OPEN_DOOR                           = 26,
                EVENT_GODFREY_INTRO_SAY_WHAT_HAPPENED                   = 27,
                EVENT_GODFREY_INTRO_SAY_GODFREY_WILL_PAY                = 28,
                EVENT_GODFREY_INTRO_SAY_KILL_GODFREY                    = 29,
                EVENT_GODFREY_INTRO_CROMUSH_SAY_GODFREY                 = 30,
                EVENT_GODFREY_INTRO_MOVE_TO_DOOR_1                      = 31,
                EVENT_GODFREY_INTRO_SAY_WHY_DOOR_SHUT                   = 32,
                EVENT_GODFREY_INTRO_MOVE_TO_ROOM                        = 33,
                EVENT_GODFREY_INTRO_PREPARE_TO_FIGHT                    = 34,

                SAY_SKILLED_IN_COMBAT                                   = 0,
                SAY_COURTYARD_DOOR                                      = 1,
                SAY_EASY_TO_PICK                                        = 2,
                SAY_THERE_WE_GO                                         = 3,
                SAY_EXCELLENT                                           = 4,
                SAY_CROMUSH                                             = 5,
                SAY_DILUTED_PLAGUE                                      = 6,
                SAY_COMPLETELY_HARMLESS                                 = 7,
                SAY_HORDES_BEST_INTERESTS                               = 8,
                SAY_SPECIAL_PLAGUE                                      = 9,
                SAY_SMALL_ARMY                                          = 10,
                SAY_ROOFTOPS                                            = 11,
                SAY_THE_TIME_HAS_COME                                   = 12,
                SAY_ALL_THE_FUN                                         = 13,
                SAY_WHY_DOOR_SHUT                                       = 14,
                SAY_WHAT_HAPPENED                                       = 15,
                SAY_GODFREY_WILL_PAY                                    = 16,
                SAY_KILL_GODFREY                                        = 17,

                CROMUSH_SAY_WARCHIEF_FORBIDS                            = 0,
                CROMUSH_SAY_ACCOMPANY_YOU                               = 1,
                CROMUSH_SAY_BE_WARNED                                   = 2,
                CROMUSH_SAY_WARCHIEFS_WRATH                             = 3,
                CROMUSH_SAY_FOR_THE_HORDE                               = 4,
                CROMUSH_SAY_THE_COWARD                                  = 5,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                me->setActive(true);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_SHADOWFANG_EVENT)
                {
                    switch (data)
                    {
                        case SHADOWFANG_EVENT_ASHBURY_OUTRO:
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
                            me->GetMotionMaster()->MoveSplinePath(1,false, false, 0.f, false, false);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_JUMP_TO_ROOM, me->GetSplineDuration());
                            break;
                        case SHADOWFANG_EVENT_SILVERLAINE_OUTRO:
                            events.ScheduleEvent(EVENT_SILVERLAINE_OUTRO_SAY_EXCELLENT, 1500);
                            break;
                        case SHADOWFANG_EVENT_SPRINGVALE_OUTRO:
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
                            me->GetMotionMaster()->MoveSplinePath(3, false, false, 0.f, false, false, true, false, 3.382f);
                            events.ScheduleEvent(EVENT_SPRINGVALE_OUTRO_SAY_SPECIAL_PLAGUE, me->GetSplineDuration() + 1000);
                            break;
                        case SHADOWFANG_EVENT_WALDEN_INTRO:
                            Talk(SAY_ROOFTOPS);
                            break;
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
                        case SHADOWFANG_EVENT_WALDEN_OUTRO:
                            me->GetMotionMaster()->MoveSplinePath(4, false, false, 0.f, false, false);
                            events.ScheduleEvent(EVENT_WALDEN_OUTRO_SAY_THE_TIME, me->GetSplineDuration());
                            break;
                        case SHADOWFANG_EVENT_GODGREY_INTRO:
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
                            me->GetMotionMaster()->MoveSplinePath(6, false, false, 0.f, false, false);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_MOVE_TO_DOOR_1, me->GetSplineDuration());
                            break;
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ASHBURY_OUTRO_JUMP_TO_ROOM:
                            me->GetMotionMaster()->MoveJump(-256.572f, 2117.51f, 81.1591f, 7.5f, 15.f, 0, 1.194f);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_SAY_SKILLED, 1500);
                            break;
                        case EVENT_ASHBURY_OUTRO_SAY_SKILLED:
                            Talk(SAY_SKILLED_IN_COMBAT);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_SAY_COURTYARD, 5000);
                            break;
                        case EVENT_ASHBURY_OUTRO_SAY_COURTYARD:
                            Talk(SAY_COURTYARD_DOOR);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_MOVE_TO_DOOR, 3000);
                            break;
                        case EVENT_ASHBURY_OUTRO_MOVE_TO_DOOR:
                            me->GetMotionMaster()->MoveSplinePath(2, false, false, 0.f, false, false, true, false, 1.932f);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_SAY_PATHETIC_LOCK, me->GetSplineDuration() + 250);
                            break;
                        case EVENT_ASHBURY_OUTRO_SAY_PATHETIC_LOCK:
                            Talk(SAY_EASY_TO_PICK);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_START_PICKING, 3000);
                            break;
                        case EVENT_ASHBURY_OUTRO_START_PICKING:
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_OPEN_THE_DOOR, 3000);
                            break;
                        case EVENT_ASHBURY_OUTRO_OPEN_THE_DOOR:
                            Talk(SAY_THERE_WE_GO);
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                            me->CastSpell(me, 58506, false);
                            instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_ASHBURY_DOOR_OPENED);
                            break;
                        case EVENT_SILVERLAINE_OUTRO_SAY_EXCELLENT:
                            Talk(SAY_EXCELLENT);
                            events.ScheduleEvent(EVENT_SILVERLAINE_OUTRO_CROMUSH_TELEPORTED, 5000);
                            break;
                        case EVENT_SILVERLAINE_OUTRO_CROMUSH_TELEPORTED:
                            {
                                if (Creature* cromush = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_CROMUSH)))
                                {
                                    cromush->SetVisible(true);
                                    cromush->CastSpell(cromush, 12980, true);
                                }

                                events.ScheduleEvent(EVENT_SILVERLAINE_OUTRO_SAY_CROMUSH, 2000);
                            }
                            break;
                        case EVENT_SILVERLAINE_OUTRO_SAY_CROMUSH:
                            Talk(SAY_CROMUSH);
                            events.ScheduleEvent(EVENT_SILVERLAINE_OUTRO_CROMUSH_SAY_KILL_SILVERLAINE, 5000);
                            break;
                        case EVENT_SILVERLAINE_OUTRO_CROMUSH_SAY_KILL_SILVERLAINE:
                            {
                                if (Creature* cromush = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_CROMUSH)))
                                    if (cromush->IsAIEnabled())
                                        cromush->AI()->Talk(CROMUSH_SAY_WARCHIEF_FORBIDS);

                                events.ScheduleEvent(EVENT_SILVERLAINE_OUTRO_SAY_DILUTED_PLAGUE, 5000);
                            }
                            break;
                        case EVENT_SILVERLAINE_OUTRO_SAY_DILUTED_PLAGUE:
                            Talk(SAY_DILUTED_PLAGUE);
                            events.ScheduleEvent(EVENT_SILVERLAINE_OUTRO_SAY_COMPLETELY_HARMLESS, 7000);
                            break;
                        case EVENT_SILVERLAINE_OUTRO_SAY_COMPLETELY_HARMLESS:
                            Talk(SAY_COMPLETELY_HARMLESS);
                            events.ScheduleEvent(EVENT_SILVERLAINE_OUTRO_CROMUSH_SAY_ACCOMPANY_YOU, 5500);
                            break;
                        case EVENT_SILVERLAINE_OUTRO_CROMUSH_SAY_ACCOMPANY_YOU:
                            {
                                if (Creature* cromush = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_CROMUSH)))
                                    if (cromush->IsAIEnabled())
                                        cromush->AI()->Talk(CROMUSH_SAY_ACCOMPANY_YOU);

                                events.ScheduleEvent(EVENT_SILVERLAINE_OUTRO_CROMUSH_SAY_BE_WARNED, 4000);
                            }
                            break;
                        case EVENT_SILVERLAINE_OUTRO_CROMUSH_SAY_BE_WARNED:
                            {
                                if (Creature* cromush = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_CROMUSH)))
                                    if (cromush->IsAIEnabled())
                                        cromush->AI()->Talk(CROMUSH_SAY_BE_WARNED);

                                events.ScheduleEvent(EVENT_SILVERLAINE_OUTRO_CROMUSH_SAY_WARCHIEFS_WRATH, 3000);
                            }
                            break;
                        case EVENT_SILVERLAINE_OUTRO_CROMUSH_SAY_WARCHIEFS_WRATH:
                            {
                                if (Creature* cromush = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_CROMUSH)))
                                    if (cromush->IsAIEnabled())
                                        cromush->AI()->Talk(CROMUSH_SAY_WARCHIEFS_WRATH);

                                events.ScheduleEvent(EVENT_SILVERLAINE_OUTRO_SAY_INTERESTS, 3000);
                            }
                            break;
                        case EVENT_SILVERLAINE_OUTRO_SAY_INTERESTS:
                            Talk(SAY_HORDES_BEST_INTERESTS);
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                            break;
                        case EVENT_SPRINGVALE_OUTRO_SAY_SPECIAL_PLAGUE:
                            Talk(SAY_SPECIAL_PLAGUE);
                            events.ScheduleEvent(EVENT_SPRINGVALE_OUTRO_SAY_SMALL_ARMY, 5000);
                            break;
                        case EVENT_SPRINGVALE_OUTRO_SAY_SMALL_ARMY:
                            Talk(SAY_SMALL_ARMY);
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                            break;
                        case EVENT_WALDEN_OUTRO_SAY_THE_TIME:
                            Talk(SAY_THE_TIME_HAS_COME);
                            events.ScheduleEvent(EVENT_WALDEN_OUTRO_CROMUSH_SAY_FOR_THE_HORDE, 10000);
                            break;
                        case EVENT_WALDEN_OUTRO_CROMUSH_SAY_FOR_THE_HORDE:
                            {
                                if (Creature* cromush = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_CROMUSH)))
                                    if (cromush->IsAIEnabled())
                                        cromush->AI()->Talk(CROMUSH_SAY_FOR_THE_HORDE);

                                events.ScheduleEvent(EVENT_WALDEN_OUTRO_CROMUSH_START_ATTACK, 3000);
                            }
                            break;
                        case EVENT_WALDEN_OUTRO_CROMUSH_START_ATTACK:
                            instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_WALDEN_OUTRO_DONE);
                            events.ScheduleEvent(EVENT_WALDEN_OUTRO_MOVE_TO_DOOR, 1000);
                            break;
                        case EVENT_WALDEN_OUTRO_MOVE_TO_DOOR:
                            me->GetMotionMaster()->MoveSplinePath(5, false, true, 0.f, false, false);
                            events.ScheduleEvent(EVENT_WALDEN_OUTRO_START_PICKING, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_WALDEN_OUTRO_START_PICKING:
                            Talk(SAY_ALL_THE_FUN);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
                            events.ScheduleEvent(EVENT_WALDEN_OUTRO_OPEN_DOOR, 5000);
                            break;
                        case EVENT_WALDEN_OUTRO_OPEN_DOOR:
                            instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_WALDEN_DOOR_OPENED);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                            me->SetFacingTo(2.814f);
                            break;
                        case EVENT_GODFREY_INTRO_MOVE_TO_DOOR_1:
                            me->GetMotionMaster()->MoveSplinePath(7, false, true, 0.f, false, false);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_SAY_WHY_DOOR_SHUT, me->GetSplineDuration());
                            break;
                        case EVENT_GODFREY_INTRO_SAY_WHY_DOOR_SHUT:
                            Talk(SAY_WHY_DOOR_SHUT);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_OPEN_DOOR, 5000);
                            break;
                        case EVENT_GODFREY_INTRO_OPEN_DOOR:
                            instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_GODGREY_DOOR_OPENED);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_SAY_WHAT_HAPPENED, 1500);
                            break;
                        case EVENT_GODFREY_INTRO_SAY_WHAT_HAPPENED:
                            Talk(SAY_WHAT_HAPPENED);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_CROMUSH_SAY_GODFREY, 3000);
                            break;
                        case EVENT_GODFREY_INTRO_CROMUSH_SAY_GODFREY:
                            {
                                if (Creature* cromush = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_CROMUSH)))
                                    if (cromush->IsAIEnabled())
                                        cromush->AI()->Talk(CROMUSH_SAY_THE_COWARD);

                                events.ScheduleEvent(EVENT_GODFREY_INTRO_SAY_GODFREY_WILL_PAY, 4000);
                            }
                            break;
                        case EVENT_GODFREY_INTRO_SAY_GODFREY_WILL_PAY:
                            Talk(SAY_GODFREY_WILL_PAY);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_SAY_KILL_GODFREY, 5000);
                            break;
                        case EVENT_GODFREY_INTRO_SAY_KILL_GODFREY:
                            Talk(SAY_KILL_GODFREY);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_MOVE_TO_ROOM, 5000);
                            break;
                        case EVENT_GODFREY_INTRO_MOVE_TO_ROOM:
                            me->GetMotionMaster()->MoveSplinePath(8, false, true, 0.f, false, false);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_PREPARE_TO_FIGHT, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_GODFREY_INTRO_PREPARE_TO_FIGHT:
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                            break;
                    }
                }
            }
        };
};

class npc_shadowfang_packleader_ivar_bloodfang : public CreatureScript
{
    public:
        npc_shadowfang_packleader_ivar_bloodfang() : CreatureScript("npc_shadowfang_packleader_ivar_bloodfang") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetShadowfangAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                // Ashbury
                EVENT_ASHBURY_OUTRO_SAY_PATHETIC                = 1,
                EVENT_ASHBURY_OUTRO_SAY_BAG_OF_BONES            = 2,
                EVENT_ASHBURY_OUTRO_SAY_CONTROL_YOURSELVES      = 3,
                EVENT_ASHBURY_OUTRO_SAY_FOLLOW_ME               = 4,
                EVENT_ASHBURY_OUTRO_BERSERKER_SAY_BONES         = 5,
                EVENT_ASHBURY_OUTRO_BERSERKER_EMOTE_SALIVATE    = 6,
                EVENT_ASHBURY_OUTRO_MOVE_TO_DOOR                = 7,
                EVENT_ASHBURY_OUTRO_SAY_PATHETIC_LOCK           = 8,
                EVENT_ASHBURY_OUTRO_BREAK_LOCK                  = 9,
                EVENT_ASHBURY_OUTRO_MOVE_FROM_DOOR              = 10,
                EVENT_ASHBURY_OUTRO_DONE                        = 11,
                // Silverlaine
                EVENT_SILVERLAINE_OUTRO_SAY_BLOODFANG_COME      = 12,
                // Springvale
                EVENT_JUMP_AT_SPRINGVALE_BRIDGE                 = 13,
                // Walden
                EVENT_WALDEN_OUTRO_SAY_YOUR_TIME_HAS_COME       = 14,
                EVENT_WALDEN_OUTRO_SAY_FURY_OF_THE_PACK         = 15,
                EVENT_WALDEN_OUTRO_WORGENS_START_ATTACK         = 16,
                EVENT_WALDEN_OUTRO_MOVE_TO_DOOR                 = 17,
                EVENT_WALDEN_OUTRO_START_PICKING                = 18,
                EVENT_WALDEN_OUTRO_OPEN_DOOR                    = 19,
                // Godfrey
                EVENT_GODFREY_INTRO_OPEN_DOOR                   = 20,
                EVENT_GODFREY_INTRO_SAY_KILL_GODFREY            = 21,
                EVENT_GODFREY_INTRO_MOVE_TO_DOOR_1              = 22,
                EVENT_GODFREY_INTRO_SAY_WHY_DOOR_SHUT           = 23,
                EVENT_GODFREY_INTRO_MOVE_TO_ROOM                = 24,
                EVENT_GODFREY_INTRO_PREPARE_TO_FIGHT            = 25,

                SAY_PATHETIC                                    = 0,
                SAY_BAG_OF_BONES                                = 1,
                SAY_CONTROL_YOURSELVES                          = 2,
                SAY_FOLLOW_ME                                   = 3,
                SAY_PATHETIC_LOCK                               = 4,
                SAY_BLOODFANG_COME_FOR_YOU                      = 5,
                SAY_WALDENS_FOUL_SCENT                          = 6,
                SAY_TIME_TO_ACT                                 = 7,
                SAY_YOUR_TIME_HAS_COME                          = 8,
                SAY_FURY_OF_THE_PACK                            = 9,
                SAY_HURRY                                       = 10,
                SAY_MY_PACK                                     = 11,
                SAY_KILL_GODFREY                                = 12,

                BERSERKER_SAY_BONES                             = 0,
                BERSERKER_EMOTE_SALIVATE                        = 1,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                me->setActive(true);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_SHADOWFANG_EVENT)
                {
                    switch (data)
                    {
                        case SHADOWFANG_EVENT_ASHBURY_OUTRO:
                            me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_SAY_PATHETIC, 2000);
                            break;
                        case SHADOWFANG_EVENT_SILVERLAINE_OUTRO:
                            me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
                            events.ScheduleEvent(EVENT_SILVERLAINE_OUTRO_SAY_BLOODFANG_COME, 3000);
                            break;
                        case SHADOWFANG_EVENT_SPRINGVALE_BRIDGE:
                            me->CastSpell(me, 58506, false);
                            me->GetMotionMaster()->MoveSplinePoint(-235.781f, 2232.24f, 122.296f);
                            events.ScheduleEvent(EVENT_JUMP_AT_SPRINGVALE_BRIDGE, me->GetSplineDuration());
                            break;
                        case SHADOWFANG_EVENT_SPRINGVALE_BRIDGE_DONE:
                            Talk(SAY_WALDENS_FOUL_SCENT);
                            break;
                        case SHADOWFANG_EVENT_WALDEN_INTRO:
                            Talk(SAY_TIME_TO_ACT);
                            break;
                        case SHADOWFANG_EVENT_WALDEN_OUTRO:
                            me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
                            me->GetMotionMaster()->MoveSplinePath(3, false, false, 0.f, false, false);
                            events.ScheduleEvent(EVENT_WALDEN_OUTRO_SAY_YOUR_TIME_HAS_COME, me->GetSplineDuration() + 500);
                            break;
                        case SHADOWFANG_EVENT_GODGREY_INTRO:
                            me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
                            me->GetMotionMaster()->MoveSplinePath(5, false, false, 0.f, false, false);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_MOVE_TO_DOOR_1, me->GetSplineDuration());
                            break;
                    }
                }
            }

            void FinishEscort()
            {
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ASHBURY_OUTRO_SAY_PATHETIC:
                            Talk(SAY_PATHETIC);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_SAY_BAG_OF_BONES, 2000);
                            break;
                        case EVENT_ASHBURY_OUTRO_SAY_BAG_OF_BONES:
                            Talk(SAY_BAG_OF_BONES);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_BERSERKER_SAY_BONES, 5000);
                            break;
                        case EVENT_ASHBURY_OUTRO_BERSERKER_SAY_BONES:
                            {
                                if (Creature* berserker = me->FindNearestCreature(47027, 10.0f))
                                    if (berserker->IsAIEnabled())
                                        berserker->AI()->Talk(BERSERKER_SAY_BONES);

                                events.ScheduleEvent(EVENT_ASHBURY_OUTRO_BERSERKER_EMOTE_SALIVATE, 1000);
                            }
                            break;
                        case EVENT_ASHBURY_OUTRO_BERSERKER_EMOTE_SALIVATE:
                            {
                                if (Creature* berserker = me->FindNearestCreature(47027, 10.0f))
                                    if (berserker->IsAIEnabled())
                                        berserker->AI()->Talk(BERSERKER_EMOTE_SALIVATE);

                                events.ScheduleEvent(EVENT_ASHBURY_OUTRO_SAY_CONTROL_YOURSELVES, 1000);
                            }
                            break;
                        case EVENT_ASHBURY_OUTRO_SAY_CONTROL_YOURSELVES:
                            Talk(SAY_CONTROL_YOURSELVES);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_SAY_FOLLOW_ME, 7000);
                            break;
                        case EVENT_ASHBURY_OUTRO_SAY_FOLLOW_ME:
                            Talk(SAY_FOLLOW_ME);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_MOVE_TO_DOOR, 5000);
                            break;
                        case EVENT_ASHBURY_OUTRO_MOVE_TO_DOOR:
                            me->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false, true, false, 1.194f);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_SAY_PATHETIC_LOCK, me->GetSplineDuration());
                            break;
                        case EVENT_ASHBURY_OUTRO_SAY_PATHETIC_LOCK:
                            Talk(SAY_PATHETIC_LOCK);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_BREAK_LOCK, 5000);
                            break;
                        case EVENT_ASHBURY_OUTRO_BREAK_LOCK:
                            instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_ASHBURY_DOOR_OPENED);
                            me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_MOVE_FROM_DOOR, 2500);
                            break;
                        case EVENT_ASHBURY_OUTRO_MOVE_FROM_DOOR:
                            me->GetMotionMaster()->MoveSplinePath(2, false, true, 0.f, false, false);
                            events.ScheduleEvent(EVENT_ASHBURY_OUTRO_DONE, me->GetSplineDuration());
                            break;
                        case EVENT_ASHBURY_OUTRO_DONE:
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                            break;
                        case EVENT_SILVERLAINE_OUTRO_SAY_BLOODFANG_COME:
                            Talk(SAY_BLOODFANG_COME_FOR_YOU);
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                            break;
                        case EVENT_JUMP_AT_SPRINGVALE_BRIDGE:
                            me->GetMotionMaster()->MoveJump(-246.336f, 2163.15f, 96.6086f, 7.5f, 15.f, 0, 2.194f);
                            break;
                        case EVENT_WALDEN_OUTRO_SAY_YOUR_TIME_HAS_COME:
                            Talk(SAY_YOUR_TIME_HAS_COME);
                            events.ScheduleEvent(EVENT_WALDEN_OUTRO_SAY_FURY_OF_THE_PACK, 5000);
                            break;
                        case EVENT_WALDEN_OUTRO_SAY_FURY_OF_THE_PACK:
                            Talk(SAY_FURY_OF_THE_PACK);
                            events.ScheduleEvent(EVENT_WALDEN_OUTRO_WORGENS_START_ATTACK, 5000);
                            break;
                        case EVENT_WALDEN_OUTRO_WORGENS_START_ATTACK:
                            instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_WALDEN_OUTRO_DONE);
                            events.ScheduleEvent(EVENT_WALDEN_OUTRO_MOVE_TO_DOOR, 2500);
                            break;
                        case EVENT_WALDEN_OUTRO_MOVE_TO_DOOR:
                            me->GetMotionMaster()->MoveSplinePath(4, false, true, 0.f, false, false, true, false, 2.814f);
                            events.ScheduleEvent(EVENT_WALDEN_OUTRO_START_PICKING, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_WALDEN_OUTRO_START_PICKING:
                            Talk(SAY_HURRY);
                            me->HandleEmoteCommand(EMOTE_STATE_USE_STANDING);
                            events.ScheduleEvent(EVENT_WALDEN_OUTRO_OPEN_DOOR, 5000);
                            break;
                        case EVENT_WALDEN_OUTRO_OPEN_DOOR:
                            instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_WALDEN_DOOR_OPENED);
                            me->HandleEmoteCommand(0);
                            me->SetFacingTo(2.814f);
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                            break;
                        case EVENT_GODFREY_INTRO_MOVE_TO_DOOR_1:
                            me->GetMotionMaster()->MoveSplinePath(6, false, true, 0.f, false, false);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_SAY_WHY_DOOR_SHUT, me->GetSplineDuration());
                            break;
                        case EVENT_GODFREY_INTRO_SAY_WHY_DOOR_SHUT:
                            Talk(SAY_MY_PACK);
                            me->HandleEmoteCommand(EMOTE_STATE_USE_STANDING);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_OPEN_DOOR, 5000);
                            break;
                        case EVENT_GODFREY_INTRO_OPEN_DOOR:
                            instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_GODGREY_DOOR_OPENED);
                            me->HandleEmoteCommand(0);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_SAY_KILL_GODFREY, 2500);
                            break;
                        case EVENT_GODFREY_INTRO_SAY_KILL_GODFREY:
                            Talk(SAY_KILL_GODFREY);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_MOVE_TO_ROOM, 1500);
                            break;
                        case EVENT_GODFREY_INTRO_MOVE_TO_ROOM:
                            me->GetMotionMaster()->MoveSplinePath(7, false, true, 0.f, false, false);
                            events.ScheduleEvent(EVENT_GODFREY_INTRO_PREPARE_TO_FIGHT, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_GODFREY_INTRO_PREPARE_TO_FIGHT:
                            me->HandleEmoteCommand(EMOTE_STATE_READY_UNARMED);
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_QUESTGIVER);
                            break;
                    }
                }
            }
        };
};

class spell_shadowfang_haunting_spirits : public SpellScriptLoader
{
    public:
        spell_shadowfang_haunting_spirits() : SpellScriptLoader("spell_shadowfang_haunting_spirits") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void CalcPeriodic(AuraEffect const* /*aurEff*/, bool& isPeriodic, int32& amplitude)
            {
                isPeriodic = true;
                amplitude = GetSpellInfo()->Id == 7057 ? 9000 : 5000;
            }

            void HandlePeriodicTick(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                    target->CastSpell(target, GetSpellInfo()->Effects[0].BasePoints, true);
            }

            void Register()
            {
                DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(aura_script_impl::CalcPeriodic, EFFECT_0, SPELL_AURA_DUMMY);
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodicTick, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_shadowfang_shield_of_bones : public SpellScriptLoader
{
    public:
        spell_shadowfang_shield_of_bones() : SpellScriptLoader("spell_shadowfang_shield_of_bones") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_ENEMY_SPELL)
                    if (Unit* caster = GetTarget())
                        caster->CastSpell(caster, 91631, true);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript * GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_shadowfang_consume_flesh : public SpellScriptLoader
{
    public:
        spell_shadowfang_consume_flesh() : SpellScriptLoader("spell_shadowfang_consume_flesh") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void HandleDamage(SpellEffIndex effIndex)
            {
                if (Unit* target = GetHitUnit())
                {
                    int32 damage = int32(target->GetMaxHealth() * GetSpellInfo()->Effects[effIndex].BasePoints / 100);
                    SetHitDamage(damage);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDamage, EFFECT_0, SPELL_EFFECT_HEALTH_LEECH);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class at_shadowfang_gargoyle_fg : public AreaTriggerScript
{
    public:
        at_shadowfang_gargoyle_fg() : AreaTriggerScript("at_shadowfang_gargoyle_fg") { }

    private:
        bool OnTrigger(Player* player, const AreaTriggerEntry* /*at*/)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(TYPE_GARGOYLE_FG) == NOT_STARTED)
                    instance->SetData(TYPE_GARGOYLE_FG, DONE);

            return false;
        }
};

class at_shadowfang_gargoyle_sg : public AreaTriggerScript
{
    public:
        at_shadowfang_gargoyle_sg() : AreaTriggerScript("at_shadowfang_gargoyle_sg") { }

    private:
        bool OnTrigger(Player* player, const AreaTriggerEntry* /*at*/)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(TYPE_GARGOYLE_SG) == NOT_STARTED)
                    instance->SetData(TYPE_GARGOYLE_SG, DONE);

            return false;
        }
};

class npc_shadowfang_gargoyle : public CreatureScript
{
    public:
        npc_shadowfang_gargoyle() : CreatureScript("npc_shadowfang_gargoyle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetShadowfangAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , groupId(0)
            { }

            enum
            {
                ACTION_ACTIVATED        = 1,

                EVENT_GARGOYLE_STRIKE   = 1,
                EVENT_FEAR              = 2,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 groupId;

            void InitializeAI()
            {
                ASSERT(instance);
                JustReachedHome();
                Reset();
            }

            void Reset()
            {
                if (groupId)
                    instance->SetData(groupId, NOT_STARTED);

                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->SetReactState(REACT_PASSIVE);
                events.Reset();
                groupId = 0;
            }

            void JustReachedHome()
            {
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_SUBMERGED_NEW);
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_GARGOYLE_FG:
                    case TYPE_GARGOYLE_SG:
                        {
                            if (data == DONE)
                            {
                                groupId = type;
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ACTIVATED), me->m_Events.CalculateTime(500));
                            }
                        }
                        break;
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ACTIVATED)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->SetInCombatWithZone();
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                switch (me->GetEntry())
                {
                    case 3869:
                        events.ScheduleEvent(EVENT_GARGOYLE_STRIKE, 1000);
                        break;
                    case 3870:
                        events.ScheduleEvent(EVENT_FEAR, 1000);
                        break;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                groupId = 0;
                events.Reset();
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
                        case EVENT_GARGOYLE_STRIKE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, 91611, false);

                                events.ScheduleEvent(EVENT_GARGOYLE_STRIKE, urand(3000, 7000));
                            }
                            break;
                        case EVENT_FEAR:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 20.0f, true))
                                    me->CastSpell(target, 38595, false);

                                events.ScheduleEvent(EVENT_FEAR, urand(3000, 7000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_shadowfang_shadow_charger : public CreatureScript
{
    public:
        npc_shadowfang_shadow_charger() : CreatureScript("npc_shadowfang_shadow_charger") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetShadowfangAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FEAR              = 1,
                EVENT_CHARGE            = 2,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CHARGE, urand(1000, 5000));
                events.ScheduleEvent(EVENT_FEAR, urand(3000, 7000));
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

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CHARGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 45.0f, true))
                                {
                                    me->getThreatManager().resetAllAggro();
                                    me->AddThreat(target, std::numeric_limits<float>::max());
                                    AttackStart(target);
                                    me->CastSpell(target, 91309, false);
                                }

                                events.ScheduleEvent(EVENT_CHARGE, urand(7000, 21000));
                            }
                            break;
                        case EVENT_FEAR:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 20, true))
                                    me->CastSpell(target, 29321, false);

                                events.ScheduleEvent(EVENT_FEAR, urand(7000, 21000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_shadowfang_teleporter : public CreatureScript
{
    public:
        npc_shadowfang_teleporter() : CreatureScript("npc_shadowfang_teleporter") { }

    private:
        enum
        {
            DINING_HALL             = 200,
            THE_COURTYARD           = 201,
            LOWER_OBSERVATORY       = 202,
            LORD_GODFREYS_CHAMBER   = 203,
        };

        bool OnGossipSelect(Player* player, Creature* /*creature*/, uint32 /*sender*/, uint32 action)
        {
            player->CLOSE_GOSSIP_MENU();

            switch (action)
            {
                case DINING_HALL:
                    player->TeleportTo(33, -261.507f, 2292.26f, 74.9996f, 2.7836f);
                    break;
                case THE_COURTYARD:
                    player->TeleportTo(33, -247.988f, 2251.93f, 100.892f, 3.4237f);
                    break;
                case LOWER_OBSERVATORY:
                    player->TeleportTo(33, -146.358f, 2172.93f, 127.953f, 5.7987f);
                    break;
                case LORD_GODFREYS_CHAMBER:
                    player->TeleportTo(33, -113.291f, 2160.04f, 155.679f, 6.0147f);
                    break;
            }

            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature)
        {
            if (player->IsInCombat())
                return false;

            if (InstanceScript* instance = creature->GetInstanceScript())
            {
                if (instance->GetBossState(TYPE_BARON_SILVERLAINE) == DONE)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "The Courtyard", GOSSIP_SENDER_MAIN, DINING_HALL);

                if (instance->GetBossState(TYPE_COMMANDER_SPRINGVALE) == DONE)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Dining Hall", GOSSIP_SENDER_MAIN, THE_COURTYARD);

                if (instance->GetBossState(TYPE_LORD_GODFREY) == DONE)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Lower Observatory", GOSSIP_SENDER_MAIN, LOWER_OBSERVATORY);

                if (instance->GetBossState(TYPE_LORD_WALDEN) == DONE)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Lord Godfrey's", GOSSIP_SENDER_MAIN, LORD_GODFREYS_CHAMBER);
            }

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }
};

class at_shadowfang_silverlaine_hall : public AreaTriggerScript
{
    public:
        at_shadowfang_silverlaine_hall() : AreaTriggerScript("at_shadowfang_silverlaine_hall") { }

    private:
        bool OnTrigger(Player* player, const AreaTriggerEntry* /*pAt*/)
        {
            if (player->GetTeam() == ALLIANCE)
            {
                if (InstanceScript* instance = player->GetInstanceScript())
                {
                    if (instance->GetBossState(TYPE_BARON_SILVERLAINE) == DONE && instance->GetData(TYPE_SHADOWFANG_EVENT) < SHADOWFANG_EVENT_SPRINGVALE_INTRO)
                    {
                        instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_SPRINGVALE_INTRO);

                        if (Creature* berserker = player->FindNearestCreature(47027, 30.f))
                            if (berserker->IsAIEnabled())
                                berserker->AI()->Talk(2);
                    }
                }
            }

            return true;
        }
};

class at_shadowfang_springvale_bridge : public AreaTriggerScript
{
    public:
        at_shadowfang_springvale_bridge() : AreaTriggerScript("at_shadowfang_springvale_bridge") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/)
        {
            if (player->GetTeam() == ALLIANCE)
                if (InstanceScript* instance = player->GetInstanceScript())
                    if (instance->GetBossState(TYPE_COMMANDER_SPRINGVALE) == DONE && instance->GetData(TYPE_SHADOWFANG_EVENT) < SHADOWFANG_EVENT_SPRINGVALE_BRIDGE)
                        instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_SPRINGVALE_BRIDGE);

            return true;
        }
};

class at_shadowfang_springvale_bridge_ivar : public AreaTriggerScript
{
    public:
        at_shadowfang_springvale_bridge_ivar() : AreaTriggerScript("at_shadowfang_springvale_bridge_ivar") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const*)
        {
            if (player->GetTeam() == ALLIANCE)
                if (InstanceScript* instance = player->GetInstanceScript())
                    if (instance->GetBossState(TYPE_COMMANDER_SPRINGVALE) == DONE && instance->GetData(TYPE_SHADOWFANG_EVENT) == SHADOWFANG_EVENT_SPRINGVALE_BRIDGE)
                        instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_SPRINGVALE_BRIDGE_DONE);

            return true;
        }
};

class at_shadowfang_godfrey_gate : public AreaTriggerScript
{
    public:
        at_shadowfang_godfrey_gate() : AreaTriggerScript("at_shadowfang_godfrey_gate") { }

    private:
        bool OnTrigger(Player* player, const AreaTriggerEntry* /*at*/)
        {
            if (!player->IsInCombat())
                if (InstanceScript* instance = player->GetInstanceScript())
                    if (instance->GetBossState(TYPE_LORD_WALDEN) == DONE && instance->GetData(TYPE_SHADOWFANG_EVENT) < SHADOWFANG_EVENT_GODGREY_INTRO)
                        instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_GODGREY_INTRO);

            return false;
        }
};

void AddSC_shadowfang_keep()
{
    new npc_shadowfang_deathstalker_commander_belmont();
    new npc_shadowfang_packleader_ivar_bloodfang();
    new npc_shadowfang_gargoyle();
    new npc_shadowfang_shadow_charger();
    new npc_shadowfang_teleporter();

    new at_shadowfang_gargoyle_fg();
    new at_shadowfang_gargoyle_sg();
    new at_shadowfang_silverlaine_hall();
    new at_shadowfang_springvale_bridge();
    new at_shadowfang_springvale_bridge_ivar();
    new at_shadowfang_godfrey_gate();

    new spell_shadowfang_haunting_spirits();
    new spell_shadowfang_shield_of_bones();
    new spell_shadowfang_consume_flesh();
}
