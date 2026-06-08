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

#include "InstanceScript.h"
#include "pit_of_saron.h"
#include "Vehicle.h"
#include "CreatureTextMgr.h"
#include "CellVisitors.hpp"

Position const IntroSP          = { 427.4740f, 211.4167f, 530.6508f, 6.230820f };
Position const IntroTyrannusSP  = { 539.633972f, 222.141006f, 548.684998f, 3.10669f };
Position const IntroTyrannusMP  = { 684.482361f, 184.669724f, 597.960851f, 0.00000f };

struct IntroData
{
    uint32 Entry[2];
    Position MovePos;
} Intro[21] =
{
    { { NPC_JAINA, NPC_SYLVANAS },                          Position(440.787994f, 213.759003f, 528.710022f, 6.23082f) },

    { { NPC_ELANDRA, NPC_KALIRA },                          Position(438.946014f, 215.427002f, 528.708984f, 6.23082f) },
    { { NPC_KORELN, NPC_LORALEN },                          Position(438.505005f, 211.539993f, 528.708008f, 6.23082f) },

    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    Position(450.540985f, 212.276993f, 528.830994f, 5.96159f) },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    Position(444.035004f, 197.669006f, 528.830994f, 6.22627f) },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    Position(446.739990f, 228.576996f, 528.830994f, 6.18085f) },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    Position(443.346008f, 192.343002f, 528.830994f, 6.26197f) },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    Position(447.351990f, 222.753998f, 528.830994f, 0.32321f) },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    Position(449.834991f, 206.682007f, 528.830994f, 6.02612f) },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    Position(446.292999f, 195.046997f, 528.830994f, 6.24019f) },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    Position(449.187988f, 226.212006f, 528.830994f, 0.10967f) },
    { { NPC_CHAMPION_1_ALLIANCE, NPC_CHAMPION_1_HORDE },    Position(452.884003f, 209.141006f, 528.830994f, 6.15814f) },

    { { NPC_CHAMPION_2_ALLIANCE, NPC_CHAMPION_2_HORDE },    Position(442.691010f, 223.524994f, 528.830994f, 0.14984f) },
    { { NPC_CHAMPION_2_ALLIANCE, NPC_CHAMPION_2_HORDE },    Position(442.526001f, 199.360992f, 528.830994f, 6.27459f) },
    { { NPC_CHAMPION_2_ALLIANCE, NPC_CHAMPION_2_HORDE },    Position(442.842987f, 203.192993f, 528.830994f, 6.06092f) },
    { { NPC_CHAMPION_2_ALLIANCE, NPC_CHAMPION_2_HORDE },    Position(442.967010f, 219.535004f, 528.830994f, 0.06910f) },

    { { NPC_CHAMPION_3_ALLIANCE, NPC_CHAMPION_3_HORDE },    Position(447.290009f, 213.916000f, 528.830994f, 6.18960f) },
    { { NPC_CHAMPION_3_ALLIANCE, NPC_CHAMPION_3_HORDE },    Position(445.794006f, 206.057007f, 528.830994f, 5.86232f) },
    { { NPC_CHAMPION_3_ALLIANCE, NPC_CHAMPION_3_HORDE },    Position(446.541992f, 209.985992f, 528.830994f, 6.09510f) }
};

struct GarfrostOutroData
{
    uint32 Entry[2];
    Position SP;
    uint8 PathID;
    float Facing;
    uint16 Emote;
} GarfrostOutro[23] =
{
    { { NPC_MARTIN_VICTUS, NPC_GORKUN_IRONSKULL },              Position(695.2707f, -122.2613f, 514.6277f, 4.670f), 1, 1.623156f,  333 },

    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(692.2550f, -109.7774f, 513.8868f, 4.670f), 1, 1.623156f,  333 },
    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(709.0308f, -117.4574f, 513.9078f, 4.670f), 2, 5.951573f,  0   },
    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(695.3519f, -113.8298f, 513.9438f, 4.670f), 3, 0.0f,       0   },

    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(685.2068f, -120.0649f, 513.8765f, 4.670f), 1, 0.0f,       0   },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(701.4228f, -122.0119f, 514.5953f, 4.670f), 2, 5.532694f,  0   },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(697.4965f, -108.4167f, 513.9598f, 4.670f), 3, 1.658063f,  333 },

    { { NPC_FREED_SLAVE_3_ALLIANCE, NPC_FREED_SLAVE_3_HORDE },  Position(682.8306f, -117.2830f, 513.9179f, 4.670f), 1, 4.555309f,  0   },

    { { NPC_ALLIANCE_SLAVE_1, NPC_HORDE_SLAVE_1 },              Position(681.3015f, -121.7195f, 514.2673f, 4.670f), 1, 4.049164f,  0   },
    { { NPC_ALLIANCE_SLAVE_1, NPC_HORDE_SLAVE_1 },              Position(707.2883f, -122.4088f, 514.6421f, 4.670f), 2, 0.0f,       133 },
    { { NPC_ALLIANCE_SLAVE_1, NPC_HORDE_SLAVE_1 },              Position(704.7084f, -120.8466f, 513.9177f, 4.670f), 3, 0.0f,       233 },
    { { NPC_ALLIANCE_SLAVE_1, NPC_HORDE_SLAVE_1 },              Position(688.4884f, -121.5569f, 514.2455f, 4.670f), 4, 0.0f,       133 },
    { { NPC_ALLIANCE_SLAVE_1, NPC_HORDE_SLAVE_1 },              Position(698.3312f, -120.9770f, 513.9698f, 4.670f), 5, 5.201081f,  233 },
    { { NPC_ALLIANCE_SLAVE_1, NPC_HORDE_SLAVE_1 },              Position(692.6679f, -120.1608f, 513.9083f, 4.670f), 6, 0.0f,       133 },

    { { NPC_ALLIANCE_SLAVE_2, NPC_HORDE_SLAVE_2 },              Position(703.1763f, -116.1393f, 513.9350f, 4.670f), 1, 2.181662f,  133 },
    { { NPC_ALLIANCE_SLAVE_2, NPC_HORDE_SLAVE_2 },              Position(699.8424f, -117.5871f, 513.9312f, 4.670f), 2, 4.345870f,  133 },
    { { NPC_ALLIANCE_SLAVE_2, NPC_HORDE_SLAVE_2 },              Position(695.8632f, -118.5587f, 513.9286f, 4.670f), 3, 0.0f,       133 },
    { { NPC_ALLIANCE_SLAVE_2, NPC_HORDE_SLAVE_2 },              Position(695.8632f, -118.5587f, 513.9286f, 4.670f), 4, 0.0f,       133 },

    { { NPC_ALLIANCE_SLAVE_4, NPC_HORDE_SLAVE_4 },              Position(705.7089f, -114.4012f, 513.9401f, 4.670f), 1, 0.0f,       0   },
    { { NPC_ALLIANCE_SLAVE_4, NPC_HORDE_SLAVE_4 },              Position(699.1582f, -113.2069f, 513.9459f, 4.670f), 2, 1.099557f,  69  },
    { { NPC_ALLIANCE_SLAVE_4, NPC_HORDE_SLAVE_4 },              Position(683.6194f, -113.6458f, 513.9411f, 4.670f), 3, 1.134464f,  69  },
    { { NPC_ALLIANCE_SLAVE_4, NPC_HORDE_SLAVE_4 },              Position(686.6467f, -114.9189f, 513.9382f, 4.670f), 4, 4.590216f,  69  },
    { { NPC_ALLIANCE_SLAVE_4, NPC_HORDE_SLAVE_4 },              Position(690.4474f, -112.8813f, 513.9442f, 4.670f), 5, 0.0f,       0   }
};

class DelayEventSetEmote : public BasicEvent
{
public:
    DelayEventSetEmote(Unit* me, int32 emote) : m_me(me), m_emote(emote) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        m_me->SetUInt32Value(UNIT_NPC_EMOTESTATE, m_emote);
        return true;
    }

private:
    Unit* m_me;
    int32 m_emote;
};

Position const KrickOutroPos[8] =
{
    { 828.9342f, 118.6247f, 509.5190f, 0.0000000f },  // Krick's Outro Position
    { 841.0100f, 196.2450f, 573.9640f, 0.2046099f },  // Scourgelord Tyrannus Outro Spawn Position
    { 777.2274f, 119.5521f, 510.0363f, 6.0562930f },  // Sylvanas / Jaine Outro Spawn Position (NPC_SYLVANAS_PART1)
    { 823.3984f, 114.4907f, 509.4899f, 0.0000000f },  // Sylvanas / Jaine Outro Move Position (1)
    { 835.5887f, 139.4345f, 530.9526f, 0.0000000f },  // Tyrannus fly down Position
    { 828.9342f, 118.6247f, 514.5190f, 0.0000000f },  // Krick's Choke Position
    { 828.9342f, 118.6247f, 509.4958f, 0.0000000f },  // Kirck's Death Position
    { 914.4820f, 143.1602f, 633.3624f, 0.0000000f }   // Tyrannus fly up
};

