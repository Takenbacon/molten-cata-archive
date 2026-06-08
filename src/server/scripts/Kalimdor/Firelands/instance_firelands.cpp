#include "firelands.h"
#include "CreatureTextMgr.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "ScriptMgr.h"

DoorData const doorData[] =
{
    {208877, DATA_BETHTILAC,          DOOR_TYPE_ROOM,    BOUNDARY_NONE},
    {209066, DATA_BALEROC,            DOOR_TYPE_ROOM,    BOUNDARY_NONE},
    {209990, DATA_BALEROC,            DOOR_TYPE_PASSAGE, BOUNDARY_NONE},
    {209277, DATA_BALEROC,            DOOR_TYPE_PASSAGE, BOUNDARY_NONE},
    {208906, DATA_MAJORDOMO_STAGHELM, DOOR_TYPE_PASSAGE, BOUNDARY_NONE},
    {209073, DATA_RAGNAROS,           DOOR_TYPE_ROOM,    BOUNDARY_NONE},
    {0,      0,                       DOOR_TYPE_ROOM,    BOUNDARY_NONE},
};

const Position EggRightSP[15]=
{
    {-75.7465f, -312.448f,  57.635f, 0.0f},
    {-74.6927f, -320.656f, 58.3547f, 0.0f},
    {-74.7535f, -315.134f, 57.5391f, 0.0f},
    { -73.309f, -318.392f, 57.8698f, 0.0f},
    {-73.3056f, -323.069f, 57.8901f, 0.0f},
    {-82.1667f, -317.708f, 59.5959f, 0.0f},
    {-80.3142f, -313.243f, 58.8568f, 0.0f},
    {-80.2188f, -319.125f, 59.0552f, 0.0f},
    {-80.4358f, -315.873f, 59.1256f, 0.0f},
    {-76.0139f, -323.479f, 58.0313f, 0.0f},
    {-80.0451f, -322.16f,  58.2648f, 0.0f},
    {-77.5104f, -314.273f, 58.4678f, 0.0f},
    {-77.6267f, -320.929f, 58.4328f, 0.0f},
    {-72.3368f, -316.344f, 57.0935f, 0.0f},
    {-71.9306f, -320.792f, 57.6518f, 0.0f},
};

const Position EggLeftSP[15]=
{
    {-78.4913f, -247.017f, 56.8091f, 0.0f},
    {-79.0729f, -240.932f, 58.4307f, 0.0f},
    {-84.5712f, -246.243f, 58.1995f, 0.0f},
    {-76.7674f, -241.071f, 57.9157f, 0.0f},
    {-86.9236f, -244.703f, 58.1053f, 0.0f},
    {-81.4635f, -251.17f,  56.8089f, 0.0f},
    {-80.3177f, -248.812f, 56.8902f, 0.0f},
    {-82.7031f, -248.099f, 57.5093f, 0.0f},
    {-85.5347f, -248.391f, 57.6335f, 0.0f},
    {-84.4167f, -243.474f, 58.0891f, 0.0f},
    {-75.4115f, -243.203f,  56.958f, 0.0f},
    {-78.1215f, -243.175f, 56.9449f, 0.0f},
    {-81.4792f, -239.995f, 58.2832f, 0.0f},
    {-76.7396f, -245.425f, 56.5201f, 0.0f},
    {-83.9444f, -240.785f, 57.3081f, 0.0f},
};

const Position MonstrosityRightSP = {-26.9896f, -307.976f, 53.4449f, 2.18166f};
const Position MonstrosityLeftSP = {-10.8611f, -250.189f, 54.7939f, 3.71755f};

const Position HarbingerRightSP = {-52.8663f, -281.828f, 54.9113f, 5.53269f};
const Position HarbingerLeftSP = {-53.2882f, -271.948f, 54.9999f, 0.680678f};

const Position EggPileRightSP = {-76.8559f, -317.726f, 58.5892f, 0.0f};
const Position EggPileLeftSP = {-81.1458f, -244.802f, 58.0416f, 0.0f};

struct FirelandsTrashEntry
{
    uint32 entry;
    uint8 trashId;
    Position pos;
};

