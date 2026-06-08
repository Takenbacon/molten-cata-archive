#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "InstanceScript.h"
#include "G3D/CollisionDetection.h"
#include "Vehicle.h"
#include "vortex_pinnacle.h"

enum
{
    // Dungeon Bosses
    BOSS_GRAND_VIZIER_ERTAN              = 43878,
    BOSS_ALTAIRUS                        = 43873,
    BOSS_ASAAD                           = 43875,

    // Trash mobs

    NPC_ZEPHYR                           = 45991,
    NPC_SLIPSTREAM                       = 45455,
    NPC_SLIPSTREAM_LZ                    = 45504,

    GO_MAGIC_BRAZIER                     = 207408,
    SPELL_INST_RIDE_VEHICLE_HARDCODED    = 46598,
    SPELL_INST_SLIPSTREAM                = 85063,

    SPELL_INST_GROUNDING_FIELD  = 87726,
    SPELL_INST_BEAM_A           = 87721,
    SPELL_INST_BEAM_B           = 87722,
    SPELL_INST_BEAM_C           = 87723,
    SPELL_INST_PRISM_BEAMS      = 87724,

    NPC_GROUNDING_FIELD         = 47085,

    TYPE_MAIN_BEAM_ID           = 1,
    TYPE_SLIPSTREAM_ID          = 2,

    ACTION_UPDATE_SLIPSTREAM    = 3,

    DATA_MAIN_BEAM_ID1          = 1,
    DATA_MAIN_BEAM_ID2          = 2,

    MAX_ENCOUNTER               = 3,
};

struct SlipstreamPosition
{
    uint32 entry;
    Position pos;
};

const SlipstreamPosition SlipstreamSP[14]=
{
    {NPC_SLIPSTREAM, {-310.458f, -29.74f, 625.083f, 0.f}},
    {NPC_SLIPSTREAM_LZ, {-326.051f, -25.3210f, 626.980f, 0.5061455f}},
    {NPC_SLIPSTREAM, {-382.441f, 42.315f, 625.083f, 0.f}},
    {NPC_SLIPSTREAM_LZ, {-378.034f, 26.89190f, 626.980f, 0.5061455f}},
    {NPC_SLIPSTREAM, {-775.517f, -70.93f, 640.312f, 0.f}},
    {NPC_SLIPSTREAM, {-848.227f, -68.72f, 654.220f, 0.f}},
    {NPC_SLIPSTREAM, {-844.885f, -205.1f, 660.708f, 0.f}},
    {NPC_SLIPSTREAM_LZ, {-906.080f, -176.514f, 664.505f, 2.8623400f}},
    {NPC_SLIPSTREAM, {-1190.88f, 125.20f, 737.624f, 0.f}},
    {NPC_SLIPSTREAM, {-1138.55f, 178.52f, 711.494f, 0.f}},
    {NPC_SLIPSTREAM, {-1245.21f, 230.98f, 690.608f, 0.f}},
    {NPC_SLIPSTREAM, {-1282.07f, 344.85f, 660.987f, 0.f}},
    {NPC_SLIPSTREAM, {-1229.64f, 412.26f, 641.293f, 0.f}},
    {NPC_SLIPSTREAM_LZ, {-1193.67f, 472.8350f, 634.865f, 0.5061455f}},
};

