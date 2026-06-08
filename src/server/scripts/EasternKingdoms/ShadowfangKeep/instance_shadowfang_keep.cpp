#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "InstanceScript.h"
#include "shadowfang_keep.h"
#include "ScriptedSmoothEscortAI.h"

// Spawn positions for npc Veteran Forsaken Trooper
const Position TrooperSP[20] =
{
    // At dungeon enter
    { -226.722f, 2124.83f, 80.4463f, 4.62512f },
    { -228.497f, 2122.73f, 80.2518f, 4.78220f },
    { -216.899f, 2120.18f, 80.2476f, 4.27606f },
    { -217.365f, 2122.68f, 80.4175f, 4.34587f },
    // After first boss died
    { -233.040f, 2149.04f, 90.7073f, 4.34587f },
    { -237.592f, 2150.78f, 90.7073f, 4.55531f },
    { -240.047f, 2143.16f, 87.0962f, 4.45059f },
    { -233.597f, 2140.91f, 87.0962f, 4.39823f },
    // After second boss died
    { -289.322f, 2302.25f, 90.6018f, 4.92101f },
    { -287.829f, 2301.64f, 90.5964f, 4.76898f },
    { -288.619f, 2304.07f, 90.6065f, 0.57272f },
    { -287.216f, 2303.47f, 90.5969f, 0.64352f },
    // At 4 boss
    { -131.498f, 2170.57f, 138.780f, 3.12414f },
    { -131.438f, 2174.30f, 138.780f, 3.47321f },
    { -134.288f, 2164.36f, 138.780f, 2.37365f },
    { -136.833f, 2161.72f, 138.780f, 2.05949f },
    // At last boss
    { -91.5174f, 2148.32f, 145.004f, 0.00000f },
    { -75.3976f, 2143.99f, 155.609f, 3.57792f },
    { -111.995f, 2133.53f, 145.004f, 1.69297f },
    { -94.2517f, 2138.56f, 145.004f, 5.14872f },
};

// Spawn positions for npc Forsaken Blightspreader
const Position BlightspreaderSP[10] =
{
    // At dungeon enter
    { -225.693f, 2136.02f, 80.9545f, 4.67748f },
    { -214.486f, 2134.03f, 80.9486f, 4.48550f },
    // After first boss died
    { -220.705f, 2140.32f, 90.7073f, 2.75762f },
    { -218.477f, 2146.08f, 90.7073f, 2.89725f },
    // After second boss died
    { -223.637f, 2275.91f, 77.1357f, 5.58505f },
    { -217.880f, 2285.48f, 77.1357f, 1.44862f },
    // At 4 boss
    { -132.720f, 2166.21f, 138.780f, 2.80998f },
    { -131.734f, 2167.90f, 138.780f, 2.80998f },
    // At last boss
    { -102.142f, 2123.20f, 155.738f, 5.86431f },
    { -87.6441f, 2126.23f, 145.004f, 2.44346f },
};

// Spawn positions for npc Deathstalker Commander Belmont
const Position BelmontSP[6] =
{
    // At dungeon enter
    { -220.958f, 2129.48f, 80.7898f, 4.60767f },
    // 1 boss
    { -239.720f, 2131.62f, 87.0719f, 4.04738f },
    // 2 boss
    { -260.385f, 2290.04f, 75.0826f, 2.77507f },
    // 3 boss
    { -265.213f, 2270.08f, 96.9193f, 5.92950f },
    // 4 boss
    { -171.564f, 2181.05f, 129.283f, 1.06933f },
    // 5 boss
    { -169.070f, 2186.84f, 151.989f, 4.79931f },
};

// Spawn positions for npc High Warlord Cromush
const Position CromushSP[3] =
{
    // 2 boss
    { -269.828f, 2293.46f, 77.5684f, 5.95157f },
    // 4 boss
    { -137.918f, 2169.69f, 137.561f, 2.77507f },
    // 5 boss
    { -110.026f, 2158.99f, 155.762f, 6.17846f },
};