const FirelandsTrashEntry FirelandsTrash[8]=
{
    {53648, 1, {-127.309f, 410.750f, 91.7280f, 4.79965f}},
    {53115, 1, {-172.814f, 315.389f, 50.0955f, 3.49066f}},
    {53642, 1, {-177.177f, 343.505f, 63.4795f, 4.64258f}},
    {53642, 2, {-185.156f, 289.684f, 57.0546f, 0.90757f}},
    {53642, 3, {-146.596f, 400.026f, 79.1147f, 0.36651f}},
    {53642, 4, {-108.679f, 394.576f, 80.0082f, 3.12414f}},
    {53222, 1, {-176.194f, -264.82f, 55.5337f, 6.05017f}},
    {53119, 1, {-169.172f, -266.48f, 55.5063f, 2.90858f}},
};

const Position UnstableMagmaStalkerSP[2]=
{
    {-97.1806f, -85.8368f, 53.8718f, 3.14159f},
    {-3.60243f, 42.6267f, 54.3676f, 0.017453f},
};

const Position UnstableMagmaSP[2]=
{
    {-97.1806f, -85.8368f, 53.8718f, 1.5708f},
    {-3.60243f, 42.6267f, 54.3676f, 2.90080f},
};

const Position FlamewakerSubjugatorSP[2]=
{
    {-80.9427f, -100.399f, 56.2039f, 2.61799f},
    {-15.8993f, 70.967f, 55.4522f, 5.35816f},
};

const Position FlamewakerAnimatorSP[8]=
{
    {-76.3958f, -81.5104f, 56.3223f, 3.31613f},
    {-99.4306f, -59.7604f, 55.704f, 5.14872f},
    {-114.946f, -88.7118f, 55.3253f, 0.0523599f},
    {-97.5868f, -110.608f, 55.5129f, 1.76278f},
    {-0.885417f, 76.2812f, 55.4079f, 4.4855f},
    {-16.0278f, 19.3229f, 55.7126f, 0.855211f},
    {-20.3108f, 57.0087f, 55.6563f, 5.95157f},
    {-28.8194f, 37.0434f, 55.4638f, 0.122173f},
};

const Position InfernoHawkSP[5]=
{
    {-243.035f, 265.514f, 148.419f, 4.61691f},
    {-586.087f, 237.721f, 158.649f, 0.94247f},
    {-193.136f, 188.809f, 91.8709f, 4.19577f},
    {-392.228f, 35.7666f, 253.173f, 1.21292f},
    {-304.625f, 1.30386f, 87.4165f, 5.18304f},
};

const Position ShannoxControllerSP = {47.87847f, -66.97916f, 53.73103f, 0.0f};

const Position BalerocDoorSP = {164.997f, -63.3559f, 52.0035f, 0.226893f};

class instance_firelands : public InstanceMapScript
{
    enum
    {
        EVENT_STAGHELM_INTRO_TALK_1                 = 5,
        EVENT_STAGHELM_INTRO_TALK_2                 = 6,
        EVENT_STAGHELM_INTRO_TALK_3                 = 7,
        EVENT_STAGHELM_INTRO_SPAWN_BRIDGE_1         = 8,
        EVENT_STAGHELM_INTRO_SPAWN_BRIDGE_2         = 9,

        STAGHELM_YELL_INTRO_1                       = 1,
        STAGHELM_YELL_INTRO_2                       = 2,
        STAGHELM_YELL_INTRO_3                       = 3,

        SOUND_BRIDGE_SPAWN                          = 25339,

        SPELL_TRIGGER_BRIDGE_VISUAL                 = 101035,
    };

    public:
        instance_firelands() : InstanceMapScript("instance_firelands", 720) { }

        struct instnace_script_impl : public InstanceScript
        {
            instnace_script_impl(InstanceMap* map) : InstanceScript(map)
            {
                SetBossNumber(MAX_BOSS_ENCOUNTER);
                LoadDoorData(doorData);
            }

