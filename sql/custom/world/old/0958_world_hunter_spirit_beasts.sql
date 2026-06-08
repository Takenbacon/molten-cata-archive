-- [SQL] [Gackt's report] [9762] Hunter - Beast Mastery spirit beasts and rare pets Skoll, Arcturis, Ghostcrawler, Ban'thalos, Karoma, Sambas, Jadefang, Ever-Core the Punisher, Terrorpene, Ankha, The Evalcharr and Magria will now be present with rare spawns
-- [SQL] Hunter - Rare pet Madexx can now be tamed
-- [SQL] Hunter - Rare pet Olm the Wise can now be tamed
-- [SQL] Npcs - Rare creature Thartuk the Exile is now attackable
SET @NPC_SKOLL := 35189;
SET @NPC_ARCTURIS := 38453;
SET @NPC_GHOSTCRAWLER := 50051;
SET @NPC_ANKHA := 54318;
SET @NPC_MAGRIA := 54319;
SET @NPC_BANTHALOS := 54320;
SET @NPC_KAROMA := 50138;
SET @NPC_SAMBAS := 50159;
SET @NPC_TERRORPENE := 50058;
SET @NPC_THE_EVALCHARR := 8660;
SET @NPC_JADEFANG := 49822;
SET @NPC_EVER_CORE_THE_PUNISHER := 18698;
SET @NPC_HELLGAZER := 39186;
SET @NPC_MADEXX := 51403;
SET @NPC_THE_RAZZA := 11497;
SET @NPC_OLM_THE_WISE := 14343;
SET @NPC_THARTUK_THE_EXILE := 50053;
SET @CGUID := 400001;
SET @POOL_1 := 30001;
SET @POOL_2 := 30002;
SET @POOL_3 := 30003;
SET @POOL_4 := 30004;
SET @POOL_5 := 30005;
SET @POOL_6 := 30006;
UPDATE `creature_template` SET `faction_A` = 14, `faction_H` = 14, `mindmg` = 436, `maxdmg` = 654, `attackpower` = 163, `dmg_multiplier` = 35, `baseattacktime` = 2000, `unit_flags` = 32832, `dynamicflags` = 4, `type_flags` = 0, `WDBVerified` = 15595 WHERE `entry` = @NPC_THARTUK_THE_EXILE;
UPDATE `creature_template` SET `faction_A` = 189, `faction_H` = 189, `unit_flags` = 32840 WHERE `entry` = @NPC_OLM_THE_WISE;
UPDATE `creature_template` SET `unit_flags` = 72, `AIName` = "SmartAI" WHERE `entry` = @NPC_THE_RAZZA;
UPDATE `creature_template` SET `faction_A` = 14, `faction_H` = 14, `speed_walk` = 1.11111, `mindmg` = 9, `maxdmg` = 103, `attackpower` = 26, `dmg_multiplier` = 5, `baseattacktime` = 2000, `unit_flags` = 64, `type_flags` = 0, `family` = 0, `WDBVerified` = 15595 WHERE `entry` = @NPC_HELLGAZER;
UPDATE `creature_template` SET `faction_A` = 16, `faction_H` = 16, `mindmg` = 484, `maxdmg` = 726, `attackpower` = 181, `dmg_multiplier` = 35, `baseattacktime` = 2000, `WDBVerified` = 15595 WHERE `entry` = @NPC_MADEXX;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `faction_A` = 2200, `faction_H` = 2200, `speed_run` = 2, `rank` = 4, `mindmg` = 417, `maxdmg` = 627, `attackpower` = 157, `dmg_multiplier` = 42, `baseattacktime` = 1818, `unit_flags` = 32840, `family` = 46, `type` = 1, `WDBVerified` = 15595 WHERE `entry` = @NPC_ANKHA;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `faction_A` = 2200, `faction_H` = 2200, `speed_run` = 2, `rank` = 4, `mindmg` = 500, `maxdmg` = 750, `attackpower` = 187, `dmg_multiplier` = 35, `baseattacktime` = 2000, `unit_flags` = 32832, `family` = 46, `type` = 1, `WDBVerified` = 15595 WHERE `entry` = @NPC_MAGRIA;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `faction_A` = 2156, `faction_H` = 2156, `rank` = 4, `mindmg` = 454, `maxdmg` = 682, `attackpower` = 170, `dmg_multiplier` = 38.5, `baseattacktime` = 1672, `unit_flags` = 32848, `family` = 46, `type` = 1, `WDBVerified` = 15595 WHERE `entry` = @NPC_BANTHALOS;
UPDATE `creature_template` SET `mindmg` = 500, `maxdmg` = 750, `attackpower` = 187, `dmg_multiplier` = 35, `WDBVerified` = 15595 WHERE `entry` = @NPC_GHOSTCRAWLER;
UPDATE `creature_template` SET `faction_A` = 14, `faction_H` = 14, `mindmg` = 500, `maxdmg` = 750, `attackpower` = 187, `dmg_multiplier` = 35, `WDBVerified` = 15595 WHERE `entry` IN (@NPC_KAROMA, @NPC_SAMBAS);
UPDATE `creature_template` SET `mindmg` = 436, `maxdmg` = 654, `attackpower` = 163, `dmg_multiplier` = 35, `WDBVerified` = 15595 WHERE `entry` = @NPC_TERRORPENE;
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` IN (@NPC_THE_EVALCHARR, @NPC_EVER_CORE_THE_PUNISHER, @NPC_ARCTURIS);
UPDATE `creature_template` SET `mindmg` = 500, `maxdmg` = 750, `attackpower` = 187, `dmg_multiplier` = 35, `WDBVerified` = 15595 WHERE `entry` = @NPC_JADEFANG;
DELETE FROM `creature` WHERE `id` IN (@NPC_SKOLL, @NPC_ARCTURIS, @NPC_GHOSTCRAWLER, @NPC_ANKHA, @NPC_MAGRIA, @NPC_BANTHALOS, @NPC_KAROMA, @NPC_TERRORPENE, @NPC_THE_EVALCHARR, @NPC_EVER_CORE_THE_PUNISHER, @NPC_HELLGAZER, @NPC_THE_RAZZA);
REPLACE INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+0, @NPC_ARCTURIS, 571, 1, 65535, 0, 1, 3440.69, -4653.63, 235.185, 1.55268, 64800, 5, 0, 15423, 0, 1, 0, 0, 0),
(@CGUID+1, @NPC_ARCTURIS, 571, 1, 65535, 0, 1, 3531.9, -2675.17, 103.09, 5.11054, 64800, 5, 0, 15423, 0, 1, 0, 0, 0),
(@CGUID+2, @NPC_ARCTURIS, 571, 1, 65535, 0, 1, 3472.74, -2638.3, 87.246, 2.66795, 64800, 5, 0, 15423, 0, 1, 0, 0, 0),
(@CGUID+3, 27230, 571, 1, 1, 0, 1, 3434.1, -4676.23, 237.099, 3.60349, 64800, 5, 0, 10635, 0, 1, 0, 0, 0),
(@CGUID+4, @NPC_SKOLL, 571, 1, 1, 0, 1, 7153.92, -1446.18, 924.292, 4.10583, 64800, 20, 0, 18900, 0, 1, 0, 0, 0),
(@CGUID+5, @NPC_SKOLL, 571, 1, 1, 0, 1, 7124.52, -300.483, 783.226, 2.93167, 64800, 20, 0, 18900, 0, 1, 0, 0, 0),
(@CGUID+6, @NPC_SKOLL, 571, 1, 1, 0, 1, 7803.8, -165.557, 879.893, 1.49831, 64800, 20, 0, 18900, 0, 1, 0, 0, 0),
(@CGUID+7, 29369, 571, 1, 1, 0, 1, 7825.87, -132.721, 883.25, 0.260602, 64800, 0, 0, 11770, 0, 0, 0, 0, 0),
(@CGUID+8, @NPC_ANKHA, 1, 1, 65535, 0, 1, 4739.02, -2309.93, 1188.01, 4.11908, 64800, 3, 0, 232470, 0, 1, 0, 0, 0),
(@CGUID+9, @NPC_BANTHALOS, 1, 1, 1, 0, 1, 4407.39, -2052.17, 1319.04, 1.11615, 64800, 0, 0, 387450, 0, 2, 0, 0, 0),
(@CGUID+10, @NPC_MAGRIA, 1, 1, 65535, 0, 1, 4631.47, -2683.83, 1143.29, 3.04165, 64800, 0, 0, 232470, 0, 0, 0, 0, 0),
(@CGUID+11, 50057, 1, 1, 1, 0, 1, 4478.44, -2826.54, 1091.81, 1.99378, 64800, 0, 0, 92968, 8162, 2, 0, 0, 0),
(@CGUID+12, @NPC_TERRORPENE, 1, 1, 1, 0, 1, 4061.91, -3276.16, 956.033, 5.13661, 64800, 5, 0, 111561, 0, 1, 0, 0, 0),
(@CGUID+13, 50053, 1, 1, 1, 0, 1, 5338.79, -3164.09, 1603.52, 1.97941, 64800, 0, 0, 74374, 0, 2, 0, 0, 0),
(@CGUID+14, 50056, 1, 1, 1, 0, 1, 3901.42, -2453.93, 1060.38, 6.22298, 64800, 0, 0, 25000000, 0, 0, 0, 0, 0),
(@CGUID+15, 50009, 0, 1, 1, 0, 1, -5684.43, 5371.77, -487.693, 6.22778, 64800, 0, 0, 30000000, 0, 2, 0, 0, 0),
(@CGUID+16, @NPC_GHOSTCRAWLER, 0, 1, 1, 0, 1, -7008.09, 7062.77, -873.427, 2.58051, 64800, 0, 0, 1549800, 0, 0, 0, 0, 0),
(@CGUID+17, @NPC_GHOSTCRAWLER, 0, 1, 1, 0, 1, -6991.62, 7112.2, -875.948, 4.24555, 64800, 0, 0, 1549800, 0, 0, 0, 0, 0),
(@CGUID+18, @NPC_GHOSTCRAWLER, 0, 1, 1, 0, 1, -7272.99, 7606.19, -927.404, 0.986148, 64800, 0, 0, 1549800, 0, 0, 0, 0, 0),
(@CGUID+19, 50050, 0, 1, 1, 0, 1, -5705.71, 6342.35, -1042.76, 5.79333, 64800, 0, 0, 67018, 8338, 0, 0, 0, 0),
(@CGUID+20, 50052, 0, 1, 1, 0, 1, -7034.32, 3945.98, -462.684, 0.675664, 64800, 0, 0, 55780, 0, 0, 0, 0, 0),
(@CGUID+21, 51071, 0, 1, 1, 4693, 1, -7134.51, 4003.57, 16.438, 1.98968, 64800, 0, 0, 55780, 100, 0, 0, 0, 0),
(@CGUID+22, 51079, 0, 1, 1, 0, 1, -6946.09, 4104.47, 10.8003, 4.97419, 64800, 0, 0, 55780, 0, 0, 0, 0, 0),
(@CGUID+23, 49913, 0, 1, 1, 0, 1, -5567.61, 3480.64, -39.3783, 6.01712, 64800, 0, 0, 74374, 0, 0, 0, 0, 0),
(@CGUID+24, 50005, 0, 1, 1, 0, 1, -6965.79, 6526.27, -931.463, 1.32594, 64800, 0, 0, 55790, 0, 0, 0, 0, 0),
(@CGUID+25, @NPC_KAROMA, 0, 1, 1, 0, 1, -3624.5, -5587.19, 30.6935, 1.84004, 64800, 0, 0, 116235, 0, 0, 0, 0, 0),
(@CGUID+26, @NPC_THE_EVALCHARR, 1, 1, 1, 0, 1, 3471.88, -4415.35, 131.996, 4.74963, 64800, 8, 0, 674, 0, 1, 0, 0, 0),
(@CGUID+27, @NPC_THE_EVALCHARR, 1, 1, 1, 0, 1, 3527.01, -4122.61, 106.783, 2.18153, 64800, 8, 0, 674, 0, 1, 0, 0, 0),
(@CGUID+28, @NPC_EVER_CORE_THE_PUNISHER, 530, 1, 0, 0, 1, 3014.36, 4025.81, 144.105, 2.90805, 64800, 5, 0, 10466, 5982, 1, 0, 0, 0),
(@CGUID+29, @NPC_EVER_CORE_THE_PUNISHER, 530, 1, 0, 0, 1, 3835.65, 3835.2, 103.641, 5.80224, 64800, 5, 0, 10466, 5982, 1, 0, 0, 0),
(@CGUID+30, @NPC_EVER_CORE_THE_PUNISHER, 530, 1, 0, 0, 1, 4824.65, 2738.08, 88.9073, 0.75999, 64800, 5, 0, 10466, 5982, 1, 0, 0, 0),
(@CGUID+31, @NPC_EVER_CORE_THE_PUNISHER, 530, 1, 0, 0, 1, 4113.73, 1677.64, 130.749, 0.237701, 64800, 5, 0, 10466, 5982, 1, 0, 0, 0),
(@CGUID+32, @NPC_HELLGAZER, 1, 1, 1, 0, 1, -7746.59, -3011.1, 40.6232, 2.04204, 64800, 8, 0, 2878, 0, 1, 0, 0, 0),
(@CGUID+33, @NPC_THE_RAZZA, 1, 1, 65535, 0, 1, -3731.22, 1061.32, 132.345, 1.7815, 64800, 0, 0, 2452, 1283, 0, 0, 0, 0);
DELETE FROM `pool_creature` WHERE `pool_entry` IN (@POOL_1, @POOL_2, @POOL_3, @POOL_4, @POOL_5, @POOL_6, 105, 204);
INSERT INTO `pool_creature` (`guid`, `pool_entry`, `chance`, `description`) VALUES
(@CGUID+0, @POOL_1, 0, "38453 Arcturis"),
(@CGUID+1, @POOL_1, 0, "38453 Arcturis"),
(@CGUID+2, @POOL_1, 0, "38453 Arcturis"),
(@CGUID+3, @POOL_1, 85, "common spawn instead of 38453 Arcturis"),
(@CGUID+4, @POOL_2, 0, "35189 Skoll"),
(@CGUID+5, @POOL_2, 0, "35189 Skoll"),
(@CGUID+6, @POOL_2, 0, "35189 Skoll"),
(@CGUID+7, @POOL_2, 85, "common spawn instead of 35189 Skoll"),
(@CGUID+8, @POOL_3, 0, "Mount Hyjal Rare4"),
(@CGUID+9, @POOL_3, 0, "Mount Hyjal Rare4"),
(@CGUID+10, @POOL_3, 0, "Mount Hyjal Rare4"),
(@CGUID+11, @POOL_3, 0, "Mount Hyjal Rare4"),
(@CGUID+12, @POOL_3, 0, "Mount Hyjal Rare4"),
(@CGUID+13, @POOL_3, 0, "Mount Hyjal Rare4"),
(@CGUID+14, @POOL_3, 0, "Mount Hyjal Rare2"),
(@CGUID+15, @POOL_4, 0, "Vashj'ir Rare2"),
(@CGUID+16, @POOL_4, 0, "Vashj'ir Rare4"),
(@CGUID+17, @POOL_4, 0, "Vashj'ir Rare4"),
(@CGUID+18, @POOL_4, 0, "Vashj'ir Rare4"),
(@CGUID+19, @POOL_4, 0, "Vashj'ir Rare4"),
(@CGUID+20, @POOL_4, 0, "Vashj'ir Rare4"),
(@CGUID+21, @POOL_4, 0, "Vashj'ir Rare4"),
(@CGUID+22, @POOL_4, 0, "Vashj'ir Rare4"),
(@CGUID+23, @POOL_4, 0, "Vashj'ir Rare4"),
(@CGUID+24, @POOL_4, 0, "Vashj'ir Rare4"),
(@CGUID+26, @POOL_5, 0, 'The Evalcharr'),
(@CGUID+27, @POOL_5, 0, 'The Evalcharr'),
(@CGUID+28, @POOL_6, 0, "38453 Ever-Core the Punisher"),
(@CGUID+29, @POOL_6, 0, "38453 Ever-Core the Punisher"),
(@CGUID+30, @POOL_6, 0, "38453 Ever-Core the Punisher"),
(@CGUID+31, @POOL_6, 0, "38453 Ever-Core the Punisher");
DELETE FROM `pool_template` WHERE `entry` IN (@POOL_1, @POOL_2, @POOL_3, @POOL_4, @POOL_5, @POOL_6, 105, 204);
INSERT INTO `pool_template` (`entry`, `max_limit`, `description`) VALUES
(@POOL_1, 1, "Arcturis"),
(@POOL_2, 1, "Skoll"),
(@POOL_3, 1, "Mount Hyjal Rare4"),
(@POOL_4, 1, "Vashj'ir Rare4"),
(@POOL_5, 1, "The Evalcharr"),
(@POOL_6, 1, "Ever-Core the Punisher");
DELETE FROM `waypoint_data` WHERE `id` IN (@CGUID+9, @CGUID+11, @CGUID+13, @CGUID+15);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_flag`, `action`, `action_chance`, `wpguid`) VALUES
(@CGUID+9, 1, 4557.87, -2744.12, 1198.14, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 2, 4508.36, -2872.61, 1152.78, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 3, 4531.68, -2916.2, 1090.5, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 4, 4577.66, -2946.31, 1082.54, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 5, 4649.42, -2979.08, 1084.96, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 6, 4703.94, -3045.47, 1087.33, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 7, 4717, -3095.9, 1082.36, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 8, 4698.29, -3180.39, 1067.92, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 9, 4692.29, -3255.21, 1064.25, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 10, 4678.75, -3340.71, 1051.63, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 11, 4624.02, -3401.71, 1040.51, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 12, 4553.87, -3471.53, 1024.9, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 13, 4534.27, -3529.21, 1006.54, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 14, 4536.89, -3588.41, 998.776, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 15, 4592.42, -3628.83, 981.648, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 16, 4622.5, -3659.12, 973.341, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 17, 4646.81, -3719.39, 969.692, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 18, 4642.46, -3804.07, 959.381, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 19, 4615.21, -3855.86, 975.701, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 20, 4617.13, -3875.92, 991.73, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 21, 4665.25, -3883.02, 1009.77, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 22, 4695.25, -3725.72, 1006.85, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 23, 4689.43, -3681.23, 998.383, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 24, 4602.04, -3626.11, 981.735, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 25, 4537.42, -3526.9, 1032.38, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 26, 4557.41, -3432.21, 1028.1, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 27, 4570.81, -3366.28, 1021.55, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 28, 4576.59, -3312.51, 1021.55, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 29, 4562.29, -3207.26, 1052.7, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 30, 4611.52, -3085.61, 1052.7, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 31, 4579.81, -3048.7, 1108.2, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 32, 4515.78, -2911.43, 1082.43, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 33, 4479.07, -2827.99, 1091.58, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 34, 4453.01, -2765.85, 1105.68, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 35, 4509.8, -2724.82, 1140.31, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 36, 4557.87, -2744.12, 1198.14, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 37, 4508.36, -2872.61, 1152.78, 0, 0, 0, 0, 100, 0),
(@CGUID+9, 38, 4531.68, -2916.2, 1090.5, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 1, 5346.56, -3182.87, 1608.61, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 2, 5346.22, -3181.93, 1608.61, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 3, 5345.37, -3179.56, 1608.14, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 4, 5344.77, -3177.89, 1607.64, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 5, 5343.57, -3175.14, 1607.01, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 6, 5342.38, -3172.39, 1606.14, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 7, 5341.59, -3170.55, 1605.51, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 8, 5340.79, -3168.72, 1604.89, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 9, 5339.6, -3165.96, 1604.28, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 10, 5338.81, -3164.13, 1603.53, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 11, 5338.01, -3162.29, 1602.78, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 12, 5336.82, -3159.53, 1602.03, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 13, 5336.02, -3157.7, 1601.41, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 14, 5335.72, -3157, 1601.16, 0, 0, 0, 0, 100, 0),
(@CGUID+11, 15, 5335.72, -3157, 1601.16, 0, 0, 0, 0, 100, 0),
(@CGUID+13, 1, 4413.67, -2042.44, 1319.04, 0, 0, 0, 0, 100, 0),
(@CGUID+13, 2, 4447.92, -2025.37, 1319.04, 0, 0, 0, 0, 100, 0),
(@CGUID+13, 3, 4484.21, -2037.51, 1319.04, 0, 0, 0, 0, 100, 0),
(@CGUID+13, 4, 4501.29, -2071.76, 1319.04, 0, 0, 0, 0, 100, 0),
(@CGUID+13, 5, 4489.14, -2108.05, 1319.04, 0, 0, 0, 0, 100, 0),
(@CGUID+13, 6, 4454.89, -2125.13, 1319.04, 0, 0, 0, 0, 100, 0),
(@CGUID+13, 7, 4418.6, -2112.98, 1319.04, 0, 0, 0, 0, 100, 0),
(@CGUID+13, 8, 4401.53, -2078.74, 1319.04, 0, 0, 0, 0, 100, 0),
(@CGUID+13, 9, 4413.67, -2042.44, 1319.04, 0, 0, 0, 0, 100, 0),
(@CGUID+13, 10, 4447.92, -2025.37, 1319.04, 0, 0, 0, 0, 100, 0),
(@CGUID+13, 11, 4484.21, -2037.51, 1319.04, 0, 0, 0, 0, 100, 0),
(@CGUID+15, 1, -5695.9, 5372.12, -487.693, 0, 0, 0, 0, 100, 0),
(@CGUID+15, 2, -5694.9, 5372.12, -487.693, 0, 0, 0, 0, 100, 0),
(@CGUID+15, 3, -5394.9, 5372.12, -487.693, 0, 0, 0, 0, 100, 0),
(@CGUID+15, 4, -5482.76, 5584.25, -487.693, 0, 0, 0, 0, 100, 0),
(@CGUID+15, 5, -5694.9, 5672.12, -487.693, 0, 0, 0, 0, 100, 0),
(@CGUID+15, 6, -5907.03, 5584.25, -487.693, 0, 0, 0, 0, 100, 0),
(@CGUID+15, 7, -5994.9, 5372.12, -487.693, 0, 0, 0, 0, 100, 0),
(@CGUID+15, 8, -5907.03, 5159.99, -487.693, 0, 0, 0, 0, 100, 0),
(@CGUID+15, 9, -5694.9, 5072.12, -487.693, 0, 0, 0, 0, 100, 0),
(@CGUID+15, 10, -5482.76, 5159.99, -487.693, 0, 0, 0, 0, 100, 0),
(@CGUID+15, 11, -5394.9, 5372.12, -487.693, 0, 0, 0, 0, 100, 0),
(@CGUID+15, 12, -5482.76, 5584.25, -487.693, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_path` WHERE `guid` IN (@CGUID+9, @CGUID+11, @CGUID+13, @CGUID+15);
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@CGUID+9, @CGUID+9),
(@CGUID+11, @CGUID+11),
(@CGUID+13, @CGUID+13),
(@CGUID+15, @CGUID+15);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_THE_EVALCHARR, @NPC_EVER_CORE_THE_PUNISHER, @NPC_THE_RAZZA, @NPC_ARCTURIS);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_THE_EVALCHARR, @NPC_EVER_CORE_THE_PUNISHER, @NPC_THE_RAZZA, @NPC_ARCTURIS) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_THE_EVALCHARR, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 12000, 20000, 11, 15797, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Evalcharr - IC - Cast Lightning Breath"),
(@NPC_EVER_CORE_THE_PUNISHER, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ever-Core the Punisher - On Aggro - Say Line 0 (No Repeat)"),
(@NPC_EVER_CORE_THE_PUNISHER, 0, 1, 0, 0, 0, 100, 0, 4000, 8000, 18000, 22000, 11, 35892, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ever-Core the Punisher - In Combat - Cast 'Suppression' (No Repeat)"),
(@NPC_EVER_CORE_THE_PUNISHER, 0, 2, 0, 9, 0, 100, 0, 0, 8, 19000, 23000, 11, 33860, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ever-Core the Punisher - Within 0-8 Range - Cast 'Arcane Explosion' (No Repeat)"),
(@NPC_THE_RAZZA, 0, 0, 0, 0, 0, 100, 0, 2000, 3000, 9000, 12000, 11, 21067, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Razza - IC - Cast Poison Bolt"),
(@NPC_THE_RAZZA, 0, 1, 0, 0, 0, 100, 0, 6000, 9000, 17000, 22000, 11, 12058, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Razza - IC - Cast Chain Lightning"),
(@NPC_THE_RAZZA, 0, 2, 3, 2, 0, 100, 1, 0, 30, 0, 0, 11, 8599, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Razza - IC - Cast Enrage at 30% HP"),
(@NPC_THE_RAZZA, 0, 3, 0, 61, 0, 100, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Razza - IC - Say Text at 30% HP"),
(@NPC_ARCTURIS, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 11, 61184, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Arcturis - On Aggro - Cast Pounce");
DELETE FROM `creature_text` WHERE `entry` = @NPC_THE_RAZZA;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_THE_RAZZA, 0, 0, "%s becomes enraged!", 16, 0, 100, 0, 0, 0, "The Razza");
-- [SQL] Hunter - Crystalline Tear of Loyalty will now be lootable by all rare pets
DELETE FROM `creature_loot_template` WHERE `item` = 68055;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(50058, 68055, 100, 1, 0, 1, 1),
(50138, 68055, 100, 1, 0, 1, 1),
(50154, 68055, 100, 1, 0, 1, 1),
(50159, 68055, 100, 1, 0, 1, 1),
(51401, 68055, 100, 1, 0, 1, 1),
(51402, 68055, 100, 1, 0, 1, 1),
(51403, 68055, 100, 1, 0, 1, 1),
(51404, 68055, 100, 1, 0, 1, 1),
(50815, 68055, 100, 1, 0, 1, 1),
(50959, 68055, 100, 1, 0, 1, 1),
(54318, 68055, 100, 1, 0, 1, 1),
(54319, 68055, 100, 1, 0, 1, 1),
(54320, 68055, 100, 1, 0, 1, 1),
(54321, 68055, 100, 1, 0, 1, 1),
(54322, 68055, 100, 1, 0, 1, 1),
(54324, 68055, 100, 1, 0, 1, 1),
(54338, 68055, 100, 1, 0, 1, 1);
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` IN (50058, 50138, 50154, 50159, 50815, 50959, 51401, 51402, 51403, 51404, 54318, 54319, 54320, 54321, 54322, 54324, 54338);
DELETE FROM `creature_model_info` WHERE `modelid` = 31094;
INSERT INTO `creature_model_info` (`modelid`, `bounding_radius`, `combat_reach`, `gender`, `modelid_other_gender`) VALUES
(31094, 0.6721, 1.65, 2, 0);