struct AmbushEventData
{
    uint32 Entry;
    Position SP;
    Position HomePosition;
} AmbushEvent[4] =
{
    { NPC_RESCUED_SLAVE_ALLIANCE,   Position(777.1528f, -33.56945f, 508.4370f, 0.0f),   Position(833.9722f, 3.460069f, 509.8930f, 0.7839f) },
    { NPC_RESCUED_SLAVE_ALLIANCE,   Position(776.8889f, -30.59375f, 508.3727f, 0.0f),   Position(847.1567f, 8.375586f, 510.3930f, 3.3537f) },
    { NPC_RESCUED_SLAVE_HORDE,      Position(773.0347f, -29.69444f, 508.4276f, 0.0f),   Position(850.6934f, 11.93934f, 510.2888f, 4.4577f) },
    { NPC_RESCUED_SLAVE_HORDE,      Position(772.3507f, -26.21875f, 508.3785f, 0.0f),   Position(828.1960f, 1.664373f, 509.7711f, 0.5401f) }
};

struct AmbushersData
{
    Position SP;
    Position JumpPosition;
} Ambushers[5]
{
    { Position(807.8350f, -37.7014f, 548.8120f, 1.9373f), Position(810.4724f, -7.7395f, 509.5314f, 2.0518f) },
    { Position(823.7999f, -29.1788f, 529.0150f, 1.7627f), Position(820.9735f, 1.18120f, 590.6229f, 2.0518f) },
    { Position(843.9290f, -34.8941f, 556.8950f, 1.9373f), Position(834.5920f, 6.25811f, 509.9837f, 2.0518f) },
    { Position(882.4379f, -31.2049f, 563.5390f, 2.4260f), Position(839.8666f, 9.01136f, 510.1735f, 2.0518f) },
    { Position(884.8679f, -21.4253f, 546.6770f, 2.3736f), Position(858.6112f, 8.15657f, 510.3289f, 2.0518f) }
};

struct SlavesGatheringData
{
    uint32 Entry[2];
    Position SP;
    uint32 PathID;
} SlavesGathering[26]
{
    { { NPC_MARTIN_VICTUS_2, NPC_GORKUN_IRONSKULL_2 },          Position(848.6719f, -1.303819f, 510.1528f, 2.303835f), 0 },

    { { NPC_ELANDRA, NPC_KALIRA },                              Position(861.4531f, 12.223960f, 510.3981f, 1.047198f), 0 },
    { { NPC_KORELN, NPC_LORALEN },                              Position(849.9827f, 3.4479170f, 510.2982f, 4.991642f), 0 },

    { { NPC_ALLIANCE_SLAVE_2, NPC_HORDE_SLAVE_2 },              Position(867.2309f, -10.90972f, 509.7407f, 2.408554f), 0 },
    { { NPC_ALLIANCE_SLAVE_2, NPC_HORDE_SLAVE_2 },              Position(882.4879f, -5.260417f, 509.7367f, 2.583087f), 0 },

    { { NPC_ALLIANCE_SLAVE_4, NPC_HORDE_SLAVE_4 },              Position(868.7882f, 10.604170f, 510.0660f, 3.193953f), 0 },
    { { NPC_ALLIANCE_SLAVE_4, NPC_HORDE_SLAVE_4 },              Position(878.5903f, -4.675347f, 509.7407f, 0.244346f), 6 },

    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(868.8455f, 8.4565970f, 510.0486f, 3.228859f), 0 },
    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(864.4705f, -10.14063f, 509.7407f, 5.445427f), 0 },
    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(864.9410f, -13.33160f, 509.7407f, 2.321288f), 0 },
    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(861.7066f, -23.03299f, 512.0504f, 2.268928f), 0 },

    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(851.3524f, -1.133681f, 510.2153f, 2.251475f), 0 },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(868.8108f, 6.1197920f, 510.0417f, 2.705260f), 0 },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(838.0538f, -14.29861f, 509.5955f, 0.767944f), 4 },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(835.6979f, -25.65104f, 509.6884f, 0.855211f), 0 },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(847.8733f, -21.77604f, 509.5087f, 2.076942f), 0 },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(879.3316f, -2.079861f, 509.6615f, 5.916666f), 0 },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(883.5295f, -0.416667f, 509.7691f, 2.967060f), 0 },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(844.7830f, -26.94097f, 509.2952f, 1.431170f), 0 },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(843.0121f, -27.73785f, 509.3307f, 1.448623f), 0 },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(847.0035f, -26.73611f, 509.1221f, 1.466077f), 0 },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(862.6180f, -21.95139f, 512.1476f, 2.338741f), 0 },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(856.7293f, -33.78397f, 512.0022f, 2.501956f), 5 },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(863.3629f, 15.597220f, 510.4288f, 4.206244f), 0 },

    { { NPC_FREED_SLAVE_3_ALLIANCE, NPC_FREED_SLAVE_3_HORDE },  Position(848.0746f, -4.069445f, 510.0625f, 2.286381f), 0 },
    { { NPC_FREED_SLAVE_3_ALLIANCE, NPC_FREED_SLAVE_3_HORDE },  Position(883.2083f, -2.847222f, 509.7499f, 2.879793f), 0 },
};

Position const TyrannusGauntletPositions[3] = 
{
    { 882.3148f, 58.4346f, 560.7764f, 3.7090f },
    { 930.3643f, -3.6122f, 602.2279f, 1.4444f },
    { 966.8344f, -28.334f, 637.3438f, 0.4654f }
};

Position const YmirjarDeathbringersSP[2] =
{
    { 950.4214f, 58.71074f, 566.9242f, 2.130694f },
    { 950.8627f, 51.79332f, 567.8438f, 1.792204f }
};

struct YmirjarUndeadData
{
    uint32 Entry;
    Position SP[2];
} YmirjarUndead[4] =
{
    { NPC_YMIRJAR_WRATHBRINGER, { Position(879.4639f, 41.1996f, 521.1939f, 3.7350f), Position(911.9359f, 63.3541f, 547.4979f, 3.7350f) } },
    { NPC_YMIRJAR_WRATHBRINGER, { Position(885.7150f, 65.5156f, 533.4310f, 3.8571f), Position(919.7329f, 89.0971f, 558.7589f, 3.8571f) } },
    { NPC_YMIRJAR_FLAMEBEARER,  { Position(879.4639f, 61.0139f, 527.5150f, 3.5779f), Position(909.3560f, 83.1684f, 551.5170f, 3.5779f) } },
    { NPC_YMIRJAR_FLAMEBEARER,  { Position(889.4899f, 45.2864f, 527.0330f, 3.9793f), Position(920.9459f, 69.1667f, 557.3939f, 3.1765f) } }
};

class DelayEventSummonUndead : public BasicEvent
{
public:
    DelayEventSummonUndead(Unit* me, uint8 index) : m_me(me), m_index(index) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        m_me->CastSpell(m_me, 69516);

        for (uint8 i = 0; i < 4; i++)
            m_me->SummonCreature(YmirjarUndead[i].Entry, YmirjarUndead[i].SP[m_index]);

        return true;
    }

private:
    Unit* m_me;
    uint8 m_index;
};

struct FallenUndeadData
{
    uint32 Entry;
    Position SP;
    Position MP;
} FallenUndead[10] =
{
    { NPC_WRATHBONE_COLDWRAITH, Position(944.9588f, -70.802f, 592.3001f, 1.8946f), Position(939.2204f, -5.7012f, 528.0819f, 1.3694f) },
    { NPC_FALLEN_WARRIOR,       Position(942.3043f, -71.693f, 591.7619f, 1.8946f), Position(931.8928f, -4.2053f, 581.1111f, 1.3694f) },
    { NPC_WRATHBONE_COLDWRAITH, Position(940.2072f, -72.397f, 591.7559f, 1.8946f), Position(924.2492f, -2.6449f, 580.8799f, 1.3694f) },
    { NPC_FALLEN_WARRIOR,       Position(938.2097f, -73.067f, 592.0999f, 1.8946f), Position(932.1601f, -13.202f, 584.0095f, 1.3694f) },
    { NPC_FALLEN_WARRIOR,       Position(937.3510f, -77.659f, 592.4204f, 1.8946f), Position(927.4003f, -13.700f, 583.8326f, 1.3694f) },
    { NPC_WRATHBONE_COLDWRAITH, Position(934.5743f, -76.466f, 592.0368f, 1.8946f), Position(933.8109f, -45.009f, 591.6589f, 1.5825f) },
    { NPC_FALLEN_WARRIOR,       Position(932.9172f, -79.776f, 592.1183f, 1.8946f), Position(928.1179f, -43.525f, 590.8759f, 2.2420f) },
    { NPC_WRATHBONE_COLDWRAITH, Position(929.5282f, -81.462f, 592.1922f, 1.8946f), Position(920.7830f, -44.854f, 590.4119f, 1.5906f) },
    { NPC_FALLEN_WARRIOR,       Position(939.8576f, -84.348f, 594.1403f, 1.8946f), Position(930.1090f, -56.889f, 591.8489f, 2.3539f) },
    { NPC_FALLEN_WARRIOR,       Position(934.8672f, -86.023f, 593.8013f, 1.8946f), Position(924.9459f, -60.164f, 591.8790f, 2.2372f) },
};

