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

#include "ScriptMgr.h"
#include "trial_of_the_crusader.h"

const Position BeastBossSP = { 563.9358f, 229.8299f, 394.8061f, 4.694936f };

const Position AcidmawSP = { 549.5139f, 170.1389f, 394.7965f, 5.009095f };

const Position DreadscaleMovePos = { 563.748f, 179.766f, 394.4862f, 4.694936f };

const Position FizzlebangSP = { 563.6007f, 208.5278f, 395.2696f, 4.718082f };

const Position JaraxxusPortalSP = { 563.6597f, 139.7569f, 399.2507f, 4.712389f };

const Position JaraxxusSP = { 563.8248f, 140.5097f, 393.9765f, 4.701352f };

const Position ValkirTwinsSP[2] =
{
    { 571.684f, 204.9028f, 399.263f, 4.590216f },
    { 555.451f, 205.8889f, 399.263f, 4.886922f },
};

const GOPosition TributeChestSP = { 805.62f, 134.87f, 142.16f, 3.27f, 0.f, 0.f, 0.f, 0.f };

const GOPosition PortalToDalaranSP = { 644.6250f, 149.2743f, 140.6015f, 5.f, 0.f, 0.f, 0.f, 0.f };

const Position BarrettRamseySP = { 559.191f, 90.48959f, 395.2729f, 5.061455f };

const Position LichKingSP = { 563.5693f, 172.979f, 394.3888f, 4.711376f };

const Position LichKingPortalSP = { 563.6996f, 175.9826f, 394.5042f, 4.694936f };

const Position AnubarakSP = { 783.9305f, 132.9722f, 142.6711f, 3.141593f };

const Position OutroSP[2] =
{
    { 648.9167f, 131.0208f, 141.6161f, 0 }, // 0 - Highlord Tirion Fordring
    { 649.1614f, 142.0399f, 141.3057f, 0 }, // 1 - Argent Mage
};

const Position ControllerSP = { 563.672974f, 139.570999f, 393.837006f, 4.71062f };

const uint32 BarrettRamseyEntry[5] =
{
    35909,
    35035,
    35766,
    35770,
    35771,
};

const uint32 DedicatedInsanityItems[405] =
{
    47658,47659,47660,47661,47662,47664,47665,47666,47667,47668,47670,47671,47672,47673,
    47674,47675,47677,47678,47681,47682,47684,47685,47686,47687,47688,47689,47690,47691,
    47692,47693,47694,47695,47696,47697,47698,47699,47701,47702,47704,47705,47706,47707,
    47708,47709,47710,47712,47713,47714,47715,47716,47729,47730,47731,47732,47733,47734,
    47735,47753,47754,47755,47756,47757,47768,47769,47770,47771,47772,47778,47779,47780,
    47781,47782,47803,47804,47805,47806,47807,47915,47916,47917,47918,47919,47920,47921,
    47922,47923,47924,47925,47926,47927,47928,47929,47930,47931,47932,47933,47934,47935,
    47937,47938,47939,47940,47941,47942,47943,47944,47945,47946,47947,47948,47949,47950,
    47951,47952,47953,47954,47955,47956,47957,47958,47959,47960,47961,47962,47963,47964,
    47965,47966,47967,47968,47969,47970,47971,47972,47973,47974,47975,47976,47977,47978,
    47979,47983,47984,47985,47986,47987,47988,47989,47990,47991,47992,47993,47994,47995,
    47996,47997,47998,47999,48000,48001,48002,48003,48004,48005,48006,48007,48008,48009,
    48010,48011,48012,48013,48014,48015,48016,48017,48018,48019,48020,48021,48022,48023,
    48024,48025,48026,48027,48028,48030,48032,48034,48036,48038,48039,48040,48041,48042,
    48043,48044,48045,48046,48047,48048,48049,48050,48051,48052,48053,48054,48055,48056,
    48062,48063,48064,48065,48066,48077,48078,48079,48080,48081,48092,48093,48094,48095,
    48096,48133,48134,48135,48136,48137,48148,48149,48150,48151,48152,48163,48164,48165,
    48166,48167,48178,48179,48180,48181,48182,48193,48194,48195,48196,48197,48208,48209,
    48210,48211,48212,48223,48224,48225,48226,48227,48238,48239,48240,48241,48242,48255,
    48256,48257,48258,48259,48270,48271,48272,48273,48274,48285,48286,48287,48288,48289,
    48300,48301,48302,48303,48304,48316,48317,48318,48319,48320,48331,48332,48333,48334,
    48335,48346,48347,48348,48349,48350,48361,48362,48363,48364,48365,48376,48377,48378,
    48379,48380,48391,48392,48393,48394,48395,48430,48446,48450,48452,48454,48461,48462,
    48463,48464,48465,48481,48482,48483,48484,48485,48496,48497,48498,48499,48500,48538,
    48539,48540,48541,48542,48553,48554,48555,48556,48557,48575,48576,48577,48578,48579,
    48590,48591,48592,48593,48594,48607,48608,48609,48610,48611,48622,48623,48624,48625,
    48626,48637,48638,48639,48640,48641,48657,48658,48659,48660,48661,48666,48667,48668,
    48669,48670,48671,48672,48673,48674,48675,48693,48695,48697,48699,48701,48703,48705,
    48708,48709,48710,48711,48712,48713,48714,48722,48724,49233,49234,49237,49238
};

