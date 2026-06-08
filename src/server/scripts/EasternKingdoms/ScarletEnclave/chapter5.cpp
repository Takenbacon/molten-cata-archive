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

#include "MoveSpline.h"
#include "MoveSplineInit.h"

enum
{
    TYPE_FIGHT_POINT_ID     = 100,
    TYPE_EVENT_STATE        = 101,

    ACTION_START_ENCOUNTER  = -100,
    ACTION_FINISH_FIGHT     = -101,
    ACTION_OUTRO            = -102,
};

const Position DefenderSP[80] =
{
    { 2305.290039f, -5286.890137f, 82.023003f, 5.025210f },
    { 2279.020020f, -5290.140137f, 83.309998f, 1.538280f },
    { 2275.850098f, -5292.910156f, 83.378998f, 1.542210f },
    { 2249.010010f, -5315.419922f, 82.082001f, 3.841610f },
    { 2244.189941f, -5313.899902f, 82.167000f, 4.897970f },
    { 2240.199951f, -5317.189941f, 82.167000f, 5.950400f },
    { 2282.320068f, -5290.459961f, 83.466003f, 1.459740f },
    { 2285.060059f, -5294.319824f, 84.103996f, 1.542210f },
    { 2293.139893f, -5298.870117f, 81.996002f, 4.660240f },
    { 2292.820068f, -5302.830078f, 81.997002f, 1.436190f },
    { 2262.750000f, -5316.819824f, 81.823997f, 0.040550f },
    { 2309.050049f, -5289.979980f, 82.052002f, 1.973930f },
    { 2318.149902f, -5280.580078f, 81.913002f, 2.806710f },
    { 2317.280029f, -5283.520020f, 81.799004f, 2.700690f },
    { 2303.590088f, -5291.970215f, 81.996002f, 1.973930f },
    { 2315.550049f, -5286.540039f, 82.070999f, 2.684980f },
    { 2328.169922f, -5287.430176f, 81.775002f, 0.006750f },
    { 2310.770020f, -5300.490234f, 81.996002f, 5.814790f },
    { 2250.060059f, -5321.200195f, 81.976997f, 2.954110f },
    { 2311.820068f, -5303.450195f, 81.996002f, 1.122030f },
    { 2285.780029f, -5317.930176f, 88.725998f, 2.208240f },
    { 2260.510010f, -5321.089844f, 81.808998f, 5.330210f },
    { 2245.649902f, -5324.379883f, 82.167000f, 1.513690f },
    { 2281.540039f, -5321.069824f, 88.919998f, 2.310340f },
    { 2314.090088f, -5299.569824f, 81.996002f, 4.204720f },
    { 2240.760010f, -5322.680176f, 82.167000f, 0.633240f },
    { 2314.719971f, -5302.850098f, 81.996002f, 2.614290f },
    { 2332.129883f, -5283.279785f, 81.778999f, 4.727010f },
    { 2255.639893f, -5336.839844f, 86.000000f, 5.758240f },
    { 2317.060059f, -5304.970215f, 81.996002f, 2.698080f },
    { 2288.159912f, -5325.899902f, 90.889999f, 2.208260f },
    { 2315.959961f, -5307.879883f, 81.996002f, 2.772690f },
    { 2318.459961f, -5305.870117f, 81.996002f, 2.702000f },
    { 2318.330078f, -5308.850098f, 81.996002f, 2.741280f },
    { 2269.909912f, -5334.500000f, 87.436996f, 1.772360f },
    { 2260.610107f, -5336.569824f, 86.637001f, 3.916490f },
    { 2331.840088f, -5291.580078f, 81.808998f, 1.581490f },
    { 2321.639893f, -5307.319824f, 81.996002f, 2.721640f },
    { 2320.689941f, -5309.859863f, 81.996002f, 2.737350f },
    { 2335.679932f, -5287.700195f, 81.930000f, 2.963790f },
    { 2323.659912f, -5308.220215f, 81.996002f, 2.721640f },
    { 2322.840088f, -5310.779785f, 81.996002f, 2.717710f },
    { 2275.280029f, -5333.870117f, 88.411003f, 1.764500f },
    { 2258.120117f, -5341.790039f, 86.862000f, 1.697730f },
    { 2256.120117f, -5344.970215f, 86.940002f, 1.556110f },
    { 2259.159912f, -5345.080078f, 86.940002f, 1.473640f },
    { 2295.790039f, -5335.799805f, 90.878998f, 2.128540f },
    { 2323.219971f, -5311.279785f, 81.996002f, 2.669020f },
    { 2297.800049f, -5334.680176f, 90.878998f, 2.038220f },
    { 2293.989990f, -5337.020020f, 90.878998f, 2.128540f },
    { 2270.060059f, -5345.080078f, 86.941002f, 1.666320f },
    { 2297.949951f, -5337.180176f, 90.879997f, 2.148180f },
    { 2300.520020f, -5338.390137f, 90.879997f, 2.085350f },
    { 2296.110107f, -5338.089844f, 90.878998f, 2.124620f },
    { 2292.179932f, -5338.330078f, 90.878998f, 2.181170f },
    { 2294.010010f, -5339.129883f, 90.878998f, 2.089270f },
    { 2298.370117f, -5339.319824f, 90.879997f, 2.077490f },
    { 2300.270020f, -5340.310059f, 90.879997f, 2.069640f },
    { 2258.959961f, -5347.290039f, 86.940002f, 1.497200f },
    { 2296.469971f, -5340.549805f, 90.879997f, 2.065710f },
    { 2294.340088f, -5341.850098f, 90.879997f, 2.014660f },
    { 2256.040039f, -5348.200195f, 86.940002f, 1.587520f },
    { 2259.199951f, -5349.609863f, 86.940002f, 1.734390f },
    { 2256.100098f, -5350.189941f, 86.940002f, 1.591450f },
    { 2302.090088f, -5340.850098f, 90.879997f, 2.189020f },
    { 2296.449951f, -5342.419922f, 90.879997f, 2.082990f },
    { 2298.350098f, -5341.229980f, 90.879997f, 2.010730f },
    { 2300.239990f, -5342.290039f, 90.879997f, 2.104980f },
    { 2298.449951f, -5343.620117f, 90.879997f, 2.104980f },
    { 2301.550049f, -5342.790039f, 90.879997f, 2.163890f },
    { 2296.600098f, -5344.750000f, 90.879997f, 2.148180f },
    { 2300.360107f, -5344.069824f, 90.879997f, 2.106560f },
    { 2298.560059f, -5344.939941f, 90.879997f, 2.136400f },
    { 2306.610107f, -5344.060059f, 90.879997f, 2.328810f },
    { 2297.050049f, -5350.069824f, 90.879997f, 2.200010f },
    { 2299.830078f, -5348.370117f, 90.879997f, 2.124610f },
    { 2304.659912f, -5345.270020f, 90.878998f, 2.159950f },
    { 2305.810059f, -5347.200195f, 91.573997f, 2.159950f },
    { 2303.050049f, -5348.009766f, 91.573997f, 2.171730f },
    { 2300.149902f, -5350.930176f, 91.573997f, 2.242420f },
};

const Position GhoulSP[40] =
{
    { 2431.60f, -5168.50f, 80.0655f, 2.01250f },
    { 2440.36f, -5170.79f, 78.8762f, 2.27325f },
    { 2430.34f, -5179.29f, 78.0889f, 1.70855f },
    { 2436.31f, -5158.08f, 81.9756f, 2.33844f },
    { 2449.33f, -5141.37f, 79.8002f, 3.06494f },
    { 2433.93f, -5144.61f, 83.4121f, 1.73369f },
    { 2418.45f, -5148.59f, 84.8348f, 0.93257f },
    { 2411.97f, -5155.36f, 83.0193f, 0.70088f },
    { 2398.57f, -5147.04f, 82.0928f, 0.14325f },
    { 2395.42f, -5135.42f, 81.4609f, 6.13584f },
    { 2388.75f, -5161.50f, 75.3399f, 0.36708f },
    { 2394.10f, -5169.71f, 76.3456f, 0.94435f },
    { 2399.62f, -5174.35f, 78.4307f, 0.87759f },
    { 2406.36f, -5181.26f, 78.0531f, 1.11714f },
    { 2414.04f, -5175.75f, 79.5035f, 1.42737f },
    { 2446.58f, -5146.98f, 80.0656f, 2.86073f },
    { 2444.90f, -5156.28f, 79.8760f, 2.55442f },
    { 2436.26f, -5111.44f, 79.3697f, 4.45508f },
    { 2422.48f, -5110.12f, 80.2066f, 4.95773f },
    { 2432.70f, -5123.44f, 81.2245f, 4.56897f },
    { 2404.04f, -5155.62f, 81.8081f, 0.44991f },
    { 2396.02f, -5152.85f, 80.1592f, 0.20487f },
    { 2393.20f, -5145.77f, 80.4921f, 0.29676f },
    { 2402.40f, -5141.75f, 83.2543f, 6.10478f },
    { 2412.92f, -5144.78f, 84.5645f, 0.57557f },
    { 2401.64f, -5167.47f, 79.3735f, 0.61877f },
    { 2395.40f, -5162.37f, 77.2931f, 0.53630f },
    { 2406.23f, -5162.73f, 80.5257f, 0.67375f },
    { 2407.24f, -5174.07f, 80.4058f, 1.08216f },
    { 2414.11f, -5168.09f, 81.1106f, 1.19604f },
    { 2423.66f, -5144.30f, 84.4574f, 0.64626f },
    { 2402.89f, -5134.01f, 82.7684f, 6.03802f },
    { 2390.32f, -5130.94f, 80.1217f, 6.10084f },
    { 2384.39f, -5136.72f, 78.3595f, 6.15424f },
    { 2386.65f, -5146.98f, 77.8623f, 0.09882f },
    { 2420.57f, -5174.93f, 78.8855f, 1.51646f },
    { 2414.07f, -5180.82f, 77.8697f, 1.28084f },
    { 2427.60f, -5173.57f, 78.9831f, 1.90524f },
    { 2437.29f, -5163.36f, 80.6641f, 2.56498f },
    { 2439.05f, -5153.46f, 81.4344f, 2.82416f },
};

const Position WarriorSP[20] =
{
    { 2422.94f, -5139.60f, 83.8019f, 0.94438f },
    { 2431.69f, -5150.36f, 83.7377f, 1.30017f },
    { 2439.04f, -5147.73f, 81.7467f, 1.45961f },
    { 2448.13f, -5132.04f, 79.4611f, 3.56604f },
    { 2440.23f, -5119.01f, 78.9702f, 4.34201f },
    { 2430.53f, -5116.94f, 79.7512f, 4.66559f },
    { 2423.74f, -5120.98f, 80.9650f, 5.22950f },
    { 2423.55f, -5131.81f, 83.2184f, 6.02275f },
    { 2408.61f, -5138.20f, 83.7292f, 6.20339f },
    { 2407.85f, -5150.44f, 83.7312f, 0.63491f },
    { 2412.48f, -5160.87f, 81.7372f, 1.06689f },
    { 2422.21f, -5169.76f, 80.3774f, 1.25538f },
    { 2407.74f, -5168.76f, 80.8225f, 0.88781f },
    { 2399.26f, -5160.57f, 79.0472f, 0.54538f },
    { 2389.99f, -5152.75f, 77.8413f, 0.39380f },
    { 2388.34f, -5141.08f, 79.2396f, 0.30426f },
    { 2382.87f, -5130.88f, 78.5692f, 5.79891f },
    { 2393.05f, -5108.18f, 82.6364f, 5.75571f },
    { 2386.57f, -5120.42f, 80.8382f, 6.01882f },
    { 2422.29f, -5185.38f, 76.4784f, 1.31978f },
};

const Position AbominationSP[5]=
{
    { 2211.29f, -5237.47f, 80.4449f, 6.18413f },
    { 2205.08f, -5242.27f, 80.4924f, 5.36888f },
    { 2205.38f, -5254.52f, 81.1136f, 4.72879f },
    { 2218.59f, -5249.33f, 77.4819f, 5.50241f },
    { 2215.95f, -5261.65f, 78.5060f, 5.26678f },
};

const Position BehemothSP[2]=
{
    { 2453.18f, -5183.31f, 76.1869f, 3.22886f },
    { 2435.99f, -5097.61f, 82.9616f, 5.06145f },
};