// Spawn positions for npc Bloodfang Berserker
const Position BerserkerSP[36] =
{
    // At dungeon enter
    { -228.286f, 2124.88f, 80.3408f, 4.46594f },
    { -226.276f, 2135.13f, 80.8474f, 4.49343f },
    { -227.200f, 2130.25f, 80.7003f, 4.46987f },
    { -216.820f, 2121.93f, 80.2904f, 4.62302f },
    { -215.278f, 2126.85f, 80.6412f, 4.38662f },
    { -214.227f, 2131.58f, 80.7890f, 4.39800f },
    // 1 boss
    { -256.205f, 2118.07f, 90.0795f, 1.00445f },
    { -258.332f, 2119.02f, 90.0795f, 1.04065f },
    { -253.896f, 2116.94f, 90.0795f, 0.92967f },
    { -227.457f, 2149.91f, 90.6243f, 2.79253f },
    { -229.707f, 2144.31f, 90.6243f, 2.79253f },
    { -239.939f, 2140.51f, 87.0131f, 4.94419f },
    // 2 boss
    { -255.284f, 2289.76f, 94.3826f, 2.77331f },
    { -240.645f, 2283.77f, 94.3189f, 2.82792f },
    { -233.386f, 2281.18f, 94.3483f, 2.92138f },
    { -278.997f, 2289.85f, 94.3591f, 5.98351f },
    { -273.051f, 2305.91f, 94.3590f, 5.93245f },
    { -290.227f, 2308.45f, 90.6099f, 3.88257f },
    // 3 boss
    { -256.161f, 2266.39f, 100.889f, 5.98351f },
    { -258.352f, 2267.32f, 100.544f, 5.98351f },
    { -252.902f, 2265.48f, 100.889f, 5.98351f },
    { -207.445f, 2241.05f, 120.626f, 5.98351f },
    { -213.261f, 2239.09f, 120.994f, 5.98351f },
    { -247.313f, 2228.71f, 123.203f, 5.98351f },
    // 4 boss
    { -132.720f, 2166.21f, 138.780f, 2.80998f },
    { -131.734f, 2167.90f, 138.780f, 2.80998f },
    { -131.498f, 2170.57f, 138.780f, 3.12414f },
    { -131.438f, 2174.30f, 138.780f, 3.47321f },
    { -134.288f, 2164.36f, 138.780f, 2.37365f },
    { -136.833f, 2161.72f, 138.780f, 2.05949f },
    // 5 boss
    { -109.050f, 2132.08f, 145.004f, 1.71042f },
    { -92.4045f, 2141.42f, 145.004f, 0.29670f },
    { -87.4427f, 2152.68f, 145.004f, 3.14159f },
    { -94.9236f, 2128.72f, 145.004f, 3.66519f },
    { -74.6024f, 2152.20f, 155.789f, 2.82743f },
    { -76.5694f, 2138.99f, 154.230f, 0.29670f },
};

// Spawn positions for npc Packleader Ivar Bloodfang
const Position IvarSP[6] =
{
    // At dungeon enter
    { -220.942f, 2131.357f, 80.757f, 4.39600f },
    // 1 boss
    { -254.768f, 2120.91f, 91.1795f, 1.19400f },
    // 2 boss
    { -269.767f, 2293.54f, 94.4860f, 5.89920f },
    // 3 boss
    { -235.781f, 2232.24f, 122.296f, 5.89920f },
    // 4 boss
    { -171.564f, 2181.05f, 129.283f, 1.06933f },
    // 5 boss
    { -169.070f, 2186.84f, 151.989f, 4.79931f },
};

const Position LesserGargoyleSP[4] =
{
    { -235.56f, 2110.86f, 100.053f, 1.21060f },
    { -224.07f, 2106.04f, 100.153f, 1.37133f },
    { -202.33f, 2127.68f, 100.236f, 2.74017f },
    { -198.31f, 2138.08f, 100.236f, 2.86234f },
};