const Position ZephyrWPF[53]=
{
    {-1092.990f, 445.870f, 644.800f, 0.0f},{-1073.88f, 432.994f, 646.438f, 0.0f},{-1059.01f, 429.355f, 649.568f, 0.0f},
    {-1043.19f, 432.824f, 652.980f, 0.0f},{-1031.17f, 441.199f, 656.113f, 0.0f},{-1023.23f, 453.754f, 659.561f, 0.0f},
    {-1021.05f, 466.799f, 662.841f, 0.0f},{-1024.02f, 479.974f, 666.171f, 0.0f},{-1031.34f, 490.546f, 669.345f, 0.0f},
    {-1042.12f, 497.525f, 672.796f, 0.0f},{-1053.56f, 499.365f, 676.020f, 0.0f},{-1064.86f, 496.532f, 679.115f, 0.0f},
    {-1073.45f, 490.259f, 681.966f, 0.0f},{-1079.13f, 481.060f, 684.844f, 0.0f},{-1080.46f, 471.429f, 687.450f, 0.0f},
    {-1077.93f, 462.174f, 690.027f, 0.0f},{-1072.63f, 455.174f, 692.422f, 0.0f},{-1065.01f, 451.031f, 694.798f, 0.0f},
    {-1057.18f, 450.106f, 697.013f, 0.0f},{-1050.00f, 452.224f, 698.782f, 0.0f},{-1040.730f, 460.570f, 700.020f, 0.0f},
};

const Position ZephyrWPS[62]=
{
    {-794.280f, 482.770f, 699.930f, 0.0f},{-784.413f, 489.965f, 698.693f, 0.0f},{-776.749f, 491.120f, 696.848f, 0.0f},
    {-768.920f, 488.957f, 694.596f, 0.0f},{-762.215f, 483.730f, 692.265f, 0.0f},{-757.913f, 476.240f, 689.933f, 0.0f},
    {-756.770f, 466.904f, 687.402f, 0.0f},{-759.236f, 457.538f, 684.822f, 0.0f},{-766.009f, 449.164f, 681.952f, 0.0f},
    {-775.126f, 444.055f, 679.161f, 0.0f},{-787.049f, 442.661f, 675.972f, 0.0f},{-798.126f, 446.066f, 672.737f, 0.0f},
    {-807.847f, 454.346f, 669.293f, 0.0f},{-813.637f, 465.748f, 666.098f, 0.0f},{-815.069f, 478.958f, 662.827f, 0.0f},
    {-811.112f, 492.125f, 659.419f, 0.0f},{-801.418f, 503.573f, 655.950f, 0.0f},{-788.651f, 510.133f, 652.900f, 0.0f},
    {-772.984f, 511.418f, 649.585f, 0.0f},{-757.905f, 506.619f, 646.363f, 0.0f},{-747.380f, 499.330f, 644.700f, 0.0f},
};

const Position GroundFieldSP1[4]=
{
    {-1021.677f, 461.6684f, 700.1023f, 0.0f},
    {-990.9340f, 466.7552f, 700.0436f, 0.0f},
    {-1016.434f, 492.8455f, 700.0325f, 0.0f},
    {-1008.997f, 474.3663f, 708.1033f, 0.0f},
};

const Position GroundFieldSP2[4]=
{
    {-821.4792f, 500.3004f, 700.0289f, 0.0f},
    {-851.3368f, 469.3629f, 700.0286f, 0.0f},
    {-820.2327f, 468.5017f, 700.1062f, 0.0f},
    {-829.7674f, 477.9531f, 708.1063f, 0.0f},
};

