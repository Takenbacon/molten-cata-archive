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

#include "ScriptedGossip.h"
#include "ScriptedEscortAI.h"
#include "old_hillsbrad.h"

enum Erozion
{
    QUEST_ENTRY_HILLSBRAD       = 10282,
    QUEST_ENTRY_DIVERSION       = 10283,
    QUEST_ENTRY_ESCAPE          = 10284,
    QUEST_ENTRY_RETURN          = 10285,
    ITEM_ENTRY_BOMBS            = 25853,

    ENTRY_THRALL                = 17876,

    ACTION_ER_OUTRO_RP_1        = 0,
    ACTION_ER_OUTRO_RP_2        = 1,
    ACTION_ER_OUTRO_RP_3        = 2,
    ACTION_ER_OUTRO_RP_4        = 3,
    ACTION_ER_OUTRO_RP_5        = 4,
    ACTION_ER_OUTRO_RP_6        = 5,

    SPELL_SPAWN_GENERIC         = 34427,
    SPELL_MEMORY_WIPE           = 33336,
    SPELL_MEMORY_RESUME         = 33337,

    SAY_OUTRO_1                 = 0,
    SAY_OUTRO_2                 = 1,
    SAY_OUTRO_3                 = 2
};

#define GOSSIP_HELLO_EROZION1   "I need a pack of Incendiary Bombs."
#define GOSSIP_HELLO_EROZION2   "Can you teleport me?"

/*######
## npc_erozion
######*/

class npc_erozion : public CreatureScript
{
public:
    npc_erozion() : CreatureScript("npc_erozion") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_INFO_DEF+1)
        {
            player->AddItem(ITEM_ENTRY_BOMBS, true);
            player->SEND_GOSSIP_MENU(9515, creature->GetGUID());
        }
        if (action == GOSSIP_ACTION_INFO_DEF+2)
        {
            player->CLOSE_GOSSIP_MENU();
        }
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        InstanceScript* instance = creature->GetInstanceScript();
        if (instance->GetData(TYPE_BARREL_DIVERSION) != DONE && !player->HasItemCount(ITEM_ENTRY_BOMBS))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_HELLO_EROZION1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+1);

        if (player->GetQuestStatus(QUEST_ENTRY_RETURN) == QUEST_STATUS_COMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_HELLO_EROZION2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+2);

        player->SEND_GOSSIP_MENU(9778, creature->GetGUID());

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void IsSummonedBy(Unit* summoner) override
        {
            if (summoner && summoner->GetTypeId() == TYPEID_UNIT && summoner->ToCreature()->GetEntry() == ENTRY_THRALL)
                DoAction(ACTION_ER_OUTRO_RP_1);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_ER_OUTRO_RP_1:
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    DoCast(SPELL_SPAWN_GENERIC);
                    Talk(SAY_OUTRO_1);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ER_OUTRO_RP_2), me->m_Events.CalculateTime(5000));
                    break;
                case ACTION_ER_OUTRO_RP_2:
                    DoCast(SPELL_MEMORY_WIPE);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ER_OUTRO_RP_3), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_ER_OUTRO_RP_3:
                    Talk(SAY_OUTRO_2);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ER_OUTRO_RP_4), me->m_Events.CalculateTime(8000));
                    break;
                case ACTION_ER_OUTRO_RP_4:
                    Talk(SAY_OUTRO_3);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ER_OUTRO_RP_5), me->m_Events.CalculateTime(6000));
                    break;
                case ACTION_ER_OUTRO_RP_5:
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    DoCast(SPELL_MEMORY_RESUME);
                    if (Creature* thrall = me->FindNearestCreature(ENTRY_THRALL, 50.0f))
                        thrall->AI()->DoAction(16);
                    break;
            }
        }
    };
};

/*######
## npc_thrall_old_hillsbrad
######*/

enum ThrallOldHillsbrad
{
    // Thrall texts
    SAY_TH_START_EVENT_PART1    = 0,
    SAY_TH_ARMORY               = 1,
    SAY_TH_SKARLOC_MEET         = 2,
    SAY_TH_SKARLOC_TAUNT        = 3,
    SAY_TH_START_EVENT_PART2    = 4,
    SAY_TH_MOUNTS_UP            = 5,
    SAY_TH_CHURCH_END           = 6,
    SAY_TH_MEET_TARETHA         = 7,
    SAY_TH_EPOCH_WONDER         = 8,
    SAY_TH_EPOCH_KILL_TARETHA   = 9,
    SAY_TH_EVENT_COMPLETE       = 10,
    SAY_TH_RANDOM_LOW_HP        = 11,
    SAY_TH_RANDOM_DIE           = 12,
    SAY_TH_RANDOM_AGGRO         = 13,
    SAY_TH_RANDOM_KILL          = 14,
    SAY_TH_LEAVE_COMBAT         = 15,
    SAY_TH_STARTLE_HORSE        = 16,
    SAY_TH_CALM_HORSE           = 17,
    SAY_TH_BARN_DONE            = 18,
    SAY_TH_OUTRO_1              = 19,
    SAY_TH_OUTRO_2              = 20,

