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

#include "ScriptMgr.h"
#include "naxxramas.h"

enum
{
    ACTION_SAFETY_DANCE_FAIL    = -1,

    TYPE_SAFETY_DANCE           = 19962139,
};

const GOSpawn Fissure_0_SP[39] =
{
    { 181677, { 2729.520020f, -3697.780029f, 273.625000f, 0.104719f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2731.620117f, -3706.179932f, 273.622986f, 3.508116f, 0.f, 0.f, 0.f, 1.f } },
    { 181536, { 2740.489990f, -3692.129883f, 274.386993f, 0.792787f, 0.f, 0.f, 1.f, 0.f } },
    { 181537, { 2738.399902f, -3703.129883f, 274.385010f, 5.746107f, 0.f, 0.f, 1.f, 0.f } },
    { 181538, { 2752.929932f, -3706.520020f, 274.316986f, 1.047840f, 0.f, 0.f, 1.f, 0.f } },
    { 181539, { 2746.129883f, -3700.189941f, 274.316986f, 5.493281f, 0.f, 0.f, 1.f, 0.f } },
    { 181542, { 2764.290039f, -3698.090088f, 274.421997f, 5.490798f, 0.f, 0.f, 1.f, 0.f } },
    { 181544, { 2774.959961f, -3701.129883f, 274.316986f, 0.523547f, 0.f, 0.f, 1.f, 0.f } },
    { 181545, { 2772.290039f, -3711.439941f, 274.421997f, 6.022431f, 0.f, 0.f, 1.f, 0.f } },
    { 181546, { 2761.820068f, -3711.919922f, 274.315002f, 3.961475f, 0.f, 0.f, 1.f, 0.f } },
    { 181547, { 2754.189941f, -3718.120117f, 274.316986f, 5.370356f, 0.f, 0.f, 1.f, 0.f } },
    { 181548, { 2765.760010f, -3718.729980f, 274.316986f, 4.807985f, 0.f, 0.f, 1.f, 0.f } },
    { 181549, { 2776.159912f, -3721.790039f, 274.386993f, 3.937366f, 0.f, 0.f, 1.f, 0.f } },
    { 181550, { 2765.330078f, -3728.610107f, 274.315002f, 6.217947f, 0.f, 0.f, 1.f, 0.f } },
    { 181551, { 2774.989990f, -3731.790039f, 274.386993f, 3.927916f, 0.f, 0.f, 1.f, 0.f } },
    { 181552, { 2784.169922f, -3724.729980f, 274.385010f, 1.050840f, 0.f, 0.f, 1.f, 0.f } },
    { 181677, { 2735.919922f, -3697.260010f, 273.649994f, 0.523598f, 0.f, 0.f, 0.f, 1.f } },
    { 181677, { 2768.830078f, -3701.379883f, 273.665009f, 1.518440f, 0.f, 0.f, 0.f, 1.f } },
    { 181677, { 2747.199951f, -3693.010010f, 273.665985f, 4.433136f, 0.f, 0.f, 0.f, 1.f } },
    { 181677, { 2734.929932f, -3688.939941f, 273.627991f, 5.637414f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2757.500000f, -3708.949951f, 273.667999f, 5.323256f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2752.929932f, -3699.580078f, 273.666992f, 0.436332f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2771.050049f, -3717.310059f, 273.670013f, 5.916667f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2745.570068f, -3720.840088f, 273.653992f, 1.867500f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2781.350098f, -3720.310059f, 273.640015f, 2.670350f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2749.959961f, -3724.479980f, 273.622986f, 0.645772f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2766.439941f, -3708.409912f, 273.666992f, 5.009095f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2760.500000f, -3732.280029f, 273.631989f, 5.096365f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2737.570068f, -3710.510010f, 273.623993f, 2.967040f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2755.070068f, -3728.919922f, 273.626007f, 0.523598f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2771.050049f, -3727.310059f, 273.670013f, 5.846853f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2759.639893f, -3724.620117f, 273.660004f, 2.129300f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2759.149902f, -3718.010010f, 273.669006f, 4.276055f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2745.729980f, -3711.429932f, 273.621002f, 0.767944f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2779.750000f, -3728.209961f, 273.644012f, 2.670350f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2787.399902f, -3731.159912f, 273.615997f, 5.183625f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2791.409912f, -3726.310059f, 273.622009f, 1.483530f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2781.850098f, -3735.080078f, 273.619995f, 1.518440f, 0.f, 0.f, 0.f, 1.f } },
    { 181695, { 2771.590088f, -3736.929932f, 273.618011f, 1.483530f, 0.f, 0.f, 0.f, 1.f } },
};