class instance_the_vortex_pinnacle : public InstanceMapScript
{
    public:
        instance_the_vortex_pinnacle() : InstanceMapScript("instance_the_vortex_pinnacle", 657) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const
        {
            return new instance_script_impl(map);
        }

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetBossNumber(MAX_ENCOUNTER);
            }

            enum
            {
                EVENT_SUMMON_ZEPHYR         = 1,
                EVENT_UPDATE_FALLING_PLAYER = 2,
            };

            struct FallingPlayer
            {
                ObjectGuid playerGUID;
                uint8 personalTimer;
                uint8 slipstreamId;
            };

            EventMap events;
            ObjectGuid grandVizierErtanGUID;
            ObjectGuid altairusGUID;
            ObjectGuid asaadGUID;
            ObjectGuid slipstreamGUID[14];
            uint32 zephyrTimer;
            uint8 orbCount;
            std::list<FallingPlayer> players;

            void Initialize()
            {
                players.clear();
                orbCount = 0;
                SummonSlipstream();
                SummonGroundingField(GroundFieldSP1, DATA_MAIN_BEAM_ID1);
                SummonGroundingField(GroundFieldSP2, DATA_MAIN_BEAM_ID2);
                events.ScheduleEvent(EVENT_SUMMON_ZEPHYR, 250);
            }

            void SummonSlipstream()
            {
                for (int i = 0; i < 14; ++i)
                {
                    if (Creature* slipstream = instance->SummonCreature(SlipstreamSP[i].entry, SlipstreamSP[i].pos))
                    {
                        slipstreamGUID[i] = slipstream->GetGUID();

                        if (slipstream->IsAIEnabled())
                            slipstream->GetAI()->SetData(TYPE_SLIPSTREAM_ID, i);
                    }
                }
            }

            void SummonGroundingField(const Position * summonPos, uint8 beamId)
            {
                ObjectGuid beamGUID[4];

                for (int i = 0; i < 4; ++i)
                {
                    if (Creature* beam = instance->SummonCreature(NPC_GROUNDING_FIELD, summonPos[i]))
                    {
                        beamGUID[i] = beam->GetGUID();
                        beam->setActive(true);
                    }
                }

                for (int i = 0; i < 4; ++i)
                {
                    if (Creature* beam = instance->GetCreature(beamGUID[i]))
                    {
                        uint32 beamSpell;
                        uint8 targetIndex;

                        switch (i)
                        {
                            case 0:
                                targetIndex = 1;
                                beamSpell = SPELL_INST_BEAM_A;
                                break;
                            case 1:
                                targetIndex = 2;
                                beamSpell = SPELL_INST_BEAM_B;
                                break;
                            case 2:
                                targetIndex = 0;
                                beamSpell = SPELL_INST_BEAM_C;
                                break;
                            case 3:
                                {
                                    if (beam->IsAIEnabled())
                                        beam->GetAI()->SetData(TYPE_MAIN_BEAM_ID, beamId);
                                }
                                return;
                        }

                        if (Creature* target = instance->GetCreature(beamGUID[targetIndex]))
                            beam->CastSpell(target, beamSpell, true);
                    }
                }
            }

            bool OnPlayerFalling(Player* player)
            {
                uint8 id;

                if (GetBossState(DATA_GRAND_VIZIER_ERTAN) != DONE)
                    id = RAND(0, 2);
                else if (GetBossState(DATA_ALTAIRUS) != DONE)
                    id = 4;
                else
                    id = 9;

                player->TeleportTo(657, SlipstreamSP[id].pos.GetPositionX(), SlipstreamSP[id].pos.GetPositionY(), SlipstreamSP[id].pos.GetPositionZ() + 50.0f, 0);

                FallingPlayer new_player;
                new_player.playerGUID = player->GetGUID();
                new_player.personalTimer = 5;
                new_player.slipstreamId = id;
                players.push_back(new_player);
                events.RescheduleEvent(EVENT_UPDATE_FALLING_PLAYER, 250);
                return true;
            }

            void InitializeZephyr(Creature* zephyr, const Position * position)
            {
                zephyr->setActive(true);
                Movement::MoveSplineInit init(zephyr);
                G3D::Vector3 vertice(0, 0, 0);
                init.Path().push_back(vertice);

                for (int i = 0; i < 21; ++i)
                {
                    G3D::Vector3 vertice(position[i].GetPositionX(), position[i].GetPositionY(), position[i].GetPositionZ());
                    init.Path().push_back(vertice);
                }

                init.SetSmooth();
                init.SetUncompressed();
                init.SetWalk(true);
                init.Launch();
                zephyr->DespawnOrUnsummon(zephyr->GetSplineDuration());
            }

            void Update(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUMMON_ZEPHYR:
                            {
                                if (Creature* zephyr = instance->SummonCreature(NPC_ZEPHYR, ZephyrWPF[0]))
                                    InitializeZephyr(zephyr, ZephyrWPF);

                                if (Creature* zephyr = instance->SummonCreature(NPC_ZEPHYR, ZephyrWPS[0]))
                                    InitializeZephyr(zephyr, ZephyrWPS);

                                events.ScheduleEvent(EVENT_SUMMON_ZEPHYR, 5000);
                            }
                            break;
                        case EVENT_UPDATE_FALLING_PLAYER:
                            {
                                for (std::list<FallingPlayer>::iterator itr = players.begin(); itr != players.end();)
                                {
                                    if (itr->personalTimer > 0)
                                    {
                                        --itr->personalTimer;
                                        ++itr;
                                    }
                                    else
                                    {
                                        if (Creature* slipstream = instance->GetCreature(slipstreamGUID[itr->slipstreamId]))
                                            if (Player* player = Unit::GetPlayer(*slipstream, itr->playerGUID))
                                                player->CastSpell(slipstream, SPELL_INST_RIDE_VEHICLE_HARDCODED, true);

                                        itr = players.erase(itr);
                                    }
                                }

                                if (!players.empty())
                                    events.ScheduleEvent(EVENT_UPDATE_FALLING_PLAYER, 250);
                            }
                            break;
                    }
                }
            }

            void OnCreatureCreate(Creature* creature)
            {
                switch (creature->GetEntry())
                {
                    case BOSS_GRAND_VIZIER_ERTAN:
                        grandVizierErtanGUID = creature->GetGUID();
                        break;
                    case BOSS_ALTAIRUS:
                        altairusGUID = creature->GetGUID();
                        break;
                    case BOSS_ASAAD:
                        asaadGUID = creature->GetGUID();
                        break;
                    case 45572:
                        creature->SetReactState(REACT_PASSIVE);
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const
            {
                if (type >= DATA_NEXT_SLIPSTREAM_BY_ID && type < DATA_NEXT_SLIPSTREAM_BY_ID + 14)
                {
                    uint8 slipstreamId = type - DATA_NEXT_SLIPSTREAM_BY_ID;

                    switch (slipstreamId)
                    {
                        // Landing zone Id's
                        case 1:
                        case 3:
                        case 7:
                        case 13:
                            return ObjectGuid::Empty;
                        default:
                            return (slipstreamGUID[slipstreamId + 1]);
                    }
                }
                else
                {
                    switch (type)
                    {
                        case DATA_GRAND_VIZIER_ERTAN:  return grandVizierErtanGUID;
                        case DATA_ALTAIRUS:            return altairusGUID;
                        case DATA_ASAAD:               return asaadGUID;
                    }
                }

                return ObjectGuid::Empty;
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case DATA_GRAND_VIZIER_ERTAN:
                    case DATA_ALTAIRUS:
                        {
                            for (int i = 0; i < 14; ++i)
                                if (Creature* slipstream = instance->GetCreature(slipstreamGUID[i]))
                                    if (slipstream->IsAIEnabled())
                                        slipstream->GetAI()->DoAction(ACTION_UPDATE_SLIPSTREAM);
                        }
                        break;
                    case DATA_ASAAD:
                        {
                            if (state == DONE && orbCount >= 5)
                                UpdateOrbAchievement();
                        }
                        break;
                }

                return true;
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == DATA_GOLDEN_ORB)
                {
                    orbCount += data;
                    UpdateOrbAchievement();
                }
            }

            void UpdateOrbAchievement()
            {
                if (orbCount >= 5 && GetBossState(DATA_ASAAD) == DONE)
                {
                    Map::PlayerList const &players = instance->GetPlayers();

                    for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                        if (Player* player = itr->GetSource())
                            player->CastSpell(player, 94756, false);
                }
            }

            std::string GetSaveData()
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "V P " << GetBossSaveData();

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(const char* in)
            {
                if (!in)
                {
                    OUT_LOAD_INST_DATA_FAIL;
                    return;
                }

                OUT_LOAD_INST_DATA(in);

                char dataHead1, dataHead2;

                std::istringstream loadStream(in);
                loadStream >> dataHead1 >> dataHead2;

                if (dataHead1 == 'V' && dataHead2 == 'P')
                {
                    for (uint8 i = 0; i < MAX_ENCOUNTER; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState != DONE)
                            tmpState = NOT_STARTED;

                        SetBossState(i, EncounterState(tmpState));
                    }

                } else OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }
        };
};