const float FightCenter[40][3] =
{
    { 2294.47f, -5267.75f, 81.9088f },
    { 2278.28f, -5269.71f, 81.6773f },
    { 2269.02f, -5281.37f, 81.9334f },
    { 2256.46f, -5291.78f, 82.1128f },
    { 2242.38f, -5293.73f, 82.3179f },
    { 2240.20f, -5282.30f, 80.8274f },
    { 2270.33f, -5292.07f, 82.5783f },
    { 2289.71f, -5289.47f, 83.0052f },
    { 2285.33f, -5279.94f, 82.2469f },
    { 2266.26f, -5266.52f, 80.2357f },
    { 2254.21f, -5278.55f, 82.3676f },
    { 2303.72f, -5279.61f, 81.7767f },
    { 2306.84f, -5265.76f, 82.3290f },
    { 2294.57f, -5256.23f, 82.5506f },
    { 2280.62f, -5256.19f, 79.8759f },
    { 2267.28f, -5255.31f, 77.8694f },
    { 2314.73f, -5274.39f, 82.1561f },
    { 2303.82f, -5291.23f, 81.9962f },
    { 2245.10f, -5274.06f, 79.5598f },
    { 2297.14f, -5296.71f, 81.9971f },
    { 2281.72f, -5294.04f, 84.0133f },
    { 2260.72f, -5284.91f, 81.8315f },
    { 2257.56f, -5303.30f, 82.1678f },
    { 2261.71f, -5274.79f, 81.6346f },
    { 2294.73f, -5278.18f, 81.8266f },
    { 2248.37f, -5284.66f, 82.7297f },
    { 2286.23f, -5263.92f, 81.6330f },
    { 2310.64f, -5257.21f, 83.5010f },
    { 2249.55f, -5261.94f, 76.3345f },
    { 2273.73f, -5263.06f, 80.3042f },
    { 2255.91f, -5269.17f, 79.7881f },
    { 2270.24f, -5273.96f, 81.5958f },
    { 2277.65f, -5282.94f, 82.4287f },
    { 2287.14f, -5272.43f, 81.8750f },
    { 2262.90f, -5295.98f, 82.1675f },
    { 2249.64f, -5293.35f, 82.1654f },
    { 2302.98f, -5271.71f, 81.9079f },
    { 2311.02f, -5284.98f, 82.0025f },
    { 2297.68f, -5286.43f, 81.9953f },
    { 2299.03f, -5262.18f, 82.3391f },
};

const GOPosition  HolyLightningHSP[5] =
{
    { 2268.648f, -5344.329f, 86.94088f, 2.47836f, 0.f, 0.f, 0.9455185f, 0.3255684f },
    { 2290.013f, -5248.240f, 82.41460f, 0.06981f, 0.f, 0.f, 0.0348987f, 0.9993908f },
    { 2322.023f, -5299.277f, 81.99951f, 0.19198f, 0.f, 0.f, 0.0958452f, 0.9953963f },
    { 2256.331f, -5269.824f, 80.03564f, 1.01228f, 0.f, 0.f, 0.4848089f, 0.8746201f },
    { 2299.604f, -5267.319f, 81.93887f, 2.35619f, 0.f, 0.f, 0.9238787f, 0.3826855f },
};

const GOPosition  HolyLightningVSP[3] =
{
    { 2248.281f, -5308.292f, 80.57009f, 2.565632f, 0.f, 0.f, 0.9588194f, 0.2840165f },
    { 2281.657f, -5307.493f, 86.68705f, 5.026549f, 0.f, 0.f, -0.587784f, 0.8090174f },
    { 2291.603f, -5331.028f, 131.3173f, 5.410522f, 0.f, 0.f, -0.422617f, 0.9063079f },
};

const Position DefenderOutroSP[4] =
{
    { 2277.112f, -5278.047f, 82.21397f, 5.18362f },
    { 2285.049f, -5277.875f, 82.22345f, 4.01425f },
    { 2286.607f, -5281.870f, 82.40318f, 3.01942f },
    { 2275.101f, -5281.815f, 82.34644f, 0.05235f },
};

const float EventArea[2] = { 2299.705f, -5205.515f };

const Position KoltiraSP = { 2438.449951f, -5137.02002f, 82.6968f, 4.13643f };

const Position ThassarianSP = { 2431.820068f, -5130.470215f, 83.301102f, 4.04916f };

const Position OrbazSP = { 2436.040039f, -5132.310059f, 82.888397f, 3.90954f };

const Position TirionSP = { 2165.711f, -5266.124f, 95.5025f, 6.063953f };

const Position EligorSP = { 2277.47f, -5310.786f, 87.1491f, 1.623156f };

const Position KorfaxSP = { 2285.42f, -5305.125f, 86.24626f, 1.623156f };

const Position LeonidSP = { 2279.225f, -5320.23f, 88.8615f, 1.623156f };

const Position MaxwellSP = { 2276.197f, -5306.005f, 86.05442f, 1.623156f };

const Position RayneSP = { 2274.33f, -5318.618f, 88.09841f, 1.623156f };

const Position DukeSP = { 2286.514f, -5309.612f, 87.26872f, 1.623156f };

const Position RimblatSP = { 2280.8f, -5316.569f, 88.42204f, 1.623156f };

const Position OutroSP[]=
{
    // Koltira
    { 2286.580f, -5278.034f, 85.24726f, 4.433136f },
    // Thassarian
    { 2273.127f, -5277.294f, 85.07075f, 4.869469f },
    // Darion
    { 2280.008f, -5281.646f, 85.44575f, 4.781867f },
    // Alexandros
    { 2280.162f, -5263.098f, 81.11143f, 4.705677f },
    // Darion Ghost
    { 2280.538f, -5280.103f, 82.41162f, 1.605703f },
    // Lich King
    { 2280.304f, -5257.205f, 80.09781f, 4.625123f },
};

const  Position ScourgeAttackPos = { 2275.77f, -5243.12f, 79.0605f, 4.78495f };

#define HACKY_HACK "We need to regain our strength before we can burn down the chapel. In the meantime, continue the fight for our cause.."

struct LightOfDawnFighterAI : public ScriptedAI
{
    LightOfDawnFighterAI(Creature* creature, uint8 type = FIGHTER_TYPE_SCOURGE_DEFAULT)
        : ScriptedAI(creature)
        , fighterType(type)
        , outro(false)
    { }

    enum
    {
        FIGHTER_TYPE_SCOURGE_DEFAULT    = 1,
        FIGHTER_TYPE_SCOURGE_HERO       = 2,
        FIGHTER_TYPE_CHAPEL_DEFAULT     = 3,
        FIGHTER_TYPE_CHAPEL_HERO        = 4,

        EMOTE_FALLS_UNCONSCIOUS         = 200,
    };

    EventMap events;
    uint8 fightCenter;
    uint8 fighterType;
    bool outro;

    void InitializeAI()
    {
        fightCenter = urand(0, 19);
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
            case ACTION_FINISH_FIGHT:
                outro = true;
                events.Reset();
                break;
            case ACTION_OUTRO:
                outro = true;
                break;
        }
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == TYPE_FIGHT_POINT_ID)
            fightCenter = data;
    }

    uint32 GetData(uint32 type) const override
    {
        if (type == TYPE_FIGHT_POINT_ID)
            return fightCenter;

        return 0;
    }

    bool IsOnValidPlace(Unit* target) const
    {
        if (target->GetTypeId() == TYPEID_PLAYER || target->IsAIEnabled() && target->GetAI()->GetData(TYPE_FIGHT_POINT_ID) == fightCenter)
            return target->GetExactDistSq(FightCenter[fightCenter][0], FightCenter[fightCenter][1], FightCenter[fightCenter][2]) <= 25.f;

        return false;
    }

    void AttackStart(Unit* target) override
    {
        if (outro || target->GetTypeId() == TYPEID_PLAYER || IsOnValidPlace(target))
            ScriptedAI::AttackStart(target);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
    }

    void _JustDied()
    {
        events.Reset();
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* logDamage) override
    {
        if (fighterType != FIGHTER_TYPE_SCOURGE_DEFAULT)
        {
            if (me->GetHealth() <= damage)
            {
                if (fighterType == FIGHTER_TYPE_SCOURGE_HERO)
                    me->SetHealth(me->GetMaxHealth());
                else if (fighterType == FIGHTER_TYPE_CHAPEL_HERO)
                {
                    if (logDamage)
                        *logDamage = 0;

                    damage = 0;
                    outro = true;
                    events.Reset();
                    Talk(EMOTE_FALLS_UNCONSCIOUS);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->SetStandState(UNIT_STAND_STATE_DEAD);
                }
            }
            else if (fighterType != FIGHTER_TYPE_CHAPEL_DEFAULT && attacker->GetTypeId() != TYPEID_PLAYER)
            {
                damage /= 10;

                if (logDamage)
                    *logDamage = damage;
            }
        }
    }

    Unit* SelectVictim()
    {
        auto const& threatlist = me->getThreatManager().getThreatList();

        if (threatlist.empty())
        {
            EnterEvadeMode();
            return NULL;
        }

        bool atFightArea = me->GetExactDistSq(FightCenter[fightCenter][0], FightCenter[fightCenter][1], FightCenter[fightCenter][2]) <= 25.f;

        if (atFightArea)
        {
            auto const& tauntAuras = me->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT);

            if (!tauntAuras.empty())
            {
                // Auras are pushed_back, last caster will be on the end
                for (auto aura = tauntAuras.rbegin(); aura != tauntAuras.rend(); ++aura)
                {
                    if (Unit* caster = (*aura)->GetCaster())
                    {
                        if (IsOnValidPlace(caster))
                        {
                            if (me->GetReactState() == REACT_PASSIVE)
                                me->SetReactState(REACT_AGGRESSIVE);

                            AttackStart(caster);
                            return caster;
                        }
                    }
                }
            }

            float threat = std::numeric_limits<float>::lowest();
            Unit* target = NULL;

            for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
            {
                if (Unit* currTarget = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                {
                    if ((*i)->getThreat() > threat && IsOnValidPlace(currTarget))
                    {
                        threat = (*i)->getThreat();
                        target = currTarget;
                    }
                }
            }

            if (target)
            {
                if (me->GetReactState() == REACT_PASSIVE)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->getThreatManager().resetAllAggro();
                    me->AddThreat(target, std::numeric_limits<float>::max());
                }

                AttackStart(target);
                return target;
            }
        }

        if (me->GetReactState() == REACT_AGGRESSIVE)
        {
            me->SetReactState(REACT_PASSIVE);
            AttackStop();
        }

        if (!me->isMoving() && !me->HasUnitState(UNIT_STATE_NOT_MOVE | UNIT_STATE_CASTING | UNIT_STATE_POSSESSED) && !atFightArea)
        {
            float dist = frand(0, 3.5f);
            float angle = frand(0, float(2 * M_PI));

            float x = FightCenter[fightCenter][0] + dist * cosf(angle);
            float y = FightCenter[fightCenter][1] + dist * sinf(angle);
            float z = me->GetMap()->GetHeight(x, y, FightCenter[fightCenter][2] + 5.0f);

            me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, false, NULL, 0.f, false, true);
        }

        return NULL;
    }

    bool UpdateVictim()
    {
        if (outro)
            return CreatureAI::UpdateVictim();

        if (!me->IsInCombat())
            return false;

        return SelectVictim();
    }

    void UpdateAI(uint32 diff)
    {
        if (!UpdateVictim())
            return;

        DoMeleeAttackIfReady();
    }
};

class npc_light_of_dawn_highlord_darion_mograine : public CreatureScript
{
    public:
        npc_light_of_dawn_highlord_darion_mograine() : CreatureScript("npc_light_of_dawn_highlord_darion_mograine") { }

    private:
        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            if (action == GOSSIP_ACTION_INFO_DEF + 1 && creature->IsAIEnabled())
                creature->AI()->DoAction(ACTION_START_ENCOUNTER);

            player->CLOSE_GOSSIP_MENU();
            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (creature->IsQuestGiver())
                player->PrepareQuestMenu(creature->GetGUID());