struct TunnelEndEventData
{
    uint32 Entry[2];
    Position SP;
    uint8 PathID;
    uint16 EmoteId;
    Position FinalMP;
} TunnelEndEvent[19] =
{
    { { NPC_MARTIN_VICTUS_2, NPC_GORKUN_IRONSKULL_2 },          Position(1071.268f, 46.80666f, 630.3840f, 1.888075f), 1,  333, Position(990.286f, 184.338f, 628.1561f, 5.505799f) },

    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(1067.197f, 44.92814f, 630.2748f, 1.639128f), 4,  425, Position(1032.22f, 164.734f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(1070.375f, 44.47374f, 630.1113f, 1.727464f), 5,  425, Position(1030.01f, 161.964f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(1072.806f, 41.71195f, 629.9567f, 2.204934f), 6,  425, Position(1021.07f, 124.280f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(1075.159f, 38.21759f, 629.7778f, 1.682804f), 7,  425, Position(1043.78f, 189.712f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(1073.262f, 44.36908f, 630.0726f, 1.906166f), 8,  425, Position(1035.56f, 132.979f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_1_ALLIANCE, NPC_FREED_SLAVE_1_HORDE },  Position(1075.451f, 42.06913f, 629.8911f, 1.822381f), 9,  425, Position(1054.87f, 184.623f, 628.2811f, 0.000000f) },

    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(1070.542f, 39.27950f, 629.8271f, 1.819262f), 6,  333, Position(1024.48f, 124.905f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(1076.686f, 33.61458f, 629.8578f, 1.852479f), 7,  333, Position(1046.44f, 108.689f, 628.5706f, 0.000000f) },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(1069.159f, 36.14317f, 629.7061f, 1.597877f), 8,  333, Position(1021.67f, 184.898f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(1070.996f, 34.51474f, 629.8886f, 1.679168f), 9,  333, Position(1065.85f, 117.887f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(1078.714f, 34.11663f, 629.7890f, 1.930016f), 10, 333, Position(1036.38f, 122.835f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(1073.013f, 33.10165f, 630.0263f, 1.798189f), 11, 333, Position(1052.06f, 140.203f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(1074.211f, 33.79337f, 629.8702f, 2.045152f), 12, 333, Position(1052.58f, 136.922f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_2_ALLIANCE, NPC_FREED_SLAVE_2_HORDE },  Position(1071.698f, 29.95087f, 630.2755f, 1.826100f), 13, 333, Position(1041.07f, 127.792f, 628.2811f, 0.000000f) },

    { { NPC_FREED_SLAVE_3_ALLIANCE, NPC_FREED_SLAVE_3_HORDE },  Position(1078.720f, 28.73771f, 630.5019f, 1.748613f), 2,  333, Position(1051.88f, 167.484f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_3_ALLIANCE, NPC_FREED_SLAVE_3_HORDE },  Position(1074.438f, 27.44628f, 630.8602f, 1.811426f), 3,  333, Position(1014.48f, 146.212f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_3_ALLIANCE, NPC_FREED_SLAVE_3_HORDE },  Position(1070.472f, 31.77212f, 630.2106f, 1.620030f), 4,  333, Position(1043.27f, 152.503f, 628.2811f, 0.000000f) },
    { { NPC_FREED_SLAVE_3_ALLIANCE, NPC_FREED_SLAVE_3_HORDE },  Position(1072.536f, 26.13296f, 631.2305f, 1.686741f), 5,  333, Position(1060.26f, 119.399f, 628.2811f, 0.000000f) },
};

Position const TyrannusIntroGorkunVictusMP = { 1058.5333f, 108.6220f, 629.0480f, 5.2134f };

Position const TyrannusIntroUndeadPositions[3] =
{
    { 1073.5999f, 89.8524f, 631.6060f, 0.8901f },
    { 1060.1199f, 88.0052f, 630.9910f, 0.8901f },
    { 1068.1538f, 86.1097f, 631.3536f, 1.7644f }
};

class DelayEventSetFaction : public BasicEvent
{
public:
    DelayEventSetFaction(Unit* me, uint32 faction) : m_me(me), m_faction(faction) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        if (Creature* creature = m_me->ToCreature())
        {
            creature->setFaction(m_faction);
            creature->AI()->DoZoneInCombat();
        }

        return true;
    }

private:
    Unit* m_me;
    uint32 m_faction;
};

Position const  SindragosaPositions[3] =
{
    { 902.78f, 259.15f, 658.03f, 5.52f },
    { 948.39f, 215.47f, 653.71f, 5.51f },
    { 816.47f, 182.78f, 659.97f, 5.84f }
};

struct OutroLeadersData
{
    uint32 Entry[2];
    Position SP;
    uint8 PathId;
} OutroLeaders[3] =
{
    { { NPC_JAINA_OUTRO, NPC_SYLVANAS_OUTRO },  Position(1063.2486f, 98.7906f, 631.0036f, 1.9428f), 2 },
    { { NPC_ELANDRA, NPC_KALIRA },              Position(1058.1983f, 96.7741f, 630.6161f, 2.1084f), 1 },
    { { NPC_KORELN, NPC_LORALEN },              Position(1069.1778f, 101.981f, 630.9857f, 1.9177f), 1 },
};

Position const BarrierPosition = { 1055.49f, 115.03f, 628.15f, 2.08f };

Position const FrostBombPosition = { 1001.0872f, 162.3968f, 628.1561f, 5.8801f };

DoorData const Doors[] =
{
    { GO_ICE_WALL,                       DATA_GARFROST,  DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_ICE_WALL,                       DATA_ICK,       DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_HALLS_OF_REFLECTION_PORTCULLIS, DATA_TYRANNUS,  DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
};

class AllSlavesInRangeCheck
{
public:
    AllSlavesInRangeCheck(const Creature* object, float maxRange) : creature(object), m_fRange(maxRange) { }
    bool operator() (Creature* npc)
    {
        if ((npc->GetEntry() == NPC_GEIST_AMBUSHER ||
            npc->GetEntry() == NPC_ALLIANCE_SLAVE_1 ||
            npc->GetEntry() == NPC_ALLIANCE_SLAVE_2 ||
            npc->GetEntry() == NPC_ALLIANCE_SLAVE_3 ||
            npc->GetEntry() == NPC_ALLIANCE_SLAVE_4 ||
            npc->GetEntry() == NPC_HORDE_SLAVE_1 ||
            npc->GetEntry() == NPC_HORDE_SLAVE_2 ||
            npc->GetEntry() == NPC_HORDE_SLAVE_3 ||
            npc->GetEntry() == NPC_HORDE_SLAVE_4 ||
            npc->GetEntry() == 36830) && creature->IsWithinDist(npc, m_fRange, false))
            return true;

        return false;
    }

private:
    const Creature* creature;
    float m_fRange;
};

enum Events
{
    EVENT_INTRO_1                               = 1,
    EVENT_INTRO_2,
    EVENT_INTRO_3,
    EVENT_INTRO_4,
    EVENT_INTRO_5,
    EVENT_INTRO_6,
    EVENT_INTRO_7,
    EVENT_INTRO_8,
    EVENT_INTRO_9,
    EVENT_INTRO_10,
    EVENT_INTRO_11,
    EVENT_INTRO_12,

    EVENT_GARFROST_OUTRO_TYRANNUS_TALK,

    EVENT_KRICK_OUTRO_1,
    EVENT_KRICK_OUTRO_2,
    EVENT_KRICK_OUTRO_3,
    EVENT_KRICK_OUTRO_4,
    EVENT_KRICK_OUTRO_5,
    EVENT_KRICK_OUTRO_6,
    EVENT_KRICK_OUTRO_7,
    EVENT_KRICK_OUTRO_8,
    EVENT_KRICK_OUTRO_9,
    EVENT_KRICK_OUTRO_10,
    EVENT_KRICK_OUTRO_11,
    EVENT_KRICK_OUTRO_12,
    EVENT_KRICK_OUTRO_13,

    EVENT_AMBUSHERS_JUMP,

    EVENT_GAUNTLET_INTRO_1,
    EVENT_GAUNTLET_INTRO_2,
    EVENT_GAUNTLET_INTRO_3,
    EVENT_GAUNTLET_INTRO_4,

    EVENT_TUNNEL_END_1,
    EVENT_TUNNEL_END_2,

    EVENT_TYRANNUS_INTRO_1,

    EVENT_TYRANNUS_OUTRO,
    EVENT_TYRANNUS_OUTRO_1,
    EVENT_TYRANNUS_OUTRO_2,
    EVENT_TYRANNUS_OUTRO_3,
    EVENT_TYRANNUS_OUTRO_4,
    EVENT_TYRANNUS_OUTRO_5,
    EVENT_TYRANNUS_OUTRO_6,
    EVENT_TYRANNUS_OUTRO_7,
    EVENT_TYRANNUS_OUTRO_8
};

enum Misc
{
    SOUND_TYRANNUS_SHOUT            = 16750,

    SPELL_SHADOW_CHANNELING         = 45104,
    SPELL_STRANGULATING             = 69413,
    SPELL_NECROMANTIC_POWER         = 69347,
    SPELL_RAISE_DEAD                = 69350,

    SPELL_KRICK_KILL_CREDIT         = 71308,

    SPELL_JAINAS_CALL_1             = 70623,
    SPELL_JAINAS_CALL_2             = 70527,
    SPELL_JAINAS_CALL_3             = 70525,

    SPELL_CALL_OF_SYLVANAS_1        = 70638,
    SPELL_CALL_OF_SYLVANAS_2        = 70636,
    SPELL_CALL_OF_SYLVANAS_3        = 70639,

    SPELL_FROST_BOMB                = 70521,

    NPC_CORRUPTED_CHAMPION          = 36796,

    SAY_TYRANNUS_GARFROST_DEATH     = 0,
    SAY_GARFROST_OUTRO              = 0,

    SAY_KRICK_OUTRO_1               = 6,
    SAY_KRICK_OUTRO_3               = 7,
    SAY_KRICK_OUTRO_5               = 8,
    SAY_KRICK_OUTRO_8               = 9,
};

class instance_pit_of_saron : public InstanceMapScript
{
    public:
        instance_pit_of_saron() : InstanceMapScript(PoSScriptName, 658) { }

        struct instance_pit_of_saron_InstanceScript : public InstanceScript
        {
            instance_pit_of_saron_InstanceScript(Map* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadDoorData(Doors);

                introStarted = false;
                ambushStarted = false;
                gauntletIntroReady = false;
                gauntletStarted_1 = false;
                gauntletStarted_2 = false;
                tunnelShowerStarted = false;
                tunnelShowerEnd = false;

                dontLookUp = true;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_AMBUSH_EVENT:
                        if (ambushStarted)
                            return;

                        ambushStarted = true;

                        for (uint8 i = 0; i < 4; i++)
                        {
                            if (Creature* slave = instance->SummonCreature(AmbushEvent[i].Entry, AmbushEvent[i].SP))
                            {
                                slave->SetHomePosition(AmbushEvent[i].HomePosition);
                                slave->GetMotionMaster()->MoveSplinePath((i % 2) + 1);

                                if (i == 3)
                                    slave->m_Events.AddEvent(new DelayEventTalkTo(slave, 0, ObjectGuid::Empty, false), slave->m_Events.CalculateTime(4000));

                                events.ScheduleEvent(EVENT_AMBUSHERS_JUMP, 5000);
                            }
                        }
                        break;
                    case ACTION_START_GAUNTLET_EVENT_1:
                        if (!gauntletStarted_1 && GetBossState(DATA_ICK) == DONE && GetBossState(DATA_GARFROST) == DONE)
                        {
                            gauntletStarted_1 = true;

                            for (uint8 i = 0; i < 2; i++)
                            {
                                if (Creature* deathbringer = instance->SummonCreature(NPC_YMIRJAR_DEATHBRINGER, YmirjarDeathbringersSP[i]))
                                {
                                    deathbringer->GetMotionMaster()->MoveSplinePath(i + 1);
                                    deathbringer->m_Events.AddEvent(new DelayEventSummonUndead(deathbringer, i), deathbringer->m_Events.CalculateTime(deathbringer->GetSplineDuration() + 300));
                                }

                                DespawnCreature(tyrannusIntroGUID);
                                DespawnCreature(tyrannusKrickGUID);

                                if (Creature* tyrannus = instance->SummonCreature(NPC_TYRANNUS_EVENTS, TyrannusGauntletPositions[0]))
                                {
                                    tyrannusGauntletGUID = tyrannus->GetGUID();
                                    tyrannus->AI()->Talk(6);
                                }
                            }

                            events.ScheduleEvent(EVENT_GAUNTLET_INTRO_2, 8000);
                        }
                        break;
                    case ACTION_START_GAUNTLET_EVENT_2:
                        if (!gauntletStarted_2 && GetBossState(DATA_ICK) == DONE && GetBossState(DATA_GARFROST) == DONE)
                        {
                            gauntletStarted_2 = true;

                            if (Creature* tyrannus = instance->GetCreature(tyrannusGauntletGUID))
                                tyrannus->AI()->Talk(7);

                            for (uint8 i = 0; i < 10; i++)
                            {
                                if (Creature* summon = instance->SummonCreature(FallenUndead[i].Entry, FallenUndead[i].SP))
                                    summon->GetMotionMaster()->MoveSplinePoint(FallenUndead[i].MP, 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                            }

                            events.ScheduleEvent(EVENT_GAUNTLET_INTRO_3, 8000);
                        }
                        break;
                    case ACTION_START_ICICLE_SHOWER:
                        if (!tunnelShowerStarted)
                        {
                            tunnelShowerStarted = true;

                            if (Creature* tyrannus = instance->GetCreature(tyrannusGauntletGUID))
                                tyrannus->AI()->Talk(8);

                            for (auto& guid : tunnelStalkersGUIDs)
                                if (Creature* trig = instance->GetCreature(guid))
                                    trig->AI()->DoAction(ACTION_START_ICICLE_SHOWER);
                        }
                        break;
                    case ACTION_ICICLE_HIT_PLAYER:
                        dontLookUp = false;
                        break;
                    case ACTION_STOP_ICICLE_SHOWER:
                        if (tunnelShowerStarted && !tunnelShowerEnd)
                        {
                            tunnelShowerEnd = true;
                            events.ScheduleEvent(EVENT_TUNNEL_END_1, 6000);
                        }
                        break;
                    case ACTION_TYRANNUS_INTRO:
                        if (Creature* victusOrGorkun = instance->GetCreature(victusOrGorkunGUID))
                        {
                            for (auto& guid : tyrannusIntroSoldiersGUIDs)
                            {
                                if (Creature* soldier = instance->GetCreature(guid))
                                {
                                    if (soldier->GetEntry() == NPC_MARTIN_VICTUS_2 || soldier->GetEntry() == NPC_GORKUN_IRONSKULL_2)
                                    {
                                        victusOrGorkun->GetMotionMaster()->MovePoint(0, TyrannusIntroGorkunVictusMP);
                                        victusOrGorkun->SetHomePosition(TyrannusIntroGorkunVictusMP);
                                        victusOrGorkun->AI()->Talk(0);
                                    }
                                    else
                                    {
                                        soldier->SetFacingTo(5.03f);
                                        Position HP = soldier->GetPosition();
                                        HP.SetOrientation(5.03f);
                                        soldier->SetHomePosition(HP);
                                    }

                                    soldier->setFaction(1770);
                                }
                            }
                        }

                        events.ScheduleEvent(EVENT_TYRANNUS_INTRO_1, 20000);
                        break;
                }

                SaveToDB();
            }

            void OnPlayerEnter(Player* player) override
            {
                if (!introStarted)
                {
                    introStarted = true;
                    events.ScheduleEvent(EVENT_INTRO_1, 8000);

                    if (Creature* tyrannus = instance->SummonCreature(NPC_TYRANNUS_EVENTS, IntroTyrannusSP))
                    {
                        tyrannusIntroGUID = tyrannus->GetGUID();

                        std::list<Creature*> necrolytes;
                        tyrannus->GetCreatureListWithEntryInGrid(necrolytes, NPC_DEATHWHISPER_NECROLYTE, 150.0f);
                        if (!necrolytes.empty())
                            for (auto& necrolyte : necrolytes)
                            {
                                necrolyte->SetReactState(REACT_DEFENSIVE);
                                necrolyte->CastSpell(necrolyte, SPELL_SHADOW_CHANNELING);
                                necrolyteIntroGUIDs.push_back(necrolyte->GetGUID());
                            }
                    }

                    SaveToDB();
                }

                if (tunnelShowerEnd && victusOrGorkunGUID.IsEmpty() && GetBossState(DATA_TYRANNUS) != IN_PROGRESS)
                {
                    for (uint8 i = 0; i < 19; i++)
                    {
                        if (Creature* summon = instance->SummonCreature(TunnelEndEvent[i].Entry[GetOwnerTeam() == ALLIANCE ? 0 : 1], TunnelEndEvent[i].SP))
                        {
                            summon->GetMotionMaster()->MoveSplinePath(TunnelEndEvent[i].PathID, false, false, 0.0f, false, true, false, false, 2.007129f);
                            summon->m_Events.AddEvent(new DelayEventSetEmote(summon, TunnelEndEvent[i].EmoteId), summon->m_Events.CalculateTime(summon->GetSplineDuration() + 500));
                            tyrannusIntroSoldiersGUIDs.push_back(summon->GetGUID());
                        }
                    }
                }
            }

            void Update(uint32 diff) override
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        ////////////////////////////////////////////////////////////////////////////////////
                        //                                     INTRO                                      //
                        ////////////////////////////////////////////////////////////////////////////////////
                        case EVENT_INTRO_1:
                            for (uint8 i = 0; i < 21; i++)
                            {
                                if (Creature* summon = instance->SummonCreature(Intro[i].Entry[GetOwnerTeam() == ALLIANCE ? 0 : 1], IntroSP))
                                {
                                    summon->GetMotionMaster()->MoveSplinePoint(Intro[i].MovePos, 0.0f, false, false, (Unit*)0, Intro[i].MovePos.GetOrientation());
                                    summon->m_Events.AddEvent(new DelayEventSetEmote(summon, EMOTE_STATE_READY1H), summon->m_Events.CalculateTime(summon->GetSplineDuration() + 500));
                                    summon->SetHomePosition(Intro[i].MovePos);

                                    if (i > 2)
                                        soldiersIntroGUIDs.push_back(summon->GetGUID());
                                }
                            }

                            events.ScheduleEvent(EVENT_INTRO_2, 3000);
                            break;
                        case EVENT_INTRO_2:
                            if (Creature* tyrannus = instance->GetCreature(tyrannusIntroGUID))
                                tyrannus->AI()->Talk(0);

                            events.ScheduleEvent(EVENT_INTRO_3, 8000);
                            break;
                        case EVENT_INTRO_3:
                            if (Creature* tyrannus = instance->GetCreature(tyrannusIntroGUID))
                                tyrannus->AI()->Talk(1);

                            events.ScheduleEvent(EVENT_INTRO_4, 12000);
                            break;
                        case EVENT_INTRO_4:
                            if (Creature* leader = instance->GetCreature(jainaOrSylvanasGUID))
                                leader->AI()->Talk(0);

                            for (auto& guid : soldiersIntroGUIDs)
                            {
                                if (Creature* soldier = instance->GetCreature(guid))
                                    for (auto& guid : necrolyteIntroGUIDs)
                                        if (Creature* necrolyte = instance->GetCreature(guid))
                                            if (soldier->GetPositionY() > 210.0f == necrolyte->GetPositionY() > 210.0f)
                                                soldier->GetMotionMaster()->MoveChase(necrolyte);
                            }

                            if (Creature* tyrannus = instance->GetCreature(tyrannusIntroGUID))
                            {
                                for (auto& guid : necrolyteIntroGUIDs)
                                    if (Creature* necrolyte = instance->GetCreature(guid))
                                        necrolyte->GetMotionMaster()->MoveSplinePoint(necrolyte->GetNearPosition(necrolyte->GetDistance2d(tyrannus) * 0.8f, necrolyte->GetRelativeAngle(tyrannus)), 0.0f, true, false, (Unit*)0, 3.2879f);
                            }

                            events.ScheduleEvent(EVENT_INTRO_5, 2000);
                            break;
                        case EVENT_INTRO_5:
                            if (Creature* tyrannus = instance->GetCreature(tyrannusIntroGUID))
                                tyrannus->AI()->Talk(2);

                            events.ScheduleEvent(EVENT_INTRO_6, 4000);
                            break;
                        case EVENT_INTRO_6:
                            for (auto& guid : soldiersIntroGUIDs)
                                if (Creature* soldier = instance->GetCreature(guid))
                                {
                                    soldier->StopMoving();
                                    soldier->CastSpell(soldier, SPELL_STRANGULATING);
                                    soldier->SetDisableGravity(true);

                                    Position pos = soldier->GetRandomNearPosition(2.0f);
                                    pos.m_positionZ += 5.0f;

                                    soldier->GetMotionMaster()->MoveSplinePoint(pos, 4.0f, false, true);
                                }

                            events.ScheduleEvent(EVENT_INTRO_7, 6000);
                            break;
                        case EVENT_INTRO_7:
                            if (Creature* tyrannus = instance->GetCreature(tyrannusIntroGUID))
                                tyrannus->PlayDirectSound(SOUND_TYRANNUS_SHOUT);

                            events.ScheduleEvent(EVENT_INTRO_8, 3000);
                            break;
                        case EVENT_INTRO_8:
                            if (Creature* tyrannus = instance->GetCreature(tyrannusIntroGUID))
                                tyrannus->CastSpell((Unit*)0, SPELL_NECROMANTIC_POWER);

                            events.ScheduleEvent(EVENT_INTRO_9, 1000);
                            break;
                        case EVENT_INTRO_9:
                            for (auto& guid : soldiersIntroGUIDs)
                                if (Creature* soldier = instance->GetCreature(guid))
                                {
                                    soldier->RemoveAurasDueToSpell(SPELL_STRANGULATING);
                                    soldier->SetDisableGravity(false);
                                    soldier->SetFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                                    soldier->SetStandState(UNIT_STAND_STATE_DEAD);
                                    soldier->GetMotionMaster()->MoveFall();
                                }

                            events.ScheduleEvent(EVENT_INTRO_10, 4000);
                            break;
                        case EVENT_INTRO_10:
                            if (Creature* leader = instance->GetCreature(jainaOrSylvanasGUID))
                                leader->AI()->Talk(1);

                            for (auto& guid : soldiersIntroGUIDs)
                                if (Creature* soldier = instance->GetCreature(guid))
                                {
                                    soldier->CastSpell(soldier, SPELL_RAISE_DEAD);
                                    soldier->RemoveFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                                    soldier->SetStandState(UNIT_STAND_STATE_STAND);
                                    soldier->UpdateEntry(NPC_CORRUPTED_CHAMPION);
                                }

                            events.ScheduleEvent(EVENT_INTRO_11, 4000);
                            break;
                        case EVENT_INTRO_11:
                            if (Creature* leader = instance->GetCreature(jainaOrSylvanasGUID))
                            {
                                if (leader->GetEntry() == NPC_JAINA)
                                    leader->m_Events.AddEvent(new DelayEventTalkTo(leader, 2, ObjectGuid::Empty, false), leader->m_Events.CalculateTime(5000));

                                for (auto& guid : soldiersIntroGUIDs)
                                    if (Creature* soldier = instance->GetCreature(guid))
                                        soldier->AI()->AttackStart(leader);
                            }

                            events.ScheduleEvent(EVENT_INTRO_12, 15000);
                            break;
                        case EVENT_INTRO_12:
                            if (Creature* tyrannus = instance->GetCreature(tyrannusIntroGUID))
                            {
                                tyrannus->GetMotionMaster()->MoveSplinePoint(IntroTyrannusMP, 20.0f, false, true);
                                tyrannus->DespawnOrUnsummon(tyrannus->GetSplineDuration());
                            }

                            if (Creature* leader = instance->GetCreature(jainaOrSylvanasGUID))
                            {
                                leader->AI()->Talk(3);
                                leader->m_Events.AddEvent(new DelayEventTalkTo(leader, 4, ObjectGuid::Empty, false), leader->m_Events.CalculateTime(7000));
                            }
                            break;
                        ////////////////////////////////////////////////////////////////////////////////////
                        //                                 GARFROST OUTRO                                 //
                        ////////////////////////////////////////////////////////////////////////////////////
                        case EVENT_GARFROST_OUTRO_TYRANNUS_TALK:
                            if (Creature* tyrannus = instance->GetCreature(tyrannusGUID))
                            {
                                sCreatureTextMgr->SendChat(tyrannus, SAY_TYRANNUS_GARFROST_DEATH, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_MAP);
                            }
                            break;
                        ////////////////////////////////////////////////////////////////////////////////////
                        //                                   KRICK OUTRO                                  //
                        ////////////////////////////////////////////////////////////////////////////////////
                        case EVENT_KRICK_OUTRO_1:
                            events.Reset();

                            if (Creature* leader = instance->GetCreature(jainaOrSylvanasGUID))
                                leader->DespawnOrUnsummon();

                            if (Creature* krick = instance->GetCreature(krickGUID))
                            {
                                if (Creature* leader = instance->SummonCreature(GetOwnerTeam() == ALLIANCE ? NPC_JAINA : NPC_SYLVANAS, KrickOutroPos[2]))
                                    leader->GetMotionMaster()->MoveSplinePoint(KrickOutroPos[3], 0.0f, false, false, krick, 0.0f, false, true);

                                krick->AI()->Talk(SAY_KRICK_OUTRO_1);
                                krick->SetFacingTo(3.808f);
                            }

                            events.ScheduleEvent(EVENT_KRICK_OUTRO_2, 6000);
                            break;
                        case EVENT_KRICK_OUTRO_2:
                            if (Creature* leader = instance->GetCreature(jainaOrSylvanasGUID))
                            {
                                if (Creature* krick = instance->GetCreature(krickGUID))
                                    krick->SetFacingToObject(leader);

                                leader->AI()->Talk(5);
                            }
                            
                            events.ScheduleEvent(EVENT_KRICK_OUTRO_3, 5000);
                            break;
                        case EVENT_KRICK_OUTRO_3:
                            if (Creature* krick = instance->GetCreature(krickGUID))
                                krick->AI()->Talk(SAY_KRICK_OUTRO_3);

                            events.ScheduleEvent(EVENT_KRICK_OUTRO_4, 18000);
                            break;
                        case EVENT_KRICK_OUTRO_4:
                            if (Creature* leader = instance->GetCreature(jainaOrSylvanasGUID))
                                leader->AI()->Talk(6);

                            events.ScheduleEvent(EVENT_KRICK_OUTRO_5, 5000);
                            break;
                        case EVENT_KRICK_OUTRO_5:
                            if (Creature* krick = instance->GetCreature(krickGUID))
                                krick->AI()->Talk(SAY_KRICK_OUTRO_5);

                            events.ScheduleEvent(EVENT_KRICK_OUTRO_6, 1000);
                            break;
                        case EVENT_KRICK_OUTRO_6:
                            if (Creature* tyrannus = instance->SummonCreature(NPC_TYRANNUS_EVENTS, KrickOutroPos[1]))
                            {
                                DespawnCreature(tyrannusKrickGUID);

                                tyrannusKrickGUID = tyrannus->GetGUID();

                                if (Creature* krick = instance->GetCreature(krickGUID))
                                    tyrannus->GetMotionMaster()->MoveSplinePoint(KrickOutroPos[4], 20.0f, false, true, krick);
                            }

                            events.ScheduleEvent(EVENT_KRICK_OUTRO_7, 5000);
                            break;
                        case EVENT_KRICK_OUTRO_7:
                            if (Creature* tyrannus = instance->GetCreature(tyrannusKrickGUID))
                                tyrannus->AI()->Talk(4);

                            events.ScheduleEvent(EVENT_KRICK_OUTRO_8, 5000);
                            break;
                        case EVENT_KRICK_OUTRO_8:
                            if (Creature* krick = instance->GetCreature(krickGUID))
                            {
                                krick->CastSpell(krick, SPELL_STRANGULATING);
                                krick->SetDisableGravity(true);
                                krick->GetMotionMaster()->MoveSplinePoint(KrickOutroPos[5], 4.0f, false, true);
                            }

                            events.ScheduleEvent(EVENT_KRICK_OUTRO_9, 2000);
                            break;
                        case EVENT_KRICK_OUTRO_9:
                            if (Creature* krick = instance->GetCreature(krickGUID))
                            {
                                krick->AI()->Talk(SAY_KRICK_OUTRO_8);

                                if (Creature* tyrannus = instance->GetCreature(tyrannusKrickGUID))
                                    tyrannus->CastSpell(krick, SPELL_NECROMANTIC_POWER, true);
                            }

                            events.ScheduleEvent(EVENT_KRICK_OUTRO_10, 1000);
                            break;
                        case EVENT_KRICK_OUTRO_10:
                            if (Creature* krick = instance->GetCreature(krickGUID))
                            {
                                krick->RemoveAurasDueToSpell(SPELL_STRANGULATING);
                                krick->SetDisableGravity(false);
                                krick->SetFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                                krick->SetStandState(UNIT_STAND_STATE_DEAD);
                                krick->GetMotionMaster()->MoveFall();
                            }

                            events.ScheduleEvent(EVENT_KRICK_OUTRO_11, 2000);
                            break;
                        case EVENT_KRICK_OUTRO_11:
                            if (Creature* krick = instance->GetCreature(krickGUID))
                                krick->CastSpell(krick, SPELL_KRICK_KILL_CREDIT, true);

                            events.ScheduleEvent(EVENT_KRICK_OUTRO_12, 3000);
                            break;
                        case EVENT_KRICK_OUTRO_12:
                            if (Creature* tyrannus = instance->GetCreature(tyrannusKrickGUID))
                                tyrannus->AI()->Talk(5);

                            events.ScheduleEvent(EVENT_KRICK_OUTRO_13, 8000);
                            break;
                        case EVENT_KRICK_OUTRO_13:
                            if (Creature* leader = instance->GetCreature(jainaOrSylvanasGUID))
                                leader->AI()->Talk(7);

                            if (Creature* tyrannus = instance->GetCreature(tyrannusKrickGUID))
                            {
                                tyrannus->GetMotionMaster()->MoveSplinePoint(KrickOutroPos[7], 20.0f, false, true);
                                tyrannus->DespawnOrUnsummon(tyrannus->GetSplineDuration());
                            }

                            if (GetBossState(DATA_GARFROST) == DONE)
                                events.ScheduleEvent(EVENT_GAUNTLET_INTRO_1, 3000);
                            else
                                gauntletIntroReady = true;
                            break;
                        ////////////////////////////////////////////////////////////////////////////////////
                        //                                     AMBUSH                                     //
                        ////////////////////////////////////////////////////////////////////////////////////
                        case EVENT_AMBUSHERS_JUMP:
                            for (uint8 i = 0; i < 5; i++)
                            {
                                if (Creature* ambusher = instance->GetCreature(ambusherGUIDs[i]))
                                    ambusher->GetMotionMaster()->MoveJump(Ambushers[i].JumpPosition, 20.0f, 10.0f, 1004, Ambushers[i].JumpPosition.GetOrientation());
                            }
                            break;
                        ////////////////////////////////////////////////////////////////////////////////////
                        //                                    GAUNTLET                                    //
                        ////////////////////////////////////////////////////////////////////////////////////
                        case EVENT_GAUNTLET_INTRO_1:
                            if (Creature* leader = instance->GetCreature(jainaOrSylvanasGUID))
                                leader->GetMotionMaster()->MoveSplinePath(1, false, true);

                            for (uint8 i = 0; i < 26; i++)
                            {
                                if (Creature* summon = instance->SummonCreature(SlavesGathering[i].Entry[GetOwnerTeam() == ALLIANCE ? 0 : 1], SlavesGathering[i].SP))
                                {
                                    if (SlavesGathering[i].PathID)
                                        summon->GetMotionMaster()->MoveSplinePath(SlavesGathering[i].PathID, false, true, 0.0f, true);

                                    if (i == 0)
                                    {
                                        std::list<Creature*> npcsToDespawn;

                                        CellCoord pair(Trinity::ComputeCellCoord(summon->GetPositionX(), summon->GetPositionY()));
                                        Cell cell(pair);
                                        cell.SetNoCreate();

                                        AllSlavesInRangeCheck check(summon, 100.0f);
                                        Trinity::CreatureListSearcher<AllSlavesInRangeCheck> searcher(summon, npcsToDespawn, check);
                                        Trinity::VisitCell(cell, pair, Trinity::makeGridVisitor(searcher), (*summon->GetMap()), *summon, 100.f);

                                        if (!npcsToDespawn.empty())
                                            for (auto& slave : npcsToDespawn)
                                                slave->DespawnOrUnsummon();
                                    }
                                }
                            }
                            break;
                        case EVENT_GAUNTLET_INTRO_2:
                            if (Creature* tyrannus = instance->GetCreature(tyrannusGauntletGUID))
                            {
                                tyrannus->GetMotionMaster()->MoveSplinePoint(TyrannusGauntletPositions[1], 20.0f, false, true, (Unit*)0, TyrannusGauntletPositions[1].GetOrientation());
                            }
                            break;
                        case EVENT_GAUNTLET_INTRO_3:
                            if (Creature* tyrannus = instance->GetCreature(tyrannusGauntletGUID))
                            {
                                tyrannus->GetMotionMaster()->MoveSplinePoint(TyrannusGauntletPositions[2], 20.0f, false, true);
                                events.ScheduleEvent(EVENT_GAUNTLET_INTRO_4, tyrannus->GetSplineDuration());
                            }
                            break;
                        case EVENT_GAUNTLET_INTRO_4:
                            if (Creature* tyrannus = instance->GetCreature(tyrannusGauntletGUID))
                            {
                                tyrannus->SetVisible(false);
                            }
                            break;
                        ////////////////////////////////////////////////////////////////////////////////////
                        //                                   TUNNEL END                                   //
                        ////////////////////////////////////////////////////////////////////////////////////
                        case EVENT_TUNNEL_END_1:
                            if (dontLookUp && instance->IsHeroic())
                                DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, 72845);

                            DespawnCreatureContainer(tunnelStalkersGUIDs);
                            events.ScheduleEvent(EVENT_TUNNEL_END_2, 6000);
                            break;
                        case EVENT_TUNNEL_END_2:
                            for (uint8 i = 0; i < 19; i++)
                            {
                                if (Creature* summon = instance->SummonCreature(TunnelEndEvent[i].Entry[GetOwnerTeam() == ALLIANCE ? 0 : 1], TunnelEndEvent[i].SP))
                                {
                                    summon->GetMotionMaster()->MoveSplinePath(TunnelEndEvent[i].PathID, false, false, 0.0f, false, true, false, false, 2.007129f);
                                    summon->m_Events.AddEvent(new DelayEventSetEmote(summon, TunnelEndEvent[i].EmoteId), summon->m_Events.CalculateTime(summon->GetSplineDuration() + 500));
                                    tyrannusIntroSoldiersGUIDs.push_back(summon->GetGUID());
                                }
                            }
                            break;
                        ////////////////////////////////////////////////////////////////////////////////////
                        //                                    TYRANNUS                                    //
                        ////////////////////////////////////////////////////////////////////////////////////
                        case EVENT_TYRANNUS_INTRO_1:
                            if (!tyrannusIntroUndeadGUIDs.empty())
                            {
                                for (auto guid : tyrannusIntroUndeadGUIDs)
                                    if (Creature* creature = instance->GetCreature(guid))
                                    {
                                        if (creature->IsAlive())
                                            return;
                                        else
                                            creature->DespawnOrUnsummon();
                                    }
                            }

                            tyrannusIntroUndeadGUIDs.clear();

                            for (uint8 i = 0; i < 3; i++)
                            {
                                if (Creature* summon = instance->SummonCreature(NPC_FALLEN_WARRIOR, TyrannusIntroUndeadPositions[i]))
                                {
                                    summon->m_Events.AddEvent(new DelayEventSetFaction(summon, 1771), summon->m_Events.CalculateTime(4000));
                                    summon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                                    tyrannusIntroUndeadGUIDs.push_back(summon->GetGUID());
                                }
                            }

                            events.ScheduleEvent(EVENT_TYRANNUS_INTRO_1, 25000);
                            break;
                        case EVENT_TYRANNUS_OUTRO:
                            for (uint8 i = 0; i < 19; i++)
                            {
                                if (Creature* summon = instance->GetCreature(tyrannusIntroSoldiersGUIDs[i]))
                                {
                                    summon->StopMoving();
                                    summon->GetMotionMaster()->MoveSplinePoint(TunnelEndEvent[i].FinalMP, 0.0f, false, false, (Unit*)0, TunnelEndEvent[i].FinalMP.GetOrientation(), false, true);

                                    if (i == 0)
                                    {
                                        events.ScheduleEvent(EVENT_TYRANNUS_OUTRO_1, summon->GetSplineDuration() + 3000);
                                        summon->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                                    }
                                    else
                                        summon->m_Events.AddEvent(new DelayEventSetEmote(summon, EMOTE_ONESHOT_CHEER), summon->m_Events.CalculateTime(summon->GetSplineDuration() + 500));
                                }
                            }
                            break;
                        case EVENT_TYRANNUS_OUTRO_1:
                            if (Creature* victusOrGorkun = instance->GetCreature(victusOrGorkunGUID))
                            {
                                victusOrGorkun->AI()->Talk(2);
                                victusOrGorkun->m_Events.AddEvent(new DelayEventTalkTo(victusOrGorkun, 2, ObjectGuid::Empty, false), victusOrGorkun->m_Events.CalculateTime(15500));
                            }

                            events.ScheduleEvent(EVENT_TYRANNUS_OUTRO_2, 20000);
                            break;
                        case EVENT_TYRANNUS_OUTRO_2:
                            if (Creature* sindragosa = instance->SummonCreature(NPC_SINDRAGOSA, SindragosaPositions[0]))
                            {
                                sindragosaGUID = sindragosa->GetGUID();
                                sindragosa->SetCanFly(true);
                                sindragosa->SetDisableGravity(true);
                                sindragosa->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                                sindragosa->GetMotionMaster()->MoveSplinePoint(SindragosaPositions[1], 18.0f, false, true);
                            }

                            events.ScheduleEvent(EVENT_TYRANNUS_OUTRO_3, 1000);
                            break;
                        case EVENT_TYRANNUS_OUTRO_3:
                            if (GameObject* barrier = instance->SummonGameObject(GO_BARRIER, 1055.49f, 115.03f, 628.15f, 2.08f, 0.0f, 0.0f, 0.0f, 0.0f, 86400, false))
                                barrierGUID = barrier->GetGUID();

                            for (uint8 i = 0; i < 3; i++)
                            {
                                if (Creature* summon = instance->SummonCreature(OutroLeaders[i].Entry[GetOwnerTeam() == ALLIANCE ? 0 : 1], OutroLeaders[i].SP))
                                {
                                    outroLeadersGUIDs.push_back(summon->GetGUID());

                                    if (i == 0)
                                        summon->CastSpell(summon, GetOwnerTeam() == ALLIANCE ? SPELL_JAINAS_CALL_1 : SPELL_CALL_OF_SYLVANAS_1);
                                }
                            }

                            events.ScheduleEvent(EVENT_TYRANNUS_OUTRO_4, 3000);
                            break;
                        case EVENT_TYRANNUS_OUTRO_4:
                            if (Creature* leader = instance->GetCreature(outroLeadersGUIDs[0]))
                            {
                                leader->AI()->Talk(8);
                                leader->CastSpell(leader, GetOwnerTeam() == ALLIANCE ? SPELL_JAINAS_CALL_2 : SPELL_CALL_OF_SYLVANAS_2, true);

                                for (auto& ref : instance->GetPlayers())
                                    if (Player* player = ref.GetSource())
                                        leader->CastSpell(player, GetOwnerTeam() == ALLIANCE ? SPELL_JAINAS_CALL_3 : SPELL_CALL_OF_SYLVANAS_3, true);
                            }

                            events.ScheduleEvent(EVENT_TYRANNUS_OUTRO_5, 1500);
                            break;
                        case EVENT_TYRANNUS_OUTRO_5:
                            if (Creature* sindragosa = instance->GetCreature(sindragosaGUID))
                                sindragosa->CastSpell(FrostBombPosition.GetPositionX(), FrostBombPosition.GetPositionY(), FrostBombPosition.GetPositionZ(), SPELL_FROST_BOMB, false);

                            events.ScheduleEvent(EVENT_TYRANNUS_OUTRO_6, 6000);
                            break;
                        case EVENT_TYRANNUS_OUTRO_6:
                            if (Creature* sindragosa = instance->GetCreature(sindragosaGUID))
                            {
                                sindragosa->GetMotionMaster()->MoveSplinePoint(SindragosaPositions[2], 15.0f, false, true);
                                sindragosa->DespawnOrUnsummon(sindragosa->GetSplineDuration() + 200);
                            }

                            if (GameObject* barrier = instance->GetGameObject(barrierGUID))
                                barrier->Delete();

                            events.ScheduleEvent(EVENT_TYRANNUS_OUTRO_7, 2000);
                            break;
                        case EVENT_TYRANNUS_OUTRO_7:
                            for (uint8 i = 1; i < 3; i++)
                            {
                                if (Creature* summon = instance->GetCreature(outroLeadersGUIDs[i]))
                                {
                                    summon->GetMotionMaster()->MoveSplinePath(OutroLeaders[i].PathId, false, true);
                                    summon->m_Events.AddEvent(new DelayEventSetEmote(summon, EMOTE_STATE_KNEEL), summon->m_Events.CalculateTime(summon->GetSplineDuration() + 1000));
                                }
                            }

                            if (Creature* leader = instance->GetCreature(jainaOrSylvanasGUID))
                                leader->AI()->Talk(9);

                            events.ScheduleEvent(EVENT_TYRANNUS_OUTRO_8, 6000);
                            break;
                        case EVENT_TYRANNUS_OUTRO_8:
                            if (Creature* leader = instance->GetCreature(jainaOrSylvanasGUID))
                            {
                                leader->GetMotionMaster()->MoveSplinePath(1);

                                if (GetOwnerTeam() == ALLIANCE)
                                    leader->m_Events.AddEvent(new DelayEventTalkTo(leader, 10, ObjectGuid::Empty, false), leader->m_Events.CalculateTime(leader->GetSplineDuration()));
                            }
                            break;
                    }

                    SaveToDB();
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_GARFROST:
                        garfrostGUID = creature->GetGUID();
                        break;
                    case NPC_KRICK:
                        krickGUID = creature->GetGUID();
                        break;
                    case NPC_ICK:
                        ickGUID = creature->GetGUID();
                        break;
                    case NPC_TYRANNUS:
                        tyrannusGUID = creature->GetGUID();
                        break;
                    case NPC_RIMEFANG:
                        rimefangGUID = creature->GetGUID();
                        break;
                    case NPC_MARTIN_VICTUS_2:
                    case NPC_GORKUN_IRONSKULL_2:
                        victusOrGorkunGUID = creature->GetGUID();
                        break;
                    case NPC_SYLVANAS:
                    case NPC_JAINA:
                        jainaOrSylvanasGUID = creature->GetGUID();
                        creature->setActive(true);
                        break;
                    case NPC_HORDE_SLAVE_1:
                        if (GetOwnerTeam() == ALLIANCE)
                           creature->UpdateEntry(NPC_ALLIANCE_SLAVE_1);
                        break;
                    case NPC_HORDE_SLAVE_2:
                        if (GetOwnerTeam() == ALLIANCE)
                           creature->UpdateEntry(NPC_ALLIANCE_SLAVE_2);
                        break;
                    case NPC_HORDE_SLAVE_3:
                        if (GetOwnerTeam() == ALLIANCE)
                           creature->UpdateEntry(NPC_ALLIANCE_SLAVE_3);
                        break;
                    case NPC_HORDE_SLAVE_4:
                        if (GetOwnerTeam() == ALLIANCE)
                           creature->UpdateEntry(NPC_ALLIANCE_SLAVE_4);
                        break;
                    case NPC_FREED_SLAVE_1_HORDE:
                        if (GetOwnerTeam() == ALLIANCE)
                            creature->UpdateEntry(NPC_FREED_SLAVE_1_ALLIANCE);
                        break;
                    case NPC_FREED_SLAVE_2_HORDE:
                        if (GetOwnerTeam() == ALLIANCE)
                            creature->UpdateEntry(NPC_FREED_SLAVE_2_ALLIANCE);
                        break;
                    case NPC_FREED_SLAVE_3_HORDE:
                        if (GetOwnerTeam() == ALLIANCE)
                            creature->UpdateEntry(NPC_FREED_SLAVE_3_ALLIANCE);
                        break;
                    case NPC_RESCUED_SLAVE_HORDE:
                        if (GetOwnerTeam() == ALLIANCE)
                            creature->UpdateEntry(NPC_RESCUED_SLAVE_ALLIANCE);
                        break;
                    case NPC_INVIS_STALKER_TUNNEL:
                        tunnelStalkersGUIDs.push_back(creature->GetGUID());
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_ICE_WALL:
                    case GO_HALLS_OF_REFLECTION_PORTCULLIS:
                        AddDoor(go, true);
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_ICE_WALL:
                    case GO_HALLS_OF_REFLECTION_PORTCULLIS:
                        AddDoor(go, false);
                        break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case DATA_GARFROST:
                        if (state == DONE)
                        {
                            for (uint8 i = 0; i < 23; i++)
                            {
                                if (Creature* summon = instance->SummonCreature(GarfrostOutro[i].Entry[GetOwnerTeam() == ALLIANCE ? 0 : 1], GarfrostOutro[i].SP))
                                {
                                    summon->GetMotionMaster()->MoveSplinePath(GarfrostOutro[i].PathID, false, false, 0.0f, false, true, false, GarfrostOutro[i].Facing);

                                    if (GarfrostOutro[i].Emote)
                                        summon->m_Events.AddEvent(new DelayEventSetEmote(summon, GarfrostOutro[i].Emote), summon->m_Events.CalculateTime(summon->GetSplineDuration() + 1500));

                                    if (i == 0)
                                    {
                                        summon->m_Events.AddEvent(new DelayEventTalkTo(summon, SAY_GARFROST_OUTRO, ObjectGuid::Empty, false), summon->m_Events.CalculateTime(summon->GetSplineDuration() + 1000));
                                        events.ScheduleEvent(EVENT_GARFROST_OUTRO_TYRANNUS_TALK, summon->GetSplineDuration() + 6000);
                                    }
                                }
                            }

                            if (gauntletIntroReady)
                            {
                                gauntletIntroReady = false;
                                events.ScheduleEvent(EVENT_GAUNTLET_INTRO_1, 3000);
                            }
                        }
                        break;
                    case DATA_ICK:
                        if (state == DONE)
                        {
                            if (Creature* krick = instance->GetCreature(krickGUID))
                            {
                                krick->GetMotionMaster()->MoveSplinePoint(KrickOutroPos[0], 0.0f, false, false, (Unit*)0, KrickOutroPos[0].GetOrientation(), false, true);
                                events.ScheduleEvent(EVENT_KRICK_OUTRO_1, krick->GetSplineDuration());
                            }
                        }
                        break;
                    case DATA_TYRANNUS:
                        if (state == DONE)
                        {
                            events.CancelEvent(EVENT_TYRANNUS_INTRO_1);
                            events.ScheduleEvent(EVENT_TYRANNUS_OUTRO, 1000);

                            for (auto& guid : tyrannusIntroSoldiersGUIDs)
                            {
                                if (Creature* soldier = instance->GetCreature(guid))
                                    soldier->SetHomePosition(soldier->GetPosition());
                            }

                            if (!tyrannusIntroUndeadGUIDs.empty())
                                DespawnCreatureContainer(tyrannusIntroUndeadGUIDs);
                        }
                        else if (state == FAIL)
                        {
                            DespawnCreatureContainer(tyrannusIntroUndeadGUIDs);
                        }
                        break;
                }

                return true;
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_GARFROST:
                        return garfrostGUID;
                    case DATA_KRICK:
                        return krickGUID;
                    case DATA_ICK:
                        return ickGUID;
                    case DATA_TYRANNUS:
                        return tyrannusGUID;
                    case DATA_RIMEFANG:
                        return rimefangGUID;
                    case DATA_VICTUS_GORKUN:
                        return victusOrGorkunGUID;
                    default:
                        break;
                }

                return ObjectGuid::Empty;
            }

            void InitializeAfterLoad() override
            {
                if (!ambushStarted)
                {
                    for (uint8 i = 0; i < 5; i++)
                        if (Creature* ambusher = instance->SummonCreature(NPC_GEIST_AMBUSHER, Ambushers[i].SP))
                            ambusherGUIDs.push_back(ambusher->GetGUID());
                }

                if (tunnelShowerEnd)
                {
                    events.ScheduleEvent(EVENT_TUNNEL_END_2, 1000);
                }
            }

            void WriteSaveDataMore(std::ostringstream& data) override
            {
                data << introStarted << ' '
                     << ambushStarted << ' '
                     << gauntletIntroReady << ' '
                     << gauntletStarted_1 << ' '
                     << gauntletStarted_2 << ' '
                     << tunnelShowerStarted << ' '
                     << tunnelShowerEnd << ' '
                     << dontLookUp;
            }

            void ReadSaveDataMore(std::istringstream& data) override
            {
                data >> introStarted
                     >> ambushStarted
                     >> gauntletIntroReady
                     >> gauntletStarted_1
                     >> gauntletStarted_2
                     >> tunnelShowerStarted
                     >> tunnelShowerEnd
                     >> dontLookUp;

                if (!tunnelShowerEnd)
                    tunnelShowerStarted = false;
            }

        private:
            ObjectGuid tyrannusIntroGUID;
            ObjectGuid tyrannusKrickGUID;
            ObjectGuid tyrannusGauntletGUID;

            GuidVector necrolyteIntroGUIDs;
            GuidVector soldiersIntroGUIDs;
            GuidVector ambusherGUIDs;
            GuidVector tunnelStalkersGUIDs;
            GuidVector tyrannusIntroSoldiersGUIDs;
            GuidVector tyrannusIntroUndeadGUIDs;
            GuidVector outroLeadersGUIDs;
            
            ObjectGuid garfrostGUID;
            ObjectGuid krickGUID;
            ObjectGuid ickGUID;
            ObjectGuid tyrannusGUID;
            ObjectGuid rimefangGUID;

            ObjectGuid jainaOrSylvanasGUID;
            ObjectGuid victusOrGorkunGUID;
            ObjectGuid barrierGUID;
            ObjectGuid sindragosaGUID;

            EventMap events;

            bool introStarted;
            bool ambushStarted;
            bool gauntletIntroReady;
            bool gauntletStarted_1;
            bool gauntletStarted_2;
            bool tunnelShowerStarted;
            bool tunnelShowerEnd;
            bool dontLookUp;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_pit_of_saron_InstanceScript(map);
        }
};

void AddSC_instance_pit_of_saron()
{
    new instance_pit_of_saron();
}