const GOSpawn Fissure_1_SP[27] =
{
    { 181677, { 2729.020020f, -3684.860107f, 274.372986f, 6.248280f, 0.f, 0.f, 0.f, 1.f } },
    { 181677, { 2729.199951f, -3673.429932f, 273.621002f, 6.126106f, 0.f, 0.f, 0.f, 1.f } },
    { 181529, { 2763.330078f, -3680.530029f, 274.351990f, 3.146375f, 0.f, 0.f, 1.f, 0.f } },
    { 181530, { 2758.159912f, -3667.129883f, 274.351990f, 3.138830f, 0.f, 0.f, 1.f, 0.f } },
    { 181532, { 2743.090088f, -3671.320068f, 274.316986f, 2.464250f, 0.f, 0.f, 1.f, 0.f } },
    { 181533, { 2754.010010f, -3673.770020f, 274.386993f, 0.791340f, 0.f, 0.f, 1.f, 0.f } },
    { 181534, { 2737.169922f, -3675.159912f, 274.316986f, 4.369656f, 0.f, 0.f, 1.f, 0.f } },
    { 181535, { 2747.129883f, -3684.350098f, 274.351990f, 3.132430f, 0.f, 0.f, 1.f, 0.f } },
    { 181540, { 2752.919922f, -3693.020020f, 274.316986f, 4.099895f, 0.f, 0.f, 1.f, 0.f } },
    { 181541, { 2760.580078f, -3688.310059f, 274.386993f, 0.412781f, 0.f, 0.f, 1.f, 0.f } },
    { 181543, { 2772.080078f, -3692.149902f, 274.351990f, 5.018846f, 0.f, 0.f, 1.f, 0.f } },
    { 181676, { 2771.370117f, -3681.639893f, 273.666992f, 6.178466f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2762.270020f, -3672.939941f, 273.666992f, 3.455755f, 0.f, 0.f, 0.f, 1.f } },
    { 181677, { 2778.209961f, -3694.979980f, 273.638000f, 0.663223f, 0.f, 0.f, 0.f, 1.f } },
    { 181677, { 2761.620117f, -3693.179932f, 273.664001f, 2.600530f, 0.f, 0.f, 0.f, 1.f } },
    { 181677, { 2740.540039f, -3681.250000f, 273.644012f, 1.815140f, 0.f, 0.f, 0.f, 1.f } },
    { 181677, { 2766.620117f, -3687.919922f, 273.664001f, 5.846853f, 0.f, 0.f, 0.f, 1.f } },
    { 181677, { 2747.860107f, -3676.919922f, 273.661987f, 0.296705f, 0.f, 0.f, 0.f, 1.f } },
    { 181677, { 2745.500000f, -3666.689941f, 273.639008f, 4.729846f, 0.f, 0.f, 0.f, 1.f } },
    { 181677, { 2755.709961f, -3682.959961f, 273.665985f, 5.009095f, 0.f, 0.f, 0.f, 1.f } },
    { 181514, { 2757.840088f, -3659.560059f, 274.316986f, 1.971160f, 0.f, 0.f, 1.f, 0.f } },
    { 181531, { 2749.340088f, -3662.209961f, 274.351990f, 3.636865f, 0.f, 0.f, 1.f, 0.f } },
    { 181676, { 2752.570068f, -3655.189941f, 273.626007f, 1.466080f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2746.199951f, -3658.669922f, 273.618988f, 3.001950f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2746.330078f, -3649.139893f, 273.621002f, 3.455755f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2752.820068f, -3666.020020f, 273.653992f, 2.583080f, 0.f, 0.f, 0.f, 1.f } },
    { 181677, { 2734.000000f, -3663.360107f, 273.621002f, 4.363326f, 0.f, 0.f, 0.f, 1.f } },
};

