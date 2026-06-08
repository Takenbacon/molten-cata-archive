#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "hour_of_twilight.h"
#include "ScriptedSmoothEscortAI.h"
#include "CreatureTextMgr.h"
#include "ObjectVisitors.hpp"

enum
{
    ACTION_ARCURION_INTRO_SAY_SHAMAN            = -1,
    ACTION_INTRO_ELEMENTAL_DIED                 = -2,
    ACTION_ARCURION_INTRO_SAY_DESTROY_THEM_ALL  = -3,
    ACTION_ARCURION_INTRO_SAY_YOU_WILL_GO       = -4,
    ACTION_ARCURION_APPEAR                      = -5,
    ACTION_ARCURION_ENGAGED                     = -6,
    ACTION_ICY_TOMB                             = -7,
    ACTION_ICY_TOMB_DESTROYED                   = -8,
    ACTION_ARCURION_BELOW_30                    = -9,
    ACTION_ARCURION_DEFEATED                    = -10,
    ACTION_THRALL_MOVE_TO_ASIRA                 = -11,
};

const Position ArcurionSpawnVisualStalkerSP = { 4763.700f, 61.606f, 66.439f, 0.f };

const Position GlowingEyesStalkerSP = { 4838.124f, 89.120f, 125.591f, 0.f };

class boss_arcurion : public CreatureScript
{
    public:
        boss_arcurion() : CreatureScript("boss_arcurion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_ARCURION) { }

            enum
            {
                ACTION_INTRO_SAY_MERE_MORTAL    = 1,
                ACTION_INTRO_ATTACK_PLAYERS     = 2,
                ACTION_INIT_GLOWING_EYES        = 3,
                ACTION_SAY_YOU_ARE_NOTHING      = 4,

                EVENT_HAND_OF_FROST             = 1,
                EVENT_CHAINS_OF_FROST           = 2,
                EVENT_ICY_TOMB                  = 3,

                SAY_INTRO_SHAMAN                = 1,
                SAY_DESTROY_THEM_ALL            = 2,
                SAY_YOU_WILL_GO_NOWHERE         = 3,
                SAY_YOU_ARE_FOOL                = 4,
                SAY_YOU_ARE_MERE_MORTAL         = 5,
                EMOTE_TWILIGHT_FORCES           = 6,
                EMOTE_ICY_TOMB                  = 7,
                SAY_ICY_TOMB                    = 8,
                SAY_YOU_ARE_NOTHING             = 9,
                SAY_DIED                        = 10,
                SAY_KILL_PLAYER                 = 11,
            };

            ObjectGuid spawnStalkerGUID;
            ObjectGuid glowingEyesStalkerGUID;
            bool torrent;

            void InitializeAI()
            {
                Reset();
                me->setActive(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                me->SetControlled(true, UNIT_STATE_ROOT);
                me->SetDisableGravity(true);
                me->SetVisible(false);

                if (Creature* stalker = me->SummonCreature(57197, ArcurionSpawnVisualStalkerSP))
                    spawnStalkerGUID = stalker->GetGUID();

                if (Creature* glowingEye = me->SummonCreature(54599, GlowingEyesStalkerSP))
                    glowingEyesStalkerGUID = glowingEye->GetGUID();
            }

            void Reset()
            {
                _Reset();
                torrent = false;
            }

            void DespawnEvent()
            {
                if (Creature* stalker = ObjectAccessor::GetCreature(*me, glowingEyesStalkerGUID))
                {
                    stalker->CancelMissile(102187);
                    stalker->DespawnOrUnsummon();
                }

                if (Creature* stalker = ObjectAccessor::GetCreature(*me, spawnStalkerGUID))
                    stalker->DespawnOrUnsummon();

                summons.DespawnAll();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void EnterEvadeMode()
            {
                if (instance->GetData(TYPE_ARCURION_EVENT) == ARCURION_EVENT_ARCURION)
                    instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_FAIL);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ARCURION_INTRO_SAY_SHAMAN:
                        sCreatureTextMgr->SendChat(me, SAY_INTRO_SHAMAN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                        break;
                    case ACTION_ARCURION_INTRO_SAY_DESTROY_THEM_ALL:
                        sCreatureTextMgr->SendChat(me, SAY_DESTROY_THEM_ALL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                        break;
                    case ACTION_ARCURION_INTRO_SAY_YOU_WILL_GO:
                        sCreatureTextMgr->SendChat(me, SAY_YOU_WILL_GO_NOWHERE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                        break;
                    case ACTION_ARCURION_APPEAR:
                        {
                            if (Creature* stalker = ObjectAccessor::GetCreature(*me, spawnStalkerGUID))
                                stalker->CastSpell(stalker, 104767, false);

                            me->SetVisible(true);
                            sCreatureTextMgr->SendChat(me, SAY_YOU_ARE_FOOL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INIT_GLOWING_EYES), me->m_Events.CalculateTime(4000));
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_SAY_MERE_MORTAL), me->m_Events.CalculateTime(11000));
                        }
                        break;
                    case ACTION_INTRO_SAY_MERE_MORTAL:
                        sCreatureTextMgr->SendChat(me, SAY_YOU_ARE_MERE_MORTAL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_ATTACK_PLAYERS), me->m_Events.CalculateTime(10000));
                        break;
                    case ACTION_INIT_GLOWING_EYES:
                        {
                            if (Creature* stalker = ObjectAccessor::GetCreature(*me, glowingEyesStalkerGUID))
                                stalker->CastSpell(stalker, 102185, false, NULL, NULL, me->GetGUID());
                        }
                        break;
                    case ACTION_INTRO_ATTACK_PLAYERS:
                        {
                            me->SetDisableGravity(false);
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                            me->SetControlled(false, UNIT_STATE_ROOT);
                            me->SetInCombatWithZone();

                            if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                            {
                                if (thrall->IsAIEnabled())
                                    thrall->AI()->DoAction(ACTION_ARCURION_ENGAGED);

                                thrall->CombatStart(me, true);
                                thrall->AddThreat(me, 0.f);
                                me->AddThreat(thrall, 0.f);
                            }

                            EntryCheckPredicate pred(54600);
                            summons.DoAction(ACTION_ARCURION_ENGAGED, pred);
                            sCreatureTextMgr->SendChat(me, EMOTE_TWILIGHT_FORCES, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        }
                        break;
                    case ACTION_SAY_YOU_ARE_NOTHING:
                        sCreatureTextMgr->SendChat(me, SAY_YOU_ARE_NOTHING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case ACTION_ENCOUNTER_FAIL:
                        _Reset();
                        DespawnEvent();
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 57197:
                    case 54598:
                    case 54599:
                        return;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 57197:
                    case 54598:
                    case 54599:
                        return;
                    default:
                        summons.Despawn(summoned);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_HAND_OF_FROST, urand(1500, 3000));
                events.ScheduleEvent(EVENT_CHAINS_OF_FROST, urand(7500, 15000));
                events.ScheduleEvent(EVENT_ICY_TOMB, 40000);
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
                instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_ARCURION_FALL);
                sCreatureTextMgr->SendChat(me, SAY_DIED, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                if (Creature* stalker = ObjectAccessor::GetCreature(*me, glowingEyesStalkerGUID))
                {
                    stalker->RemoveAllAuras();
                    stalker->CancelMissile(102187);
                }

                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                    if (thrall->IsAIEnabled())
                        thrall->AI()->DoAction(ACTION_ARCURION_DEFEATED);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (!torrent && me->GetHealthPct() <= 30.f)
                {
                    torrent = true;
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->CastSpell(me, 104050, false);
                    events.Reset();
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_YOU_ARE_NOTHING), me->m_Events.CalculateTime(4500));

                    if (Creature* stalker = ObjectAccessor::GetCreature(*me, glowingEyesStalkerGUID))
                        stalker->RemoveAllAuras();

                    if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                    {
                        if (thrall->IsAIEnabled())
                            thrall->AI()->DoAction(ACTION_ARCURION_BELOW_30);

                        me->SetFacingTo(me->GetAngle(thrall));
                    }

                    return;
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HAND_OF_FROST:
                            me->CastSpell(me->GetVictim(), 102593, false);
                            events.ScheduleEvent(EVENT_HAND_OF_FROST, urand(2500, 5000));
                            break;
                        case EVENT_CHAINS_OF_FROST:
                            me->CastSpell((Unit*)NULL, 102582, false);
                            events.ScheduleEvent(EVENT_CHAINS_OF_FROST, urand(12000, 24000));
                            break;
                        case EVENT_ICY_TOMB:
                            {
                                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_THRALL)))
                                {
                                    if (thrall->IsAIEnabled())
                                        thrall->AI()->DoAction(ACTION_ICY_TOMB);

                                    me->CastSpell(thrall, 103252, false);
                                }