class instance_trial_of_the_crusader : public InstanceMapScript
{
    public:
        instance_trial_of_the_crusader() : InstanceMapScript("instance_trial_of_the_crusader", 649) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_script_impl(map);
        }

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map) { }

            enum
            {
                EVENT_REPORT_PLAYERS_FAILED             = 1,
                EVENT_NORTHREND_BEASTS                  = 100,
                EVENT_JARAXXUS                          = 200,
                EVENT_CHAMPIONS_ALLIANCE                = 300,
                EVENT_CHAMPIONS_HORDE                   = 400,
                EVENT_CHAMPIONS_END                     = 500,
                EVENT_VALKYR_SISTERS                    = 600,
                EVENT_ANUBARAK                          = 700,
                EVENT_ANUBARAK_OUTRO                    = 800,
                EVENT_NORTHREND_BEASTS_BERSERK          = 900,
                EVENT_CHECK_DEDICATED_INSANITY_CRITERIA = 1000,

                // Highlord Tirion Fordring - 34996
                SAY_STAGE_0_01                          = 0,
                SAY_STAGE_0_02                          = 1,
                SAY_STAGE_0_04                          = 2,
                SAY_STAGE_0_05                          = 3,
                SAY_STAGE_0_06                          = 4,
                SAY_STAGE_0_WIPE                        = 5,
                SAY_STAGE_1_01                          = 6,
                SAY_STAGE_1_07                          = 7,
                SAY_STAGE_1_08                          = 8,
                SAY_STAGE_1_11                          = 9,
                SAY_STAGE_2_01                          = 10,
                SAY_STAGE_2_03                          = 11,
                SAY_STAGE_2_06                          = 12,
                SAY_STAGE_3_01                          = 13,
                SAY_STAGE_3_02                          = 14,
                SAY_STAGE_4_01                          = 15,
                SAY_STAGE_4_03                          = 16,

                // Varian Wrynn
                SAY_STAGE_0_03a                         = 0,
                SAY_STAGE_1_10                          = 1,
                SAY_STAGE_2_02a                         = 2,
                SAY_STAGE_2_04a                         = 3,
                SAY_STAGE_2_05a                         = 4,
                SAY_STAGE_3_03a                         = 5,

                // Garrosh
                SAY_STAGE_0_03h                         = 0,
                SAY_STAGE_1_09                          = 1,
                SAY_STAGE_2_02h                         = 2,
                SAY_STAGE_2_04h                         = 3,
                SAY_STAGE_2_05h                         = 4,
                SAY_STAGE_3_03h                         = 5,

                // Wilfred Fizzlebang
                SAY_STAGE_1_02                          = 0,
                SAY_STAGE_1_03                          = 1,
                SAY_STAGE_1_04                          = 2,
                SAY_STAGE_1_06                          = 3,

                // Lord Jaraxxus
                SAY_STAGE_1_05                          = 0,

                //  The Lich King
                SAY_STAGE_4_02                          = 0,
                SAY_STAGE_4_05                          = 1,
                SAY_STAGE_4_04                          = 2,

                // Highlord Tirion Fordring - 36095
                SAY_STAGE_4_06                          = 0,
                SAY_STAGE_4_07                          = 1,

                SPELL_BERSERK                           = 26662,

                ZONE_COLISEUM                           = 4722,
            };

            ObjectGuid barrettGUID;
            ObjectGuid tirionGUID;
            ObjectGuid tirionFordringGUID;
            ObjectGuid fizzlebangGUID;
            ObjectGuid garroshGUID;
            ObjectGuid varianGUID;
            ObjectGuid triggerGUID;
            ObjectGuid portalGUID;
            ObjectGuid lichKingGUID;

            ObjectGuid gormokGUID;
            ObjectGuid acidmawGUID;
            ObjectGuid dreadscaleGUID;
            ObjectGuid icehowlGUID;
            ObjectGuid jaraxxusGUID;
            ObjectGuid championsControllerGUID;
            ObjectGuid darkbaneGUID;
            ObjectGuid lightbaneGUID;
            ObjectGuid anubarakGUID;

            ObjectGuid crusadersCacheGUID;
            ObjectGuid floorGUID;
            ObjectGuid tributeChestGUID;
            ObjectGuid mainGateDoorGUID;
            ObjectGuid eastPortcullisGUID;
            ObjectGuid webDoorGUID;

            // Achievement stuff
            uint32 notOneButTwoJormungarsTimer;
            uint32 resilienceWillFixItTimer;
            uint8 snoboldCount;
            uint8 mistressOfPainCount;
            bool tributeToImmortalityEligible;
            bool tributeToDedicatedInsanityEligible;

            uint32 trialCounter;
            uint32 northrendBeasts;
            bool northrendBeastsBerserk;
            bool anubarakSummoned;

            EventMap events;

            void Initialize() override
            {
                SetHeaders(DataHeader);
                SetBossNumber(MAX_ENCOUNTERS);

                trialCounter = 50;
                northrendBeasts = NOT_STARTED;
                notOneButTwoJormungarsTimer = 0;
                resilienceWillFixItTimer = 0;
                snoboldCount = 0;
                mistressOfPainCount = 0;
                northrendBeastsBerserk = false;
                tributeToDedicatedInsanityEligible = instance->GetDifficulty() == RAID_DIFFICULTY_10MAN_HEROIC;
                tributeToImmortalityEligible = true;
                anubarakSummoned = false;
            }

            void InitializeAfterLoad() override
            {
                if (instance->IsHeroic())
                {
                    instance->SetAreaOrZoneWorldState(ZONE_COLISEUM, UPDATE_STATE_UI_SHOW, 1);
                    instance->SetAreaOrZoneWorldState(ZONE_COLISEUM, UPDATE_STATE_UI_COUNT, trialCounter);
                }

                if (!trialCounter)
                    return;

                if (!anubarakSummoned)
                {
                    uint8 barretId = 0;

                    for (barretId = BOSS_BEASTS; barretId <= BOSS_VALKIRIES; ++barretId)
                    {
                        if (GetBossState(barretId) != DONE)
                        {
                            if (TempSummon* barrett = instance->SummonCreature(BarrettRamseyEntry[barretId], BarrettRamseySP))
                                barrettGUID = barrett->GetGUID();

                            return;
                        }
                    }

                    if (TempSummon* barrett = instance->SummonCreature(BarrettRamseyEntry[BOSS_ANUBARAK], BarrettRamseySP))
                        barrettGUID = barrett->GetGUID();
                }
                else if (GetBossState(BOSS_ANUBARAK) != DONE)
                    if (TempSummon* anubarak = instance->SummonCreature(NPC_ANUBARAK, AnubarakSP, NULL, DESPAWN_TIME))
                        anubarak->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
            }

            bool IsValidDedicatedInsanityItem(const ItemTemplate* item)
            {
                if (!item)
                    return true;

                // Any item below item level 245.
                if (item->ItemLevel < 245)
                    return true;

                // Val'anyr, Hammer of Ancient Kings - exception, too powerful
                if (item->ItemId == 46017)
                    return false;

                // This also includes items crafted from patterns obtained in ToC 10 norm/hc
                if (item->ItemLevel == 245 && item->Bonding == BIND_WHEN_EQUIPED)
                    return true;

                auto itr = std::find(DedicatedInsanityItems, DedicatedInsanityItems + 405, item->ItemLevel);

                if (itr != (DedicatedInsanityItems + 405))
                    return true;

                return false;
            }

            void Update(uint32 diff) override
            {
                if (GetData(TYPE_NORTHREND_BEASTS) == SNAKES_SPECIAL && notOneButTwoJormungarsTimer)
                {
                    if (notOneButTwoJormungarsTimer <= diff)
                        notOneButTwoJormungarsTimer = 0;
                    else
                        notOneButTwoJormungarsTimer -= diff;
                }

                if (GetBossState(BOSS_CRUSADERS) == SPECIAL && resilienceWillFixItTimer)
                {
                    if (resilienceWillFixItTimer <= diff)
                        resilienceWillFixItTimer = 0;
                    else
                        resilienceWillFixItTimer -= diff;
                }

                if (events.Empty())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_REPORT_PLAYERS_FAILED:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_0_WIPE);
                            }
                            break;
                        case EVENT_NORTHREND_BEASTS + 0:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_0_01);

                                events.ScheduleEvent(EVENT_NORTHREND_BEASTS + 1, 22000);
                            }
                            break;
                        case EVENT_NORTHREND_BEASTS + 1:
                            {
                                if (Creature* varian = instance->GetCreature(varianGUID))
                                    if (varian->IsAIEnabled())
                                        varian->AI()->Talk(SAY_STAGE_0_03a);

                                events.ScheduleEvent(EVENT_NORTHREND_BEASTS + 2, 5000);
                            }
                            break;
                        case EVENT_NORTHREND_BEASTS + 2:
                            {
                                if (Creature* garrosh = instance->GetCreature(garroshGUID))
                                    if (garrosh->IsAIEnabled())
                                        garrosh->AI()->Talk(SAY_STAGE_0_03h);

                                events.ScheduleEvent(EVENT_NORTHREND_BEASTS + 3, 8000);
                            }
                            break;
                        case EVENT_NORTHREND_BEASTS + 3:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_0_02);

                                events.ScheduleEvent(EVENT_NORTHREND_BEASTS + 4, 5000);
                            }
                            break;
                        case EVENT_NORTHREND_BEASTS + 4:
                            {
                                if (TempSummon* gormok = instance->SummonCreature(NPC_GORMOK, BeastBossSP, NULL, 300000))
                                {
                                    DoUseDoorOrButton(mainGateDoorGUID);
                                    gormok->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                    gormok->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                                    gormok->m_Events.AddEvent(new DelayEventDoAction(gormok, ACTION_READY_TO_FIGHT), gormok->m_Events.CalculateTime(gormok->GetSplineDuration()));
                                }

                                events.ScheduleEvent(EVENT_NORTHREND_BEASTS + 5, 5000);
                            }
                            break;
                        case EVENT_NORTHREND_BEASTS + 5:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    tirion->SetInCombatWithZone();
                            }
                            break;
                        case EVENT_NORTHREND_BEASTS + 6:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_0_04);

                                if (TempSummon* dreadscale = instance->SummonCreature(NPC_DREADSCALE, BeastBossSP, NULL, 300000))
                                {
                                    DoUseDoorOrButton(mainGateDoorGUID);
                                    dreadscale->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                    dreadscale->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                                    dreadscale->m_Events.AddEvent(new DelayEventDoAction(dreadscale, ACTION_READY_TO_FIGHT), dreadscale->m_Events.CalculateTime(dreadscale->GetSplineDuration()));

                                    events.ScheduleEvent(EVENT_NORTHREND_BEASTS + 10, dreadscale->GetSplineDuration() > 1000 ? dreadscale->GetSplineDuration() - 1000 : 0);
                                }
                            }
                            break;
                        case EVENT_NORTHREND_BEASTS + 10:
                            {
                                if (TempSummon* acidmaw = instance->SummonCreature(NPC_ACIDMAW, AcidmawSP, NULL, 300000))
                                {
                                    acidmaw->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                    acidmaw->m_Events.AddEvent(new DelayEventDoAction(acidmaw, ACTION_READY_TO_FIGHT), acidmaw->m_Events.CalculateTime(1000));
                                }
                            }
                            break;
                        case EVENT_NORTHREND_BEASTS + 7:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_0_05);

                                if (TempSummon* icehowl = instance->SummonCreature(NPC_ICEHOWL, BeastBossSP, NULL, 300000))
                                {
                                    DoUseDoorOrButton(mainGateDoorGUID);
                                    icehowl->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                    icehowl->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                                    icehowl->m_Events.AddEvent(new DelayEventDoAction(icehowl, ACTION_READY_TO_FIGHT), icehowl->m_Events.CalculateTime(icehowl->GetSplineDuration()));
                                }
                            }
                            break;
                        case EVENT_NORTHREND_BEASTS + 8:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                {
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_0_06);

                                    tirion->DeleteThreatList();
                                    tirion->CombatStop();
                                }
                            }
                            break;
                        case EVENT_NORTHREND_BEASTS_BERSERK:
                            {
                                northrendBeastsBerserk = true;

                                if (Creature* gormok = instance->GetCreature(gormokGUID))
                                    if (gormok->IsAlive())
                                        gormok->CastSpell(gormok, SPELL_BERSERK, true);

                                if (Creature* acidmaw = instance->GetCreature(acidmawGUID))
                                    if (acidmaw->IsAlive())
                                        acidmaw->CastSpell(acidmaw, SPELL_BERSERK, true);

                                if (Creature* dreadscale = instance->GetCreature(dreadscaleGUID))
                                    if (dreadscale->IsAlive())
                                        dreadscale->CastSpell(dreadscale, SPELL_BERSERK, true);

                                if (Creature* icehowl = instance->GetCreature(icehowlGUID))
                                    if (icehowl->IsAlive())
                                        icehowl->CastSpell(icehowl, SPELL_BERSERK, true);
                            }
                            break;
                        case EVENT_JARAXXUS + 0:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_1_01);

                                if (TempSummon* fizzlebang = instance->SummonCreature(NPC_FIZZLEBANG, FizzlebangSP, NULL, 300000))
                                {
                                    DoUseDoorOrButton(mainGateDoorGUID);
                                    fizzlebang->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                    fizzlebang->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, false, false);
                                    events.ScheduleEvent(EVENT_JARAXXUS + 1, fizzlebang->GetSplineDuration() + 250);
                                }

                                DespawnCreature(icehowlGUID);
                            }
                            break;
                        case EVENT_JARAXXUS + 1:
                            DoUseDoorOrButton(mainGateDoorGUID);
                            events.ScheduleEvent(EVENT_JARAXXUS + 2, 4000);
                            break;
                        case EVENT_JARAXXUS + 2:
                            {
                                if (Creature* fizzlebang = instance->GetCreature(fizzlebangGUID))
                                    if (fizzlebang->IsAIEnabled())
                                        fizzlebang->AI()->Talk(SAY_STAGE_1_02);

                                events.ScheduleEvent(EVENT_JARAXXUS + 3, 12000);
                            }
                            break;
                        case EVENT_JARAXXUS + 3:
                            {
                                if (Creature* fizzlebang = instance->GetCreature(fizzlebangGUID))
                                {
                                    if (fizzlebang->IsAIEnabled())
                                        fizzlebang->AI()->Talk(SAY_STAGE_1_03);

                                    fizzlebang->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST_OMNI);

                                    if (Unit* trigger = instance->SummonCreature(NPC_TRIGGER, JaraxxusPortalSP))
                                    {
                                        triggerGUID = trigger->GetGUID();
                                        trigger->SetDisplayId(22862);
                                        trigger->CastSpell(trigger, SPELL_WILFRED_PORTAL, false);
                                    }
                                }

                                events.ScheduleEvent(EVENT_JARAXXUS + 4, 4000);
                            }
                            break;
                        case EVENT_JARAXXUS + 4:
                            {
                                if (Creature* fizzlebang = instance->GetCreature(fizzlebangGUID))
                                {
                                    fizzlebang->HandleEmoteCommand(EMOTE_ONESHOT_SPELL_CAST_OMNI);

                                    if (Creature* portal = instance->SummonCreature(NPC_WILFRED_PORTAL, JaraxxusPortalSP))
                                    {
                                        portalGUID = portal->GetGUID();
                                        portal->SetReactState(REACT_PASSIVE);
                                        portal->CastSpell(portal, SPELL_WILFRED_PORTAL, false);
                                    }
                                }

                                events.ScheduleEvent(EVENT_JARAXXUS + 5, 7000);
                            }
                            break;
                        case EVENT_JARAXXUS + 5:
                            {
                                if (Creature* fizzlebang = instance->GetCreature(fizzlebangGUID))
                                    if (fizzlebang->IsAIEnabled())
                                        fizzlebang->AI()->Talk(SAY_STAGE_1_04);

                                if (TempSummon* jaraxxus = instance->SummonCreature(NPC_JARAXXUS, JaraxxusSP, NULL, 300000))
                                {
                                    jaraxxus->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                    jaraxxus->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, false, false);
                                }

                                events.ScheduleEvent(EVENT_JARAXXUS + 6, 5000);
                            }
                            break;
                        case EVENT_JARAXXUS + 6:
                            {
                                Creature* fizzlebang = instance->GetCreature(fizzlebangGUID);
                                Creature* jaraxxus = instance->GetCreature(jaraxxusGUID);

                                if (fizzlebang && jaraxxus)
                                {
                                    jaraxxus->SetTarget(fizzlebang->GetGUID());
                                    jaraxxus->SetFacingToObject(fizzlebang);
                                }

                                DespawnCreature(portalGUID);
                                DespawnCreature(triggerGUID);

                                events.ScheduleEvent(EVENT_JARAXXUS + 7, 10000);
                            }
                            break;
                        case EVENT_JARAXXUS + 7:
                            {
                                if (Creature* jaraxxus = instance->GetCreature(jaraxxusGUID))
                                    if (jaraxxus->IsAIEnabled())
                                        jaraxxus->AI()->Talk(SAY_STAGE_1_05);

                                events.ScheduleEvent(EVENT_JARAXXUS + 8, 5000);
                            }
                            break;
                        case EVENT_JARAXXUS + 8:
                            {
                                if (Creature* fizzlebang = instance->GetCreature(fizzlebangGUID))
                                    if (fizzlebang->IsAIEnabled())
                                        fizzlebang->AI()->Talk(SAY_STAGE_1_06);

                                if (Creature* jaraxxus = instance->GetCreature(jaraxxusGUID))
                                    jaraxxus->CastSpell((Unit*)NULL, 67888, false);

                                events.ScheduleEvent(EVENT_JARAXXUS + 9, 2000);
                            }
                            break;
                        case EVENT_JARAXXUS + 9:
                            {
                                if (Creature* jaraxxus = instance->GetCreature(jaraxxusGUID))
                                    if (jaraxxus->IsAIEnabled())
                                        jaraxxus->AI()->DoAction(ACTION_READY_TO_FIGHT);

                                events.ScheduleEvent(EVENT_JARAXXUS + 10, 1000);
                            }
                            break;
                        case EVENT_JARAXXUS + 10:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                {
                                    tirion->SetInCombatWithZone();

                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_1_07);
                                }
                            }
                            break;
                        case EVENT_JARAXXUS + 11:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                {
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_1_08);

                                    tirion->DeleteThreatList();
                                    tirion->CombatStop();
                                }

                                events.ScheduleEvent(EVENT_JARAXXUS + 12, 18000);
                            }
                            break;
                        case EVENT_JARAXXUS + 12:
                            {
                                if (Creature* garrosh = instance->GetCreature(garroshGUID))
                                    if (garrosh->IsAIEnabled())
                                        garrosh->AI()->Talk(SAY_STAGE_1_09);

                                events.ScheduleEvent(EVENT_JARAXXUS + 13, 9000);
                            }
                            break;
                        case EVENT_JARAXXUS + 13:
                            {
                                if (Creature* varian = instance->GetCreature(varianGUID))
                                    if (varian->IsAIEnabled())
                                        varian->AI()->Talk(SAY_STAGE_1_10);

                                events.ScheduleEvent(EVENT_JARAXXUS + 14, 5000);
                            }
                            break;
                        case EVENT_JARAXXUS + 14:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_1_11);
                            }
                            break;
                        case EVENT_CHAMPIONS_ALLIANCE + 0:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_2_01);

                                events.ScheduleEvent(EVENT_CHAMPIONS_ALLIANCE + 1, 12000);
                            }
                            break;
                        case EVENT_CHAMPIONS_ALLIANCE + 1:
                            {
                                if (Creature* garrosh = instance->GetCreature(garroshGUID))
                                    if (garrosh->IsAIEnabled())
                                        garrosh->AI()->Talk(SAY_STAGE_2_02h);

                                events.ScheduleEvent(EVENT_CHAMPIONS_ALLIANCE + 2, 15000);
                            }
                            break;
                        case EVENT_CHAMPIONS_ALLIANCE + 2:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_2_03);

                                events.ScheduleEvent(EVENT_CHAMPIONS_ALLIANCE + 3, 5000);
                            }
                            break;
                        case EVENT_CHAMPIONS_ALLIANCE + 3:
                            {
                                if (Creature* garrosh = instance->GetCreature(garroshGUID))
                                    if (garrosh->IsAIEnabled())
                                        garrosh->AI()->Talk(SAY_STAGE_2_04h);

                                events.ScheduleEvent(EVENT_CHAMPIONS_ALLIANCE + 4, 6000);
                            }
                            break;
                        case EVENT_CHAMPIONS_ALLIANCE + 4:
                            {
                                if (Creature* varian = instance->GetCreature(varianGUID))
                                    if (varian->IsAIEnabled())
                                        varian->AI()->Talk(SAY_STAGE_2_05a);

                                events.ScheduleEvent(EVENT_CHAMPIONS_ALLIANCE + 5, 3000);
                            }
                            break;
                        case EVENT_CHAMPIONS_ALLIANCE + 5:
                            {
                                if (Creature* championsController = instance->SummonCreature(NPC_CHAMPIONS_CONTROLLER, ControllerSP))
                                    if (championsController->IsAIEnabled())
                                        championsController->AI()->DoAction(ACTION_START_ENCOUNTER);
                            }
                            break;
                        case EVENT_CHAMPIONS_HORDE + 0:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_2_01);

                                events.ScheduleEvent(EVENT_CHAMPIONS_HORDE + 1, 10000);
                            }
                            break;
                        case EVENT_CHAMPIONS_HORDE + 1:
                            {
                                if (Creature* varian = instance->GetCreature(varianGUID))
                                    if (varian->IsAIEnabled())
                                        varian->AI()->Talk(SAY_STAGE_2_02a);

                                events.ScheduleEvent(EVENT_CHAMPIONS_HORDE + 2, 17000);
                            }
                            break;
                        case EVENT_CHAMPIONS_HORDE + 2:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_2_03);

                                events.ScheduleEvent(EVENT_CHAMPIONS_HORDE + 3, 5000);
                            }
                            break;
                        case EVENT_CHAMPIONS_HORDE + 3:
                            {
                                if (Creature* varian = instance->GetCreature(varianGUID))
                                    if (varian->IsAIEnabled())
                                        varian->AI()->Talk(SAY_STAGE_2_04a);

                                events.ScheduleEvent(EVENT_CHAMPIONS_HORDE + 4, 5000);
                            }
                            break;
                        case EVENT_CHAMPIONS_HORDE + 4:
                            {
                                if (Creature* garrosh = instance->GetCreature(garroshGUID))
                                    if (garrosh->IsAIEnabled())
                                        garrosh->AI()->Talk(SAY_STAGE_2_05h);

                                events.ScheduleEvent(EVENT_CHAMPIONS_HORDE + 5, 3000);
                            }
                            break;
                        case EVENT_CHAMPIONS_HORDE + 5:
                            {
                                if (Creature* championsController = instance->SummonCreature(NPC_CHAMPIONS_CONTROLLER, ControllerSP))
                                    if (championsController->IsAIEnabled())
                                        championsController->AI()->DoAction(ACTION_START_ENCOUNTER);
                            }
                            break;
                        case EVENT_CHAMPIONS_END:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_2_06);
                            }
                            break;
                        case EVENT_VALKYR_SISTERS + 0:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_3_01);

                                events.ScheduleEvent(EVENT_VALKYR_SISTERS + 1, 13000);
                            }
                            break;
                        case EVENT_VALKYR_SISTERS + 1:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_3_02);

                                if (TempSummon* lightbane = instance->SummonCreature(NPC_LIGHTBANE, ValkirTwinsSP[0], NULL, 300000))
                                    lightbane->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);

                                if (TempSummon* darkbane = instance->SummonCreature(NPC_DARKBANE, ValkirTwinsSP[1], NULL, 300000))
                                    darkbane->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);

                                DoUseDoorOrButton(mainGateDoorGUID);
                                events.ScheduleEvent(EVENT_VALKYR_SISTERS + 2, 3000);
                            }
                            break;
                        case EVENT_VALKYR_SISTERS + 2:
                            {
                                if (Creature* lightbane = instance->GetCreature(lightbaneGUID))
                                {
                                    lightbane->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                                    lightbane->m_Events.AddEvent(new DelayEventDoAction(lightbane, ACTION_READY_TO_FIGHT), lightbane->m_Events.CalculateTime(lightbane->GetSplineDuration()));
                                }

                                if (Creature* darkbane = instance->GetCreature(darkbaneGUID))
                                {
                                    darkbane->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                                    darkbane->m_Events.AddEvent(new DelayEventDoAction(darkbane, ACTION_READY_TO_FIGHT), darkbane->m_Events.CalculateTime(darkbane->GetSplineDuration()));
                                }

                                events.ScheduleEvent(EVENT_VALKYR_SISTERS + 3, 10000);
                            }
                            break;
                        case EVENT_VALKYR_SISTERS + 3:
                            DoUseDoorOrButton(mainGateDoorGUID);
                            break;
                        case EVENT_ANUBARAK + 0:
                            {
                                if (Creature* varian = instance->GetCreature(varianGUID))
                                    if (varian->IsAIEnabled())
                                        varian->AI()->Talk(SAY_STAGE_3_03a);

                                events.ScheduleEvent(EVENT_ANUBARAK + 2, 30000);
                            }
                            break;
                        case EVENT_ANUBARAK + 1:
                            {
                                if (Creature* garrosh = instance->GetCreature(garroshGUID))
                                    if (garrosh->IsAIEnabled())
                                        garrosh->AI()->Talk(SAY_STAGE_3_03h);

                                events.ScheduleEvent(EVENT_ANUBARAK + 2, 30000);
                            }
                            break;
                        case EVENT_ANUBARAK + 2:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_4_01);

                                events.ScheduleEvent(EVENT_ANUBARAK + 3, 10000);
                            }
                            break;
                        case EVENT_ANUBARAK + 3:
                            {
                                if (TempSummon* lichKing = instance->SummonCreature(NPC_LICH_KING, LichKingSP, NULL, 300000))
                                {
                                    lichKingGUID = lichKing->GetGUID();
                                    lichKing->SetTempSummonType(TEMPSUMMON_TIMED_DESPAWN);
                                }

                                if (TempSummon* portal = instance->SummonCreature(NPC_TRIGGER, LichKingPortalSP, NULL, 30000))
                                {
                                    portal->CastSpell(portal, 51807, false);
                                    portal->SetDisplayId(portal->GetCreatureTemplate()->Modelid2);
                                    portal->SetTempSummonType(TEMPSUMMON_TIMED_DESPAWN);
                                }

                                events.ScheduleEvent(EVENT_ANUBARAK + 4, 8000);
                            }
                            break;
                        case EVENT_ANUBARAK + 4:
                            {
                                if (Creature* lichKing = instance->GetCreature(lichKingGUID))
                                {
                                    if (lichKing->IsAIEnabled())
                                        lichKing->AI()->Talk(SAY_STAGE_4_02);

                                    lichKing->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, false, false);
                                    events.ScheduleEvent(EVENT_ANUBARAK + 6, lichKing->GetSplineDuration() + 1000);
                                }

                                events.ScheduleEvent(EVENT_ANUBARAK + 5, 3000);
                            }
                            break;
                        case EVENT_ANUBARAK + 5:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_4_03);
                            }
                            break;
                        case EVENT_ANUBARAK + 6:
                            {
                                if (Creature* lichKing = instance->GetCreature(lichKingGUID))
                                {
                                    if (lichKing->IsAIEnabled())
                                        lichKing->AI()->Talk(SAY_STAGE_4_04);

                                    lichKing->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_TALK);
                                }

                                events.ScheduleEvent(EVENT_ANUBARAK + 7, 10000);
                            }
                            break;
                        case EVENT_ANUBARAK + 7:
                            {
                                if (Creature* lichKing = instance->GetCreature(lichKingGUID))
                                    lichKing->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);

                                    events.ScheduleEvent(EVENT_ANUBARAK + 8, 5000);
                            }
                            break;
                        case EVENT_ANUBARAK + 8:
                            {
                                if (Creature* lichKing = instance->GetCreature(lichKingGUID))
                                {
                                    if (lichKing->IsAIEnabled())
                                        lichKing->AI()->Talk(SAY_STAGE_4_05);

                                    lichKing->HandleEmoteCommand(EMOTE_ONESHOT_KNEEL);
                                }

                                events.ScheduleEvent(EVENT_ANUBARAK + 10, 250);
                            }
                            break;
                        case EVENT_ANUBARAK + 9:
                            {
                                if (Creature* lichKing = instance->GetCreature(lichKingGUID))
                                    lichKing->CastSpell(lichKing, 68198, false);

                                events.ScheduleEvent(EVENT_ANUBARAK + 11, 250);
                            }
                            break;
                        case EVENT_ANUBARAK + 10:
                            {
                                if (GameObject* go = instance->GetGameObject(floorGUID))
                                    go->SetDestructibleState(GO_DESTRUCTIBLE_DAMAGED);

                                if (Creature* lichKing = instance->GetCreature(lichKingGUID))
                                {
                                    lichKing->CastSpell(lichKing, SPELL_TELEPORT_VISUAL, false);
                                    lichKing->CastSpell(lichKing, SPELL_CORPSE_TELEPORT, false);
                                    lichKing->CastSpell(lichKing, SPELL_DESTROY_FLOOR_KNOCKUP, false);
                                    lichKing->DespawnOrUnsummon(250);
                                }

                                if (TempSummon* anubarak = instance->SummonCreature(NPC_ANUBARAK, AnubarakSP, NULL, DESPAWN_TIME))
                                    anubarak->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);

                                anubarakSummoned = true;
                                SaveToDB();
                            }
                            break;
                        case EVENT_ANUBARAK_OUTRO + 0:
                            DespawnCreature(tirionFordringGUID);
                            instance->SummonCreature(NPC_TIRION_FORDRING, OutroSP[0], NULL, DESPAWN_TIME);
                            instance->SummonCreature(NPC_ARGENT_MAGE, OutroSP[0], NULL, DESPAWN_TIME);
                            instance->SummonGameObject(GO_PORTAL_TO_DALARAN, PortalToDalaranSP, DESPAWN_TIME);
                            events.ScheduleEvent(EVENT_ANUBARAK_OUTRO + 1, 20000);
                            break;
                        case EVENT_ANUBARAK_OUTRO + 1:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_4_06);

                                events.ScheduleEvent(EVENT_ANUBARAK_OUTRO + 2, 20000);
                            }
                            break;
                        case EVENT_ANUBARAK_OUTRO + 2:
                            {
                                if (Creature* tirion = instance->GetCreature(tirionGUID))
                                    if (tirion->IsAIEnabled())
                                        tirion->AI()->Talk(SAY_STAGE_4_07);
                            }
                            break;
                        case EVENT_CHECK_DEDICATED_INSANITY_CRITERIA:
                            {
                                auto const& players = instance->GetPlayers();

                                for (auto itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        for (uint8 slot = EQUIPMENT_SLOT_MAINHAND; slot <= EQUIPMENT_SLOT_RANGED; ++slot)
                                        {
                                            if (Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                                            {
                                                if (!IsValidDedicatedInsanityItem(item->GetTemplate()))
                                                {
                                                    tributeToDedicatedInsanityEligible = false;
                                                    SaveToDB();
                                                    return;
                                                }
                                            }
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHECK_DEDICATED_INSANITY_CRITERIA, 1000);
                            }
                            break;
                    }
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_NORTHREND_BEASTS_START:
                        SetData(TYPE_NORTHREND_BEASTS, NOT_STARTED);
                        events.ScheduleEvent(EVENT_NORTHREND_BEASTS + 0, 1000);
                        break;
                    case ACTION_JARAXXUS_START:
                        {
                            if (Creature* jaraxxus = instance->GetCreature(jaraxxusGUID))
                                jaraxxus->m_Events.AddEvent(new DelayEventDoAction(jaraxxus, ACTION_READY_TO_FIGHT), jaraxxus->m_Events.CalculateTime(3000));
                            else
                                events.ScheduleEvent(EVENT_JARAXXUS + 0, 1000);
                        }
                        break;
                    case ACTION_CHAMPIONS_START:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                events.ScheduleEvent(EVENT_CHAMPIONS_ALLIANCE + 0, 1000);
                            else
                                events.ScheduleEvent(EVENT_CHAMPIONS_HORDE + 0, 1000);
                        }
                        break;
                    case ACTION_VALKIRIES_START:
                        events.ScheduleEvent(EVENT_VALKYR_SISTERS + 0, 1000);
                        break;
                    case ACTION_ANUBARAK_START:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                events.ScheduleEvent(EVENT_ANUBARAK + 0, 1000);
                            else
                                events.ScheduleEvent(EVENT_ANUBARAK + 1, 1000);
                        }
                        break;
                    case ACTION_CHAMPIONS_ACHIEVEMENT: //Means the first blood
                        resilienceWillFixItTimer = 60000;
                        break;
                }
            }

            bool IsEncounterInProgress() const override
            {
                for (uint8 i = 0; i < MAX_ENCOUNTERS; ++i)
                    if (GetBossState(i) == IN_PROGRESS)
                        return true;

                return false;
            }

            bool CheckAchievementCriteriaMeet(uint32 criteria_id, Player const* /*source*/, Unit const* /*target*/, uint32 /*miscvalue1*/) override
            {
                switch (criteria_id)
                {
                    case UPPER_BACK_PAIN_10_PLAYER:
                    case UPPER_BACK_PAIN_10_PLAYER_HEROIC:
                        return snoboldCount >= 2;
                    case UPPER_BACK_PAIN_25_PLAYER:
                    case UPPER_BACK_PAIN_25_PLAYER_HEROIC:
                        return snoboldCount >= 4;
                    case THREE_SIXTY_PAIN_SPIKE_10_PLAYER:
                    case THREE_SIXTY_PAIN_SPIKE_10_PLAYER_HEROIC:
                    case THREE_SIXTY_PAIN_SPIKE_25_PLAYER:
                    case THREE_SIXTY_PAIN_SPIKE_25_PLAYER_HEROIC:
                        return mistressOfPainCount >= 2;
                    case A_TRIBUTE_TO_SKILL_10_PLAYER:
                    case A_TRIBUTE_TO_SKILL_25_PLAYER:
                        return trialCounter >= 25;
                    case A_TRIBUTE_TO_MAD_SKILL_10_PLAYER:
                    case A_TRIBUTE_TO_MAD_SKILL_25_PLAYER:
                        return trialCounter >= 45;
                    case A_TRIBUTE_TO_INSANITY_10_PLAYER:
                    case A_TRIBUTE_TO_INSANITY_25_PLAYER:
                    case REALM_FIRST_GRAND_CRUSADER:
                        return trialCounter == 50;
                    case A_TRIBUTE_TO_IMMORTALITY_HORDE:
                    case A_TRIBUTE_TO_IMMORTALITY_ALLIANCE:
                        return trialCounter == 50 && tributeToImmortalityEligible;
                    case A_TRIBUTE_TO_DEDICATED_INSANITY:
                        return tributeToDedicatedInsanityEligible;
                }

                return false;
            }

            void OnPlayerExit(Player* player) override
            {
                if (player && player->IsInWorld())
                    player->SetVehicleId(0);
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_TIRION:
                        tirionGUID = creature->GetGUID();
                        break;
                    case NPC_TIRION_FORDRING:
                        tirionFordringGUID = creature->GetGUID();
                        break;
                    case NPC_FIZZLEBANG:
                        fizzlebangGUID = creature->GetGUID();
                        break;
                    case NPC_GARROSH:
                        garroshGUID = creature->GetGUID();
                        break;
                    case NPC_VARIAN:
                        varianGUID = creature->GetGUID();
                        break;
                    case NPC_GORMOK:
                        gormokGUID = creature->GetGUID();
                        break;
                    case NPC_ACIDMAW:
                        {
                            acidmawGUID = creature->GetGUID();

                            if (northrendBeastsBerserk)
                                creature->CastSpell(creature, SPELL_BERSERK, true);
                        }
                        break;
                    case NPC_DREADSCALE:
                        {
                            dreadscaleGUID = creature->GetGUID();

                            if (northrendBeastsBerserk)
                                creature->CastSpell(creature, SPELL_BERSERK, true);
                        }
                        break;
                    case NPC_ICEHOWL:
                        {
                            icehowlGUID = creature->GetGUID();

                            if (northrendBeastsBerserk)
                                creature->CastSpell(creature, SPELL_BERSERK, true);
                        }
                        break;
                    case NPC_JARAXXUS:
                        jaraxxusGUID = creature->GetGUID();
                        break;
                    case NPC_CHAMPIONS_CONTROLLER:
                        championsControllerGUID = creature->GetGUID();
                        break;
                    case NPC_DARKBANE:
                        darkbaneGUID = creature->GetGUID();
                        break;
                    case NPC_LIGHTBANE:
                        lightbaneGUID = creature->GetGUID();
                        break;
                    case NPC_ANUBARAK:
                        anubarakGUID = creature->GetGUID();
                        creature->SetRespawnDelay(7 * DAY);
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_CRUSADERS_CACHE_10:
                    case GO_CRUSADERS_CACHE_25:
                    case GO_CRUSADERS_CACHE_10_H:
                    case GO_CRUSADERS_CACHE_25_H:
                        crusadersCacheGUID = go->GetGUID();
                        break;
                    case GO_ARGENT_COLISEUM_FLOOR:
                        {
                            floorGUID = go->GetGUID();

                            if (anubarakSummoned)
                                go->SetDestructibleState(GO_DESTRUCTIBLE_DAMAGED);
                        }
                        break;
                    case GO_MAIN_GATE_DOOR:
                        mainGateDoorGUID = go->GetGUID();
                        break;
                    case GO_EAST_PORTCULLIS:
                        eastPortcullisGUID = go->GetGUID();
                        break;
                    case GO_WEB_DOOR:
                        webDoorGUID = go->GetGUID();
                        break;
                    case GO_TRIBUTE_CHEST_10H_25:
                    case GO_TRIBUTE_CHEST_10H_45:
                    case GO_TRIBUTE_CHEST_10H_50:
                    case GO_TRIBUTE_CHEST_10H_99:
                    case GO_TRIBUTE_CHEST_25H_25:
                    case GO_TRIBUTE_CHEST_25H_45:
                    case GO_TRIBUTE_CHEST_25H_50:
                    case GO_TRIBUTE_CHEST_25H_99:
                        tributeChestGUID = go->GetGUID();
                        break;
                }
            }

            void OnUnitDeath(Unit* unit) override
            {
                if (tributeToImmortalityEligible && unit->GetTypeId() == TYPEID_PLAYER && IsEncounterInProgress())
                {
                    tributeToImmortalityEligible = false;
                    SaveToDB();
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                EncounterState oldState = GetBossState(type);

                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (type <= BOSS_VALKIRIES && oldState != state)
                {
                    if (state == DONE)
                    {
                        DespawnCreature(barrettGUID);

                        if (TempSummon* barrett = instance->SummonCreature(BarrettRamseyEntry[type + 1], BarrettRamseySP))
                            barrettGUID = barrett->GetGUID();
                    }
                    else if (state == FAIL)
                    {
                        DespawnCreature(barrettGUID);

                        if (TempSummon* barrett = instance->SummonCreature(BarrettRamseyEntry[type], BarrettRamseySP))
                            barrettGUID = barrett->GetGUID();
                    }
                }

                switch (type)
                {
                    case BOSS_BEASTS:
                        {
                            switch (state)
                            {
                                case IN_PROGRESS:
                                    events.ScheduleEvent(EVENT_NORTHREND_BEASTS_BERSERK, 900000);
                                    break;
                                case FAIL:
                                case DONE:
                                    events.ScheduleEvent(EVENT_NORTHREND_BEASTS + 8, 5000);
                                default:
                                    northrendBeastsBerserk = false;
                                    events.CancelEvent(EVENT_NORTHREND_BEASTS_BERSERK);
                                    break;
                            }
                        }
                        break;
                    case BOSS_JARAXXUS:
                        {
                            if (state == DONE)
                                events.ScheduleEvent(EVENT_JARAXXUS + 11, 1000);
                        }
                        break;
                    case BOSS_CRUSADERS:
                        {
                            // Cleanup Jaraxxus
                            DespawnCreature(jaraxxusGUID);
                            DespawnCreature(fizzlebangGUID);

                            switch (state)
                            {
                                case IN_PROGRESS:
                                    resilienceWillFixItTimer = 0;
                                    break;
                                case DONE:
                                    {
                                        DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, SPELL_DEFEAT_FACTION_CHAMPIONS);

                                        if (resilienceWillFixItTimer > 0)
                                            DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, SPELL_CHAMPIONS_KILLED_IN_MINUTE);

                                        DoRespawnGameObject(crusadersCacheGUID, 7 * DAY);

                                        if (GameObject* cache = instance->GetGameObject(crusadersCacheGUID))
                                            cache->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                        events.ScheduleEvent(EVENT_CHAMPIONS_END, 1000);
                                    }
                                    break;
                                default:
                                    break;
                            }
                        }
                        break;
                    case BOSS_VALKIRIES:
                        {
                            // Cleanup chest
                            DespawnGO(crusadersCacheGUID);

                            if (state == FAIL)
                            {
                                DespawnCreature(darkbaneGUID);
                                DespawnCreature(lightbaneGUID);
                            }
                        }
                        break;
                    case BOSS_ANUBARAK:
                        {
                            if (state == DONE)
                            {
                                uint32 tributeChest = 0;

                                if (instance->GetSpawnMode() == RAID_DIFFICULTY_10MAN_HEROIC)
                                {
                                    if (trialCounter >= 50)
                                        tributeChest = GO_TRIBUTE_CHEST_10H_99;
                                    else
                                    {
                                        if (trialCounter >= 45)
                                            tributeChest = GO_TRIBUTE_CHEST_10H_50;
                                        else
                                        {
                                            if (trialCounter >= 25)
                                                tributeChest = GO_TRIBUTE_CHEST_10H_45;
                                            else
                                                tributeChest = GO_TRIBUTE_CHEST_10H_25;
                                        }
                                    }
                                }
                                else if (instance->GetSpawnMode() == RAID_DIFFICULTY_25MAN_HEROIC)
                                {
                                    if (trialCounter >= 50)
                                        tributeChest = GO_TRIBUTE_CHEST_25H_99;
                                    else
                                    {
                                        if (trialCounter >= 45)
                                            tributeChest = GO_TRIBUTE_CHEST_25H_50;
                                        else
                                        {
                                            if (trialCounter >= 25)
                                                tributeChest = GO_TRIBUTE_CHEST_25H_45;
                                            else
                                                tributeChest = GO_TRIBUTE_CHEST_25H_25;
                                        }
                                    }
                                }

                                if (tributeChest)
                                    instance->SummonGameObject(tributeChest, TributeChestSP, WEEK);

                                events.ScheduleEvent(EVENT_ANUBARAK_OUTRO + 0 , 1000);
                            }
                        }
                        break;
                }

                if (IsEncounterInProgress())
                {
                    if (GameObject* go = instance->GetGameObject(eastPortcullisGUID))
                        go->SetGoState(GO_STATE_READY);

                    if (GameObject* go = instance->GetGameObject(webDoorGUID))
                        go->SetGoState(GO_STATE_READY);

                    if (tributeToDedicatedInsanityEligible)
                    {
                        auto const &players = instance->GetPlayers();

                        for (auto itr = players.begin(); itr != players.end(); ++itr)
                        {
                            if (Player* plr = itr->GetSource())
                            {
                                if (!plr->IsGameMaster() && plr->IsInCombat())
                                {
                                    for (uint8 i = EQUIPMENT_SLOT_START; i < EQUIPMENT_SLOT_END; ++i)
                                    {
                                        if (Item* item = plr->GetItemByPos(INVENTORY_SLOT_BAG_0, i))
                                        {
                                            if (!IsValidDedicatedInsanityItem(item->GetTemplate()))
                                            {
                                                tributeToDedicatedInsanityEligible = false;
                                                SaveToDB();
                                                return true;
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        events.RescheduleEvent(EVENT_CHECK_DEDICATED_INSANITY_CRITERIA, 1000);
                    }
                }
                else
                {
                    if (GameObject* go = instance->GetGameObject(eastPortcullisGUID))
                        go->SetGoState(GO_STATE_ACTIVE_ALTERNATIVE);

                    if (GameObject* go = instance->GetGameObject(webDoorGUID))
                        go->SetGoState(GO_STATE_ACTIVE_ALTERNATIVE);

                    events.CancelEvent(EVENT_CHECK_DEDICATED_INSANITY_CRITERIA);
                }

                if (type < MAX_ENCOUNTERS)
                {
                    if (state == FAIL)
                    {
                        if (instance->IsHeroic())
                        {
                            if (tributeToDedicatedInsanityEligible)
                                tributeToDedicatedInsanityEligible = false;

                            --trialCounter;

                            // if theres no more attemps allowed
                            if (!trialCounter)
                            {
                                DespawnCreature(barrettGUID);
                                DespawnCreature(anubarakGUID);
                            }

                            instance->SetAreaOrZoneWorldState(ZONE_COLISEUM, UPDATE_STATE_UI_COUNT, trialCounter);
                        }
                    }

                    SaveToDB();
                }

                return true;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_COUNTER:
                        trialCounter = data;
                        SaveToDB();
                        break;
                    case TYPE_NORTHREND_BEASTS:
                        {
                            northrendBeasts = data;

                            switch (data)
                            {
                                case GORMOK_DONE:
                                    SetData(TYPE_NORTHREND_BEASTS, IN_PROGRESS);
                                    events.ScheduleEvent(EVENT_NORTHREND_BEASTS + 6, 5000);
                                    break;
                                case SNAKES_IN_PROGRESS:
                                    notOneButTwoJormungarsTimer = 0;
                                    break;
                                case SNAKES_SPECIAL:
                                    notOneButTwoJormungarsTimer = 10000;
                                    break;
                                case SNAKES_DONE:
                                    {
                                        if (notOneButTwoJormungarsTimer > 0)
                                            DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, SPELL_WORMS_KILLED_IN_10_SECONDS);

                                        SetData(TYPE_NORTHREND_BEASTS, IN_PROGRESS);
                                        events.ScheduleEvent(EVENT_NORTHREND_BEASTS + 7, 5000);
                                    }
                                    break;
                                case ICEHOWL_DONE:
                                    SetData(TYPE_NORTHREND_BEASTS, DONE);
                                    break;
                                case FAIL:
                                    SetBossState(BOSS_BEASTS, FAIL);
                                    break;
                            }
                        }
                        break;
                    //Achievements
                    case DATA_SNOBOLD_COUNT:
                        {
                            if (data == INCREASE)
                                ++snoboldCount;
                            else if (data == DECREASE)
                                --snoboldCount;
                        }
                        break;
                    case DATA_MISTRESS_OF_PAIN_COUNT:
                        {
                            if (data == INCREASE)
                                ++mistressOfPainCount;
                            else if (data == DECREASE)
                                --mistressOfPainCount;
                        }
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case NPC_TIRION:
                        return tirionGUID;
                    case NPC_TIRION_FORDRING:
                        return tirionFordringGUID;
                    case NPC_FIZZLEBANG:
                        return fizzlebangGUID;
                    case NPC_GARROSH:
                        return garroshGUID;
                    case NPC_VARIAN:
                        return varianGUID;
                    case NPC_GORMOK:
                        return gormokGUID;
                    case NPC_ACIDMAW:
                        return acidmawGUID;
                    case NPC_DREADSCALE:
                        return dreadscaleGUID;
                    case NPC_ICEHOWL:
                        return icehowlGUID;
                    case NPC_JARAXXUS:
                        return jaraxxusGUID;
                    case NPC_CHAMPIONS_CONTROLLER:
                        return championsControllerGUID;
                    case NPC_DARKBANE:
                        return darkbaneGUID;
                    case NPC_LIGHTBANE:
                        return lightbaneGUID;
                    case NPC_ANUBARAK:
                        return anubarakGUID;
                    case GO_ARGENT_COLISEUM_FLOOR:
                        return floorGUID;
                    case GO_MAIN_GATE_DOOR:
                        return mainGateDoorGUID;
                    case GO_EAST_PORTCULLIS:
                        return eastPortcullisGUID;
                    case GO_WEB_DOOR:
                        return webDoorGUID;
                }

                return ObjectGuid::Empty;
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case TYPE_COUNTER:
                        return trialCounter;
                    case TYPE_NORTHREND_BEASTS:
                        return northrendBeasts;
                }

                return 0;
            }

            void WriteSaveDataMore(std::ostringstream& data) override
            {
                data << trialCounter << ' ' << uint32(anubarakSummoned) << ' ' << uint32(tributeToImmortalityEligible) << ' ' << uint32(tributeToDedicatedInsanityEligible);
            }

            void ReadSaveDataMore(std::istringstream& data) override
            {
                data >> trialCounter >> anubarakSummoned >> tributeToImmortalityEligible >> tributeToDedicatedInsanityEligible;
            }
        };
};

void AddSC_instance_trial_of_the_crusader()
{
    new instance_trial_of_the_crusader();
}