const GOSpawn Fissure_2_SP[17] =
{
    { 181525, { 2783.360107f, -3688.360107f, 274.385010f, 3.161315f, 0.f, 0.f, 1.f, 0.f } },
    { 181526, { 2781.560059f, -3671.000000f, 274.351990f, 3.153636f, 0.f, 0.f, 1.f, 0.f } },
    { 181527, { 2777.409912f, -3677.639893f, 274.386993f, 0.791340f, 0.f, 0.f, 1.f, 0.f } },
    { 181528, { 2769.250000f, -3671.419922f, 274.421997f, 5.859179f, 0.f, 0.f, 1.f, 0.f } },
    { 181676, { 2783.050049f, -3681.860107f, 273.670013f, 4.834566f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2779.169922f, -3684.179932f, 273.667999f, 2.670350f, 0.f, 0.f, 0.f, 1.f } },
    { 181513, { 2774.300049f, -3660.659912f, 274.316986f, 6.099253f, 0.f, 0.f, 1.f, 0.f } },
    { 181515, { 2755.239990f, -3649.899902f, 274.316986f, 3.396846f, 0.f, 0.f, 1.f, 0.f } },
    { 181516, { 2763.550049f, -3654.040039f, 274.316986f, 3.399225f, 0.f, 0.f, 1.f, 0.f } },
    { 181676, { 2753.280029f, -3643.090088f, 273.618011f, 0.436332f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2766.389893f, -3642.320068f, 273.852997f, 3.508116f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2759.669922f, -3641.100098f, 273.591003f, 5.637414f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2771.629883f, -3642.939941f, 274.378998f, 5.550148f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2761.929932f, -3648.030029f, 273.626007f, 5.916667f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2771.850098f, -3665.620117f, 273.666992f, 3.106650f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2771.770020f, -3652.750000f, 273.657990f, 5.637414f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2765.449951f, -3663.310059f, 273.666992f, 4.939285f, 0.f, 0.f, 0.f, 1.f } },
};

const GOSpawn Fissure_3_SP[32] =
{
    { 181523, { 2795.810059f, -3677.560059f, 274.072998f, 2.853150f, 0.f, 0.f, 1.f, 0.f } },
    { 181524, { 2792.330078f, -3684.129883f, 274.316986f, 4.976155f, 0.f, 0.f, 1.f, 0.f } },
    { 181678, { 2789.239990f, -3668.479980f, 273.669006f, 5.916667f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2787.770020f, -3674.879883f, 273.667999f, 0.296705f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2795.439941f, -3687.739990f, 273.622009f, 5.777040f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2796.979980f, -3671.729980f, 273.669006f, 2.583080f, 0.f, 0.f, 0.f, 1.f } },
    { 181510, { 2787.260010f, -3654.129883f, 274.316986f, 3.534306f, 0.f, 0.f, 1.f, 0.f } },
    { 181511, { 2782.399902f, -3660.399902f, 274.315002f, 2.110890f, 0.f, 0.f, 1.f, 0.f } },
    { 181512, { 2778.429932f, -3651.310059f, 274.316986f, 3.540596f, 0.f, 0.f, 1.f, 0.f } },
    { 181517, { 2793.239990f, -3664.129883f, 274.316986f, 0.635802f, 0.f, 0.f, 1.f, 0.f } },
    { 181676, { 2782.949951f, -3641.679932f, 273.593994f, 5.410522f, 0.f, 0.f, 0.f, 1.f } },
    { 181676, { 2776.290039f, -3642.560059f, 273.964996f, 0.017452f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2793.000000f, -3646.919922f, 273.619995f, 5.323256f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2793.969971f, -3656.830078f, 273.636993f, 0.663223f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2786.820068f, -3647.310059f, 273.635010f, 5.846853f, 0.f, 0.f, 0.f, 1.f } },
    { 181519, { 2812.000000f, -3671.979980f, 274.072998f, 5.809874f, 0.f, 0.f, 1.f, 0.f } },
    { 181520, { 2810.560059f, -3680.580078f, 274.316986f, 3.186725f, 0.f, 0.f, 1.f, 0.f } },
    { 181521, { 2800.149902f, -3682.709961f, 274.351990f, 1.038820f, 0.f, 0.f, 1.f, 0.f } },
    { 181522, { 2805.959961f, -3691.669922f, 274.316986f, 4.434376f, 0.f, 0.f, 1.f, 0.f } },
    { 181678, { 2818.810059f, -3672.169922f, 273.628998f, 4.939285f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2821.090088f, -3691.969971f, 275.803986f, 2.792520f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2808.350098f, -3685.409912f, 273.644989f, 5.009095f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2819.540039f, -3677.429932f, 273.638000f, 1.518440f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2813.310059f, -3699.760010f, 273.621002f, 4.433136f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2817.310059f, -3687.080078f, 273.621002f, 2.600530f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2817.399902f, -3684.560059f, 273.622986f, 5.462883f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2815.570068f, -3697.729980f, 273.621002f, 0.994837f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2803.580078f, -3675.669922f, 273.665985f, 3.473216f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2807.489990f, -3668.250000f, 273.644012f, 4.729846f, 0.f, 0.f, 0.f, 1.f } },
    { 181518, { 2802.510010f, -3664.729980f, 274.316986f, 0.635802f, 0.f, 0.f, 1.f, 0.f } },
    { 181678, { 2802.320068f, -3659.689941f, 273.626007f, 1.466080f, 0.f, 0.f, 0.f, 1.f } },
    { 181678, { 2811.570068f, -3663.929932f, 273.622986f, 3.001950f, 0.f, 0.f, 0.f, 1.f } },
};