    // Taretha texts
    SAY_TA_FREE                 = 0,
    SAY_TA_ESCAPED              = 1,
    SAY_TA_OUTRO                = 2,
    SAY_TA_END                  = 3,

    // Misc texts
    SAY_ARMORER_GUARDS          = 0,

    // Misc for Thrall
    SPELL_KNOCKOUT              = 32890,    // Used against Durnholde Armorer

    SPELL_STRIKE                = 14516,
    SPELL_SHIELD_BLOCK          = 12169,

    EVENT_STRIKE                = 1,
    EVENT_SHIELD_BLOCK          = 2,

    SPELL_SUMMON_EROZION_IMAGE  = 33954,    // If thrall dies during escort?

    THRALL_WEAPON_ITEM          = 927,
    THRALL_WEAPON_INFO          = 218169346,
    THRALL_SHIELD_ITEM          = 2129,
    THRALL_SHIELD_INFO          = 234948100,
    THRALL_MODEL_UNEQUIPPED     = 17292,
    THRALL_MODEL_EQUIPPED       = 18165,

    // Misc Creature entries
    ENTRY_ARMORER               = 18764,
    ENTRY_SKARLOC               = 17862,

    NPC_RIFLE                   = 17820,
    NPC_WARDEN                  = 17833,
    NPC_VETERAN                 = 17860,
    NPC_WATCHMAN                = 17814,
    NPC_SENTRY                  = 17815,

    NPC_GUARDSMAN               = 18092,
    NPC_PROTECTOR               = 18093,
    NPC_LOOKOUT                 = 18094,

    SKARLOC_MOUNT               = 18798,
    SKARLOC_MOUNT_MODEL         = 18223,
    EROZION_ENTRY               = 18723,
    ENTRY_EPOCH                 = 18096,
    ENTRY_TARETHA               = 18887,

    GOSSIP_ID_START             = 9090,
    GOSSIP_ID_SKARLOC1          = 9614,     // I'm glad Taretha is alive. We now must find a way to free her...
    GOSSIP_ID_SKARLOC2          = 9579,     // What do you mean by this? Is Taretha in danger?
    GOSSIP_ID_SKARLOC3          = 9580,
    GOSSIP_ID_TARREN            = 9597,     // Tarren mill is beyond these trees
    GOSSIP_ID_COMPLETE          = 9578,     // Thank you friends, I owe my freedom to you. Where is Taretha? I hoped to see her

    ACTION_ARMORER_RP_1         = 0,
    ACTION_ARMORER_RP_2         = 1,
    ACTION_ARMORER_RP_3         = 2,

    ACTION_REACH_TARREN_MILL    = 3,

    ACTION_BARN_RP_1            = 4,
    ACTION_BARN_RP_2            = 5,
    ACTION_BARN_RP_3            = 6,

    ACTION_CHURCH_RP_1          = 7,

    ACTION_INN_RP_1             = 8,
    ACTION_INN_RP_2             = 9,
    ACTION_INN_RP_3             = 10,
    ACTION_INN_RP_4             = 11,

    ACTION_OUTRO_RP_1           = 12,
    ACTION_OUTRO_RP_2           = 13,
    ACTION_OUTRO_RP_3           = 14,
    ACTION_OUTRO_RP_4           = 15,
    ACTION_OUTRO_RP_5           = 16,
    ACTION_OUTRO_DONE           = 17,

    ACTION_TARETHA_START_ESCORT = 0,
    ACTION_TARETHA_TALK_1       = 1,
    ACTION_TARETHA_TALK_2       = 2,
    ACTION_TARETHA_DONE         = 3,

    QUEST_ESCAPE_FROM_DURNHOLDE = 10284,
    QUEST_ESCAPE_KILL_CREDIT    = 20156
};

enum CheckPoints
{
    CHECKPOINT_1                = 1,        // WP 30 (After Skarloc)
    CHECKPOINT_2                = 2,        // WP 60 (Near Tarren Mill)
    CHECKPOINT_3                = 3         // WP 95 (At Taretha)
};

#define SPEED_WALK              (0.5f)
#define SPEED_RUN               (1.0f)
#define SPEED_MOUNT             (1.6f)

class npc_thrall_old_hillsbrad : public CreatureScript
{
public:
    npc_thrall_old_hillsbrad() : CreatureScript("npc_thrall_old_hillsbrad") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_thrall_old_hillsbradAI>(creature);
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();