                                sCreatureTextMgr->SendChat(me, EMOTE_ICY_TOMB, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                sCreatureTextMgr->SendChat(me, SAY_ICY_TOMB, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                                events.ScheduleEvent(EVENT_ICY_TOMB, 40000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

const float ThrallIntroWP[24][3]=
{
    { 4927.141f, 302.085f, 97.651f }, // Intro
    { 4927.292f, 296.018f, 97.122f },

    { 4927.381f, 291.700f, 96.877f }, // Attack first wave
    { 4927.269f, 286.109f, 96.852f },
    { 4926.894f, 279.942f, 97.049f },
    { 4926.303f, 273.319f, 97.123f },
    { 4924.969f, 265.095f, 97.108f },
    { 4922.833f, 257.215f, 97.063f },
    { 4920.194f, 250.237f, 97.627f },
    { 4914.408f, 238.958f, 98.110f },
    { 4911.234f, 233.387f, 98.503f },
    { 4906.674f, 227.046f, 99.192f },

    { 4899.955f, 219.298f, 99.288f }, // Second Wave Summon point
    { 4896.797f, 213.323f, 99.223f },

    { 4894.104f, 207.759f, 99.599f }, // Third Wave Summon point
    { 4891.059f, 201.989f, 99.924f },
    { 4888.092f, 196.702f, 99.904f },
    { 4884.639f, 190.613f, 99.299f },
    { 4881.548f, 185.124f, 99.191f },
    { 4877.957f, 178.223f, 99.222f },
    { 4874.710f, 173.119f, 98.981f },
    { 4870.743f, 167.643f, 98.327f },
    { 4867.203f, 163.160f, 97.981f },
    { 4864.293f, 159.244f, 97.531f },
};

class npc_arcurion_thrall_intro : public CreatureScript
{
    public:
        npc_arcurion_thrall_intro() : CreatureScript("npc_arcurion_thrall_intro") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            if (action == GOSSIP_ACTION_INFO_DEF + 1)
            {
                if (InstanceScript* instance = player->GetInstanceScript())
                {
                    if (instance->GetData(TYPE_ARCURION_EVENT) == ARCURION_EVENT_NOT_STARTED)
                    {
                        instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_INTRO);
                        instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_INITIALIZE);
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
                MENU_ID_ARCURION_INTRO  = 13015,

                ACTION_START_EVENT      = 1,
            };

            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(TYPE_ARCURION_EVENT) == ARCURION_EVENT_NOT_STARTED)
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_ARCURION_INTRO, ACTION_START_EVENT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            player->PrepareQuestMenu(creature->GetGUID());
            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }

        struct creature_script_impl : public SmoothEscortAI
        {
            creature_script_impl(Creature* creature)
                : SmoothEscortAI(creature)
                , instance(creature->GetInstanceScript())
                , summons(creature)
                , activeWaveCreaturesCount(0)
                , passive(true)
                , reload(false)
                , waiting(false)
            { }

            enum
            {
                EVENT_LAVA_BURST                            = 1,

                EVENT_INTRO_THRALL_SAY_DRAGON_SOUL          = 1,
                EVENT_INTRO_ARCURION_SAY_SHAMAN             = 2,
                EVENT_INTRO_THRALL_SAY_HOW_DID              = 3,
                EVENT_INTRO_THRALL_BEGIN_MOVEMENT           = 4,
                EVENT_INTRO_THRALL_SAY_MAGIC                = 5,
                EVENT_INTRO_THRALL_SUMMON_WAVE_2            = 6,
                EVENT_INTRO_THRALL_SAY_LOOK_OUT             = 7,
                EVENT_INTRO_ARCURION_SAY_DESTROY_THEM_ALL   = 8,
                EVENT_INTRO_ARCURION_SAY_YOU_WILL_GO        = 9,
                EVENT_INTRO_HEALING_WAVE                    = 10,
                EVENT_INTRO_CONTINUE                        = 11,

                SAY_DRAGON_SOUL_INTRO                       = 1,
                SAY_HOW_DID_THEY_FIND                       = 2,
                SAY_WHAT_MAGIC_IS_THIS                      = 3,
                SAY_LOOK_OUT                                = 4,
                SAY_HURRY                                   = 5,
                SAY_ANOTHER_AMBUSH                          = 6,
                SAY_CATCH_YOUR_BREATH                       = 7,
                EMOTE_TOO_FAR                               = 8,

                PLAYERS_UNAVAILABLE                         = 1,
                PLAYERS_TOO_FAR_AWAY                        = 2,
                PLAYERS_AVAILABLE                           = 3,
            };

            InstanceScript* instance;
            SummonList summons;
            EventMap commonEvents;
            EventMap events;
            uint8 activeWaveCreaturesCount;
            uint8 playersStatus;
            bool passive;
            bool reload;
            bool waiting;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ARCURION_EVENT)
                {
                    switch (data)
                    {
                        case ARCURION_EVENT_INTRO:
                            commonEvents.ScheduleEvent(EVENT_INTRO_THRALL_SAY_DRAGON_SOUL, 1000);
                            break;
                        case ARCURION_EVENT_WAVE_1_DONE:
                            commonEvents.ScheduleEvent(EVENT_INTRO_HEALING_WAVE, 500);
                            break;
                        case ARCURION_EVENT_WAVE_2_DONE:
                            sCreatureTextMgr->SendChat(me, SAY_HURRY, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_INTRO_HEALING_WAVE, 500);
                            break;
                        case ARCURION_EVENT_WAVE_3_DONE:
                            commonEvents.ScheduleEvent(EVENT_INTRO_HEALING_WAVE, 500);
                            break;
                    }
                }
            }

            uint8 PlayersInDungeonStatus() const
            {
                uint8 status = PLAYERS_UNAVAILABLE;

                Map::PlayerList const &players = me->GetMap()->GetPlayers();

                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                {
                    if (Player* player = itr->GetSource())
                    {
                        if (!player->IsAlive() || player->IsGameMaster())
                            continue;

                        if (me->GetExactDist2dSq(player) < 400.f)
                            return PLAYERS_AVAILABLE;
                        else
                            status = PLAYERS_TOO_FAR_AWAY;
                    }
                }

                return status;
            }

            void WaypointReached(uint32 point)
            {
                switch (point)
                {
                    case 2:
                        {
                            if (instance->GetData(TYPE_ARCURION_EVENT) == ARCURION_EVENT_WAVE_1_SUMMONED)
                            {
                                SetEscortPaused(true);
                                instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_ENGAGE_THRALL);

                                if (Unit* target = me->SelectNearestTarget(100.f))
                                    AttackStart(target);
                            }
                        }
                        break;
                    case 12:
                        SetEscortPaused(true);
                        commonEvents.ScheduleEvent(EVENT_INTRO_THRALL_SAY_MAGIC, 1000);
                        break;
                    case 15:
                        instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_WAVE_3_SUMMONED);
                        sCreatureTextMgr->SendChat(me, SAY_ANOTHER_AMBUSH, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        break;
                    case 17:
                        {
                            if (instance->GetData(TYPE_ARCURION_EVENT) == ARCURION_EVENT_WAVE_3_SUMMONED)
                            {
                                SetEscortPaused(true);
                                instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_ENGAGE_THRALL);

                                if (Unit* target = me->SelectNearestTarget(100.f))
                                    AttackStart(target);
                            }
                        }
                        break;
                    case 23:
                        instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_ROAD_TO_ARCURION);
                        sCreatureTextMgr->SendChat(me, SAY_CATCH_YOUR_BREATH, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->UpdateEntry(55779);
                        me->SetOriginalEntry(55779);
                        me->AddAIState(AI_STATE_NEED_RELOAD);
                        break;
                    default:
                        {
                            switch (PlayersInDungeonStatus())
                            {
                                case PLAYERS_TOO_FAR_AWAY:
                                    sCreatureTextMgr->SendChat(me, EMOTE_TOO_FAR, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                case PLAYERS_UNAVAILABLE:
                                    SetEscortPaused(true);
                                    waiting = true;
                                    break;
                            }
                        }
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
                if (!passive)
                    SmoothEscortAI::MoveInLineOfSight(who);

                if ((reload || waiting) && !me->IsInCombat() && who->GetTypeId() == TYPEID_PLAYER && me->GetExactDist2dSq(who) < 25.f && !who->ToPlayer()->IsGameMaster())
                {
                    if (reload)
                    {
                        instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_INITIALIZE);

                        switch (instance->GetData(TYPE_ARCURION_EVENT))
                        {
                            case ARCURION_EVENT_WAVE_1_SUMMONED:
                                commonEvents.ScheduleEvent(EVENT_INTRO_THRALL_BEGIN_MOVEMENT, 4000);
                                break;
                            case ARCURION_EVENT_WAVE_1_DONE:
                                {
                                    for (uint8 i = 5; i < 24; ++i)
                                        AddWaypoint(i, ThrallIntroWP[i][0], ThrallIntroWP[i][1], ThrallIntroWP[i][2]);

                                    Start(true);
                                }
                                break;
                            case ARCURION_EVENT_WAVE_2_DONE:
                                {
                                    for (uint8 i = 13; i < 24; ++i)
                                        AddWaypoint(i, ThrallIntroWP[i][0], ThrallIntroWP[i][1], ThrallIntroWP[i][2]);

                                    Start(true);
                                }
                                break;
                            case ARCURION_EVENT_WAVE_3_DONE:
                                {
                                    for (uint8 i = 18; i < 24; ++i)
                                        AddWaypoint(i, ThrallIntroWP[i][0], ThrallIntroWP[i][1], ThrallIntroWP[i][2]);

                                    Start(true);
                                }
                                break;
                        }
                    }
                    else if (waiting)
                        SetEscortPaused(false);

                    reload = false;
                    waiting = false;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                events.ScheduleEvent(EVENT_LAVA_BURST, 0);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                commonEvents.Reset();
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
                        case EVENT_INTRO_THRALL_SAY_DRAGON_SOUL:
                            sCreatureTextMgr->SendChat(me, SAY_DRAGON_SOUL_INTRO, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_INTRO_ARCURION_SAY_SHAMAN, 7500);
                            break;
                        case EVENT_INTRO_ARCURION_SAY_SHAMAN:
                            {
                                if (Creature* arcurion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ARCURION)))
                                    if (arcurion->IsAIEnabled())
                                        arcurion->AI()->DoAction(ACTION_ARCURION_INTRO_SAY_SHAMAN);

                                me->SetFacingTo(4.712389f);
                                activeWaveCreaturesCount = 2;
                                instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_WAVE_1_SUMMONED);
                                commonEvents.ScheduleEvent(EVENT_INTRO_THRALL_SAY_HOW_DID, 20000);
                            }
                            break;
                        case EVENT_INTRO_THRALL_SAY_HOW_DID:
                            sCreatureTextMgr->SendChat(me, SAY_HOW_DID_THEY_FIND, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_INTRO_THRALL_BEGIN_MOVEMENT, 4000);
                            break;
                        case EVENT_INTRO_THRALL_BEGIN_MOVEMENT:
                            {
                                for (uint8 i = 0; i < 24; ++i)
                                    AddWaypoint(i, ThrallIntroWP[i][0], ThrallIntroWP[i][1], ThrallIntroWP[i][2]);

                                Start(true);
                            }
                            break;
                        case EVENT_INTRO_THRALL_SAY_MAGIC:
                            commonEvents.ScheduleEvent(EVENT_INTRO_THRALL_SUMMON_WAVE_2, 1000);
                            sCreatureTextMgr->SendChat(me, SAY_WHAT_MAGIC_IS_THIS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_INTRO_THRALL_SUMMON_WAVE_2:
                            instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_WAVE_2_SUMMONED);
                            commonEvents.ScheduleEvent(EVENT_INTRO_THRALL_SAY_LOOK_OUT, 1000);
                            break;
                        case EVENT_INTRO_THRALL_SAY_LOOK_OUT:
                            sCreatureTextMgr->SendChat(me, SAY_LOOK_OUT, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            commonEvents.ScheduleEvent(EVENT_INTRO_ARCURION_SAY_DESTROY_THEM_ALL, 500);
                            break;
                        case EVENT_INTRO_ARCURION_SAY_DESTROY_THEM_ALL:
                            {
                                if (Creature* arcurion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ARCURION)))
                                    if (arcurion->IsAIEnabled())
                                        arcurion->AI()->DoAction(ACTION_ARCURION_INTRO_SAY_DESTROY_THEM_ALL);

                                commonEvents.ScheduleEvent(EVENT_INTRO_ARCURION_SAY_YOU_WILL_GO, 5000);
                            }
                            break;
                        case EVENT_INTRO_ARCURION_SAY_YOU_WILL_GO:
                            {
                                if (Creature* arcurion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ARCURION)))
                                    if (arcurion->IsAIEnabled())
                                        arcurion->AI()->DoAction(ACTION_ARCURION_INTRO_SAY_YOU_WILL_GO);
                            }
                            break;
                        case EVENT_INTRO_HEALING_WAVE:
                            me->CastSpell(me, 103641, false);
                            commonEvents.ScheduleEvent(EVENT_INTRO_CONTINUE, 4500);
                            break;
                        case EVENT_INTRO_CONTINUE:
                            SetEscortPaused(false);
                            break;
                    }
                }

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_LAVA_BURST)
                {
                    me->CastSpell((Unit*)NULL, 102475, false);
                    events.ScheduleEvent(EVENT_LAVA_BURST, 2000);
                }
            }
        };
};