            bool loadLock;
            EventMap events;
            GuidList alysrazorTrashEventList;
            GuidList eggRightList;
            GuidList eggLeftList;
            GuidList hatchlingList;
            uint32 eventData[MAX_EVENT_DATA];
            ObjectGuid bethtilacGUID;
            ObjectGuid rhyolithGUID;
            ObjectGuid shannoxGUID;
            ObjectGuid alysrazorGUID;
            ObjectGuid alysrazorVolcanoGUID;
            ObjectGuid alysrazorGroundGUID;
            ObjectGuid karGUID;
            ObjectGuid shannoxControllerGUID;
            ObjectGuid straghelmGUID;
            ObjectGuid bridgeGUID;
            ObjectGuid ragnarosGUID;
            ObjectGuid ragnarosPlatformGUID;
            ObjectGuid ragnarosChest10ModeGUID;
            ObjectGuid ragnarosChest25ModeGUID;
            ObjectGuid fireWallGUID[2];
            ObjectGuid bridgeStalkerGUID;
            ObjectGuid balerocGUID;
            uint8 alysrazorTrashEventDoneCount;

            void Initialize() override
            {
                alysrazorTrashEventList.clear();
                eggRightList.clear();
                eggLeftList.clear();
                hatchlingList.clear();
                alysrazorTrashEventDoneCount = 0;
                memset(&eventData, NOT_STARTED, sizeof(eventData));
                memset(&fireWallGUID, 0, sizeof(fireWallGUID));
                SummonAlysrazorTrashEvent();
                events.Reset();
                loadLock = false;

                for (int i = 0; i < 8; ++i)
                    if (Creature* trash = instance->SummonCreature(FirelandsTrash[i].entry, FirelandsTrash[i].pos))
                        if (trash->IsAIEnabled())
                            trash->GetAI()->SetData(TYPE_FIRELANDS_TRASH_ID, FirelandsTrash[i].trashId);

                for (int i = 0; i < 2; ++i)
                {
                    if (Creature* stalker = instance->SummonCreature(53435, UnstableMagmaStalkerSP[i]))
                    {
                        stalker->SummonCreature(53901, UnstableMagmaSP[i]);
                        stalker->SummonCreature(53188, FlamewakerSubjugatorSP[i]);

                        for (int j = 4 * i; j < 4 * i + 4; ++j)
                            stalker->SummonCreature(53187, FlamewakerAnimatorSP[j]);
                    }
                }

                for (int i = 0; i < 5; ++i)
                {
                    if (Creature* hawk = instance->SummonCreature(53102, InfernoHawkSP[i]))
                    {
                        hawk->setActive(true);
                        hawk->GetMotionMaster()->MoveSplinePath(i, true, false, 0.0f, true, true);
                    }
                }

                if (Creature* controller = instance->SummonCreature(53910, ShannoxControllerSP))
                {
                    controller->setActive(true);
                    shannoxControllerGUID = controller->GetGUID();
                }
            }