const Position StoneSleeperSP[4] =
{
    { -226.65f, 2099.30f, 100.112f, 4.38717f },
    { -238.33f, 2103.88f, 100.096f, 4.29329f },
    { -184.88f, 2132.58f, 100.236f, 5.86431f },
    { -188.46f, 2122.18f, 100.235f, 5.95157f },
};

class instance_shadowfang_keep : public InstanceMapScript
{
    public:
        instance_shadowfang_keep() : InstanceMapScript(SKScriptName, 33) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const
        {
            return new instance_script_impl(map);
        }

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(InstanceMap* map) : InstanceScript(map)
            {
                SetBossNumber(MAX_BOSS_ENCOUNTER);
            }

            enum
            {
                EVENT_APFS_ASHBURY_TO_MALEB     = 1,
                EVENT_APFS_MALEB                = 2,
                EVENT_APFS_ASHBURY_TO_SOLDIER   = 3,
                EVENT_APFS_SOLDIER              = 4,

                ID_SHADOWFANG_EVENT             = 0,
                ID_GARGOYLE_FG                  = 1,
                ID_GARGOYLE_SG                  = 2,
                ID_MAX_EVENT_ENCOUNTER          = 3,

                FORSAKENS_AT_ENTRANCE           = 0,
                FORSAKENS_AT_ASHBURY            = 1,
                FORSAKENS_AT_SILVERLAINE        = 2,
                FORSAKENS_AT_WALDEN     	    = 3,
                FORSAKENS_AT_GODFREY            = 4,
            };

            uint32 storableData[ID_MAX_EVENT_ENCOUNTER];
            GuidList trooperGUID;
            GuidList blightspreaderGUID;
            GuidList berserkerGUID;
            ObjectGuid gargoyleGUID[4];
            ObjectGuid sleeperGUID[4];
            ObjectGuid ashburyGUID;
            ObjectGuid ivarGUID;
            ObjectGuid belmontGUID;
            ObjectGuid cromushGUID;
            ObjectGuid ashburyDoorGUID;
            ObjectGuid waldenDoorGUID;
            ObjectGuid godfreyDoorGUID;
            EventMap events;

            void Initialize()
            {
                storableData[ID_GARGOYLE_FG] = NOT_STARTED;
                storableData[ID_GARGOYLE_SG] = NOT_STARTED;
                storableData[ID_SHADOWFANG_EVENT] = SHADOWFANG_EVENT_NOT_STARTED;
            }

            void SetOwnerTeam(uint32 team)
            {
                InstanceScript::SetOwnerTeam(team);
                UpdateShadowfangEvent();

                if (storableData[ID_GARGOYLE_FG] == NOT_STARTED)
                {
                    for (int i = 0; i < 2; ++i)
                    {
                        if (instance->IsHeroic())
                            if (Creature* gargoyle = instance->SummonCreature(3869, LesserGargoyleSP[i]))
                                gargoyleGUID[i] = gargoyle->GetGUID();

                        if (Creature* gargoyle = instance->SummonCreature(3870, StoneSleeperSP[i]))
                            sleeperGUID[i] = gargoyle->GetGUID();
                    }
                }

                if (storableData[ID_GARGOYLE_SG] == NOT_STARTED)
                {
                    for (int i = 2; i < 4; ++i)
                    {
                        if (instance->IsHeroic())
                            if (Creature* gargoyle = instance->SummonCreature(3869, LesserGargoyleSP[i]))
                                gargoyleGUID[i] = gargoyle->GetGUID();

                        if (Creature* gargoyle = instance->SummonCreature(3870, StoneSleeperSP[i]))
                            sleeperGUID[i] = gargoyle->GetGUID();
                    }
                }
            }