        InstanceScript* instance = creature->GetInstanceScript();

        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF+1:
                player->CLOSE_GOSSIP_MENU();

                if (instance)
                {
                    instance->SetData(TYPE_THRALL_EVENT, IN_PROGRESS);
                    instance->SetData(TYPE_THRALL_PART1, IN_PROGRESS);
                }

                creature->AI()->Talk(SAY_TH_START_EVENT_PART1);

                if (GameObject* go = creature->FindNearestGameObject(184393, 20.0f))
                    go->SetGoState(GO_STATE_ACTIVE);

                if (npc_escortAI* pEscortAI = CAST_AI(npc_thrall_old_hillsbrad::npc_thrall_old_hillsbradAI, creature->AI()))
                {
                    pEscortAI->Start(true, true, player->GetGUID());
                    pEscortAI->SetDespawnAtEnd(false);
                    pEscortAI->SetDespawnAtFar(false);
                }
                break;
            case GOSSIP_ACTION_INFO_DEF+2:
                player->ADD_GOSSIP_ITEM_DB(7499, 3, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 20);
                player->SEND_GOSSIP_MENU(GOSSIP_ID_SKARLOC2, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF+20:
                player->SEND_GOSSIP_MENU(GOSSIP_ID_SKARLOC3, creature->GetGUID());

                if (instance)
                    instance->SetData(TYPE_THRALL_PART2, IN_PROGRESS);

                creature->AI()->Talk(SAY_TH_START_EVENT_PART2);

                ENSURE_AI(npc_thrall_old_hillsbrad::npc_thrall_old_hillsbradAI, creature->AI())->StartWP();
                break;
            case GOSSIP_ACTION_INFO_DEF+3:
                player->CLOSE_GOSSIP_MENU();

                if (instance)
                    instance->SetData(TYPE_THRALL_PART3, IN_PROGRESS);

                ENSURE_AI(npc_thrall_old_hillsbrad::npc_thrall_old_hillsbradAI, creature->AI())->StartWP();
                break;
        }

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->IsQuestGiver())
        {
            player->PrepareQuestMenu(creature->GetGUID());
            player->SendPreparedQuest(creature->GetGUID());
        }

        InstanceScript* instance = creature->GetInstanceScript();

        if (instance)
        {
            if (instance->GetData(TYPE_BARREL_DIVERSION) == DONE && instance->GetData(TYPE_THRALL_EVENT) == NOT_STARTED)
            {
                player->ADD_GOSSIP_ITEM_DB(7499, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                player->SEND_GOSSIP_MENU(GOSSIP_ID_START, creature->GetGUID());
            }
            else if (instance->GetData(TYPE_THRALL_PART1) == DONE && instance->GetData(TYPE_THRALL_PART2) == NOT_STARTED)
            {
                player->ADD_GOSSIP_ITEM_DB(7499, 1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                player->SEND_GOSSIP_MENU(GOSSIP_ID_SKARLOC1, creature->GetGUID());
            }
            else if (instance->GetData(TYPE_THRALL_PART2) == DONE && instance->GetData(TYPE_THRALL_PART3) == NOT_STARTED)
            {
                player->ADD_GOSSIP_ITEM_DB(7499, 2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                player->SEND_GOSSIP_MENU(GOSSIP_ID_TARREN, creature->GetGUID());
            }
            else
                player->SEND_GOSSIP_MENU(GOSSIP_ID_START, creature->GetGUID());
        }

        return true;
    }

    struct npc_thrall_old_hillsbradAI : public npc_escortAI
    {
        npc_thrall_old_hillsbradAI(Creature* creature) : npc_escortAI(creature), instance(creature->GetInstanceScript()), summons(me)
        {
            LowHp = false;
            hasMount = false;
            checkPoint = 0;
            me->setActive(true);
            Initialize();
        }
        
        uint8 checkPoint;

        InstanceScript* instance;
        EventMap events;

        ObjectGuid mountGUID;
        ObjectGuid barnLookoutGUID;
        SummonList summons;

        bool LowHp;
        bool hasMount;

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_ARMORER_RP_1:
                    if (Creature* armorer = me->FindNearestCreature(ENTRY_ARMORER, 30.0f))
                    {
                        float x, y, z;
                        armorer->GetContactPoint(me, x, y, z);
                        me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.0f, false);
                    }
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ARMORER_RP_2), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                    break;
                case ACTION_ARMORER_RP_2:
                    if (Creature* armorer = me->FindNearestCreature(ENTRY_ARMORER, 30.0f))
                    {
                        me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
                        armorer->SetStandState(UNIT_STAND_STATE_DEAD);
                        me->AddAura(SPELL_KNOCKOUT, armorer);
                    }
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ARMORER_RP_3), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_ARMORER_RP_3:
                    SetEscortPaused(false);
                    SetRun(false);
                    break;
                case ACTION_REACH_TARREN_MILL:
                    me->SetFacingTo(1.450f);
                    break;
                case ACTION_BARN_RP_1:
                    if (Creature* blanchy = me->FindNearestCreature(18651, 20.0f)) // Young Blanchy, the horse
                    {
                        blanchy->HandleEmoteCommand(EMOTE_ONESHOT_MOUNT_SPECIAL);
                        me->SetFacingTo(4.884f);
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BARN_RP_2), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_BARN_RP_2:
                    Talk(SAY_TH_CALM_HORSE);

                    if (Creature* lookout = ObjectAccessor::GetCreature(*me, barnLookoutGUID))
                        lookout->GetMotionMaster()->MoveSplinePoint(me->GetPosition(), 0.0f, true, false, (Unit*)0, 0.0f, false, true);

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BARN_RP_3), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_BARN_RP_3:
                    me->SetFacingTo(0.515f);
                    break;
                case ACTION_CHURCH_RP_1:
                    if (Creature* lookout = me->SummonCreature(NPC_LOOKOUT, 2634.8215f, 662.7359f, 54.4504f, 4.0009f))
                        lookout->AI()->Talk(2);
                    if (Creature* guard = me->SummonCreature(NPC_GUARDSMAN, 2629.9716f, 659.5271f, 54.9218f, 4.3472f))
                        guard->m_Events.AddEvent(new DelayEventTalkTo(guard, 0, ObjectGuid::Empty, false), guard->m_Events.CalculateTime(2000));
                    me->SummonCreature(NPC_GUARDSMAN, 2632.0375f, 665.6580f, 54.2964f, 4.3936f);
                    me->SummonCreature(NPC_PROTECTOR, 2626.9113f, 664.9460f, 54.2742f, 4.8701f);
                    break;
                case ACTION_INN_RP_1:
                    Talk(SAY_TH_MEET_TARETHA);
                    break;
                case ACTION_INN_RP_2:
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INN_RP_3), me->m_Events.CalculateTime(7000));
                    break;
                case ACTION_INN_RP_3:
                    me->SetFacingTo(2.684f);
                    Talk(SAY_TH_EPOCH_WONDER);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INN_RP_4), me->m_Events.CalculateTime(6000));
                    break;
                case ACTION_INN_RP_4:
                    SetEscortPaused(false);
                    me->SetFacingTo(5.821f);
                    Talk(SAY_TH_EPOCH_KILL_TARETHA);
                    SetRun();
                    break;
                case ACTION_OUTRO_RP_1:
                    SetEscortPaused(false);
                    break;
                case ACTION_OUTRO_RP_2:
                    Talk(SAY_TH_OUTRO_1);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_RP_3), me->m_Events.CalculateTime(10000));
                    break;
                case ACTION_OUTRO_RP_3:
                    Talk(SAY_TH_OUTRO_2);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_RP_4), me->m_Events.CalculateTime(3000));
                    break;
                case ACTION_OUTRO_RP_4:
                    me->SummonCreature(EROZION_ENTRY, 2646.47f, 680.416f, 55.38f, 4.16f, TEMPSUMMON_TIMED_DESPAWN, 120000);
                    break;
                case ACTION_OUTRO_RP_5:
                    Talk(SAY_TH_EVENT_COMPLETE);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUTRO_DONE), me->m_Events.CalculateTime(3000));
                    break;
                case ACTION_OUTRO_DONE:
                    SetEscortPaused(false);
                    SetRun(true);
                    break;
            }
        }

        void WaypointReached(uint32 waypointId) override
        {
            switch (waypointId)
            {
                case 1:
                    // Group 1
                    me->SummonCreature(NPC_RIFLE, 2200.28f, 137.37f, 87.93f, 5.07f);
                    me->SummonCreature(NPC_WARDEN, 2197.44f, 131.83f, 87.93f, 0.78f);
                    me->SummonCreature(NPC_VETERAN, 2203.62f, 135.40f, 87.93f, 3.70f);
                    me->SummonCreature(NPC_VETERAN, 2200.75f, 130.13f, 87.93f, 1.48f);
                    // Group 2
                    me->SummonCreature(NPC_RIFLE, 2135.80f, 154.01f, 67.45f, 4.98f);
                    me->SummonCreature(NPC_WARDEN, 2144.36f, 151.87f, 67.74f, 4.46f);
                    me->SummonCreature(NPC_VETERAN, 2142.12f, 154.41f, 67.12f, 4.56f);
                    me->SummonCreature(NPC_VETERAN, 2138.08f, 155.38f, 67.24f, 4.60f);
                    // Group 3
                    me->SummonCreature(NPC_RIFLE, 2102.98f, 192.17f, 65.24f, 6.02f);
                    me->SummonCreature(NPC_WARDEN, 2108.48f, 198.75f, 65.18f, 5.15f);
                    me->SummonCreature(NPC_VETERAN, 2106.11f, 197.29f, 65.18f, 5.63f);
                    me->SummonCreature(NPC_VETERAN, 2104.18f, 194.82f, 65.18f, 5.75f);
                    break;
                case 6:
                    if (Creature* armorer = me->FindNearestCreature(ENTRY_ARMORER, 100.0f))
                    {
                        if (armorer->HasAura(SPELL_KNOCKOUT))
                            armorer->RemoveAurasDueToSpell(SPELL_KNOCKOUT);

                        armorer->SetStandState(UNIT_STAND_STATE_STAND);
                        armorer->SetControlled(false, UNIT_STATE_ROOT);
                    }
                    break;
                case 8:
                    if (Creature* armorer = me->FindNearestCreature(ENTRY_ARMORER, 30.0f))
                    {
                        armorer->SetControlled(true, UNIT_STATE_ROOT);
                        armorer->SetFacingTo(5.778f);
                        armorer->AI()->Talk(SAY_ARMORER_GUARDS);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ARMORER_RP_1), me->m_Events.CalculateTime(1000));
                        SetEscortPaused(true);
                    }
                    break;
                case 9:
                    Talk(SAY_TH_ARMORY);
                    me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, THRALL_WEAPON_ITEM);
                    me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID+1, THRALL_SHIELD_ITEM);
                    break;
                case 10:
                    me->SetDisplayId(THRALL_MODEL_EQUIPPED);
                    break;
                case 11:
                    SetRun();
                    break;
                case 29:
                    me->SummonCreature(ENTRY_SKARLOC, 2036.48f, 271.22f, 63.43f, 5.27f);
                    me->SetFacingTo(2.139f);
                    Talk(SAY_TH_SKARLOC_MEET);
                    break;
                case 30:
                    SetEscortPaused(true);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    SetRun(false);
                    break;
                case 31:
                    if (Creature* horse = me->FindNearestCreature(SKARLOC_MOUNT, 50.0f))
                        horse->DespawnOrUnsummon();

                    hasMount = true;
                    Talk(SAY_TH_MOUNTS_UP);
                    DoMount();
                    SetRun();
                    break;
                case 59:
                    if (Creature* mount = me->SummonCreature(SKARLOC_MOUNT, 2488.64f, 625.77f, 58.26f, 4.71f, TEMPSUMMON_TIMED_DESPAWN, 30000))
                        mountGUID = mount->GetGUID();

                    DoUnmount();
                    hasMount = false;
                    SetRun(false);
                    break;
                case 60:
                    if (Creature* horse = ObjectAccessor::GetCreature(*me, mountGUID))
                    {
                        me->SetFacingTo(6.192f);
                        Talk(SAY_TH_STARTLE_HORSE);
                        horse->GetMotionMaster()->MoveSplinePoint(2489.2333f, 584.0443f, 57.2036f, 0.0f, false);
                        horse->DespawnOrUnsummon(horse->GetSplineDuration());
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACH_TARREN_MILL), me->m_Events.CalculateTime(4000));
                    SetEscortPaused(true);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    instance->SetData(TYPE_THRALL_PART2, DONE);
                    SetRun();
                    break;
                case 64:
                    SetRun(false);
                    if (Creature* horsehand = me->FindNearestCreature(18646, 50.0f))
                        horsehand->DespawnOrUnsummon();
                    break;
                case 67:
                    me->SetFacingTo(0.526f);

                    if (Creature* lookout = me->SummonCreature(NPC_LOOKOUT, 2500.13f, 696.55f, 55.51f, 3.38f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000))
                    {
                        barnLookoutGUID = lookout->GetGUID();
                        lookout->SetWalk(true);
                        lookout->AI()->Talk(0);
                        lookout->m_Events.AddEvent(new DelayEventTalkTo(lookout, 1, ObjectGuid::Empty, false), lookout->m_Events.CalculateTime(10000));
                    }

                    if (Creature* protector = me->SummonCreature(NPC_PROTECTOR, 2500.22f, 692.60f, 55.50f, 2.84f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000))
                    {
                        protector->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                        protector->m_Events.AddEvent(new DelayEventTalkTo(protector, 0, ObjectGuid::Empty, false), protector->m_Events.CalculateTime(5000));
                        protector->SetWalk(true);
                        if (Creature* lookout = ObjectAccessor::GetCreature(*me, barnLookoutGUID))
                            protector->GetMotionMaster()->MoveFollow(lookout, 2.0f, 3.141f);
                    }

                    if (Creature* guard = me->SummonCreature(NPC_GUARDSMAN, 2500.55f, 693.64f, 55.50f, 3.14f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000))
                    {
                        guard->SetWalk(true);
                        guard->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                        if (Creature* lookout = ObjectAccessor::GetCreature(*me, barnLookoutGUID))
                            guard->GetMotionMaster()->MoveFollow(lookout, 2.0f, 3.141f);
                    }

                    if (Creature* guard = me->SummonCreature(NPC_GUARDSMAN, 2500.94f, 695.81f, 55.50f, 3.14f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000))
                    {
                        guard->SetWalk(true);
                        guard->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                        if (Creature* lookout = ObjectAccessor::GetCreature(*me, barnLookoutGUID))
                            guard->GetMotionMaster()->MoveFollow(lookout, 2.0f, 3.141f);
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BARN_RP_1), me->m_Events.CalculateTime(8000));
                    break;
                case 71:
                    SetRun();
                    Talk(SAY_TH_BARN_DONE);
                    break;
                case 82:
                    me->SetFacingTo(0.481f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHURCH_RP_1), me->m_Events.CalculateTime(2000));
                    break;
                case 84:
                    Talk(SAY_TH_CHURCH_END);
                    break;
                case 91:
                    SetRun(false);
                    
                    if (Creature* lookout = me->SummonCreature(NPC_LOOKOUT, 2648.96f, 662.59f, 61.93f, 0.79f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 30000))
                        lookout->AI()->Talk(3);

                    me->SummonCreature(NPC_PROTECTOR, 2657.36f, 662.34f, 61.93f, 2.68f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 30000);
                    me->SummonCreature(NPC_GUARDSMAN, 2656.39f, 659.77f, 61.93f, 2.61f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 30000);
                    me->SummonCreature(NPC_GUARDSMAN, 2652.71f, 660.31f, 61.93f, 1.67f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 30000);
                    break;
                case 95:
                    instance->SetData(TYPE_THRALL_PART3, DONE);
                    if (Creature* taretha = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TARETHA)))
                    {
                        taretha->AI()->Talk(SAY_TA_ESCAPED, me);
                        taretha->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    }
                    SetEscortPaused(true);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INN_RP_1), me->m_Events.CalculateTime(5000));
                    break;
                case 102:
                    SetEscortPaused(true);
                    me->SetFacingTo(1.294f);
                    if (Creature* epoch = me->FindNearestCreature(ENTRY_EPOCH, 100.0f))
                        epoch->AI()->DoAction(2); // ACTION_RP_3
                    break;
                case 103:
                    SetEscortPaused(true);
                    if (instance)
                        if (Creature* taretha = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TARETHA)))
                        {
                            taretha->SetStandState(UNIT_STAND_STATE_STAND);
                            taretha->AI()->DoAction(ACTION_TARETHA_START_ESCORT);
                        }
                    me->SetReactState(REACT_PASSIVE);
                    break;
                case 104:
                    if (Creature* taretha = me->FindNearestCreature(ENTRY_TARETHA, 30.0f))
                        taretha->AI()->DoAction(ACTION_TARETHA_TALK_2);
                    break;
                case 105:
                    // Quest Kill Credit
                    instance->DoGivePlayersQuestCredit(QUEST_ESCAPE_FROM_DURNHOLDE, QUEST_ESCAPE_KILL_CREDIT);
                    // Last waypoint, just set Thrall invisible.
                    me->SetVisible(false);
                    break;
            }
        }

        void Initialize()
        {
            if (!instance)
                return;

            DoUnmount();

            if (instance->GetData(TYPE_THRALL_PART3) == DONE)           checkPoint = CHECKPOINT_3;
            else if (instance->GetData(TYPE_THRALL_PART2) == DONE)      checkPoint = CHECKPOINT_2;
            else if (instance->GetData(TYPE_THRALL_PART1) == DONE)      checkPoint = CHECKPOINT_1;

            if (!checkPoint)
            {
                instance->SetData(TYPE_THRALL_EVENT, NOT_STARTED);

                SetEscortState(STATE_ESCORT_NONE);

                if (GameObject* door = me->FindNearestGameObject(184393, 10.0f))
                    door->SetGoState(GO_STATE_READY);

                return;
            }

            LowHp = false;

            if (Creature* taretha = me->FindNearestCreature(ENTRY_TARETHA, 10.0f, false))
            {
                taretha->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                taretha->SetStandState(UNIT_STAND_STATE_STAND);
            }

            SetEscortState(STATE_ESCORT_ESCORTING);

            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, THRALL_WEAPON_ITEM);
            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, THRALL_SHIELD_ITEM);
            me->SetDisplayId(THRALL_MODEL_EQUIPPED);

            switch (checkPoint)
            {
                case CHECKPOINT_1:
                    instance->SetData(TYPE_THRALL_PART2, NOT_STARTED);
                    SetNextWaypoint(29, false);
                    break;
                case CHECKPOINT_2:
                    instance->SetData(TYPE_THRALL_PART3, NOT_STARTED);
                    SetNextWaypoint(59, false);
                    break;
                case CHECKPOINT_3:
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    instance->SetData(TYPE_THRALL_PART4, NOT_STARTED);
                    SetNextWaypoint(94, false);
                    break;
            }
        }

        void EnterEvadeMode() override
        {
            npc_escortAI::EnterEvadeMode();
            Reset();
            if (HasEscortState(STATE_ESCORT_ESCORTING))
                Talk(SAY_TH_LEAVE_COMBAT);
        }

        void Reset() override
        {
            LowHp = false;

            if (hasMount)
                DoMount();
            else
                DoUnmount();
         }

        void JustSummoned(Creature* summoned) override
        {
            uint32 entry = summoned->GetEntry();
            if (entry == 18093 || entry == 18092 || entry == 18094)
                summoned->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);

            summons.Summon(summoned);
        }

        void StartWP()
        {
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            SetEscortPaused(false);
        }

        void DoMount()
        {
            me->Mount(SKARLOC_MOUNT_MODEL);
            me->SetSpeed(MOVE_RUN, SPEED_MOUNT);
        }

        void DoUnmount()
        {
            me->Dismount();
            me->SetSpeed(MOVE_RUN, SPEED_RUN);
        }

        void KilledUnit(Unit* /*victim*/) override
        {
            Talk(SAY_TH_RANDOM_KILL);
        }

        void JustDied(Unit* slayer) override
        {
            summons.DespawnAll();

            Talk(SAY_TH_RANDOM_DIE);

            instance->SetData(TYPE_THRALL_EVENT, FAIL);
            DoCast(me, SPELL_SUMMON_EROZION_IMAGE, true);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!LowHp && me->HealthBelowPctDamaged(20, damage))
            {
                Talk(SAY_TH_RANDOM_LOW_HP);
                LowHp = true;
            }
        }

        void EnterCombat(Unit* who) override
        {
            Talk(SAY_TH_RANDOM_AGGRO);

            if (hasMount)
                DoUnmount();

            events.ScheduleEvent(EVENT_STRIKE, urand(5000, 7000));
            events.ScheduleEvent(EVENT_SHIELD_BLOCK, 10000);
        }

        void ExecuteEvent(uint32 eventId)
        {
            switch (eventId)
            {
                case EVENT_STRIKE:
                    DoCastVictim(SPELL_STRIKE);
                    events.ScheduleEvent(EVENT_STRIKE, urand(5000, 7000));
                    break;
                case EVENT_SHIELD_BLOCK:
                    DoCast(SPELL_SHIELD_BLOCK);
                    events.ScheduleEvent(EVENT_SHIELD_BLOCK, 20000);
                    break;
            }
        }

        void UpdateEscortAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            DoMeleeAttackIfReady();
        }

        void SpellHit(Unit* /*caster*/, const SpellInfo* spell) override
        {
            if (spell->Id == SPELL_MEMORY_RESUME)
                me->RemoveAurasDueToSpell(SPELL_MEMORY_WIPE);
        }
    };
};