const Position ArcurionEncounterPos = { 4786.814f, 77.91602f, 70.86417f, 3.732f};

class npc_arcurion_thrall_fight : public CreatureScript
{
    public:
        npc_arcurion_thrall_fight() : CreatureScript("npc_arcurion_thrall_fight") { }

    private:
        enum
        {
            MENU_ID_ARCURION_ALIVE  = 13183,
            MENU_ID_ARCURION_FALL   = 13164,

            TEXT_ID_ARCURION_ALIVE  = 18583,
            TEXT_ID_ARCURION_FALL   = 18555,

            OPTION_TO_ARCURION      = 1,
            OPTION_TO_ASIRA         = 2,
        };

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
            {
                switch (action)
                {
                    case GOSSIP_ACTION_INFO_DEF + OPTION_TO_ARCURION:
                    {
                            if (instance->GetData(TYPE_ARCURION_EVENT) == ARCURION_EVENT_ROAD_TO_ARCURION)
                            {
                                instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_ARCURION);
                                instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_INITIALIZE);
                            }
                        }
                        break;
                    case GOSSIP_ACTION_INFO_DEF + OPTION_TO_ASIRA:
                        {
                            if (instance->GetData(TYPE_ARCURION_EVENT) == ARCURION_EVENT_ARCURION_FALL)
                            {
                                instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_ARCURION_TO_ASIRA);

                                if (creature->IsAIEnabled())
                                    creature->AI()->DoAction(ACTION_THRALL_MOVE_TO_ASIRA);
                            }
                        }
                        break;
                }
            }

            player->CLOSE_GOSSIP_MENU();
            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            uint32 textId = TEXT_ID_ARCURION_ALIVE;

            if (InstanceScript* instance = player->GetInstanceScript())
            {
                switch (instance->GetData(TYPE_ARCURION_EVENT))
                {
                    case ARCURION_EVENT_ROAD_TO_ARCURION:
                        player->ADD_GOSSIP_ITEM_DB(MENU_ID_ARCURION_ALIVE, OPTION_TO_ARCURION, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_TO_ARCURION);
                        break;
                    case ARCURION_EVENT_ARCURION_FALL:
                        textId = TEXT_ID_ARCURION_FALL;
                        player->ADD_GOSSIP_ITEM_DB(MENU_ID_ARCURION_FALL, OPTION_TO_ASIRA, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_TO_ASIRA);
                        break;
                }
            }

            player->PrepareQuestMenu(creature->GetGUID());
            player->SEND_GOSSIP_MENU(textId, creature->GetGUID());
            return true;
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , summons(creature)
                , reload(false)
            { }

            enum
            {
                EVENT_LOOK_AT_ARCURION              = 1,
                EVENT_SAY_SHOW_YOURSELF             = 2,
                EVENT_ARCURION_APPEAR               = 3,
                EVENT_SAY_WE_ARE_SURROUNDED         = 4,
                EVENT_LAVA_BURST                    = 5,
                EVENT_LAVA_BURST_ON_ARCURION        = 6,
                EVENT_FREE_FROM_TOMB                = 7,
                EVENT_SAY_DISCOVERED                = 8,
                EVENT_MOVE_TO_ICE_WALL              = 9,
                EVENT_DESTROY_ICE_WALL              = 10,
                EVENT_CHOST_WOLF_FORM               = 11,
                EVENT_MOVE_TO_ASIRA                 = 12,
                EVENT_ON_POSITION                   = 13,
                EVENT_UPDATE_ENTRY                  = 14,

                SAY_SHOW_YOURSELF                   = 1,
                SAY_WE_ARE_SURROUNDED               = 2,
                SAY_ALMOST_GOT_HIM                  = 3,
                SAY_DISCOVERED                      = 4,
                SAY_FOLLOW_ME                       = 5,

                ENCOUNTER_STATE_NONE                = 0x0,
                ENCOUNTER_STATE_THRALL_IN_BLOCK     = 0x1,
                ENCOUNTER_STATE_ARCURION_BELOW_30   = 0x2,
            };

            InstanceScript* instance;
            EventMap events;
            SummonList summons;
            uint8 encounterState;
            bool reload;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                SetCombatMovement(false);
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                summons.DespawnAll();
                events.CancelEvent(EVENT_LAVA_BURST);
                encounterState = ENCOUNTER_STATE_NONE;
            }

            void AddEncounterState(uint32 state)
            {
                encounterState |= state;
            }

            bool HasEncounterState(const uint32 state) const
            {
                return (encounterState & state);
            }

            void ClearEncounterState(uint32 state)
            {
                encounterState &= ~state;
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ARCURION_EVENT && data == ARCURION_EVENT_ARCURION)
                {
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                    me->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                    events.ScheduleEvent(EVENT_LOOK_AT_ARCURION, me->GetSplineDuration());
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ARCURION_ENGAGED:
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                        events.ScheduleEvent(EVENT_SAY_WE_ARE_SURROUNDED, 1000);
                        events.ScheduleEvent(EVENT_LAVA_BURST, 1000);
                        break;
                    case ACTION_ICY_TOMB:
                        AddEncounterState(ENCOUNTER_STATE_THRALL_IN_BLOCK);
                        events.CancelEvent(EVENT_LAVA_BURST);
                        break;
                    case ACTION_ENCOUNTER_FAIL:
                        summons.DespawnAll();
                        break;
                    case ACTION_ICY_TOMB_DESTROYED:
                        events.ScheduleEvent(EVENT_FREE_FROM_TOMB, 1000);
                        break;
                    case ACTION_ARCURION_BELOW_30:
                        {
                            AddEncounterState(ENCOUNTER_STATE_ARCURION_BELOW_30);

                            if (HasEncounterState(ENCOUNTER_STATE_THRALL_IN_BLOCK))
                                me->CastSpell((Unit*)NULL, 103921, false);
                            else
                                FocusAttackOnArcurion();
                        }
                        break;
                    case ACTION_ARCURION_DEFEATED:
                        me->RemoveAllAuras();
                        me->CombatStop(true);
                        me->StopMoving();
                        me->SetFacingTo(3.685f);
                        events.Reset();
                        events.ScheduleEvent(EVENT_SAY_DISCOVERED, 7000);
                        break;
                    case ACTION_THRALL_MOVE_TO_ASIRA:
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                        events.ScheduleEvent(EVENT_MOVE_TO_ICE_WALL, 0);
                        break;
                    case ACTION_THRALL_RELOAD:
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                        reload = true;
                        break;
                }
            }

            void FocusAttackOnArcurion()
            {
                me->CastSpell((Unit*)NULL, 102108, false);
                me->CastSpell((Unit*)NULL, 103834, false);
                me->CastSpell((Unit*)NULL, 103905, false);
                sCreatureTextMgr->SendChat(me, SAY_ALMOST_GOT_HIM, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                events.Reset();
                events.ScheduleEvent(EVENT_LAVA_BURST_ON_ARCURION, 10000);
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (reload && !me->IsInCombat() && who->GetTypeId() == TYPEID_PLAYER && me->GetExactDist2dSq(who) < 25.f && !who->ToPlayer()->IsGameMaster())
                {
                    if (reload)
                    {
                        reload = false;
                        instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_INITIALIZE);

                        if (instance->GetData(TYPE_ARCURION_EVENT) == ARCURION_EVENT_FROST_WALL_DESTROYED)
                            events.ScheduleEvent(EVENT_CHOST_WOLF_FORM, 0);
                    }
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                summons.DespawnAll();
                events.Reset();
                ClearEncounterState(ENCOUNTER_STATE_ARCURION_BELOW_30);

                if (HasEncounterState(ENCOUNTER_STATE_THRALL_IN_BLOCK))
                    events.ScheduleEvent(EVENT_FREE_FROM_TOMB, 0);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_LOOK_AT_ARCURION:
                            me->SetFacingTo(ArcurionEncounterPos.GetOrientation());
                            me->SetHomePosition(ArcurionEncounterPos);
                            events.ScheduleEvent(EVENT_SAY_SHOW_YOURSELF, 1000);
                            break;
                        case EVENT_SAY_SHOW_YOURSELF:
                            sCreatureTextMgr->SendChat(me, SAY_SHOW_YOURSELF, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_ARCURION_APPEAR, 2500);
                            break;
                        case EVENT_ARCURION_APPEAR:
                            {
                                if (Creature* arcurion = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_ARCURION)))
                                    if (arcurion->IsAIEnabled())
                                        arcurion->AI()->DoAction(ACTION_ARCURION_APPEAR);
                            }
                            break;
                        case EVENT_SAY_WE_ARE_SURROUNDED:
                            sCreatureTextMgr->SendChat(me, SAY_WE_ARE_SURROUNDED, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_LAVA_BURST:
                            me->CastSpell((Unit*)NULL, 102475, false);
                            events.ScheduleEvent(EVENT_LAVA_BURST, 2000);
                            break;
                        case EVENT_FREE_FROM_TOMB:
                            {
                                me->RemoveAura(103251);
                                ClearEncounterState(ENCOUNTER_STATE_THRALL_IN_BLOCK);

                                if (HasEncounterState(ENCOUNTER_STATE_ARCURION_BELOW_30))
                                    FocusAttackOnArcurion();
                                else
                                    events.ScheduleEvent(EVENT_LAVA_BURST, 250);
                            }
                            break;
                        case EVENT_LAVA_BURST_ON_ARCURION:
                            me->CastSpell((Unit*)NULL, 103923, false);
                            events.ScheduleEvent(EVENT_LAVA_BURST_ON_ARCURION, 3000);
                            break;
                        case EVENT_SAY_DISCOVERED:
                            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                            sCreatureTextMgr->SendChat(me, SAY_DISCOVERED, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            break;
                        case EVENT_MOVE_TO_ICE_WALL:
                            me->GetMotionMaster()->MoveSplinePath(2, false, false, 0.f, false, false);
                            events.ScheduleEvent(EVENT_DESTROY_ICE_WALL, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_DESTROY_ICE_WALL:
                            me->CastSpell((Unit*)NULL, 104540, false);
                            events.ScheduleEvent(EVENT_CHOST_WOLF_FORM, 5000);
                            break;
                        case EVENT_CHOST_WOLF_FORM:
                            me->CastSpell(me, 2645, false);
                            events.ScheduleEvent(EVENT_MOVE_TO_ASIRA, 2500);
                            break;
                        case EVENT_MOVE_TO_ASIRA:
                            me->GetMotionMaster()->MoveSplinePath(3, false, false, 0.f, false, false);
                            sCreatureTextMgr->SendChat(me, SAY_FOLLOW_ME, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_ON_POSITION, me->GetSplineDuration() + 1000);
                            break;
                        case EVENT_ON_POSITION:
                            me->RemoveAllAuras();
                            instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_DONE);
                            events.ScheduleEvent(EVENT_UPDATE_ENTRY, 500);
                            break;
                        case EVENT_UPDATE_ENTRY:
                            me->UpdateEntry(54972);
                            me->SetOriginalEntry(54972);
                            me->AddAIState(AI_STATE_NEED_RELOAD);
                            break;
                    }
                }
            }
        };
};