            void UpdateShadowfangEvent()
            {
                switch (storableData[ID_SHADOWFANG_EVENT])
                {
                    case SHADOWFANG_EVENT_NOT_STARTED:
                        {
                            events.ScheduleEvent(EVENT_APFS_ASHBURY_TO_MALEB, 60000);

                            if (GetOwnerTeam() == ALLIANCE)
                            {
                                for (int i = 0; i < 6; ++i)
                                    if (Creature* berserker = instance->SummonCreature(47027, BerserkerSP[i]))
                                        berserkerGUID.push_back(berserker->GetGUID());

                                if (Creature* ivar = instance->SummonCreature(47006, IvarSP[0]))
                                    ivarGUID = ivar->GetGUID();
                            }
                            else
                            {
                                for (int i = 0; i < 4; ++i)
                                    if (Creature* trooper = instance->SummonCreature(47030, TrooperSP[i]))
                                        trooperGUID.push_back(trooper->GetGUID());

                                for (int i = 0; i < 2; ++i)
                                    if (Creature* blightspreader = instance->SummonCreature(47031, BlightspreaderSP[i]))
                                        blightspreaderGUID.push_back(blightspreader->GetGUID());

                                if (Creature* belmont = instance->SummonCreature(47293, BelmontSP[0]))
                                    belmontGUID = belmont->GetGUID();
                            }
                        }
                        break;
                    case SHADOWFANG_EVENT_ASHBURY_OUTRO:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                            {
                                DespawnWorgens();

                                for (int i = 6; i < 9; ++i)
                                {
                                    if (Creature* berserker = instance->SummonCreature(47027, BerserkerSP[i]))
                                    {
                                        berserkerGUID.push_back(berserker->GetGUID());
                                        berserker->GetMotionMaster()->MoveFall();
                                    }
                                }

                                for (int i = 9; i < 11; ++i)
                                    if (Creature* berserker = instance->SummonCreature(47027, BerserkerSP[i]))
                                        berserkerGUID.push_back(berserker->GetGUID());

                                if (Creature* berserker = instance->SummonCreature(47027, BerserkerSP[11]))
                                {
                                    berserkerGUID.push_back(berserker->GetGUID());
                                    berserker->GetMotionMaster()->MoveSplinePath(1, false, true, 10.f, true, false, true);
                                }

                                if (Creature* ivar = instance->SummonCreature(47006, IvarSP[1]))
                                {
                                    ivarGUID = ivar->GetGUID();
                                    ivar->GetMotionMaster()->MoveFall();

                                    if (ivar->IsAIEnabled())
                                        ivar->AI()->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_ASHBURY_OUTRO);
                                }
                            }
                            else
                            {
                                DespawnForsakens();

                                for (int i = 4; i < 8; ++i)
                                    if (Creature* trooper = instance->SummonCreature(47030, TrooperSP[i]))
                                        trooperGUID.push_back(trooper->GetGUID());

                                for (int i = 2; i < 4; ++i)
                                    if (Creature* blightspreader = instance->SummonCreature(47031, BlightspreaderSP[i]))
                                        blightspreaderGUID.push_back(blightspreader->GetGUID());

                                if (Creature* belmont = instance->SummonCreature(47293, BelmontSP[1]))
                                {
                                    belmontGUID = belmont->GetGUID();

                                    if (belmont->IsAIEnabled())
                                        belmont->AI()->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_ASHBURY_OUTRO);
                                }
                            }
                        }
                        break;
                    case SHADOWFANG_EVENT_ASHBURY_DOOR_OPENED:
                        HandleGameObject(ashburyDoorGUID, true);
                        break;
                    case SHADOWFANG_EVENT_WALDEN_DOOR_OPENED:
                        HandleGameObject(waldenDoorGUID, true);
                        break;
                    case SHADOWFANG_EVENT_GODGREY_DOOR_OPENED:
                        HandleGameObject(godfreyDoorGUID, true);
                        break;
                    case SHADOWFANG_EVENT_SILVERLAINE_OUTRO:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                            {
                                DespawnWorgens();

                                for (int i = 12; i < 15; ++i)
                                {
                                    if (Creature* berserker = instance->SummonCreature(47027, BerserkerSP[i]))
                                    {
                                        berserkerGUID.push_back(berserker->GetGUID());
                                        berserker->GetMotionMaster()->MoveFall();
                                        berserker->HandleEmoteCommand(EMOTE_STATE_EAT_NO_SHEATHE);
                                    }
                                }

                                for (int i = 15; i < 18; ++i)
                                {
                                    if (Creature* berserker = instance->SummonCreature(47027, BerserkerSP[i]))
                                    {
                                        berserkerGUID.push_back(berserker->GetGUID());
                                        berserker->HandleEmoteCommand(EMOTE_STATE_READY_UNARMED);
                                        berserker->CastSpell(berserker, 58506, false);
                                        berserker->GetMotionMaster()->MoveFall();
                                    }
                                }

                                if (Creature* ivar = instance->SummonCreature(47006, IvarSP[2]))
                                {
                                    ivarGUID = ivar->GetGUID();
                                    ivar->GetMotionMaster()->MoveFall();

                                    if (ivar->IsAIEnabled())
                                        ivar->AI()->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_SILVERLAINE_OUTRO);
                                }
                            }
                            else
                            {
                                DespawnForsakens();

                                for (int i = 8; i < 12; ++i)
                                    if (Creature* trooper = instance->SummonCreature(47030, TrooperSP[i]))
                                        trooperGUID.push_back(trooper->GetGUID());

                                for (int i = 4; i < 6; ++i)
                                    if (Creature* blightspreader = instance->SummonCreature(47031, BlightspreaderSP[i]))
                                        blightspreaderGUID.push_back(blightspreader->GetGUID());

                                for (int i = 8; i < 12; ++i)
                                {
                                    if (Creature* trooper = instance->SummonCreature(47030, TrooperSP[i]))
                                    {
                                        trooperGUID.push_back(trooper->GetGUID());
                                        trooper->GetMotionMaster()->MoveSplinePath(i, false, true, 0.f, false, false);
                                    }
                                }

                                for (int i = 4; i < 6; ++i)
                                    if (Creature* blightspreader = instance->SummonCreature(47031, BlightspreaderSP[i]))
                                        blightspreaderGUID.push_back(blightspreader->GetGUID());

                                if (Creature* belmont = instance->SummonCreature(47293, BelmontSP[2]))
                                {
                                    belmontGUID = belmont->GetGUID();

                                    if (belmont->IsAIEnabled())
                                        belmont->AI()->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_SILVERLAINE_OUTRO);
                                }

                                if (Creature* cromush = instance->SummonCreature(47294, CromushSP[0]))
                                {
                                    cromushGUID = cromush->GetGUID();
                                    cromush->SetVisible(false);
                                }
                            }
                        }
                        break;
                    case SHADOWFANG_EVENT_WALDEN_INTRO:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                            {
                                DespawnWorgens();

                                if (Creature* ivar = instance->SummonCreature(47006, IvarSP[4]))
                                {
                                    ivarGUID = ivar->GetGUID();

                                    if (ivar->IsAIEnabled())
                                        ivar->AI()->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_WALDEN_INTRO);
                                }

                                for (int i = 24; i < 30; ++i)
                                    if (Creature* berserker = instance->SummonCreature(47027, BerserkerSP[i]))
                                        berserkerGUID.push_back(berserker->GetGUID());
                            }
                            else
                            {
                                DespawnForsakens();

                                for (int i = 12; i < 16; ++i)
                                    if (Creature* trooper = instance->SummonCreature(47030, TrooperSP[i]))
                                        trooperGUID.push_back(trooper->GetGUID());

                                for (int i = 6; i < 8; ++i)
                                    if (Creature* blightspreader = instance->SummonCreature(47031, BlightspreaderSP[i]))
                                        blightspreaderGUID.push_back(blightspreader->GetGUID());

                                if (Creature* belmont = instance->SummonCreature(47293, BelmontSP[4]))
                                {
                                    belmontGUID = belmont->GetGUID();

                                    if (belmont->IsAIEnabled())
                                        belmont->AI()->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_WALDEN_INTRO);
                                }

                                if (Creature* cromush = instance->SummonCreature(47294, CromushSP[1]))
                                    cromushGUID = cromush->GetGUID();
                            }
                        }
                        break;
                    case SHADOWFANG_EVENT_WALDEN_OUTRO_DONE:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                            {
                                for (auto itr = berserkerGUID.begin(); itr != berserkerGUID.end(); ++itr)
                                {
                                    if (Creature* berserker = instance->GetCreature(*itr))
                                    {
                                        berserker->GetMotionMaster()->MoveSplinePath(2, false, false, 0.f, false, false);
                                        berserker->DespawnOrUnsummon(berserker->GetSplineDuration());
                                    }
                                }
                            }
                            else
                            {
                                if (Creature* cromush = instance->GetCreature(cromushGUID))
                                {
                                    cromush->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                                    cromush->DespawnOrUnsummon(cromush->GetSplineDuration());
                                }

                                for (auto itr = trooperGUID.begin(); itr != trooperGUID.end(); ++itr)
                                {
                                    if (Creature* trooper = instance->GetCreature(*itr))
                                    {
                                        trooper->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                                        trooper->DespawnOrUnsummon(trooper->GetSplineDuration());
                                    }
                                }

                                for (auto itr = blightspreaderGUID.begin(); itr != blightspreaderGUID.end(); ++itr)
                                {
                                    if (Creature* blightspreader = instance->GetCreature(*itr))
                                    {
                                        blightspreader->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                                        blightspreader->DespawnOrUnsummon(blightspreader->GetSplineDuration());
                                    }
                                }
                            }
                        }
                        break;
                    case SHADOWFANG_EVENT_SPRINGVALE_BRIDGE:
                        {
                            for (int i = 21; i < 24; ++i)
                            {
                                if (Creature* berserker = instance->SummonCreature(47027, BerserkerSP[i]))
                                {
                                    berserkerGUID.push_back(berserker->GetGUID());
                                    berserker->GetMotionMaster()->MoveSplinePath(i, false, true, 0.f, false, false);
                                }
                            }

                            if (Creature* ivar = instance->SummonCreature(47006, IvarSP[3]))
                            {
                                ivarGUID = ivar->GetGUID();

                                if (ivar->IsAIEnabled())
                                    ivar->AI()->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_SPRINGVALE_BRIDGE);
                            }
                        }
                        break;
                    case SHADOWFANG_EVENT_SPRINGVALE_BRIDGE_DONE:
                        {
                            if (Creature* ivar = instance->GetCreature(ivarGUID))
                                if (ivar->IsAIEnabled())
                                    ivar->AI()->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_SPRINGVALE_BRIDGE_DONE);
                        }
                        break;
                    case SHADOWFANG_EVENT_GODGREY_INTRO:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                            {
                                DespawnWorgens();

                                if (Creature* ivar = instance->SummonCreature(47006, IvarSP[5]))
                                {
                                    ivarGUID = ivar->GetGUID();

                                    if (ivar->IsAIEnabled())
                                        ivar->AI()->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_GODGREY_INTRO);
                                }

                                for (int i = 30; i < 36; ++i)
                                {
                                    if (Creature* berserker = instance->SummonCreature(47027, BerserkerSP[i]))
                                    {
                                        berserkerGUID.push_back(berserker->GetGUID());
                                        berserker->AddAura(70628, berserker);
                                    }
                                }
                            }
                            else
                            {
                                DespawnForsakens();

                                for (int i = 16; i < 20; ++i)
                                    if (Creature* trooper = instance->SummonCreature(47030, TrooperSP[i]))
                                        trooperGUID.push_back(trooper->GetGUID());

                                for (int i = 8; i < 10; ++i)
                                    if (Creature* blightspreader = instance->SummonCreature(47031, BlightspreaderSP[i]))
                                        blightspreaderGUID.push_back(blightspreader->GetGUID());

                                if (Creature* belmont = instance->SummonCreature(47293, BelmontSP[5]))
                                {
                                    belmontGUID = belmont->GetGUID();

                                    if (belmont->IsAIEnabled())
                                        belmont->AI()->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_GODGREY_INTRO);
                                }

                                if (Creature* cromush = instance->SummonCreature(47294, CromushSP[2]))
                                {
                                    cromushGUID = cromush->GetGUID();
                                    cromush->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_STUN);
                                }

                                for (auto itr = trooperGUID.begin(); itr != trooperGUID.end(); ++itr)
                                    if (Creature* creature = instance->GetCreature(*itr))
                                        creature->AddAura(70628, creature);

                                for (auto itr = blightspreaderGUID.begin(); itr != blightspreaderGUID.end(); ++itr)
                                    if (Creature* creature = instance->GetCreature(*itr))
                                        creature->AddAura(70628, creature);
                            }
                        }
                        break;
                    case SHADOWFANG_EVENT_SPRINGVALE_OUTRO:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                            {
                                DespawnWorgens();

                                for (int i = 18; i < 21; ++i)
                                {
                                    if (Creature* berserker = instance->SummonCreature(47027, BerserkerSP[i]))
                                    {
                                        berserkerGUID.push_back(berserker->GetGUID());
                                        berserker->GetMotionMaster()->MoveSplinePath(i, false, true, 0.f, false, false);
                                    }
                                }
                            }
                            else
                            {
                                DespawnForsakens();

                                if (Creature* belmont = instance->SummonCreature(47293, BelmontSP[3]))
                                {
                                    belmontGUID = belmont->GetGUID();

                                    if (belmont->IsAIEnabled())
                                        belmont->AI()->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_SILVERLAINE_OUTRO);
                                }
                            }
                        }
                        break;
                    case SHADOWFANG_EVENT_WALDEN_OUTRO:
                        {
                            if (Creature* leader = instance->GetCreature(GetOwnerTeam() == ALLIANCE ? ivarGUID : belmontGUID))
                                if (leader->IsAIEnabled())
                                    leader->AI()->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_WALDEN_OUTRO);
                        }
                        break;
                }
            }

            void DespawnForsakens()
            {
                DespawnCreature(belmontGUID);
                DespawnCreature(cromushGUID);
                DespawnCreatureContainer(trooperGUID);
                DespawnCreatureContainer(blightspreaderGUID);
            }

            void DespawnWorgens()
            {
                DespawnCreature(ivarGUID);
                DespawnCreatureContainer(berserkerGUID);
            }

            void Update(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_APFS_ASHBURY_TO_MALEB:
                            {
                                events.ScheduleEvent(EVENT_APFS_MALEB, 5000);

                                if (Creature* ashbury = instance->GetCreature(ashburyGUID))
                                    if (ashbury->IsAIEnabled())
                                        ashbury->AI()->Talk(7);
                            }
                            break;
                        case EVENT_APFS_MALEB:
                            {
                                events.ScheduleEvent(EVENT_APFS_ASHBURY_TO_SOLDIER, 25000);

                                if (Creature* ashbury = instance->GetCreature(ashburyGUID))
                                    if (Creature* maleb = ashbury->FindNearestCreature(47862, 50.0f))
                                        if (maleb->IsAIEnabled())
                                            maleb->AI()->Talk(0);
                            }
                            break;
                        case EVENT_APFS_ASHBURY_TO_SOLDIER:
                            {
                                events.ScheduleEvent(EVENT_APFS_SOLDIER, 5000);

                                if (Creature* ashbury = instance->GetCreature(ashburyGUID))
                                    if (ashbury->IsAIEnabled())
                                        ashbury->AI()->Talk(8);
                            }
                            break;
                        case EVENT_APFS_SOLDIER:
                            {
                                if (Creature* ashbury = instance->GetCreature(ashburyGUID))
                                    if (Creature* soldier = ashbury->FindNearestCreature(47865, 50.0f))
                                        if (soldier->IsAIEnabled())
                                            soldier->AI()->Talk(0);
                            }
                            break;
                    }
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case 18895:
                        ashburyDoorGUID = go->GetGUID();
                        break;
                    case 18972:
                        waldenDoorGUID = go->GetGUID();
                        break;
                    case 18971:
                        godfreyDoorGUID = go->GetGUID();
                        break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case TYPE_BARON_ASHBURY:
                        {
                            if (state == DONE)
                                SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_ASHBURY_OUTRO);
                        }
                        break;
                    case TYPE_BARON_SILVERLAINE:
                        {
                            if (state == DONE)
                                SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_SILVERLAINE_OUTRO);
                        }
                        break;
                    case TYPE_COMMANDER_SPRINGVALE:
                        {
                            if (state == DONE)
                                SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_SPRINGVALE_OUTRO);
                        }
                        break;
                    case TYPE_LORD_WALDEN:
                        {
                            if (state == DONE)
                                SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_WALDEN_OUTRO);
                        }
                        break;
                }

                return true;
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_SHADOWFANG_EVENT:
                        storableData[ID_SHADOWFANG_EVENT] = data;
                        UpdateShadowfangEvent();
                        SaveToDB();
                        break;
                    case TYPE_GARGOYLE_FG:
                        {
                            storableData[ID_GARGOYLE_FG] = data;

                            if (data == DONE)
                            {
                                if (Creature* gargoyle = instance->GetCreature(sleeperGUID[0]))
                                    if (gargoyle->IsAIEnabled())
                                        gargoyle->AI()->Talk(0);

                                for (int i = 0; i < 2; ++i)
                                {
                                    if (Creature* gargoyle = instance->GetCreature(gargoyleGUID[i]))
                                        if (gargoyle->IsAIEnabled())
                                            gargoyle->AI()->SetData(TYPE_GARGOYLE_FG, DONE);

                                    if (Creature* gargoyle = instance->GetCreature(sleeperGUID[i]))
                                        if (gargoyle->IsAIEnabled())
                                            gargoyle->AI()->SetData(TYPE_GARGOYLE_FG, DONE);
                                }
                            }
                        }
                        break;
                    case TYPE_GARGOYLE_SG:
                        {
                            storableData[ID_GARGOYLE_SG] = data;

                            if (data == DONE)
                            {
                                if (Creature* gargoyle = instance->GetCreature(sleeperGUID[2]))
                                    if (gargoyle->IsAIEnabled())
                                        gargoyle->AI()->Talk(0);

                                for (int i = 2; i < 4; ++i)
                                {
                                    if (Creature* gargoyle = instance->GetCreature(gargoyleGUID[i]))
                                        if (gargoyle->IsAIEnabled())
                                            gargoyle->AI()->SetData(TYPE_GARGOYLE_SG, DONE);

                                    if (Creature* gargoyle = instance->GetCreature(sleeperGUID[i]))
                                        if (gargoyle->IsAIEnabled())
                                            gargoyle->AI()->SetData(TYPE_GARGOYLE_SG, DONE);
                                }
                            }
                        }
                        break;
                }

                if (data == DONE)
                    SaveToDB();
            }

            ObjectGuid GetGuidData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_CROMUSH: return cromushGUID;
                    case TYPE_IVAR:    return ivarGUID;
                }

                return ObjectGuid::Empty;
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_SHADOWFANG_EVENT: return storableData[ID_SHADOWFANG_EVENT];
                    case TYPE_GARGOYLE_FG:      return storableData[ID_GARGOYLE_FG];
                    case TYPE_GARGOYLE_SG:      return storableData[ID_GARGOYLE_SG];
                }

                return 0;
            }

            std::string GetSaveData()
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "S K " << GetBossSaveData();

                for (uint8 i = 0; i < ID_MAX_EVENT_ENCOUNTER; ++i)
                    saveStream << storableData[i] << " ";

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

                if (dataHead1 == 'S' && dataHead2 == 'K')
                {
                    for (uint8 i = 0; i < MAX_BOSS_ENCOUNTER; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState != DONE)
                            tmpState = NOT_STARTED;

                        SetBossState(i, EncounterState(tmpState));
                    }

                    for (uint8 i = 0; i < ID_MAX_EVENT_ENCOUNTER; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState != DONE)
                            tmpState = NOT_STARTED;

                        storableData[i] = tmpState;
                    }
                }
                else
                    OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }
        };
};

void AddSC_instance_shadowfang_keep()
{
    new instance_shadowfang_keep();
}