            player->ADD_GOSSIP_ITEM_DB(9795, 1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            if (creature->IsAIEnabled() && creature->AI()->GetData(TYPE_EVENT_STATE) == NOT_STARTED)
                if (player->GetQuestStatus(12801) == QUEST_STATUS_INCOMPLETE || player->IsGameMaster())
                    player->ADD_GOSSIP_ITEM_DB(9795, 1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new npc_highlord_darion_mograineAI(creature);
        }

        struct npc_highlord_darion_mograineAI : public LightOfDawnFighterAI
        {
            npc_highlord_darion_mograineAI(Creature* creature) : LightOfDawnFighterAI(creature, FIGHTER_TYPE_SCOURGE_HERO) { }

            enum
            {
                ENCOUNTER_TOTAL_DAWN                = 300,
                ENCOUNTER_TOTAL_SCOURGE             = 10000,

                WORLD_STATE_COUNTDOWN               = 3603,
                WORLD_STATE_COUNTDOWN_TIMER         = 3604,
                WORLD_STATE_EVENT_BEGIN             = 3605,
                WORLD_STATE_REMAINS                 = 3592,
                WORLD_STATE_REMAINS_SCOURGE         = 3591,
                WORLD_STATE_REMAINS_LIGHT           = 3590,

                SAY_LIGHT_OF_DAWN01                 = 0,  // pre text
                SAY_LIGHT_OF_DAWN02                 = 1,
                SAY_LIGHT_OF_DAWN03                 = 2,
                SAY_LIGHT_OF_DAWN04                 = 3,  // intro
                SAY_LIGHT_OF_DAWN05                 = 4,
                SAY_LIGHT_OF_DAWN06                 = 5,
                SAY_LIGHT_OF_DAWN07                 = 6,  // During the fight - Korfax, Champion of the Light
                SAY_LIGHT_OF_DAWN08                 = 7,  // Lord Maxwell Tyrosus
                SAY_LIGHT_OF_DAWN09                 = 8,  // Highlord Darion Mograine
                SAY_LIGHT_OF_DAWN25                 = 24, // After the fight
                SAY_LIGHT_OF_DAWN26                 = 25, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN27                 = 26, // Highlord Darion Mograine
                SAY_LIGHT_OF_DAWN28                 = 27, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN29                 = 28, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN30                 = 29, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN31                 = 30, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN32                 = 31, // Highlord Alexandros Mograine
                SAY_LIGHT_OF_DAWN33                 = 32, // Highlord Darion Mograine
                SAY_LIGHT_OF_DAWN34                 = 33, // Highlord Darion Mograine
                SAY_LIGHT_OF_DAWN35                 = 34, // Darion Mograine
                SAY_LIGHT_OF_DAWN36                 = 35, // Darion Mograine
                SAY_LIGHT_OF_DAWN37                 = 36, // Highlord Alexandros Mograine
                SAY_LIGHT_OF_DAWN38                 = 37, // Darion Mograine
                SAY_LIGHT_OF_DAWN39                 = 38, // Highlord Alexandros Mograine
                SAY_LIGHT_OF_DAWN40                 = 39, // Darion Mograine
                SAY_LIGHT_OF_DAWN41                 = 40, // Highlord Alexandros Mograine
                SAY_LIGHT_OF_DAWN42                 = 41, // Highlord Alexandros Mograine
                SAY_LIGHT_OF_DAWN43                 = 42, // The Lich King
                SAY_LIGHT_OF_DAWN44                 = 43, // Highlord Darion Mograine
                SAY_LIGHT_OF_DAWN45                 = 44, // The Lich King
                SAY_LIGHT_OF_DAWN46                 = 45, // The Lich King
                SAY_LIGHT_OF_DAWN47                 = 46, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN48                 = 47, // The Lich King
                SAY_LIGHT_OF_DAWN49                 = 48, // The Lich King
                SAY_LIGHT_OF_DAWN50                 = 49, // Lord Maxwell Tyrosus
                SAY_LIGHT_OF_DAWN51                 = 50, // The Lich King
                SAY_LIGHT_OF_DAWN52                 = 51, // Highlord Darion Mograine
                SAY_LIGHT_OF_DAWN53                 = 52, // Highlord Darion Mograine
                SAY_LIGHT_OF_DAWN54                 = 53, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN55                 = 54, // The Lich King
                SAY_LIGHT_OF_DAWN56                 = 55, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN57                 = 56, // The Lich King
                SAY_LIGHT_OF_DAWN58                 = 57, // The Lich King
                SAY_LIGHT_OF_DAWN59                 = 58, // The Lich King
                SAY_LIGHT_OF_DAWN60                 = 59, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN61                 = 60, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN62                 = 61, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN63                 = 62, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN64                 = 63, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN65                 = 64, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN66                 = 65, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN67                 = 66, // Highlord Tirion Fordring
                SAY_LIGHT_OF_DAWN68                 = 67, // Highlord Darion Mograine

                EMOTE_LIGHT_OF_DAWN04               = 71,
                EMOTE_LIGHT_OF_DAWN05               = 72,
                EMOTE_LIGHT_OF_DAWN08               = 75,
                EMOTE_LIGHT_OF_DAWN12               = 79,
                EMOTE_LIGHT_OF_DAWN15               = 82,

                GO_LIGHT_OF_DAWN                    = 191330,
                SPELL_THE_LIGHT_OF_DAWN_Q           = 53606, // quest credit

                SPELL_ANTI_MAGIC_ZONE               = 52893,
                SPELL_DEATH_STRIKE                  = 53639,
                SPELL_DEATH_EMBRACE                 = 53635,
                SPELL_ICY_TOUCH                     = 49723,
                SPELL_THE_LIGHT_OF_DAWN             = 53658,
                SPELL_THE_MIGHT_OF_MOGRAINE         = 53642, // on players when begins
                SPELL_UNHOLY_BLIGHT                 = 53640,

                // Highlord Darion Mograine
                NPC_HIGHLORD_DARION_MOGRAINE        = 29173,
                SPELL_ALEXANDROS_MOGRAINE_SPAWN     = 53667,
                SPELL_MOGRAINE_CHARGE               = 53679,
                SPELL_ASHBRINGER                    = 53701,
                SPELL_SHAKE_CAMERA                  = 33271,

                // Koltira Deathweaver & Orbaz Bloodbane are using the same abilities
                NPC_KOLTIRA_DEATHWEAVER             = 29199,
                NPC_ORBAZ_BLOODBANE                 = 29204, // this guy fleed
                NPC_THASSARIAN                      = 29200, // he also does SPELL_THE_LIGHT_OF_DAWN 53658
                // others
                NPC_RAMPAGING_ABOMINATION           = 29186,
                NPC_FLESH_BEHEMOTH                  = 29190, // giant guy
                NPC_ACHERUS_GHOUL                   = 29219, // just ghoul....
                NPC_WARRIOR_OF_THE_FROZEN_WASTES    = 29206, // use SPELL_CLEAVE 53631
                NPC_HIGHLORD_ALEXANDROS_MOGRAINE    = 29227, // ghost
                NPC_DARION_MOGRAINE                 = 29228, // ghost

                // Lich King
                NPC_THE_LICH_KING                   = 29183, // show up at end
                SPELL_APOCALYPSE                    = 53210,
                SPELL_TELEPORT_VISUAL               = 52233,
                SPELL_SOUL_FEAST_ALEX               = 53677, // on Alexandros
                SPELL_SOUL_FEAST_TIRION             = 53685, // on Tirion
                SPELL_ICEBOUND_VISAGE               = 53274, // not sure what is it for
                SPELL_REBUKE                        = 53680,
                SPELL_BONUS_DODGE                   = 8273,

                // ---- Dawn npc --------------------
                // Highlord Tirion Fordring
                NPC_HIGHLORD_TIRION_FORDRING        = 29175,
                EQUIP_HIGHLORD_TIRION_FORDRING      = 13262,
                SPELL_LAY_ON_HANDS                  = 53778,
                SPELL_REBIRTH_OF_THE_ASHBRINGER     = 53702,
                SPELL_TIRION_CHARGE                 = 53705,

                // others
                NPC_KORFAX_CHAMPION_OF_THE_LIGHT    = 29176,
                NPC_LORD_MAXWELL_TYROSUS            = 29178,
                NPC_LEONID_BARTHALOMEW_THE_REVERED  = 29179,
                NPC_DUKE_NICHOLAS_ZVERENHOFF        = 29180,
                NPC_COMMANDER_ELIGOR_DAWNBRINGER    = 29177,
                NPC_RAYNE                           = 29181,
                NPC_DEFENDER_OF_THE_LIGHT           = 29174, // also does SPELL_HEROIC_LEAP 53625
                NPC_RIMBLAT_EARTHSHATTER            = 29182,

                ACTION_UPDATE_TIME_TO_START_4       = 1,
                ACTION_UPDATE_TIME_TO_START_3       = 2,
                ACTION_UPDATE_TIME_TO_START_2       = 3,
                ACTION_UPDATE_TIME_TO_START_1       = 4,
                ACTION_UPDATE_TIME_TO_START_0       = 5,
                ACTION_START_INITIAL_SPEACH         = 6,
                ACTION_START_FIGHT                  = 7,
                ACTION_SAY_LIGHT_OF_DAWN04          = 8,
                ACTION_SAY_LIGHT_OF_DAWN05          = 9,
                ACTION_SUMMON_GHOUL                 = 10,
                ACTION_SUMMON_WARRIORS              = 11,
                ACTION_SAY_LIGHT_OF_DAWN06          = 12,
                ACTION_ATTACK_CHAPEL                = 13,
                ACTION_SUMMON_TIRION                = 14,
                ACTION_SUMMON_LIGHT_OF_DAWN         = 15,
                ACTION_FINISH_BATTLE                = 16,
                ACTION_DARION_ON_KNEELS             = 17,
                ACTION_KOLTIRA_ON_KNEELS            = 18,
                ACTION_THASSARIAN_ON_KNEELS         = 19,
                ACTION_SUMMON_ABOMINATIONS          = 20,

                ACTION_FINAL_SCENE                  = 200,
                ACTION_RESPAWN                      = 300,

                DEATH_KNIGHT_HORSE_A                = 25279,
                DEATH_KNIGHT_HORSE_B                = 25278,
                PALADIN_HORSE                       = 14338,

                AREA_QUEST_LIGHT_OF_DAWN            = 4361,
                AREA_QUEST_BROWMAN_MILL             = 4364,

                // Darion Mograine
                EVENT_ANTI_MAGIC_ZONE               = 1,
                EVENT_DEATH_STRIKE                  = 2,
                EVENT_DEATH_EMBRACE                 = 3,
                EVENT_ICY_TOUCH                     = 4,
                EVENT_UNHOLY_BLIGHT                 = 5,
                EVENT_FIGHT_SPEECH                  = 6,
            };

            // Dawn
            ObjectGuid tirionGUID;
            ObjectGuid alexandrosGUID;
            ObjectGuid darionGUID;
            ObjectGuid korfaxGUID;
            ObjectGuid maxwellGUID;
            ObjectGuid eligorGUID;
            ObjectGuid rayneGUID;
            ObjectGuid earthshatterGUID;
            ObjectGuid leonidGUID;
            ObjectGuid dukeGUID;
            GuidList defenderGUID;

            // Death
            ObjectGuid koltiraGUID;
            ObjectGuid orbazGUID;
            ObjectGuid thassarianGUID;
            ObjectGuid lichKingGUID;
            GuidList ghoulGUID;
            GuidList warriorGUID;
            GuidList behemothGUID;
            GuidList abominationGUID;

            GuidList lightningGUID;

            uint32 lightSoldiersCount;
            uint32 scourgeSoldiersCount;
            bool isBattle;
            bool eventInProgress;

            void InitializeAI()
            {
                Reset();
                me->SetReactDistance(5.f);
                me->SetCombatDistance(250.f);
                fightCenter = 26;
            }

            void Reset() override
            {
                events.Reset();

                outro = false;
                isBattle = false;
                eventInProgress = false;

                lightSoldiersCount = ENCOUNTER_TOTAL_DAWN;
                scourgeSoldiersCount = ENCOUNTER_TOTAL_SCOURGE;

                me->LoadEquipment();
                me->Mount(DEATH_KNIGHT_HORSE_A);
                me->SetStandState(UNIT_STAND_STATE_STAND);
                me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);

                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                me->GetMap()->SetAreaOrZoneOverrideLight(AREA_QUEST_LIGHT_OF_DAWN, 42, 5);
                me->GetMap()->SetAreaOrZoneOverrideLight(AREA_QUEST_BROWMAN_MILL, 42, 5);

                me->GetMap()->SetAreaOrZoneWeather(AREA_QUEST_LIGHT_OF_DAWN, 1, 0.f);
                me->GetMap()->SetAreaOrZoneWeather(AREA_QUEST_BROWMAN_MILL, 1, 0.f);

                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_COUNTDOWN, 0);
                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_COUNTDOWN_TIMER, 0);
                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_EVENT_BEGIN, 0);
                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_REMAINS, 0);
                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_REMAINS_SCOURGE, 0);
                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_REMAINS_LIGHT, 0);
                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_COUNTDOWN, 0);
                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_COUNTDOWN_TIMER, 0);
                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_EVENT_BEGIN, 0);
                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_REMAINS, 0);
                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_REMAINS_SCOURGE, 0);
                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_REMAINS_LIGHT, 0);

                DespawnCreature(tirionGUID);
                DespawnCreature(korfaxGUID);
                DespawnCreature(maxwellGUID);
                DespawnCreature(eligorGUID);
                DespawnCreature(rayneGUID);
                DespawnCreature(earthshatterGUID);
                DespawnCreature(leonidGUID);
                DespawnCreature(dukeGUID);
                DespawnCreatureContainer(defenderGUID);

                DespawnCreature(koltiraGUID);
                DespawnCreature(orbazGUID);
                DespawnCreature(thassarianGUID);
                DespawnCreature(lichKingGUID);
                DespawnCreatureContainer(abominationGUID);
                DespawnCreatureContainer(behemothGUID);
                DespawnCreatureContainer(ghoulGUID);
                DespawnCreatureContainer(warriorGUID);

                DespawnGOContainer(lightningGUID);

                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                if (Creature* koltira = me->SummonCreature(NPC_KOLTIRA_DEATHWEAVER, KoltiraSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                {
                    koltiraGUID = koltira->GetGUID();

                    if (koltira->IsAIEnabled())
                        koltira->AI()->SetData(TYPE_FIGHT_POINT_ID, 36);
                }

                if (Creature* orbaz = me->SummonCreature(NPC_ORBAZ_BLOODBANE, OrbazSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                {
                    orbazGUID = orbaz->GetGUID();

                    if (orbaz->IsAIEnabled())
                        orbaz->AI()->SetData(TYPE_FIGHT_POINT_ID, 28);
                }

                if (Creature* thassarian = me->SummonCreature(NPC_THASSARIAN, ThassarianSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                {
                    thassarianGUID = thassarian->GetGUID();

                    if (thassarian->IsAIEnabled())
                        thassarian->AI()->SetData(TYPE_FIGHT_POINT_ID, 23);
                }

                for (uint8 i = 0; i < 2; ++i)
                    if (Creature* behemoth = me->SummonCreature(NPC_FLESH_BEHEMOTH, BehemothSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 35000))
                        behemothGUID.push_back(behemoth->GetGUID());
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_EVENT_STATE)
                    return (eventInProgress ? IN_PROGRESS : NOT_STARTED);

                return LightOfDawnFighterAI::GetData(type);
            }

            void DoAction(int32 action)
            {
                LightOfDawnFighterAI::DoAction(action);

                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        {
                            if (!eventInProgress)
                            {
                                isBattle = true;
                                eventInProgress = true;

                                Talk(SAY_LIGHT_OF_DAWN01);

                                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_COUNTDOWN, 1);
                                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_COUNTDOWN_TIMER, 5);

                                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_COUNTDOWN, 1);
                                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_COUNTDOWN_TIMER, 5);

                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_UPDATE_TIME_TO_START_4), me->m_Events.CalculateTime(60000), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_UPDATE_TIME_TO_START_4:
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_COUNTDOWN_TIMER, 4);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_COUNTDOWN_TIMER, 4);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_UPDATE_TIME_TO_START_3), me->m_Events.CalculateTime(60000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_UPDATE_TIME_TO_START_3:
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_COUNTDOWN_TIMER, 3);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_COUNTDOWN_TIMER, 3);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_UPDATE_TIME_TO_START_2), me->m_Events.CalculateTime(60000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_UPDATE_TIME_TO_START_2:
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_COUNTDOWN_TIMER, 2);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_COUNTDOWN_TIMER, 2);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_UPDATE_TIME_TO_START_1), me->m_Events.CalculateTime(60000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_UPDATE_TIME_TO_START_1:
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_COUNTDOWN_TIMER, 1);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_COUNTDOWN_TIMER, 1);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_UPDATE_TIME_TO_START_0), me->m_Events.CalculateTime(60000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_UPDATE_TIME_TO_START_0:
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_COUNTDOWN_TIMER, 0);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_COUNTDOWN_TIMER, 0);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_INITIAL_SPEACH), me->m_Events.CalculateTime(60000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_START_INITIAL_SPEACH:
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_COUNTDOWN, 0);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_COUNTDOWN_TIMER, 0);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_EVENT_BEGIN, 1);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_REMAINS, 1);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_REMAINS_SCOURGE, scourgeSoldiersCount);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_REMAINS_LIGHT, lightSoldiersCount);

                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_COUNTDOWN, 0);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_COUNTDOWN_TIMER, 0);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_EVENT_BEGIN, 1);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_REMAINS, 1);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_REMAINS_SCOURGE, scourgeSoldiersCount);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_REMAINS_LIGHT, lightSoldiersCount);

                        me->GetMap()->SetActiveArea(AREA_QUEST_LIGHT_OF_DAWN, EventArea[0], EventArea[1], 225.f);

                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_LIGHT_OF_DAWN04), me->m_Events.CalculateTime(3000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SAY_LIGHT_OF_DAWN04:
                        {
                            Talk(SAY_LIGHT_OF_DAWN04);

                            for (uint8 i = 0; i < 80; ++i)
                            {
                                if (Creature* defender = me->SummonCreature(NPC_DEFENDER_OF_THE_LIGHT, DefenderSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                                {
                                    defenderGUID.push_back(defender->GetGUID());

                                    if (defender->IsAIEnabled())
                                    {
                                        uint8 fightPointId = i;

                                        if (fightPointId >= 40)
                                            fightPointId -= 40;

                                        defender->AI()->SetData(TYPE_FIGHT_POINT_ID, fightPointId);
                                    }

                                    defender->SetReactState(REACT_PASSIVE);
                                    defender->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                }
                            }

                            if (Creature* rimblat = me->SummonCreature(NPC_RIMBLAT_EARTHSHATTER, RimblatSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                            {
                                earthshatterGUID = rimblat->GetGUID();
                                rimblat->SetReactState(REACT_PASSIVE);
                                rimblat->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            if (Creature* korfax = me->SummonCreature(NPC_KORFAX_CHAMPION_OF_THE_LIGHT, KorfaxSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                            {
                                korfaxGUID = korfax->GetGUID();
                                korfax->SetReactState(REACT_PASSIVE);
                                korfax->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            if (Creature* maxwell = me->SummonCreature(NPC_LORD_MAXWELL_TYROSUS, MaxwellSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                            {
                                maxwellGUID = maxwell->GetGUID();
                                maxwell->SetReactState(REACT_PASSIVE);
                                maxwell->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            if (Creature* eligor = me->SummonCreature(NPC_COMMANDER_ELIGOR_DAWNBRINGER, EligorSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                            {
                                eligorGUID = eligor->GetGUID();
                                eligor->SetReactState(REACT_PASSIVE);
                                eligor->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            if (Creature* rayne = me->SummonCreature(NPC_RAYNE, RayneSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                            {
                                rayneGUID = rayne->GetGUID();
                                rayne->SetReactState(REACT_PASSIVE);
                                rayne->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            if (Creature* leonid = me->SummonCreature(NPC_LEONID_BARTHALOMEW_THE_REVERED, LeonidSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                            {
                                leonidGUID = leonid->GetGUID();
                                leonid->SetReactState(REACT_PASSIVE);
                                leonid->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            if (Creature* duke = me->SummonCreature(NPC_DUKE_NICHOLAS_ZVERENHOFF, DukeSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                            {
                                dukeGUID = duke->GetGUID();
                                duke->SetReactState(REACT_PASSIVE);
                                duke->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_LIGHT_OF_DAWN05), me->m_Events.CalculateTime(8000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_SAY_LIGHT_OF_DAWN05:
                        Talk(SAY_LIGHT_OF_DAWN05);

                        me->GetMap()->SetAreaOrZoneOverrideLight(AREA_QUEST_LIGHT_OF_DAWN, 1674, 20);
                        me->GetMap()->SetAreaOrZoneOverrideLight(AREA_QUEST_BROWMAN_MILL, 1674, 20);

                        me->GetMap()->SetAreaOrZoneWeather(AREA_QUEST_LIGHT_OF_DAWN, 108, 1.0f);
                        me->GetMap()->SetAreaOrZoneWeather(AREA_QUEST_BROWMAN_MILL, 108, 1.0f);

                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_GHOUL), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SUMMON_GHOUL:
                        {
                            DoCast(SPELL_SHAKE_CAMERA);

                            for (uint8 i = 0; i < 40; ++i)
                            {
                                if (Creature* ghoul = me->SummonCreature(NPC_ACHERUS_GHOUL, GhoulSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                                {
                                    ghoulGUID.push_back(ghoul->GetGUID());
                                    ghoul->CastSpell(ghoul, 53603, false);

                                    if (ghoul->IsAIEnabled())
                                        ghoul->AI()->SetData(TYPE_FIGHT_POINT_ID, i);
                                }
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_WARRIORS), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_SUMMON_WARRIORS:
                        {
                            DoCast(me, SPELL_SHAKE_CAMERA);

                            for (uint8 i = 0; i < 20; ++i)
                            {
                                if (Creature* warrior = me->SummonCreature(NPC_WARRIOR_OF_THE_FROZEN_WASTES, WarriorSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                                {
                                    warriorGUID.push_back(warrior->GetGUID());
                                    warrior->CastSpell(warrior, 53603, false);

                                    if (warrior->IsAIEnabled())
                                        warrior->AI()->SetData(TYPE_FIGHT_POINT_ID, i);
                                }
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_LIGHT_OF_DAWN06), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_SAY_LIGHT_OF_DAWN06:
                        Talk(SAY_LIGHT_OF_DAWN06);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ATTACK_CHAPEL), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_ATTACK_CHAPEL:
                        {
                            for (auto &guid : ghoulGUID)
                                StartAttackOnChapel(guid);

                            for (auto &guid : warriorGUID)
                                StartAttackOnChapel(guid);

                            for (auto &guid : behemothGUID)
                                StartAttackOnChapel(guid, NULL, 10.f);

                            me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
                            StartAttackOnChapel(ObjectGuid::Empty, me, 10.f);
                            StartAttackOnChapel(thassarianGUID, NULL, 10.f);
                            StartAttackOnChapel(koltiraGUID, NULL, 10.f);
                            StartAttackOnChapel(orbazGUID, NULL, 10.f);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_ABOMINATIONS), me->m_Events.CalculateTime(me->GetSplineDuration() > 3000 ? me->GetSplineDuration() - 3000 : me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_SUMMON_ABOMINATIONS:
                        {
                            for (uint8 i = 0; i < 5; ++i)
                            {
                                if (Creature* abomination = me->SummonCreature(NPC_RAMPAGING_ABOMINATION, AbominationSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 35000))
                                {
                                    abominationGUID.push_back(abomination->GetGUID());
                                    StartAttackOnChapel(ObjectGuid::Empty, abomination);
                                }
                            }
                        }
                        break;
                    case ACTION_START_FIGHT:
                        {
                            for (auto guid : defenderGUID)
                            {
                                if (Creature* defender = ObjectAccessor::GetCreature(*me, guid))
                                {
                                    defender->SetReactState(REACT_AGGRESSIVE);
                                    defender->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                }
                            }

                            if (Creature* rimblat = ObjectAccessor::GetCreature(*me, earthshatterGUID))
                            {
                                rimblat->SetReactState(REACT_AGGRESSIVE);
                                rimblat->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            if (Creature* korfax = ObjectAccessor::GetCreature(*me, korfaxGUID))
                            {
                                if (korfax->IsAIEnabled())
                                    korfax->AI()->Talk(SAY_LIGHT_OF_DAWN07);

                                korfax->SetReactState(REACT_AGGRESSIVE);
                                korfax->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            if (Creature* maxwell = ObjectAccessor::GetCreature(*me, maxwellGUID))
                            {
                                if (maxwell->IsAIEnabled())
                                    maxwell->AI()->Talk(SAY_LIGHT_OF_DAWN08);

                                maxwell->SetReactState(REACT_AGGRESSIVE);
                                maxwell->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            if (Creature* eligor = ObjectAccessor::GetCreature(*me, eligorGUID))
                            {
                                eligor->SetReactState(REACT_AGGRESSIVE);
                                eligor->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            if (Creature* rayne = ObjectAccessor::GetCreature(*me, rayneGUID))
                            {
                                rayne->SetReactState(REACT_AGGRESSIVE);
                                rayne->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            if (Creature* leonid = ObjectAccessor::GetCreature(*me, leonidGUID))
                            {
                                leonid->SetReactState(REACT_AGGRESSIVE);
                                leonid->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            if (Creature* duke = ObjectAccessor::GetCreature(*me, dukeGUID))
                            {
                                duke->SetReactState(REACT_AGGRESSIVE);
                                duke->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            me->CastSpell(me, SPELL_THE_MIGHT_OF_MOGRAINE, true); // need to fix, on player only
                            me->Dismount();

                            if (Creature* koltira = ObjectAccessor::GetCreature(*me, koltiraGUID))
                                koltira->Dismount();

                            if (Creature* thassarian = ObjectAccessor::GetCreature(*me, thassarianGUID))
                                thassarian->Dismount();

                            if (Creature* orbaz = ObjectAccessor::GetCreature(*me, orbazGUID))
                                orbaz->Dismount();

                            SetInCombatWithChapel(ObjectGuid::Empty, me);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_TIRION), me->m_Events.CalculateTime(300000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_SUMMON_TIRION:
                        {
                            isBattle = false;

                            me->GetMap()->SetAreaOrZoneOverrideLight(AREA_QUEST_LIGHT_OF_DAWN, 42, 5);
                            me->GetMap()->SetAreaOrZoneOverrideLight(AREA_QUEST_BROWMAN_MILL, 42, 5);

                            me->GetMap()->SetAreaOrZoneWeather(AREA_QUEST_LIGHT_OF_DAWN, 1, 0.f);
                            me->GetMap()->SetAreaOrZoneWeather(AREA_QUEST_BROWMAN_MILL, 1, 0.f);

                            if (Creature* tirion = me->SummonCreature(NPC_HIGHLORD_TIRION_FORDRING, TirionSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                            {
                                tirionGUID = tirion->GetGUID();
                                tirion->Mount(PALADIN_HORSE);
                                tirion->SetReactState(REACT_PASSIVE);
                                tirion->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                tirion->GetMotionMaster()->MoveSplinePath(1, false, false, 12.f);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_LIGHT_OF_DAWN), me->m_Events.CalculateTime(tirion->GetSplineDuration() / 2), true, DEFAULT_BASIC_EVENT_ID);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINISH_BATTLE), me->m_Events.CalculateTime(tirion->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_SUMMON_LIGHT_OF_DAWN:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                            {
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN25);

                                for (uint8 i = 0; i < 5; ++i)
                                    if (GameObject* go = tirion->SummonGameObject(191301, HolyLightningHSP[i]))
                                        lightningGUID.push_back(go->GetGUID());

                                for (uint8 i = 0; i < 3; ++i)
                                    if (GameObject* go = tirion->SummonGameObject(191302, HolyLightningVSP[i]))
                                        lightningGUID.push_back(go->GetGUID());
                            }
                        }
                        break;
                    case ACTION_FINISH_BATTLE:
                        {
                            DespawnGOContainer(lightningGUID);
                            DespawnCreatureContainer(defenderGUID);
                            DespawnCreatureContainer(abominationGUID);
                            DespawnCreatureContainer(behemothGUID);
                            DespawnCreatureContainer(ghoulGUID);
                            DespawnCreatureContainer(warriorGUID);

                            if (Creature* korfax = ObjectAccessor::GetCreature(*me, korfaxGUID))
                            {
                                StopFight(korfax);
                                korfax->SetStandState(UNIT_STAND_STATE_KNEEL);
                                korfax->GetMotionMaster()->MoveTargetedHome();
                            }

                            if (Creature* maxwell = ObjectAccessor::GetCreature(*me, maxwellGUID))
                            {
                                StopFight(maxwell);
                                maxwell->SetStandState(UNIT_STAND_STATE_KNEEL);
                                maxwell->GetMotionMaster()->MoveTargetedHome();
                            }

                            if (Creature* eligor = ObjectAccessor::GetCreature(*me, eligorGUID))
                            {
                                StopFight(eligor);
                                eligor->GetMotionMaster()->MoveTargetedHome();
                            }

                            if (Creature* rayne = ObjectAccessor::GetCreature(*me, rayneGUID))
                            {
                                StopFight(rayne);
                                rayne->GetMotionMaster()->MoveTargetedHome();
                            }

                            if (Creature* earthshatter = ObjectAccessor::GetCreature(*me, earthshatterGUID))
                            {
                                StopFight(earthshatter);
                                earthshatter->GetMotionMaster()->MoveTargetedHome();
                            }

                            if (Creature* leonid = ObjectAccessor::GetCreature(*me, leonidGUID))
                            {
                                StopFight(leonid);
                                leonid->GetMotionMaster()->MoveTargetedHome();
                            }

                            if (Creature* duke = ObjectAccessor::GetCreature(*me, dukeGUID))
                            {
                                StopFight(duke);
                                duke->GetMotionMaster()->MoveTargetedHome();
                            }

                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                            {
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN26);

                                tirion->Dismount();
                                tirion->SetFacingTo(1.692969f);
                            }

                            for (uint8 i = 0; i < 4; ++i)
                            {
                                if (Creature* defender = me->SummonCreature(NPC_DEFENDER_OF_THE_LIGHT, DefenderOutroSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                                {
                                    defenderGUID.push_back(defender->GetGUID());
                                    defender->SetReactState(REACT_PASSIVE);
                                    defender->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                    defender->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY2H);

                                    if (defender->IsAIEnabled())
                                        defender->AI()->DoAction(ACTION_OUTRO);
                                }
                            }

                            StopFight(me);
                            EnterHolyBubble(me);
                            me->GetMotionMaster()->MoveSplinePoint(OutroSP[2], 3.5f, true, true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DARION_ON_KNEELS), me->m_Events.CalculateTime(me->GetSplineDuration() + 500), true, DEFAULT_BASIC_EVENT_ID);

                            if (Creature* koltira = ObjectAccessor::GetCreature(*me, koltiraGUID))
                            {
                                StopFight(koltira);
                                EnterHolyBubble(koltira);
                                koltira->GetMotionMaster()->MoveSplinePoint(OutroSP[0], 3.5f, true, true);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_KOLTIRA_ON_KNEELS), me->m_Events.CalculateTime(koltira->GetSplineDuration() + 500), true, DEFAULT_BASIC_EVENT_ID);
                            }

                            if (Creature* thassarian = ObjectAccessor::GetCreature(*me, thassarianGUID))
                            {
                                StopFight(thassarian);
                                EnterHolyBubble(thassarian);
                                thassarian->GetMotionMaster()->MoveSplinePoint(OutroSP[1], 3.5f, true, true);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THASSARIAN_ON_KNEELS), me->m_Events.CalculateTime(thassarian->GetSplineDuration() + 500), true, DEFAULT_BASIC_EVENT_ID);
                            }

                            if (Creature* orbaz = ObjectAccessor::GetCreature(*me, orbazGUID))
                            {
                                if (orbaz->IsAIEnabled())
                                    orbaz->AI()->Talk(EMOTE_LIGHT_OF_DAWN04);

                                StopFight(orbaz);
                                orbaz->Mount(DEATH_KNIGHT_HORSE_A);
                                orbaz->GetMotionMaster()->MoveSplinePath(1, false, false, 10.f);
                                orbaz->DespawnOrUnsummon(orbaz->GetSplineDuration());
                            }
                        }
                        break;
                    case ACTION_KOLTIRA_ON_KNEELS:
                        {
                            if (Creature* koltira = ObjectAccessor::GetCreature(*me, koltiraGUID))
                            {
                                ExitHolyBubble(koltira);
                                koltira->SetFacingTo(OutroSP[0].GetOrientation());
                            }
                        }
                        break;
                    case ACTION_THASSARIAN_ON_KNEELS:
                        {
                            if (Creature* thassarian = ObjectAccessor::GetCreature(*me, thassarianGUID))
                            {
                                ExitHolyBubble(thassarian);
                                thassarian->SetFacingTo(OutroSP[1].GetOrientation());
                            }
                        }
                        break;
                    case ACTION_DARION_ON_KNEELS:
                        Talk(EMOTE_LIGHT_OF_DAWN05);
                        ExitHolyBubble(me);
                        me->SetFacingTo(OutroSP[2].GetOrientation());
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 0), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_FINAL_SCENE + 0:
                        Talk(SAY_LIGHT_OF_DAWN27);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 1), me->m_Events.CalculateTime(15000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_FINAL_SCENE + 1:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN28);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 2), me->m_Events.CalculateTime(21000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 2:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN29);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 3), me->m_Events.CalculateTime(13000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 3:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN30);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 4), me->m_Events.CalculateTime(13000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 4:
                        Talk(SAY_LIGHT_OF_DAWN31);
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 5), me->m_Events.CalculateTime(7000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_FINAL_SCENE + 5:
                        {
                            if (Creature* alexandros = me->SummonCreature(NPC_HIGHLORD_ALEXANDROS_MOGRAINE, OutroSP[3], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                            {
                                alexandrosGUID = alexandros->GetGUID();
                                alexandros->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                                alexandros->CastSpell(alexandros, SPELL_ALEXANDROS_MOGRAINE_SPAWN, true);
                                alexandros->GetMotionMaster()->MoveSplinePoint(2280.19f, -5267.878f, 81.61047f);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 6), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 6:
                        Talk(SAY_LIGHT_OF_DAWN33);
                        me->SetFacingTo(1.557603f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 7), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_FINAL_SCENE + 7:
                        {
                            if (Creature* alexandros = ObjectAccessor::GetCreature(*me, alexandrosGUID))
                            {
                                if (alexandros->IsAIEnabled())
                                    alexandros->AI()->Talk(SAY_LIGHT_OF_DAWN32);

                                alexandros->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 8), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 8:
                        Talk(SAY_LIGHT_OF_DAWN34);
                        me->SetStandState(UNIT_STAND_STATE_KNEEL);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 9), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_FINAL_SCENE + 9:
                        {
                            if (Creature* darion = me->SummonCreature(NPC_DARION_MOGRAINE, OutroSP[4], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                            {
                                darionGUID = darion->GetGUID();

                                if (darion->IsAIEnabled())
                                    darion->AI()->Talk(SAY_LIGHT_OF_DAWN35);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 10), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 10:
                        {
                            if (Creature* darion = ObjectAccessor::GetCreature(*me, darionGUID))
                                darion->GetMotionMaster()->MoveSplinePoint(2280.248f, -5269.87f, 81.82075f, 0.f, false);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 11), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 11:
                        {
                            if (Creature* darion = ObjectAccessor::GetCreature(*me, darionGUID))
                                if (darion->IsAIEnabled())
                                    darion->AI()->Talk(SAY_LIGHT_OF_DAWN36);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 12), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 12:
                        {
                            if (Creature* darion = ObjectAccessor::GetCreature(*me, darionGUID))
                                if (darion->IsAIEnabled())
                                    darion->AI()->Talk(EMOTE_LIGHT_OF_DAWN08);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 13), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 13:
                        {
                            if (Creature* alexandros = ObjectAccessor::GetCreature(*me, alexandrosGUID))
                                if (alexandros->IsAIEnabled())
                                    alexandros->AI()->Talk(SAY_LIGHT_OF_DAWN37);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 14), me->m_Events.CalculateTime(8000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 14:
                        {
                            if (Creature* darion = ObjectAccessor::GetCreature(*me, darionGUID))
                                if (darion->IsAIEnabled())
                                    darion->AI()->Talk(SAY_LIGHT_OF_DAWN38);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 15), me->m_Events.CalculateTime(8000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 15:
                        {
                            if (Creature* alexandros = ObjectAccessor::GetCreature(*me, alexandrosGUID))
                                if (alexandros->IsAIEnabled())
                                    alexandros->AI()->Talk(SAY_LIGHT_OF_DAWN39);

                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                tirion->GetMotionMaster()->MoveSplinePath(2, false, true);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 16), me->m_Events.CalculateTime(15000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 16:
                        {
                            if (Creature* darion = ObjectAccessor::GetCreature(*me, darionGUID))
                                if (darion->IsAIEnabled())
                                    darion->AI()->Talk(SAY_LIGHT_OF_DAWN40);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 17), me->m_Events.CalculateTime(11000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 17:
                        {
                            if (Creature* alexandros = ObjectAccessor::GetCreature(*me, alexandrosGUID))
                                if (alexandros->IsAIEnabled())
                                    alexandros->AI()->Talk(SAY_LIGHT_OF_DAWN41);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 18), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 18:
                        DespawnCreature(darionGUID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 19), me->m_Events.CalculateTime(24000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_FINAL_SCENE + 19:
                        {
                            if (Creature* alexandros = ObjectAccessor::GetCreature(*me, alexandrosGUID))
                                if (alexandros->IsAIEnabled())
                                    alexandros->AI()->Talk(SAY_LIGHT_OF_DAWN42);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 20), me->m_Events.CalculateTime(6000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 20:
                        {
                            if (Creature* arthas = me->SummonCreature(NPC_THE_LICH_KING, OutroSP[5], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                            {
                                lichKingGUID = arthas->GetGUID();
                                arthas->SetReactState(REACT_PASSIVE);
                                arthas->CastCustomSpell(SPELL_BONUS_DODGE, SPELLVALUE_BASE_POINT0, 1000);

                                if (arthas->IsAIEnabled())
                                    arthas->AI()->Talk(SAY_LIGHT_OF_DAWN43);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 21), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 21:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                            {
                                if (Unit* alexandros = ObjectAccessor::GetCreature(*me, alexandrosGUID))
                                {
                                    arthas->CastSpell(arthas, SPELL_ICEBOUND_VISAGE, false);
                                    arthas->CastSpell(alexandros, SPELL_SOUL_FEAST_ALEX, false);
                                }
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 22), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 22:
                        {
                            if (Creature* alexandros = ObjectAccessor::GetCreature(*me, alexandrosGUID))
                            {
                                alexandros->DespawnOrUnsummon();
                                alexandrosGUID.Clear();
                            }

                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                                if (arthas->IsAIEnabled())
                                    arthas->AI()->Talk(SAY_LIGHT_OF_DAWN45);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 23), me->m_Events.CalculateTime(3000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 23:
                        Talk(SAY_LIGHT_OF_DAWN44);
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 24), me->m_Events.CalculateTime(3000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_FINAL_SCENE + 24:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                            {
                                arthas->HandleEmoteCommand(EMOTE_ONESHOT_POINT);
                                arthas->GetMotionMaster()->MoveSplinePath(1, false, true);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 25), me->m_Events.CalculateTime(6000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 25:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                            {
                                if (arthas->IsAIEnabled())
                                    arthas->AI()->Talk(SAY_LIGHT_OF_DAWN46);

                                arthas->CastSpell(me, SPELL_REBUKE, false);
                            }

                            DoCast(me, SPELL_MOGRAINE_CHARGE);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 26), me->m_Events.CalculateTime(3000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 26:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN47);

                            me->SetStandState(UNIT_STAND_STATE_KNEEL);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 27), me->m_Events.CalculateTime(8000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 27:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                                if (arthas->IsAIEnabled())
                                    arthas->AI()->Talk(SAY_LIGHT_OF_DAWN48);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 28), me->m_Events.CalculateTime(15000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 28:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                                if (arthas->IsAIEnabled())
                                    arthas->AI()->Talk(SAY_LIGHT_OF_DAWN49);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 29), me->m_Events.CalculateTime(17000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 29:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                            {
                                if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                {
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(EMOTE_LIGHT_OF_DAWN12);

                                    tirion->SetStandState(UNIT_STAND_STATE_KNEEL);
                                    arthas->CastSpell(tirion, SPELL_SOUL_FEAST_TIRION, true);
                                }
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 30), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 30:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                            {
                                arthas->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

                                if (Creature* maxwell = ObjectAccessor::GetCreature(*me, maxwellGUID))
                                {
                                    if (maxwell->IsAIEnabled())
                                        maxwell->AI()->Talk(SAY_LIGHT_OF_DAWN50);

                                    maxwell->SetStandState(UNIT_STAND_STATE_STAND);
                                    ChargeArthas(ObjectGuid::Empty, arthas, maxwell);
                                }

                                if (Creature* korfax = ObjectAccessor::GetCreature(*me, korfaxGUID))
                                {
                                    korfax->SetStandState(UNIT_STAND_STATE_STAND);
                                    ChargeArthas(ObjectGuid::Empty, arthas, korfax);
                                }

                                ChargeArthas(earthshatterGUID, arthas);
                                ChargeArthas(eligorGUID, arthas);
                                ChargeArthas(leonidGUID, arthas);
                                ChargeArthas(rayneGUID, arthas);
                                ChargeArthas(dukeGUID, arthas);

                                for (auto & guid : defenderGUID)
                                    ChargeArthas(guid, arthas);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 31), me->m_Events.CalculateTime(4500), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 31:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                            {
                                if (arthas->IsAIEnabled())
                                    arthas->AI()->Talk(SAY_LIGHT_OF_DAWN51);

                                arthas->CastSpell((Unit*)NULL, SPELL_APOCALYPSE, false);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 32), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 32:
                        Talk(SAY_LIGHT_OF_DAWN52);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 33), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_FINAL_SCENE + 33:
                        {
                            Talk(SAY_LIGHT_OF_DAWN53);
                            me->SetStandState(UNIT_STAND_STATE_STAND);

                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                me->SetFacingToObject(tirion);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 34), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 34:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                me->CastSpell(tirion, SPELL_ASHBRINGER, true);

                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 0, uint32(EQUIP_UNEQUIP));
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 35), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 35:
                        {
                            Talk(EMOTE_LIGHT_OF_DAWN15);
                            me->SetStandState(UNIT_STAND_STATE_DEAD);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 36), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 36:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                            {
                                tirion->CastSpell(tirion, 41542, false);
                                tirion->RemoveAurasDueToSpell(SPELL_REBIRTH_OF_THE_ASHBRINGER);
                                tirion->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);

                                float x, y, z, o;
                                tirion->GetPosition(x, y, z, o);

                                me->SummonGameObject(GO_LIGHT_OF_DAWN, x, y, z, o, 0, 0, 0, 0, 30);
                            }

                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                                arthas->InterruptNonMeleeSpells(false);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 37), me->m_Events.CalculateTime(2500), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 37:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN54);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 38), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 38:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                                if (arthas->IsAIEnabled())
                                    arthas->AI()->Talk(SAY_LIGHT_OF_DAWN55);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 39), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 39:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN56);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 40), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 40:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                            {
                                tirion->CastSpell((Unit*)NULL, SPELL_TIRION_CHARGE, false);
                                tirion->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY2H);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 41), me->m_Events.CalculateTime(1500), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 41:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                                if (arthas->IsAIEnabled())
                                    arthas->AI()->Talk(SAY_LIGHT_OF_DAWN57);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 42), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 42:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                                if (arthas->IsAIEnabled())
                                    arthas->AI()->Talk(SAY_LIGHT_OF_DAWN58);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 43), me->m_Events.CalculateTime(10000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 43:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                                if (arthas->IsAIEnabled())
                                    arthas->AI()->Talk(SAY_LIGHT_OF_DAWN59);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 44), me->m_Events.CalculateTime(10000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 44:
                        {
                            if (Creature* arthas = ObjectAccessor::GetCreature(*me, lichKingGUID))
                            {
                                arthas->CastSpell(arthas, SPELL_TELEPORT_VISUAL, false);
                                arthas->DespawnOrUnsummon(1000);
                                lichKingGUID.Clear();
                            }

                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                            {
                                tirion->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                                tirion->GetMotionMaster()->MoveSplinePoint(2263.005f, -5283.583f, 81.849f, 0.f, true, false, me);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 45), me->m_Events.CalculateTime(tirion->GetSplineDuration() + 500), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_FINAL_SCENE + 45:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                tirion->CastSpell(me, SPELL_LAY_ON_HANDS, false);

                            for (auto guid : defenderGUID)
                                if (Creature* defender = ObjectAccessor::GetCreature(*me, guid))
                                    defender->SetStandState(UNIT_STAND_STATE_KNEEL);

                            if (Creature* rimblat = ObjectAccessor::GetCreature(*me, earthshatterGUID))
                                rimblat->SetStandState(UNIT_STAND_STATE_KNEEL);

                            if (Creature* korfax = ObjectAccessor::GetCreature(*me, korfaxGUID))
                                korfax->SetStandState(UNIT_STAND_STATE_KNEEL);

                            if (Creature* maxwell = ObjectAccessor::GetCreature(*me, maxwellGUID))
                                maxwell->SetStandState(UNIT_STAND_STATE_KNEEL);

                            if (Creature* eligor = ObjectAccessor::GetCreature(*me, eligorGUID))
                                eligor->SetStandState(UNIT_STAND_STATE_KNEEL);

                            if (Creature* rayne = ObjectAccessor::GetCreature(*me, rayneGUID))
                                rayne->SetStandState(UNIT_STAND_STATE_KNEEL);

                            if (Creature* leonid = ObjectAccessor::GetCreature(*me, leonidGUID))
                                leonid->SetStandState(UNIT_STAND_STATE_KNEEL);

                            if (Creature* duke = ObjectAccessor::GetCreature(*me, dukeGUID))
                                duke->SetStandState(UNIT_STAND_STATE_KNEEL);

                            me->SetStandState(UNIT_STAND_STATE_KNEEL);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 46), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 46:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN60);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 47), me->m_Events.CalculateTime(3000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 47:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                            {
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN61);

                                tirion->GetMotionMaster()->MoveSplinePath(3, false, true, 0.f, false, false, false, false, 0.f, me);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 48), me->m_Events.CalculateTime(15000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 48:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                            {
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN62);

                                tirion->SetFacingToObject(me);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 49), me->m_Events.CalculateTime(7000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 49:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN63);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 50), me->m_Events.CalculateTime(10000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 50:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN64);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 51), me->m_Events.CalculateTime(11000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 51:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN65);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 52), me->m_Events.CalculateTime(10000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 52:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN66);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 53), me->m_Events.CalculateTime(8000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 53:
                        {
                            if (Creature* tirion = ObjectAccessor::GetCreature(*me, tirionGUID))
                                if (tirion->IsAIEnabled())
                                    tirion->AI()->Talk(SAY_LIGHT_OF_DAWN67);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 54), me->m_Events.CalculateTime(10000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 54:
                        Talk(SAY_LIGHT_OF_DAWN68);
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 55), me->m_Events.CalculateTime(10000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_FINAL_SCENE + 55:
                        {
                            std::list<Player*> players;
                            GetPlayerListInGrid(players, me, 50.0f);

                            for (auto player : players)
                                player->CastSpell(player, SPELL_THE_LIGHT_OF_DAWN_Q, false);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 56), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINAL_SCENE + 56:
                        me->GetMotionMaster()->MoveSplinePoint(2261.537f, -5284.94f, 81.849f, 0.f, false, true, NULL, 0.03026668f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINAL_SCENE + 57), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_FINAL_SCENE + 57:
                        me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESPAWN), me->m_Events.CalculateTime(120000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_RESPAWN:
                        {
                            eventInProgress = false;

                            float x, y, z, o;
                            me->GetRespawnPosition(x, y, z, &o);
                            me->SetHomePosition(x, y, z, o);
                            me->NearTeleportTo(x, y, z, o);
                            Reset();
                            me->GetMap()->RemoveActiveArea(AREA_QUEST_LIGHT_OF_DAWN);
                        }
                        break;
                }
            }

            void StopFight(Creature* fighter)
            {
                if (fighter->IsAIEnabled())
                    fighter->AI()->DoAction(ACTION_FINISH_FIGHT);

                fighter->SetStandState(UNIT_STAND_STATE_STAND);
                fighter->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                fighter->SetReactState(REACT_PASSIVE);
                fighter->RemoveAllAurasOnEvade();
                fighter->DeleteThreatList();
                fighter->CombatStop(true);
            }

            void EnterHolyBubble(Creature* creature)
            {
                creature->SetDisableGravity(true);

                float x, y, z, o;
                creature->GetPosition(x, y, z, o);
                creature->NearTeleportTo(x, y, z + 3.f, o);

                creature->CastSpell(creature, SPELL_THE_LIGHT_OF_DAWN, false);
            }

            void ExitHolyBubble(Creature* creature)
            {
                creature->RemoveAura(SPELL_THE_LIGHT_OF_DAWN);
                creature->SetDisableGravity(false);

                float x, y, z, o;
                creature->GetPosition(x, y, z, o);
                creature->NearTeleportTo(x, y, z - 3.f, o);

                creature->SetStandState(UNIT_STAND_STATE_KNEEL);
            }

            void ChargeArthas(ObjectGuid guid, Creature* arthas, Creature* attacker = NULL)
            {
                if (!attacker)
                    attacker = ObjectAccessor::GetCreature(*me, guid);

                if (arthas && attacker)
                {
                    attacker->SetReactState(REACT_AGGRESSIVE);
                    attacker->CombatStart(arthas);
                    attacker->AddThreat(arthas, std::numeric_limits<float>::max());
                    arthas->AddThreat(attacker, std::numeric_limits<float>::max());
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                summoned->SetReactDistance(5.f);
                summoned->SetCombatDistance(250.f);
            }

            Creature* RespawnFallenFighter(Creature* fallen)
            {
                if (fallen->IsAIEnabled())
                {
                    uint8 fightCenter = fallen->GetAI()->GetData(TYPE_FIGHT_POINT_ID);

                    float dist = frand(5, 10.f);
                    float angle = frand(0, float(2 * M_PI));

                    float x = FightCenter[fightCenter][0] + dist * cosf(angle);
                    float y = FightCenter[fightCenter][1] + dist * sinf(angle);
                    float z = me->GetMap()->GetHeight(x, y, FightCenter[fightCenter][2] + 5.0f);

                    if (Creature* fighter = me->SummonCreature(fallen->GetEntry(), x, y, z, 0.f, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                    {
                        if (fighter->IsAIEnabled())
                            fighter->GetAI()->SetData(TYPE_FIGHT_POINT_ID, fightCenter);

                        return fighter;
                    }
                }

                return NULL;
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_WARRIOR_OF_THE_FROZEN_WASTES:
                        {
                            if (isBattle)
                            {
                                warriorGUID.remove(summoned->GetGUID());

                                if (Creature* attacker = RespawnFallenFighter(summoned))
                                {
                                    warriorGUID.push_back(attacker->GetGUID());
                                    SetInCombatWithChapel(ObjectGuid::Empty, attacker);
                                }
                            }

                            --scourgeSoldiersCount;
                            me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_REMAINS_SCOURGE, scourgeSoldiersCount);
                            me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_REMAINS_SCOURGE, scourgeSoldiersCount);
                        }
                        break;
                    case NPC_ACHERUS_GHOUL:
                        {
                            if (isBattle)
                            {
                                ghoulGUID.remove(summoned->GetGUID());

                                if (Creature* attacker = RespawnFallenFighter(summoned))
                                {
                                    ghoulGUID.push_back(attacker->GetGUID());
                                    SetInCombatWithChapel(ObjectGuid::Empty, attacker);
                                }
                            }

                            --scourgeSoldiersCount;
                            me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_REMAINS_SCOURGE, scourgeSoldiersCount);
                            me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_REMAINS_SCOURGE, scourgeSoldiersCount);
                        }
                        break;
                    case NPC_RAMPAGING_ABOMINATION:
                    case NPC_FLESH_BEHEMOTH:
                        --scourgeSoldiersCount;
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_REMAINS_SCOURGE, scourgeSoldiersCount);
                        me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_REMAINS_SCOURGE, scourgeSoldiersCount);
                        break;
                    case NPC_DEFENDER_OF_THE_LIGHT:
                        {
                            if (isBattle)
                            {
                                defenderGUID.remove(summoned->GetGUID());

                                if (Creature* attacker = RespawnFallenFighter(summoned))
                                {
                                    defenderGUID.push_back(attacker->GetGUID());
                                    SetInCombatWithScourge(ObjectGuid::Empty, attacker);
                                }
                            }

                            if (lightSoldiersCount > 20 && roll_chance_i(10))
                            {
                                --lightSoldiersCount;
                                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_LIGHT_OF_DAWN, WORLD_STATE_REMAINS_LIGHT, lightSoldiersCount);
                                me->GetMap()->SetAreaOrZoneWorldState(AREA_QUEST_BROWMAN_MILL, WORLD_STATE_REMAINS_LIGHT, lightSoldiersCount);
                            }
                        }
                        break;
                }
            }

            Position GetRandPosFromLocation(Position pos)
            {
                Position offset = { frand(-15.f, 15.f), frand(-15.f, 15.f), 0.0f, 0.0f };
                pos.RelocateOffset(offset);
                pos.m_positionZ = me->GetMap()->GetHeight(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ() + 25.f);
                return pos;
            }

            void UpdateWorldState(uint32 id, uint32 state)
            {
                Map::PlayerList const& players = me->GetMap()->GetPlayers();

                if (!players.isEmpty())
                    for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                        if (Player* player = itr->GetSource())
                            player->SendUpdateWorldState(id, state);
            }

            void EnterEvadeMode() override
            {
                me->RemoveAllAurasOnEvade();
                me->DeleteThreatList();
                me->CombatStop(true);
            }

            void EnableCombat(ObjectGuid guidA, ObjectGuid guidB, Unit* A = NULL, Unit* B = NULL)
            {
                if (!A)
                    A = ObjectAccessor::GetCreature(*me, guidA);

                if (!B)
                    B = ObjectAccessor::GetCreature(*me, guidB);

                if (A && B)
                {
                    A->CombatStart(B);
                    A->AddThreat(B, 0.f);
                    B->AddThreat(A, 0.f);

                    if (A->IsAIEnabled() && B->IsAIEnabled() && A->GetAI()->GetData(TYPE_FIGHT_POINT_ID) == B->GetAI()->GetData(TYPE_FIGHT_POINT_ID))
                    {
                        A->AddThreat(B, std::numeric_limits<float>::max());
                        B->AddThreat(A, std::numeric_limits<float>::max());
                    }
                }
            }

            void SetInCombatWithChapel(ObjectGuid guidA, Creature* attacker = NULL)
            {
                for (auto & guidB : defenderGUID)
                    EnableCombat(guidA, guidB, attacker);

                EnableCombat(guidA, korfaxGUID, attacker);
                EnableCombat(guidA, maxwellGUID, attacker);
                EnableCombat(guidA, eligorGUID, attacker);
                EnableCombat(guidA, rayneGUID, attacker);
                EnableCombat(guidA, earthshatterGUID, attacker);
                EnableCombat(guidA, leonidGUID, attacker);
                EnableCombat(guidA, dukeGUID, attacker);
            }

            void SetInCombatWithScourge(ObjectGuid guidA, Creature* defender = NULL)
            {
                for (auto & guidB : abominationGUID)
                    EnableCombat(guidA, guidB, defender);

                for (auto & guidB : behemothGUID)
                    EnableCombat(guidA, guidB, defender);

                for (auto & guidB : ghoulGUID)
                    EnableCombat(guidA, guidB, defender);

                for (auto & guidB : warriorGUID)
                    EnableCombat(guidA, guidB, defender);

                EnableCombat(guidA, ObjectGuid::Empty, defender, me);
                EnableCombat(guidA, thassarianGUID, defender);
                EnableCombat(guidA, orbazGUID, defender);
                EnableCombat(guidA, koltiraGUID, defender);
            }

            void StartAttackOnChapel(ObjectGuid guid, Creature* attacker = NULL, float speed = 0.f)
            {
                if (!attacker)
                    attacker = ObjectAccessor::GetCreature(*me, guid);

                if (attacker)
                {
                    Position pos = GetRandPosFromLocation(ScourgeAttackPos);
                    attacker->SetHomePosition(pos);
                    attacker->GetMotionMaster()->MoveSplinePoint(pos, speed, false, false, NULL, 0.f, false, true);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                if (!outro)
                {
                    SetInCombatWithChapel(koltiraGUID);
                    SetInCombatWithChapel(orbazGUID);
                    SetInCombatWithChapel(thassarianGUID);

                    for (auto &guid : abominationGUID)
                        SetInCombatWithChapel(guid);

                    for (auto &guid : behemothGUID)
                        SetInCombatWithChapel(guid);

                    for (auto &guid : ghoulGUID)
                        SetInCombatWithChapel(guid);

                    for (auto &guid : warriorGUID)
                        SetInCombatWithChapel(guid);

                    events.ScheduleEvent(EVENT_ANTI_MAGIC_ZONE, urand(1000, 6000));
                    events.ScheduleEvent(EVENT_DEATH_STRIKE, urand(5000, 10000));
                    events.ScheduleEvent(EVENT_DEATH_EMBRACE, urand(5000, 10000));
                    events.ScheduleEvent(EVENT_ICY_TOUCH, urand(5000, 10000));
                    events.ScheduleEvent(EVENT_UNHOLY_BLIGHT, urand(5000, 10000));
                    events.ScheduleEvent(EVENT_FIGHT_SPEECH, 15000);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ANTI_MAGIC_ZONE:
                            DoCast(me, SPELL_ANTI_MAGIC_ZONE);
                            events.ScheduleEvent(EVENT_ANTI_MAGIC_ZONE, urand(25000, 30000));
                            break;
                        case EVENT_DEATH_STRIKE:
                            DoCastVictim(SPELL_DEATH_STRIKE);
                            events.ScheduleEvent(EVENT_DEATH_STRIKE, urand(5000, 10000));
                            break;
                        case EVENT_DEATH_EMBRACE:
                            DoCastVictim(SPELL_DEATH_EMBRACE);
                            events.ScheduleEvent(EVENT_DEATH_EMBRACE, urand(5000, 10000));
                            break;
                        case EVENT_ICY_TOUCH:
                            DoCastVictim(SPELL_ICY_TOUCH);
                            events.ScheduleEvent(EVENT_ICY_TOUCH, urand(5000, 10000));
                            break;
                        case EVENT_UNHOLY_BLIGHT:
                            DoCastVictim(SPELL_UNHOLY_BLIGHT);
                            events.ScheduleEvent(EVENT_UNHOLY_BLIGHT, urand(5000, 10000));
                            break;
                        case EVENT_FIGHT_SPEECH:
                            Talk(SAY_LIGHT_OF_DAWN09);
                            events.ScheduleEvent(EVENT_FIGHT_SPEECH, urand(15000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_light_of_dawn_lich_king : public CreatureScript
{
    public:
        npc_light_of_dawn_lich_king() : CreatureScript("npc_light_of_dawn_lich_king") { }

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
                SPELL_TIRION_CHARGE = 53706,
            };

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* proto, uint32* logDamage) override
            {
                if (proto && proto->Id == SPELL_TIRION_CHARGE)
                    return;

                damage = 0;

                if (logDamage)
                    *logDamage = damage;
            }

            void UpdateAI(uint32 diff) { }
        };
};

class npc_light_of_dawn_warrior_of_the_frozen_wastes : public CreatureScript
{
    public:
        npc_light_of_dawn_warrior_of_the_frozen_wastes() : CreatureScript("npc_light_of_dawn_warrior_of_the_frozen_wastes") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public LightOfDawnFighterAI
        {
            creature_script_impl(Creature* creature) : LightOfDawnFighterAI(creature) { }

            enum
            {
                EVENT_CLEAVE = 1,
                
                SPELL_CLEAVE = 53631,
            };

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CLEAVE, urand(2500, 5000));
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_CLEAVE)
                {
                    DoCastVictim(SPELL_CLEAVE);
                    events.ScheduleEvent(EVENT_CLEAVE, urand(4000, 8000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_light_of_dawn_acherus_ghoul : public CreatureScript
{
    public:
        npc_light_of_dawn_acherus_ghoul() : CreatureScript("npc_light_of_dawn_acherus_ghoul") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public LightOfDawnFighterAI
        {
            creature_script_impl(Creature* creature) : LightOfDawnFighterAI(creature) { }

            enum
            {
                SPELL_GHOULPLOSION = 53632,
            };

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_GHOULPLOSION, me->GetGUID()), me->m_Events.CalculateTime(250));
            }
        };
};

class npc_light_of_dawn_flesh_behemoth : public CreatureScript
{
    public:
        npc_light_of_dawn_flesh_behemoth() : CreatureScript("npc_light_of_dawn_flesh_behemoth") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public LightOfDawnFighterAI
        {
            creature_script_impl(Creature* creature) : LightOfDawnFighterAI(creature) { }

            enum
            {
                EVENT_STOMP             = 53634,
                EVENT_THUNDERCLAP       = 36706,

                SPELL_STOMP             = 53634,
                SPELL_THUNDERCLAP       = 36706,
                SPELL_HERO_AGGRO_AURA   = 53627,
            };

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_STOMP, urand(10000, 20000));
                events.ScheduleEvent(EVENT_THUNDERCLAP, urand(10000, 20000));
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
                        case EVENT_STOMP:
                            DoCastAOE(SPELL_STOMP);
                            events.ScheduleEvent(EVENT_STOMP, urand(10000, 20000));
                            break;
                        case EVENT_THUNDERCLAP:
                            DoCastAOE(SPELL_THUNDERCLAP);
                            events.ScheduleEvent(EVENT_THUNDERCLAP, urand(10000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_light_of_dawn_rampaging_abomination : public CreatureScript
{
    public:
        npc_light_of_dawn_rampaging_abomination() : CreatureScript("npc_light_of_dawn_rampaging_abomination") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public LightOfDawnFighterAI
        {
            creature_script_impl(Creature* creature) : LightOfDawnFighterAI(creature) { }

            enum
            {
                EVENT_CLEAVE                = 53633,
                EVENT_SCOURGE_HOOK          = 50335,

                SPELL_CLEAVE                = 53633,
                SPELL_SCOURGE_HOOK          = 50335,
                SPELL_SCOURGE_AGGRO_AURA    = 53624,
            };

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CLEAVE, urand(2500, 5000));
                events.ScheduleEvent(EVENT_SCOURGE_HOOK, urand(10000, 20000));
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
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(4000, 8000));
                            break;
                        case EVENT_SCOURGE_HOOK:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.f, true, 0, -10.f))
                                    DoCast(target, SPELL_SCOURGE_HOOK);

                                events.ScheduleEvent(EVENT_SCOURGE_HOOK, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_light_of_dawn_death_knight : public CreatureScript
{
    public:
        npc_light_of_dawn_death_knight() : CreatureScript("npc_light_of_dawn_death_knight") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public LightOfDawnFighterAI
        {
            creature_script_impl(Creature* creature) : LightOfDawnFighterAI(creature, FIGHTER_TYPE_SCOURGE_HERO) { }

            enum
            {
                EVENT_BLOOD_STRIKE  = 52374,
                EVENT_DEATH_GRIP    = 49576,
                EVENT_ICY_TOUCH     = 52372,

                SPELL_BLOOD_STRIKE  = 52374,
                SPELL_DEATH_GRIP    = 49576,
                SPELL_ICY_TOUCH     = 52372,

                DEATH_KNIGHT_HORSE  = 25278,
            };

            void InitializeAI()
            {
                me->Mount(DEATH_KNIGHT_HORSE);
                Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_BLOOD_STRIKE, urand(2500, 5000));
                events.ScheduleEvent(EVENT_ICY_TOUCH, urand(5000, 10000));
                events.ScheduleEvent(EVENT_DEATH_GRIP, urand(10000, 20000));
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
                        case EVENT_BLOOD_STRIKE:
                            DoCastVictim(SPELL_BLOOD_STRIKE);
                            events.ScheduleEvent(EVENT_BLOOD_STRIKE, urand(4000, 8000));
                            break;
                        case EVENT_ICY_TOUCH:
                            DoCastVictim(SPELL_ICY_TOUCH);
                            events.ScheduleEvent(EVENT_ICY_TOUCH, urand(4000, 8000));
                            break;
                        case EVENT_DEATH_GRIP:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.f, true, 0, -10.f))
                                    DoCast(target, SPELL_DEATH_GRIP);

                                events.ScheduleEvent(EVENT_DEATH_GRIP, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_light_of_dawn_defender_of_the_light : public CreatureScript
{
    public:
        npc_light_of_dawn_defender_of_the_light() : CreatureScript("npc_light_of_dawn_defender_of_the_light") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public LightOfDawnFighterAI
        {
            creature_script_impl(Creature* creature) : LightOfDawnFighterAI(creature, FIGHTER_TYPE_CHAPEL_DEFAULT) { }

            enum
            {
                EVENT_HOLY_LIGHT    = 29427,
                EVENT_HOLY_STRIKE   = 53643,
                EVENT_HOLY_WRATH    = 53638,
                EVENT_UPPERCUT      = 53629,
                EVENT_HEROIC_LEAP   = 53625,

                SPELL_HOLY_LIGHT    = 29427,
                SPELL_HOLY_STRIKE   = 53643,
                SPELL_HOLY_WRATH    = 53638,
                SPELL_UPPERCUT      = 53629,
                SPELL_HEROIC_LEAP   = 53625,
            };

            void EnterCombat(Unit* /*who*/)
            {
                if (!outro)
                {
                    events.ScheduleEvent(EVENT_UPPERCUT, urand(3500, 7000));
                    events.ScheduleEvent(EVENT_HOLY_LIGHT, urand(5000, 10000));
                    events.ScheduleEvent(EVENT_HOLY_STRIKE, urand(5000, 10000));
                    events.ScheduleEvent(EVENT_HOLY_WRATH, urand(7000, 14000));
                    events.ScheduleEvent(EVENT_HEROIC_LEAP, urand(10000, 20000));
                }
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
                        case EVENT_HOLY_LIGHT:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_HOLY_LIGHT);

                                events.ScheduleEvent(EVENT_HOLY_LIGHT, urand(4000, 8000));
                            }
                            break;
                        case EVENT_UPPERCUT:
                            DoCastVictim(SPELL_UPPERCUT);
                            events.ScheduleEvent(EVENT_UPPERCUT, urand(3500, 7000));
                            break;
                        case EVENT_HOLY_STRIKE:
                            DoCastVictim(SPELL_HOLY_STRIKE);
                            events.ScheduleEvent(EVENT_HOLY_STRIKE, urand(4000, 8000));
                            break;
                        case EVENT_HOLY_WRATH:
                            DoCastVictim(SPELL_HOLY_WRATH);
                            events.ScheduleEvent(EVENT_HOLY_WRATH, urand(4000, 8000));
                            break;
                        case EVENT_HEROIC_LEAP:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.f, true, 0, -10.f))
                                    DoCast(target, SPELL_HEROIC_LEAP);

                                events.ScheduleEvent(EVENT_HEROIC_LEAP, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_light_of_dawn_rimblat_earthshatter : public CreatureScript
{
    public:
        npc_light_of_dawn_rimblat_earthshatter() : CreatureScript("npc_light_of_dawn_rimblat_earthshatter") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public LightOfDawnFighterAI
        {
            creature_script_impl(Creature* creature) : LightOfDawnFighterAI(creature, FIGHTER_TYPE_CHAPEL_HERO) { }

            enum
            {
                EVENT_CHAIN_HEAL    = 33642,
                EVENT_THUNDER       = 53630,

                SPELL_CHAIN_HEAL    = 33642,
                SPELL_THUNDER       = 53630,
            };

            void EnterCombat(Unit* /*who*/)
            {
                if (!outro)
                {
                    events.ScheduleEvent(EVENT_CHAIN_HEAL, urand(4000, 8000));
                    events.ScheduleEvent(EVENT_THUNDER, urand(10000, 20000));
                }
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
                        case EVENT_CHAIN_HEAL:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_CHAIN_HEAL);

                                events.ScheduleEvent(EVENT_CHAIN_HEAL, urand(4000, 8000));
                            }
                            break;
                        case EVENT_THUNDER:
                            DoCastAOE(SPELL_THUNDER);
                            events.ScheduleEvent(EVENT_THUNDER, urand(10000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_light_of_dawn_rayne : public CreatureScript
{
    public:
        npc_light_of_dawn_rayne() : CreatureScript("npc_light_of_dawn_rayne") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public LightOfDawnFighterAI
        {
            creature_script_impl(Creature* creature) : LightOfDawnFighterAI(creature, FIGHTER_TYPE_CHAPEL_HERO) { }

            enum
            {
                EVENT_REJUVENATION  = 20664,
                EVENT_STARFALL      = 20678,
                EVENT_TRANQUILITY   = 25817,
                EVENT_WRATH         = 21807,

                SPELL_REJUVENATION  = 20664,
                SPELL_STARFALL      = 20678,
                SPELL_TRANQUILITY   = 25817,
                SPELL_WRATH         = 21807,
            };

            void EnterCombat(Unit* /*who*/)
            {
                if (!outro)
                {
                    events.ScheduleEvent(EVENT_WRATH, urand(1000, 2000));
                    events.ScheduleEvent(EVENT_REJUVENATION, urand(3500, 7000));
                    events.ScheduleEvent(EVENT_STARFALL, urand(5000, 10000));
                    events.ScheduleEvent(EVENT_TRANQUILITY, urand(10000, 20000));
                }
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
                        case EVENT_REJUVENATION:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f, -EVENT_REJUVENATION))
                                    DoCast(target, EVENT_REJUVENATION);

                                events.ScheduleEvent(EVENT_REJUVENATION, urand(3500, 7000));
                            }
                            break;
                        case EVENT_WRATH:
                            DoCastVictim(SPELL_WRATH);
                            events.ScheduleEvent(EVENT_WRATH, 2500);
                            break;
                        case EVENT_STARFALL:
                            DoCastVictim(SPELL_STARFALL);
                            events.ScheduleEvent(EVENT_STARFALL, urand(4000, 8000));
                            break;
                        case EVENT_TRANQUILITY:
                            DoCast(SPELL_TRANQUILITY);
                            events.ScheduleEvent(EVENT_TRANQUILITY, urand(10000, 20000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_light_of_dawn_korfax_champion_of_the_light : public CreatureScript
{
    public:
        npc_light_of_dawn_korfax_champion_of_the_light() : CreatureScript("npc_light_of_dawn_korfax_champion_of_the_light") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public LightOfDawnFighterAI
        {
            creature_script_impl(Creature* creature) : LightOfDawnFighterAI(creature, FIGHTER_TYPE_CHAPEL_HERO) { }

            enum
            {
                EVENT_CLEAVE        = 53631,
                EVENT_HEROIC_LEAP   = 53625,

                SPELL_CLEAVE        = 53631,
                SPELL_HEROIC_LEAP   = 53625,
            };

            void EnterCombat(Unit* /*who*/)
            {
                if (!outro)
                {
                    events.ScheduleEvent(EVENT_CLEAVE, urand(2500, 5000));
                    events.ScheduleEvent(EVENT_HEROIC_LEAP, urand(10000, 20000));
                }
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
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(4000, 8000));
                            break;
                        case EVENT_HEROIC_LEAP:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.f, true, 0, -10.f))
                                    DoCast(target, SPELL_HEROIC_LEAP);

                                events.ScheduleEvent(EVENT_HEROIC_LEAP, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_light_of_dawn_commander_eligor_dawnbringer : public CreatureScript
{
    public:
        npc_light_of_dawn_commander_eligor_dawnbringer() : CreatureScript("npc_light_of_dawn_commander_eligor_dawnbringer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public LightOfDawnFighterAI
        {
            creature_script_impl(Creature* creature) : LightOfDawnFighterAI(creature, FIGHTER_TYPE_CHAPEL_HERO) { }

            enum
            {
                EVENT_HOLY_LIGHT = 1,

                SPELL_HOLY_LIGHT = 37979,
            };

            void EnterCombat(Unit* /*who*/)
            {
                if (!outro)
                    events.ScheduleEvent(EVENT_HOLY_LIGHT, urand(3000, 5000));
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_HOLY_LIGHT)
                {
                    if (Unit* target = DoSelectLowestHpFriendly(40.f))
                        DoCast(target, SPELL_HOLY_LIGHT);

                    events.ScheduleEvent(EVENT_HOLY_LIGHT, urand(4000, 8000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_light_of_dawn_chapel_hero : public CreatureScript
{
    public:
        npc_light_of_dawn_chapel_hero() : CreatureScript("npc_light_of_dawn_chapel_hero") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public LightOfDawnFighterAI
        {
            creature_script_impl(Creature* creature) : LightOfDawnFighterAI(creature, FIGHTER_TYPE_CHAPEL_HERO) { }
        };
};

class spell_light_of_dawn_rebuke : public SpellScriptLoader
{
    public:
        spell_light_of_dawn_rebuke() : SpellScriptLoader("spell_light_of_dawn_rebuke") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    float speedXY = GetSpellInfo()->Effects[effIndex].MiscValue / 10.f;
                    float speedZ = float(GetHitDamage()) / 10.f;

                    float moveTimeHalf = speedZ / Movement::gravity;
                    float max_height = -Movement::computeFallElevation(moveTimeHalf, false, -speedZ);

                    Movement::MoveSplineInit init(target);
                    init.MoveTo(2261.537f, -5284.94f, 81.849f, false);
                    init.SetParabolic(max_height, 0);
                    init.SetVelocity(speedXY);
                    init.SetOrientationFixed(true);
                    init.Launch();
                }
            }

            void Register()
            {
                OnEffectLaunchTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_LEAP_BACK);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_light_of_dawn_apocalypse : public SpellScriptLoader
{
    public:
        spell_light_of_dawn_apocalypse() : SpellScriptLoader("spell_light_of_dawn_apocalypse") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleHit()
            {
                if (Creature* target = GetHitCreature())
                {
                    target->SetStandState(UNIT_STAND_STATE_DEAD);
                    target->SetReactState(REACT_PASSIVE);
                    target->DeleteThreatList();
                    target->CombatStop(true);
                }
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::HandleHit);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_light_of_dawn_ashbringer : public SpellScriptLoader
{
    public:
        spell_light_of_dawn_ashbringer() : SpellScriptLoader("spell_light_of_dawn_ashbringer") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_REBIRTH_OF_THE_ASHBRINGER = 53702,

                EQUIP_HIGHLORD_TIRION_FORDRING  = 13262,
            };

            void HandleTriggerMissile(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
            }

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    target->RemoveAllAuras();
                    target->SetSheath(SHEATH_STATE_MELEE);
                    target->SetStandState(UNIT_STAND_STATE_STAND);
                    target->CastSpell(target, SPELL_REBIRTH_OF_THE_ASHBRINGER, false);
                    target->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 0, uint32(EQUIP_HIGHLORD_TIRION_FORDRING));
                }
            }

            void Register() override
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::HandleTriggerMissile, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_the_scarlet_enclave_c5()
{
    new npc_light_of_dawn_highlord_darion_mograine();
    new npc_light_of_dawn_lich_king();
    new npc_light_of_dawn_acherus_ghoul();
    new npc_light_of_dawn_warrior_of_the_frozen_wastes();
    new npc_light_of_dawn_flesh_behemoth();
    new npc_light_of_dawn_rampaging_abomination();
    new npc_light_of_dawn_death_knight();
    new npc_light_of_dawn_defender_of_the_light();
    new npc_light_of_dawn_rimblat_earthshatter();
    new npc_light_of_dawn_rayne();
    new npc_light_of_dawn_korfax_champion_of_the_light();
    new npc_light_of_dawn_commander_eligor_dawnbringer();
    new npc_light_of_dawn_chapel_hero();

    new spell_light_of_dawn_rebuke();
    new spell_light_of_dawn_apocalypse();
    new spell_light_of_dawn_ashbringer();
}