class npc_slipstream_vp : public CreatureScript
{
    public:
        npc_slipstream_vp() : CreatureScript("npc_slipstream_vp") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , slipstreamId(0)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_UPDATE_VISIBLE_STATE  = 1,
                EVENT_UPDATE_PLAYERS_SEAT   = 2,
            };

            EventMap events;
            uint8 slipstreamId;
            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->GetVehicleKit());
                me->setActive(true);
                me->SetVisible(false);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_SLIPSTREAM_ID)
                {
                    slipstreamId = data;
                    events.RescheduleEvent(EVENT_UPDATE_VISIBLE_STATE, 1000);
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_UPDATE_SLIPSTREAM)
                    events.RescheduleEvent(EVENT_UPDATE_VISIBLE_STATE, 1000);
            }

            void PassengerBoarded(Unit* /*unit*/, int8 seatId, bool apply)
            {
                if (apply)
                    events.ScheduleEvent(EVENT_UPDATE_PLAYERS_SEAT + seatId, 2000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_UPDATE_VISIBLE_STATE:
                            {
                                if (slipstreamId >= 4 && slipstreamId < 8)
                                    me->SetVisible(instance->GetBossState(DATA_GRAND_VIZIER_ERTAN) == DONE ? true : false);
                                else if (slipstreamId >= 8 && slipstreamId < 14)
                                    me->SetVisible(instance->GetBossState(DATA_ALTAIRUS) == DONE ? true : false);
                                else
                                    me->SetVisible(true);
                            }
                            break;
                        case EVENT_UPDATE_PLAYERS_SEAT + 0:
                        case EVENT_UPDATE_PLAYERS_SEAT + 1:
                        case EVENT_UPDATE_PLAYERS_SEAT + 2:
                        case EVENT_UPDATE_PLAYERS_SEAT + 3:
                        case EVENT_UPDATE_PLAYERS_SEAT + 4:
                            {
                                uint8 seatId = eventId - EVENT_UPDATE_PLAYERS_SEAT;

                                if (Vehicle* vehicle = me->GetVehicleKit())
                                {
                                    if (Unit* passenger = vehicle->GetPassenger(seatId))
                                    {
                                        passenger->ExitVehicle();

                                        if (Creature* slipstream = Unit::GetCreature(*me, instance->GetGuidData(DATA_NEXT_SLIPSTREAM_BY_ID + slipstreamId)))
                                        {
                                            passenger->CastSpell(passenger, SPELL_INST_SLIPSTREAM, true);
                                            passenger->CastSpell(slipstream, SPELL_INST_RIDE_VEHICLE_HARDCODED, true);
                                        }
                                    }
                                }
                            }
                            break;
                    }
                }
            }
        };
};