/*######
## npc_image_of_erozion
######*/

enum ImageOfErozion
{
    SAY_REVIVE          = 0,
    SAY_LAST_CHANCE     = 1,

    SPELL_SPAWN         = 33955
};

class npc_image_of_erozion : public CreatureScript
{
public:
    npc_image_of_erozion() : CreatureScript("npc_image_of_erozion") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_image_of_erozionAI>(creature);
    }

    struct npc_image_of_erozionAI : public ScriptedAI
    {
        npc_image_of_erozionAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

        void IsSummonedBy(Unit* summoner) override
        {
            if (!(summoner->GetTypeId() == TYPEID_UNIT && summoner->ToCreature()->GetEntry() == ENTRY_THRALL))
                return;

            DoCast(SPELL_SPAWN);

            if (instance && instance->GetData(TYPE_THRALL_EVENT) == IN_PROGRESS)
            {
                if (Player* player = me->SelectNearestPlayer(50.0f))
                    me->SetFacingToObject(player);

                if (instance->GetData(TYPE_THRALL_DEATH_COUNTER) == 20)
                    Talk(SAY_LAST_CHANCE);
                else
                    Talk(SAY_REVIVE);

                if (Creature* thrall = summoner->ToCreature())
                {
                    if (instance->GetData(TYPE_THRALL_PART3) == DONE)
                        instance->instance->SummonCreature(ENTRY_THRALL, posCheckpoints[3]);
                    else if (instance->GetData(TYPE_THRALL_PART2) == DONE)
                        instance->instance->SummonCreature(ENTRY_THRALL, posCheckpoints[2]);
                    else if (instance->GetData(TYPE_THRALL_PART1) == DONE)
                        instance->instance->SummonCreature(ENTRY_THRALL, posCheckpoints[1]);
                    else
                        instance->instance->SummonCreature(ENTRY_THRALL, posCheckpoints[0]);

                    thrall->DespawnOrUnsummon();
                }
            }

            me->DespawnOrUnsummon(8000);
        }

    private:
        InstanceScript* instance;
    };
};