class npc_arcurion_icy_tomb : public CreatureScript
{
    public:
        npc_arcurion_icy_tomb() : CreatureScript("npc_arcurion_icy_tomb") { }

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
                ACTION_DEATH = 1,
            };

            bool death;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
                Reset();
            }

            void Reset()
            {
                death = false;
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = 0;

                    if (!death)
                    {
                        death = true;
                        me->CastSpell((Unit*)NULL, 102722, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DEATH), me->m_Events.CalculateTime(1000));
                    }
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_DEATH)
                {
                    me->Kill(me);
                    me->DespawnOrUnsummon(2000);
                }
            }
        };
};

class npc_arcurion_frozen_servitor_intro : public CreatureScript
{
    public:
        npc_arcurion_frozen_servitor_intro() : CreatureScript("npc_arcurion_frozen_servitor_intro") { }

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
                EVENT_ICY_BOULDER       = 1,

                ACTION_ACTIVATE         = 1,
                ACTION_ACTIVATE_EXTRA   = 2,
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

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_SUMMONED_TRASH_ID)
                {
                    switch (data)
                    {
                        case 1:
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ACTIVATE), me->m_Events.CalculateTime(1000));
                            break;
                        case 2:
                            me->SetReactState(REACT_PASSIVE);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ACTIVATE_EXTRA), me->m_Events.CalculateTime(1000));
                            break;
                    }
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ACTIVATE:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        break;
                    case ACTION_ACTIVATE_EXTRA:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->SetInCombatWithZone();
                        break;
                }
            }

            void EnterCombat(Unit* who)
            {
                events.ScheduleEvent(EVENT_ICY_BOULDER, urand(3500, 7000));

                if (instance->GetData(TYPE_ARCURION_MINION) == NOT_STARTED)
                {
                    instance->SetData(TYPE_ARCURION_MINION, IN_PROGRESS);
                    instance->SetGuidData(TYPE_ARCURION_MINION_ATTACKER, who->GetGUID());
                } 
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                instance->SetData(TYPE_ARCURION_MINION, DONE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ICY_BOULDER)
                {
                    me->CastSpell((Unit*)NULL, 105432, false);
                    events.ScheduleEvent(EVENT_ICY_BOULDER, urand(3500, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_arcurion_crystalline_elemental_intro : public CreatureScript
{
    public:
        npc_arcurion_crystalline_elemental_intro() : CreatureScript("npc_arcurion_crystalline_elemental_intro") { }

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
                EVENT_IMPALE            = 1,

                ACTION_ACTIVATE         = 1,
                ACTION_ACTIVATE_EXTRA   = 2,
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

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_SUMMONED_TRASH_ID)
                {
                    switch (data)
                    {
                        case 1:
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ACTIVATE), me->m_Events.CalculateTime(1000));
                            break;
                        case 2:
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ACTIVATE_EXTRA), me->m_Events.CalculateTime(1000));
                            break;
                        case 3:
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            me->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                            break;
                    }
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ACTIVATE_EXTRA:
                        me->SetInCombatWithZone();
                        instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_ENGAGE_THRALL);
                    case ACTION_ACTIVATE:
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        break;
                }
            }

            void EnterCombat(Unit* who)
            {
                events.ScheduleEvent(EVENT_IMPALE, urand(3500, 7000));

                if (instance->GetData(TYPE_ARCURION_MINION) == NOT_STARTED)
                {
                    instance->SetData(TYPE_ARCURION_MINION, IN_PROGRESS);
                    instance->SetGuidData(TYPE_ARCURION_MINION_ATTACKER, who->GetGUID());
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                instance->SetData(TYPE_ARCURION_MINION, DONE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_IMPALE)
                {
                    me->CastSpell(me->GetVictim(), 104019, false);
                    events.ScheduleEvent(EVENT_IMPALE, urand(3500, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_arcurion_frozen_shard_intro : public CreatureScript
{
    public:
        npc_arcurion_frozen_shard_intro() : CreatureScript("npc_arcurion_frozen_shard_intro") { }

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
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                Reset();
            }

            void EnterCombat(Unit* who)
            {
                if (instance->GetData(TYPE_ARCURION_MINION) == NOT_STARTED)
                {
                    instance->SetData(TYPE_ARCURION_MINION, IN_PROGRESS);
                    instance->SetGuidData(TYPE_ARCURION_MINION_ATTACKER, who->GetGUID());
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                instance->SetData(TYPE_ARCURION_MINION, DONE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_arcurion_frozen_servitor_fight : public CreatureScript
{
    public:
        npc_arcurion_frozen_servitor_fight() : CreatureScript("npc_arcurion_frozen_servitor_fight") { }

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
                EVENT_ICY_BOULDER = 1,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                SetCombatMovement(false);
                SetImmuneToPullPushEffects(true);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                me->setActive(true);
                Reset();
            }

            void Reset()
            {
                me->CastSpell(me, 102300, false);
                events.Reset();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ARCURION_ENGAGED)
                    me->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_ICY_BOULDER, 0);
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

                if (events.ExecuteEvent() == EVENT_ICY_BOULDER)
                {
                    me->CastSpell((Unit*)NULL, 105432, false);
                    events.ScheduleEvent(EVENT_ICY_BOULDER, 3500);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_arcurion_dummy_selector : public SpellScriptLoader
{
    public:
        spell_arcurion_dummy_selector() : SpellScriptLoader("spell_arcurion_dummy_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CastSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CastSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_arcurion_frozen_servitor_spawn_aura : public SpellScriptLoader
{
    public:
        spell_arcurion_frozen_servitor_spawn_aura() : SpellScriptLoader("spell_arcurion_frozen_servitor_spawn_aura") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            class ServitorCheck
            {
                public:
                    ServitorCheck() { }

                    bool operator()(Creature* creature)
                    {
                        return (creature->IsAlive() && creature->GetEntry() == 54598 && !creature->HasAura(102443));
                    }
            };

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                // TODO: this is hack, need to find generic solution
                PreventDefaultAction();
                Unit* target = GetTarget();
                Unit* caster = GetCaster();

                if (target && caster)
                {
                    std::list<Creature*> targets;
                    ServitorCheck checker;
                    Trinity::CreatureListSearcher<ServitorCheck> searcher(caster, targets, checker);
                    Trinity::VisitAllNearbyObjects(caster, 200.f, searcher);

                    if (!targets.empty())
                    {
                        Creature* spellTarget = Trinity::Containers::SelectRandomContainerElement(targets);
                        target->CastSpell(spellTarget, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true, NULL, NULL, caster->GetGUID());
                    }
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};


class spell_arcurion_lava_burst : public SpellScriptLoader
{
    public:
        spell_arcurion_lava_burst() : SpellScriptLoader("spell_arcurion_lava_burst") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CheckTarget(WorldObject*& target)
            {
                if (Unit* caster = GetCaster())
                    caster->SetFacingTo(caster->GetAngle(target));
            }

            void Register()
            {
                OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_script_impl::CheckTarget, EFFECT_0, TARGET_UNIT_NEARBY_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_arcurion_icy_tomb_removed : public SpellScriptLoader
{
    public:
        spell_arcurion_icy_tomb_removed() : SpellScriptLoader("spell_arcurion_icy_tomb_removed") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_ICY_TOMB_DESTROYED);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_arcurion_lava_barrage_destroy_ice_wall : public SpellScriptLoader
{
    public:
        spell_arcurion_lava_barrage_destroy_ice_wall() : SpellScriptLoader("spell_arcurion_lava_barrage_destroy_ice_wall") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    if (InstanceScript* instance = caster->GetInstanceScript())
                        instance->SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_FROST_WALL_DESTROYED);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_arcurion()
{
    new boss_arcurion();
    new npc_arcurion_thrall_intro();
    new npc_arcurion_thrall_fight();
    new npc_arcurion_icy_tomb();
    new npc_arcurion_frozen_servitor_intro();
    new npc_arcurion_crystalline_elemental_intro();
    new npc_arcurion_frozen_shard_intro();
    new npc_arcurion_frozen_servitor_fight();

    new spell_arcurion_dummy_selector();
    new spell_arcurion_frozen_servitor_spawn_aura();
    new spell_arcurion_lava_burst();
    new spell_arcurion_icy_tomb_removed();
    new spell_arcurion_lava_barrage_destroy_ice_wall();
}