class npc_grounding_field : public CreatureScript
{
    public:
        npc_grounding_field() : CreatureScript("npc_grounding_field") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_UPDATE_PRISM_BEAMS    = 1,
                EVENT_GROUNDING_FIELD       = 2,
            };

            EventMap events;
            uint8 beamId;

            void InitializeAI()
            {
                me->SetCanFly(true);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_MAIN_BEAM_ID)
                {
                    beamId = data;
                    events.ScheduleEvent(EVENT_UPDATE_PRISM_BEAMS, 250);
                    events.ScheduleEvent(EVENT_GROUNDING_FIELD, 1000);
                }
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_MAIN_BEAM_ID)
                    return beamId;

                return 0;
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_UPDATE_PRISM_BEAMS:
                            me->CastSpell((Unit*)NULL, SPELL_INST_PRISM_BEAMS, false);
                            events.ScheduleEvent(EVENT_UPDATE_PRISM_BEAMS, 5000);
                            break;
                        case EVENT_GROUNDING_FIELD:
                            me->CastSpell((Unit*)NULL, SPELL_INST_GROUNDING_FIELD, true);
                            events.ScheduleEvent(EVENT_GROUNDING_FIELD, 1000);
                            break;
                    }
                }
            }
        };
};

class spell_grounding_field : public SpellScriptLoader
{
    public:
        spell_grounding_field() : SpellScriptLoader("spell_grounding_field") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targetList)
            {
                if (targetList.empty())
                    return;

                Unit* caster = GetCaster();
                if (!caster || !caster->IsAIEnabled())
                    return;

                Creature* field = caster->ToCreature();
                if (!field)
                    return;

                const Position * beamPos;

                switch (field->GetAI()->GetData(TYPE_MAIN_BEAM_ID))
                {
                    case DATA_MAIN_BEAM_ID1:
                        beamPos = GroundFieldSP1;
                        break;
                    case DATA_MAIN_BEAM_ID2:
                        beamPos = GroundFieldSP2;
                        break;
                    default:
                        return;
                }

                G3D::Vector3 vertice0(beamPos[0].GetPositionX(), beamPos[0].GetPositionY(), beamPos[0].GetPositionZ());
                G3D::Vector3 vertice1(beamPos[1].GetPositionX(), beamPos[1].GetPositionY(), beamPos[1].GetPositionZ());
                G3D::Vector3 vertice2(beamPos[2].GetPositionX(), beamPos[2].GetPositionY(), beamPos[2].GetPositionZ());
                G3D::Triangle triangle(vertice0, vertice1, vertice2);

                for (WorldObjectList::iterator itr = targetList.begin() ; itr != targetList.end();)
                {
                    float x, y, z;
                    (*itr)->GetPosition(x, y, z);
                    G3D::Vector3 point(x, y, z);

                    if (!G3D::CollisionDetection::isPointInsideTriangle(triangle.vertex(0), triangle.vertex(1), triangle.vertex(2), triangle.normal(), point))
                    {
                        (*itr)->ToUnit()->RemoveAura(SPELL_INST_GROUNDING_FIELD);
                        itr = targetList.erase(itr);
                    }
                    else
                        ++itr;
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_golden_orb_vp : public CreatureScript
{
    public:
        npc_golden_orb_vp() : CreatureScript("npc_golden_orb_vp") { }

    private:
        bool OnGossipHello(Player* /*player*/, Creature* creature)
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
            {
                instance->SetData(DATA_GOLDEN_ORB, 1);
                creature->SetVisible(false);
                return true;
            }

            return false;
        }
};

class spell_lightning_lash_dummy : public SpellScriptLoader
{
    public:
        spell_lightning_lash_dummy() : SpellScriptLoader("spell_lightning_lash_dummy") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetCaster()->CastSpell(GetHitUnit(), GetSpellInfo()->Effects[effIndex].BasePoints, true);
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

class spell_howling_gale_periodic : public SpellScriptLoader
{
    public:
        spell_howling_gale_periodic() : SpellScriptLoader("spell_howling_gale_periodic") { }

    private:
        class spell_howling_gale_periodic_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_howling_gale_periodic_AuraScript)

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                {
                    target->CastSpell((Unit*)NULL, 85086, true);
                    target->CastSpell((Unit*)NULL, 85159, true);
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_howling_gale_periodic_AuraScript::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new spell_howling_gale_periodic_AuraScript();
        }
};

void AddSC_instance_the_vortex_pinnacle()
{
    new instance_the_vortex_pinnacle();

    new npc_slipstream_vp();
    new npc_grounding_field();
    new npc_golden_orb_vp();

    new spell_grounding_field();
    new spell_lightning_lash_dummy();
    new spell_howling_gale_periodic();
}