/*######
## npc_taretha
######*/

enum Taretha
{
    GOSSIP_ID_EPOCH1        = 9610,     // Thank you for helping Thrall escape, friends. Now I only hope...
    GOSSIP_ID_EPOCH2        = 9613      // Yes, friends. This man was no wizard of...
};

#define GOSSIP_ITEM_EPOCH1      "Strange wizard?"
#define GOSSIP_ITEM_EPOCH2      "We'll get you out. Taretha. Don't worry. I doubt the wizard would wander too far away."

class npc_taretha : public CreatureScript
{
public:
    npc_taretha() : CreatureScript("npc_taretha") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_tarethaAI>(creature);
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        InstanceScript* instance = creature->GetInstanceScript();

        if (action == GOSSIP_ACTION_INFO_DEF+1)
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_EPOCH2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+2);
            player->SEND_GOSSIP_MENU(GOSSIP_ID_EPOCH2, creature->GetGUID());
        }
        else if (action == GOSSIP_ACTION_INFO_DEF+2)
        {
            player->CLOSE_GOSSIP_MENU();

            if (instance->GetData(TYPE_THRALL_EVENT) == IN_PROGRESS)
            {
                instance->SetData(TYPE_THRALL_PART4, IN_PROGRESS);

                creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                if (Creature* thrall = (ObjectAccessor::GetCreature(*creature, instance->GetGuidData(DATA_THRALL))))
                {
                    thrall->SummonCreature(ENTRY_EPOCH, 2639.13f, 698.55f, 65.43f, 4.59f, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 3600000);
                    thrall->AI()->DoAction(ACTION_INN_RP_2);
                }
            }
        }

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        InstanceScript* instance = creature->GetInstanceScript();

        if (instance->GetData(TYPE_THRALL_PART3) == DONE && instance->GetData(TYPE_THRALL_PART4) == NOT_STARTED)
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_EPOCH1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF+1);
            player->SEND_GOSSIP_MENU(GOSSIP_ID_EPOCH1, creature->GetGUID());
        }

        return true;
    }

    struct npc_tarethaAI : public npc_escortAI
    {
        npc_tarethaAI(Creature* creature) : npc_escortAI(creature), instance(creature->GetInstanceScript()) 
        {
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        }

        InstanceScript* instance;

        void SpellHit(Unit* /*caster*/, const SpellInfo* spell) override
        {
            if (spell->Id == SPELL_MEMORY_RESUME)
                me->RemoveAurasDueToSpell(SPELL_MEMORY_WIPE);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_TARETHA_START_ESCORT:
                    if (me->HasAura(33071)) // Shadow Prison
                        me->RemoveAurasDueToSpell(33071);

                    if (instance && instance->GetGuidData(DATA_PLAYER))
                        Start(false, true, instance->GetGuidData(DATA_PLAYER));

                    SetDespawnAtEnd(true);
                    SetDespawnAtFar(false);
                    break;
                case ACTION_TARETHA_TALK_1:
                    Talk(SAY_TA_OUTRO);
                    break;
                case ACTION_TARETHA_TALK_2:
                    Talk(SAY_TA_END);
                    me->SetFacingTo(4.518f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TARETHA_DONE), me->m_Events.CalculateTime(5000));
                    break;
                case ACTION_TARETHA_DONE:
                    SetEscortPaused(false);
                    SetRun(false);
                    break;
            }
        }
        void WaypointReached(uint32 waypointId) override
        {
            switch (waypointId)
            {
                case 7:
                    SetEscortPaused(true);

                    Talk(SAY_TA_FREE);

                    if (Creature* thrall = me->FindNearestCreature(ENTRY_THRALL, 50.0f))
                    {
                        thrall->SetFacingTo(5.786f);
                        thrall->m_Events.AddEvent(new DelayEventDoAction(thrall, ACTION_OUTRO_RP_2), thrall->m_Events.CalculateTime(5000));
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TARETHA_TALK_1), me->m_Events.CalculateTime(10000));
                    break;
            }
        }
    };
};

/*######
## AddSC
######*/

void AddSC_old_hillsbrad()
{
    new npc_erozion();
    new npc_thrall_old_hillsbrad();
    new npc_image_of_erozion();
    new npc_taretha();
}