class boss_heigan : public CreatureScript
{
    public:
        boss_heigan() : CreatureScript("boss_heigan") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_HEIGAN) { }

            enum
            {
                EVENT_DISRUPT           = 1,
                EVENT_FEVER             = 2,
                EVENT_ERUPTION          = 3,
                EVENT_DEFAULT_PHASE     = 4,
                EVENT_DANCE_PHASE       = 5,
                EVENT_ERUPTION_DANCE    = 6,
                EVENT_SAY_TAUNT         = 7,
                EVENT_RESET_ANTISPAM    = 8,

                SPELL_DECREPIT_FEVER    = 29998, // 25-man: 55011
                SPELL_SPELL_DISRUPTION  = 29310,
                SPELL_PLAGUE_CLOUD      = 29350,
                SPELL_TELEPORT          = 30211,
                SPELL_ERUPTION          = 29371,

                SAY_AGGRO               = 0,
                SAY_SLAY                = 1,
                SAY_TAUNT               = 2,
                SAY_DEATH               = 3,
                WARNING_DANCE           = 4,

                PHASE_FIGHT             = 1,
                PHASE_DANCE             = 2,
            };

            GuidList fissureGUID[4];
            uint8 phase;
            uint8 eruptSection;
            bool eruptDirection;
            bool safetyDance;
            bool slayAntiSpam;

            void InitializeAI()
            {
                Reset();

                for (uint8 i = 0; i < 39; ++i)
                    if (GameObject* go = me->SummonGameObject(Fissure_0_SP[i].entry, Fissure_0_SP[i].spawnPos))
                        fissureGUID[0].push_back(go->GetGUID());

                for (uint8 i = 0; i < 27; ++i)
                    if (GameObject* go = me->SummonGameObject(Fissure_1_SP[i].entry, Fissure_1_SP[i].spawnPos))
                        fissureGUID[1].push_back(go->GetGUID());

                for (uint8 i = 0; i < 17; ++i)
                    if (GameObject* go = me->SummonGameObject(Fissure_2_SP[i].entry, Fissure_2_SP[i].spawnPos))
                        fissureGUID[2].push_back(go->GetGUID());

                for (uint8 i = 0; i < 32; ++i)
                    if (GameObject* go = me->SummonGameObject(Fissure_3_SP[i].entry, Fissure_3_SP[i].spawnPos))
                        fissureGUID[3].push_back(go->GetGUID());
            }

            void Reset()
            {
                _Reset();
                phase = PHASE_FIGHT;
                eruptSection = 0;
                eruptDirection = true;
                safetyDance = true;
                slayAntiSpam = false;
                me->SetReactState(REACT_AGGRESSIVE);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_SAFETY_DANCE)
                    return safetyDance ? 1 : 0;

                return 0;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_DISRUPT, urand(10000, 25000));
                events.ScheduleEvent(EVENT_ERUPTION, 15000);
                events.ScheduleEvent(EVENT_FEVER, urand(15000, 20000));
                events.ScheduleEvent(EVENT_SAY_TAUNT, urand(15000, 30000));
                events.ScheduleEvent(EVENT_DANCE_PHASE, 90000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SLAY);
                    slayAntiSpam = true;
                    safetyDance = false;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdatePlayerVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DISRUPT:
                            DoCastAOE(SPELL_SPELL_DISRUPTION);
                            events.ScheduleEvent(EVENT_DISRUPT, urand(5000, 10000));
                            break;
                        case EVENT_FEVER:
                            DoCastAOE(SPELL_DECREPIT_FEVER);
                            events.ScheduleEvent(EVENT_FEVER, urand(20000, 25000));
                            break;
                        case EVENT_DANCE_PHASE:
                            Talk(WARNING_DANCE);
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            DoCast(SPELL_TELEPORT);
                            DoCast(SPELL_PLAGUE_CLOUD);
                            phase = PHASE_DANCE;
                            eruptSection = 3;
                            eruptDirection = true;
                            slayAntiSpam = false;
                            events.Reset();
                            events.ScheduleEvent(EVENT_ERUPTION_DANCE, 8000);
                            events.ScheduleEvent(EVENT_DEFAULT_PHASE, 45000);
                            break;
                        case EVENT_DEFAULT_PHASE:
                            me->SetReactState(REACT_AGGRESSIVE);
                            phase = PHASE_FIGHT;
                            eruptSection = 0;
                            eruptDirection = true;
                            slayAntiSpam = false;
                            events.Reset();
                            events.ScheduleEvent(EVENT_ERUPTION, 15000);
                            events.ScheduleEvent(EVENT_DISRUPT, urand(10000, 25000));
                            events.ScheduleEvent(EVENT_FEVER, urand(15000, 20000));
                            events.ScheduleEvent(EVENT_DANCE_PHASE, 90000);
                            break;
                        case EVENT_ERUPTION:
                        case EVENT_ERUPTION_DANCE:
                            {
                                for (uint8 i = 0; i < 4; ++i)
                                {
                                    if (i != eruptSection)
                                    {
                                        for (ObjectGuid guid : fissureGUID[i])
                                        {
                                            if (GameObject* fissure = ObjectAccessor::GetGameObject(*me, guid))
                                            {
                                                fissure->SendCustomAnim(0);
                                                fissure->CastSpell(NULL, SPELL_ERUPTION);
                                            }
                                        }
                                    }
                                }

                                if (eruptSection == 0)
                                    eruptDirection = true;
                                else if (eruptSection == 3)
                                    eruptDirection = false;

                                eruptDirection ? ++eruptSection : --eruptSection;
                                events.ScheduleEvent(eventId, eventId == EVENT_ERUPTION_DANCE ? 3000 : 10000);
                            }
                            break;
                        case EVENT_SAY_TAUNT:
                            Talk(SAY_TAUNT);
                            events.ScheduleEvent(EVENT_SAY_TAUNT, urand(30000, 60000));
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class achievement_safety_dance : public AchievementCriteriaScript
{
    public:
        achievement_safety_dance() : AchievementCriteriaScript("achievement_safety_dance") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            if (target && target->IsAIEnabled())
                return target->GetAI()->GetData(TYPE_SAFETY_DANCE);

            return false;
        }
};

void AddSC_boss_heigan()
{
    new boss_heigan();

    new achievement_safety_dance();
}