            void Update(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_STAGHELM_INTRO_TALK_1:
                            {
                                if (Creature* straghelm = instance->GetCreature(straghelmGUID))
                                    sCreatureTextMgr->SendChat(straghelm, STAGHELM_YELL_INTRO_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_STAGHELM_INTRO_TALK_2, 11000);
                            }
                            break;
                        case EVENT_STAGHELM_INTRO_TALK_2:
                            {
                                if (Creature* straghelm = instance->GetCreature(straghelmGUID))
                                    sCreatureTextMgr->SendChat(straghelm, STAGHELM_YELL_INTRO_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_STAGHELM_INTRO_TALK_3, 11000);
                            }
                            break;
                        case EVENT_STAGHELM_INTRO_TALK_3:
                            {
                                if (Creature* straghelm = instance->GetCreature(straghelmGUID))
                                    sCreatureTextMgr->SendChat(straghelm, STAGHELM_YELL_INTRO_3, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_STAGHELM_INTRO_SPAWN_BRIDGE_1, 14000);
                            }
                            break;
                        case EVENT_STAGHELM_INTRO_SPAWN_BRIDGE_1:
                            {
                                if (Creature* stalker = instance->GetCreature(bridgeStalkerGUID))
                                {
                                    stalker->PlayDistanceSound(SOUND_BRIDGE_SPAWN);
                                    stalker->CastSpell(stalker, SPELL_TRIGGER_BRIDGE_VISUAL, false);
                                }

                                events.ScheduleEvent(EVENT_STAGHELM_INTRO_SPAWN_BRIDGE_2, 15500);
                            }
                            break;
                        case EVENT_STAGHELM_INTRO_SPAWN_BRIDGE_2:
                            SetData(TYPE_STAGHELM_INTRO_EVENT, DONE);
                            break;
                    }
                }
            }

            void SummonAlysrazorTrashEvent()
            {
                for (int i = 0; i < 15; ++i)
                {
                    if (Creature* egg = instance->SummonCreature(53914, EggRightSP[i]))
                        eggRightList.push_back(egg->GetGUID());

                    if (Creature* egg = instance->SummonCreature(53914, EggLeftSP[i]))
                        eggLeftList.push_back(egg->GetGUID());
                }

                if (Creature* monstrosity = instance->SummonCreature(53791, MonstrosityRightSP))
                if (Creature* harbringer = instance->SummonCreature(53793, HarbingerRightSP))
                {
                    if (monstrosity->IsAIEnabled())
                        monstrosity->AI()->DoAction(ACTION_INIT_RIGHT);

                    if (harbringer->IsAIEnabled())
                    {
                        harbringer->AI()->SetGUID(monstrosity->GetGUID(), TYPE_MONSTROSITY_GUID);
                        harbringer->AI()->Reset();
                    }
                }

                if (Creature* monstrosity = instance->SummonCreature(53786, MonstrosityLeftSP))
                if (Creature* harbringer = instance->SummonCreature(53793, HarbingerLeftSP))
                {
                    if (monstrosity->IsAIEnabled())
                        monstrosity->AI()->DoAction(ACTION_INIT_LEFT);

                    if (harbringer->IsAIEnabled())
                    {
                        harbringer->AI()->SetGUID(monstrosity->GetGUID(), TYPE_MONSTROSITY_GUID);
                        harbringer->AI()->Reset();
                    }
                }

                if (Creature* pile = instance->SummonCreature(53795, EggPileRightSP))
                    if (pile->IsAIEnabled())
                        pile->AI()->DoAction(ACTION_INIT_RIGHT);

                if (Creature* pile = instance->SummonCreature(53795, EggPileLeftSP))
                    if (pile->IsAIEnabled())
                        pile->AI()->DoAction(ACTION_INIT_LEFT);
            }

            void ProcessEvent(WorldObject* object, uint32 eventId, WorldObject* /*invoker*/)
            {
                switch (eventId)
                {
                    case 28864:
                        {
                            if (eggLeftList.empty())
                                return;

                            if (Creature* egg = instance->GetCreature(Trinity::Containers::SelectRandomContainerElement(eggLeftList)))
                                if (egg->IsAIEnabled())
                                    egg->AI()->DoAction(ACTION_EGG_SUMMON);
                        }
                        break;
                    case 28865:
                        {
                            if (eggRightList.empty())
                                return;

                            if (Creature* egg = instance->GetCreature(Trinity::Containers::SelectRandomContainerElement(eggRightList)))
                                if (egg->IsAIEnabled())
                                    egg->AI()->DoAction(ACTION_EGG_SUMMON);
                        }
                        break;
                    case 28784:
                        {
                            if (Creature* alysrazor = instance->GetCreature(alysrazorGUID))
                                if (alysrazor->IsAIEnabled())
                                    alysrazor->GetAI()->SetGUID(object->GetGUID(), TYPE_ALYSRAZOR_METEOR_CASTER_1);
                        }
                        break;
                    case 29096:
                        {
                            if (Creature* alysrazor = instance->GetCreature(alysrazorGUID))
                                if (alysrazor->IsAIEnabled())
                                    alysrazor->GetAI()->SetGUID(object->GetGUID(), TYPE_ALYSRAZOR_METEOR_CASTER_2);
                        }
                        break;
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_BOSS_BETHTILAC:
                        bethtilacGUID = creature->GetGUID();
                        break;
                    case NPC_BOSS_LORD_RHYOLITH:
                        rhyolithGUID = creature->GetGUID();
                        break;
                    case NPC_BOSS_SHANNOX:
                        shannoxGUID = creature->GetGUID();
                        break;
                    case NPC_BOSS_ALYSRAZOR:
                        alysrazorGUID = creature->GetGUID();
                        break;
                    case NPC_BLAZING_MONSTROSITY_RIGHT:
                    case NPC_BLAZING_MONSTROSITY_LEFT:
                    case NPC_HARBINGER_OF_FLAME:
                    case NPC_EGG_PILE:
                        alysrazorTrashEventList.push_back(creature->GetGUID());
                        break;
                    case NPC_SMOULDERING_HATCHLING:
                        hatchlingList.push_back(creature->GetGUID());
                        break;
                    case NPC_KAR_THE_EVERBURNING:
                        karGUID = creature->GetGUID();
                        break;
                    case NPC_BOSS_MAJORDOMO_STAGHELM:
                        straghelmGUID = creature->GetGUID();
                        break;
                    case NPC_BOSS_RAGNAROS:
                        ragnarosGUID = creature->GetGUID();
                        break;
                    case 42098:
                        creature->setActive(true);
                        bridgeStalkerGUID = creature->GetGUID();
                        break;
                    case 53952:
                    case 53729:
                        creature->SetFloatValue(UNIT_FIELD_COMBATREACH, 0.f);
                        creature->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 0.f);
                        break;
                    case NPC_BOSS_BALEROC:
                        balerocGUID = creature->GetGUID();
                        break;
                }
            }

            void OnUnitDeath(Unit* unit) override
            {
                if (unit->GetTypeId() != TYPEID_UNIT)
                    return;

                switch (unit->GetEntry())
                {
                    case 53115: // Molten Lord
                    case 53119: // Flamewaker Forward Guard
                    case 53121: // Flamewaker Cauterizer
                    case 53167: // Unbound Pyrelord
                    case 53185: // Flamewaker Overseer
                    case 53187: // Flamewaker Animator
                    case 53188: // Flamewaker Subjugator
                    case 53222: // Flamewaker Centurion
                    case 53435: // Unstable Magma Elemental Stalker
                    case 53616: // Kar the Everburning
                    case 53622: // Lava Spawn
                    case 53635: // Cinderweb Drone
                    case 53639: // Flamewaker Cauterizer
                    case 53642: // Cinderweb Spinner
                    case 53901: // Unstable Magma
                    case 54143: // Molten Flamefather
                    case 54144: // Magmakin
                    case 54161: // Flame Archon
                    case 53094: // Patriarch Fire Turtle
                    case 53095: // Matriarch Fire Turtle
                    case 53096: // Fire Turtle Hatchling
                    case 53120: // Flamewaker Pathfinder
                    case 53130: // Ancient Lava Dweller
                    case 53134: // Ancient Core Hound
                    case 53141: // Molten Surger
                    case 53206: // Hell Hound
                    case 53223: // Flamewaker Beast Handler
                    case 53224: // Flamewaker Taskmaster
                    case 53244: // Flamewaker Trainee
                    case 53640: // Flamewaker Sentinel
                    case 54073: // Flamewaker Hound Master
                        SetData(TYPE_FIRELANDS_TRASH_DIED, 1);
                        break;
                }
            }

            void RespawnAlysrazorTrashEvent()
            {
                for (GuidList::const_iterator itr = eggRightList.begin(); itr != eggRightList.end(); ++itr)
                    if (Creature* trash = instance->GetCreature(*itr))
                        trash->RestoreDisplayId();

                for (GuidList::const_iterator itr = eggLeftList.begin(); itr != eggLeftList.end(); ++itr)
                    if (Creature* trash = instance->GetCreature(*itr))
                        trash->RestoreDisplayId();
            }

            uint32 GetData(uint32 type) const
            {
                if (type < MAX_EVENT_DATA)
                    return eventData[type];

                return 0;
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_ALYSRAZOR_TRASH_EVENT:
                        {
                            switch (data)
                            {
                                case FAIL:
                                    {
                                        if (eventData[type] != FAIL)
                                        {
                                            eventData[type] = FAIL;
                                            RespawnAlysrazorTrashEvent();

                                            for (GuidList::const_iterator itr = hatchlingList.begin(); itr != hatchlingList.end(); ++itr)
                                                if (Creature* trash = instance->GetCreature(*itr))
                                                    trash->ForcedDespawn();

                                            for (GuidList::const_iterator itr = alysrazorTrashEventList.begin(); itr != alysrazorTrashEventList.end(); ++itr)
                                                if (Creature* trash = instance->GetCreature(*itr))
                                                {
                                                    if (!trash->IsAlive())
                                                    {
                                                        trash->Respawn();

                                                        if (trash->IsAIEnabled())
                                                            trash->AI()->Reset();
                                                    }

                                                    float x, y, z, o;
                                                    trash->GetHomePosition(x, y, z, o);
                                                    trash->NearTeleportTo(x, y, z, o);

                                                    if (trash->IsAIEnabled())
                                                        trash->AI()->EnterEvadeMode();
                                                }

                                            hatchlingList.clear();
                                            eventData[type] = NOT_STARTED;
                                        }
                                    }
                                    break;
                                case IN_PROGRESS:
                                    {
                                        if (eventData[type] != IN_PROGRESS)
                                        {
                                            eventData[type] = IN_PROGRESS;
                                            alysrazorTrashEventDoneCount = alysrazorTrashEventList.size();
                                            RespawnAlysrazorTrashEvent();

                                            for (GuidList::const_iterator itr = alysrazorTrashEventList.begin(); itr != alysrazorTrashEventList.end(); ++itr)
                                                if (Creature* trash = instance->GetCreature(*itr))
                                                {
                                                    if (!trash->IsAlive())
                                                        trash->Respawn();

                                                    if (!trash->IsInCombat())
                                                        trash->SetInCombatWithZone();
                                                }
                                        }
                                    }
                                    break;
                                case DONE:
                                    {
                                        if (alysrazorTrashEventDoneCount)
                                            --alysrazorTrashEventDoneCount;

                                        if (!alysrazorTrashEventDoneCount && eventData[type] != DONE)
                                        {
                                            eventData[type] = DONE;
                                            SaveToDB();

                                            for (GuidList::const_iterator itr = alysrazorTrashEventList.begin(); itr != alysrazorTrashEventList.end(); ++itr)
                                                if (Creature* trash = instance->GetCreature(*itr))
                                                {
                                                    if (trash->IsAlive())
                                                        trash->Kill(trash);

                                                    trash->ForcedDespawn(3000);
                                                }

                                            for (GuidList::const_iterator itr = eggRightList.begin(); itr != eggRightList.end(); ++itr)
                                                if (Creature* trash = instance->GetCreature(*itr))
                                                    trash->ForcedDespawn(3000);

                                            for (GuidList::const_iterator itr = eggLeftList.begin(); itr != eggLeftList.end(); ++itr)
                                                if (Creature* trash = instance->GetCreature(*itr))
                                                    trash->ForcedDespawn(3000);

                                            hatchlingList.clear();
                                            alysrazorTrashEventList.clear();
                                            eggRightList.clear();
                                            eggLeftList.clear();
                                        }
                                    }
                                    break;
                            }
                        }
                        break;
                    case TYPE_ALYSRAZOR_TRASH_EGG:
                        {
                            switch (data)
                            {
                                case DATA_LEFT:
                                    {
                                        for (GuidList::const_iterator itr = eggLeftList.begin(); itr != eggLeftList.end(); ++itr)
                                            if (Creature* trash = instance->GetCreature(*itr))
                                                if (trash->IsAIEnabled())
                                                    trash->AI()->DoAction(ACTION_TRASH_DESPAWN);
                                    }
                                    break;
                                case DATA_RIGHT:
                                    {
                                        for (GuidList::const_iterator itr = eggRightList.begin(); itr != eggRightList.end(); ++itr)
                                            if (Creature* trash = instance->GetCreature(*itr))
                                                if (trash->IsAIEnabled())
                                                    trash->AI()->DoAction(ACTION_TRASH_DESPAWN);
                                    }
                                    break;
                            }
                        }
                        break;
                    case TYPE_FIRELANDS_TRASH_DIED:
                        {
                            eventData[type] += data;
                            SaveToDB();

                            if (eventData[type] >= 25)
                                if (Creature* shannox = instance->GetCreature(shannoxGUID))
                                    if (shannox->IsAIEnabled())
                                        shannox->AI()->JustReachedHome();

                            switch (eventData[type])
                            {
                                case 5:
                                    {
                                        if (Creature* controller = instance->GetCreature(shannoxControllerGUID))
                                            sCreatureTextMgr->SendChat(controller, 0, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    }
                                    break;
                                case 15:
                                    {
                                        if (Creature* controller = instance->GetCreature(shannoxControllerGUID))
                                            sCreatureTextMgr->SendChat(controller, 1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    }
                                    break;
                                case 25:
                                    {
                                        if (Creature* shannox = instance->GetCreature(shannoxGUID))
                                            sCreatureTextMgr->SendChat(shannox, 0, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    }
                                    break;
                            }
                        }
                        break;
                    case TYPE_STAGHELM_INTRO_EVENT:
                        {
                            eventData[type] = data;

                            if (data == DONE)
                            {
                                SaveToDB();

                                if (GameObject* bridge = instance->GetGameObject(bridgeGUID))
                                    bridge->SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED);

                                if (Creature* straghelm = instance->GetCreature(straghelmGUID))
                                    if (straghelm->IsAIEnabled())
                                        straghelm->AI()->Reset();
                            }
                        }
                        break;
                    case TYPE_ALYSRAZOR_MOLTEN_GROUND:
                        {
                            if (data == DONE)
                            {
                                if (GameObject* moltenGround = instance->GetGameObject(alysrazorGroundGUID))
                                {
                                    moltenGround->SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED);
                                    // Collision has to be enabled, otherwise we have a hole in mesh
                                    moltenGround->EnableCollision(true);
                                }
                            }
                        }
                        break;
                    case TYPE_SULFURON_KEEP_WAY:
                        {
                            eventData[type] = data;

                            switch (data)
                            {
                                case DONE:
                                    SaveToDB();
                                    HandleGameObject(fireWallGUID[0], true);
                                    HandleGameObject(fireWallGUID[1], true);
                                    break;
                                case IN_PROGRESS:
                                    HandleGameObject(fireWallGUID[0], false);
                                    HandleGameObject(fireWallGUID[1], false);
                                    break;
                                case NOT_STARTED:
                                    HandleGameObject(fireWallGUID[0], true);
                                    HandleGameObject(fireWallGUID[1], false);
                                    break;
                            }
                        }
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go)
            {
                switch (go->GetEntry())
                {
                    case 208877:
                    case 209066:
                    case 209990:
                    case 208906:
                    case 209073:
                        AddDoor(go, true);
                        break;
                    case 209277:
                        {
                            if (go->GetExactDist(&BalerocDoorSP) < 5.0f)
                                AddDoor(go, true);
                        }
                        break;
                    case 209251:
                        bridgeGUID = go->GetGUID();
                        go->SetDestructibleState(eventData[TYPE_STAGHELM_INTRO_EVENT] == DONE ? GO_DESTRUCTIBLE_DESTROYED : GO_DESTRUCTIBLE_DAMAGED);
                        break;
                    case 209252:
                        alysrazorGroundGUID = go->GetGUID();
                        go->setActive(true);
                        break;
                    case 209255:
                        go->setActive(true);
                        break;
                    case 209253:
                        alysrazorVolcanoGUID = go->GetGUID();
                        go->setActive(true);
                        break;
                    case 208835:
                        go->setActive(true);
                        ragnarosPlatformGUID = go->GetGUID();
                        break;
                    case 209261:
                        ragnarosChest25ModeGUID = go->GetGUID();
                        break;
                    case 208967:
                        ragnarosChest10ModeGUID = go->GetGUID();
                        break;
                    case 208873:
                        {
                            switch (go->GetGoState())
                            {
                                case GO_STATE_ACTIVE:
                                    {
                                        fireWallGUID[0] = go->GetGUID();

                                        if (eventData[TYPE_SULFURON_KEEP_WAY] == DONE)
                                            HandleGameObject(fireWallGUID[0], true, go);
                                    }
                                    break;
                                case GO_STATE_READY:
                                    {
                                        fireWallGUID[1] = go->GetGUID();

                                        if (eventData[TYPE_SULFURON_KEEP_WAY] == DONE)
                                            HandleGameObject(fireWallGUID[1], true, go);
                                    }
                                    break;
                                default:
                                    break;
                            }
                        }
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go)
            {
                switch (go->GetEntry())
                {
                    case 208877:
                    case 209066:
                    case 209990:
                    case 208906:
                    case 209073:
                        AddDoor(go, false);
                        break;
                    case 209277:
                        {
                            if (go->GetExactDist(&BalerocDoorSP) < 5.0f)
                                AddDoor(go, false);
                        }
                        break;
                }
            }

            void CheckBosses()
            {
                for (int i = DATA_BETHTILAC; i <= DATA_BALEROC; ++i)
                    if (GetBossState(i) != DONE)
                        return;

                if (eventData[TYPE_STAGHELM_INTRO_EVENT] != DONE)
                {
                    events.ScheduleEvent(EVENT_STAGHELM_INTRO_TALK_1, 12500);
                    eventData[TYPE_STAGHELM_INTRO_EVENT] = DONE;
                    SaveToDB();
                }
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case DATA_ALYSRAZOR:
                        {
                            switch (state)
                            {
                                case IN_PROGRESS:
                                    {
                                        if (GameObject* volcano = instance->GetGameObject(alysrazorVolcanoGUID))
                                            volcano->SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED);
                                    }
                                    break;
                                case DONE:
                                    CheckBosses();
                                    break;
                                default:
                                    break;
                            }
                        }
                        break;
                    case DATA_BETHTILAC:
                    case DATA_LORD_RHYOLITH:
                    case DATA_SHANNOX:
                    case DATA_BALEROC:
                        {
                            if (state == DONE)
                                CheckBosses();
                        }
                        break;
                    case DATA_RAGNAROS:
                        {
                            if (state == SPECIAL)
                            {
                                if (GameObject* go = instance->GetGameObject(instance->Is25ManRaid() ? ragnarosChest25ModeGUID : ragnarosChest10ModeGUID))
                                {
                                    if (!go->isSpawned())
                                    {
                                        go->SetRespawnTime(7 * DAY);
                                        go->SetLootRecipient(GetValidLootRecipient());
                                    }
                                }
                            }
                        }
                        break;
                }

                return true;
            }

            ObjectGuid GetGuidData(uint32 data) const
            {
                switch (data)
                {
                    case DATA_BETHTILAC:            return bethtilacGUID;
                    case DATA_LORD_RHYOLITH:        return rhyolithGUID;
                    case DATA_SHANNOX:              return shannoxGUID;
                    case DATA_ALYSRAZOR:            return alysrazorGUID;
                    case DATA_KAR_THE_EVERBURNING:  return karGUID;
                    case DATA_RAGNAROS:             return ragnarosGUID;
                    case DATA_RAGNAROS_PLATFORM:    return ragnarosPlatformGUID;
                    case DATA_BALEROC:              return balerocGUID;
                }

                return ObjectGuid::Empty;
            }

            std::string GetSaveData()
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;

                if (loadLock)
                    return saveStream.str();

                saveStream << "F L " << GetBossSaveData() << eventData[0] << " " << eventData[1] << " " <<
                    eventData[2] << " " << eventData[3];

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(const char* in)
            {
                if (!in || loadLock)
                {
                    OUT_LOAD_INST_DATA_FAIL;
                    return;
                }

                loadLock = true;
                OUT_LOAD_INST_DATA(in);

                char dataHead1, dataHead2;

                std::istringstream loadStream(in);
                loadStream >> dataHead1 >> dataHead2;

                if (dataHead1 == 'F' && dataHead2 == 'L')
                {
                    for (uint8 i = 0; i < MAX_BOSS_ENCOUNTER; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState == IN_PROGRESS || tmpState > SPECIAL)
                            tmpState = NOT_STARTED;

                        SetBossState(i, EncounterState(tmpState));
                    }

                    for (uint8 i = 0; i < MAX_EVENT_DATA; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState != DONE && i != TYPE_FIRELANDS_TRASH_DIED)
                            tmpState = NOT_STARTED;

                        SetData(i, tmpState);
                    }

                    CheckBosses();

                } else OUT_LOAD_INST_DATA_FAIL;

                loadLock = false;
                OUT_LOAD_INST_DATA_COMPLETE;
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instnace_script_impl(map);
        }
};

void AddSC_instance_firelands()
{
    new instance_firelands();
}
