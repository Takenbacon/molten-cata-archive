/*---------------------------------------------------------------------------------------------------------------*/
/*                                                 MOUNT HYJAL                                                   */
/*---------------------------------------------------------------------------------------------------------------*/
-- WZS
DELETE FROM `worldzonescript_template` WHERE `zoneId` = 616;
INSERT INTO `worldzonescript_template` (`ZoneId`, `ScriptName`, `comment`) VALUES
(616, "zone_mount_hyjal", "Mount Hyjal WorldZoneScript");

-- Phase Definitions
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 25 AND `SourceGroup` = 616;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`, `NegativeCondition`, `ErrorTextId`,`ScriptName`,`Comment`) VALUES
(25, 616, 1, 0, 8, 25372, 0, 0, 1, 0, '', "Hyjal Phase Definition");

DELETE FROM `phase_definitions` WHERE `ZoneId` = 616;
INSERT INTO `phase_definitions` (`zoneId`, `entry`, `phasemask`, `phaseId`, `terrainswapmap`, `worldMapAreaId`, `flags`, `comment`) VALUES
(616, 1, 0, 0, 719, 683, 0, "Mount Hyjal: Default Terrainswap");

-- Guards
UPDATE `creature_template` SET `spell1` = 18328, `spell2` = 19643, `spell3` = 15618, `spell4` = 0, `AIName` = '', `ScriptName` = "guard_generic" WHERE `entry` = 43427;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 43427 AND `source_type` = 0;

DELETE FROM `creature_aura` WHERE `guid` NOT IN (SELECT `guid` FROM `creature`);
DELETE FROM `creature_bytes` WHERE `guid` NOT IN (SELECT `guid` FROM `creature`);
DELETE FROM `creature_emote` WHERE `guid` NOT IN (SELECT `guid` FROM `creature`);
DELETE FROM `creature_path` WHERE `guid` NOT IN (SELECT `guid` FROM `creature`);
DELETE FROM `creature_terrainswap` WHERE `guid` NOT IN (SELECT `guid` FROM `creature`);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` < 0 AND -entryorguid NOT IN(SELECT `guid` FROM `creature`);

-- Warchief's Command / Hero's Call
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (12125, 12129);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 12125, 0, 0, 1, 9, 0, 27721, 0, 0, 0, 0, 0, '', "Only show gossip if player is on quest"),
(15, 12125, 0, 0, 2, 28, 0, 27721, 0, 0, 0, 0, 0, '', "Only show gossip if player is on quest"),
(15, 12129, 0, 0, 1, 9, 0, 27726, 0, 0, 0, 0, 0, '', "Only show gossip if player is on quest"),
(15, 12129, 0, 0, 2, 28, 0, 27726, 0, 0, 0, 0, 0, '', "Only show gossip if player is on quest");

/*---------------------------------------------------------------------------------------------------------------*/
/*                                                  Nordrassil                                                   */
/*---------------------------------------------------------------------------------------------------------------*/
-- Protect the World Tree
UPDATE `quest_template` SET `ExclusiveGroup` = -25460 WHERE `ID` IN (25460, 25370);
UPDATE `quest_template` SET `PrevQuestId` = 25460 WHERE `ID` = 25317;
/*---------------------------------------------------------------------------------------------------------------*/
/*                                                 Barrow Dens                                                   */
/*---------------------------------------------------------------------------------------------------------------*/
-- -- Fandral's Aura
DELETE FROM `creature_template_aura` WHERE `entry` = 40140;
INSERT INTO `creature_template_aura` VALUES
(40140, 74866);

-- -- Alysra spawns
UPDATE `creature_template` SET `unit_flags` = 32768, `InhabitType` = 4 WHERE `entry` IN (38917, 40178);

DELETE FROM `creature` WHERE `id` IN (38917, 40178);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@GUID + 1, 38917, 1, 616, 5625, 1, 1, 5658.77, -2986.45, 1569.273, 4.839, 360, 0, 0),
(@GUID + 2, 40178, 1, 616, 5032, 1, 32768, 5704.337, -3146.557, 1595.380, 4.798, 360, 0, 0);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (38917, 40178);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`)VALUES
(38917, 0, 50331648),
(40178, 0, 50331648);

UPDATE `creature_model_info` SET `BoundingRadius` = 10, `CombatReach` = 12 WHERE `DisplayID` = 29162;

-- -- Barrow Deeps Watchers
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = "SmartAI", `DamageModifier` = 0.4 WHERE `entry` = 38934;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 38934 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(38934, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 42, 0, 80, 0, 0, 0, 0, 1, 0, 0, 0, 0.0, 0.0, 0.0, 0.0,"Barrow Deeps Watcher - On Spawn - Set Invincibility"),
(38934, 0, 1, 0, 1, 0, 100, 0, 500, 500, 5000, 5000, 49, 0, 0, 0, 0, 0, 0, 25, 20, 0, 0, 0.0, 0.0, 0.0, 0.0,"Barrow Deeps Watcher - OOC - Look for Target");

DELETE FROM `creature_template_aura` WHERE `entry` = 38934;
INSERT INTO `creature_template_aura` VALUES
(38934, 70465);

DELETE FROM `creature` WHERE `id` = 38934;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@GUID + 1, 38934, 1, 616, 5032, 1, 1, 5709.154, -3192.519, 1595.497, 1.676, 360, 0, 0),
(@GUID + 2, 38934, 1, 616, 5032, 1, 1, 5716.323, -3241.561, 1582.566, 2.752, 360, 0, 0),
(@GUID + 3, 38934, 1, 616, 5032, 1, 1, 5685.091, -3246.074, 1582.899, 0.530, 360, 0, 0),
(@GUID + 4, 38934, 1, 616, 5032, 1, 1, 5672.635, -3278.140, 1582.149, 0.074, 360, 0, 0),
(@GUID + 5, 38934, 1, 616, 5032, 1, 1, 5654.428, -3279.719, 1568.073, 1.802, 360, 0, 0),
(@GUID + 6, 38934, 1, 616, 5032, 1, 1, 5646.612, -3283.826, 1568.073, 2.002, 360, 0, 0);

-- -- Twilight Assassins
DELETE FROM `creature` WHERE `id` = 38951;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@GUID + 1, 38951, 1, 616, 5032, 1, 1, 5708.580, -3186.050, 1596.620, 5.063, 120, 0, 0),
(@GUID + 2, 38951, 1, 616, 5032, 1, 1, 5711.230, -3241.560, 1582.530, 3.658, 120, 0, 0),
(@GUID + 3, 38951, 1, 616, 5032, 1, 1, 5692.350, -3241.890, 1582.810, 3.131, 120, 0, 0),
(@GUID + 4, 38951, 1, 616, 5032, 1, 1, 5677.420, -3278.820, 1582.020, 3.567, 120, 0, 0),
(@GUID + 5, 38951, 1, 616, 5032, 1, 1, 5664.980, -3250.430, 1581.660, 1.926, 120, 0, 0),
(@GUID + 6, 38951, 1, 616, 5032, 1, 1, 5650.510, -3248.220, 1567.560, 1.474, 120, 0, 0),
(@GUID + 7, 38951, 1, 616, 5032, 1, 1, 5614.780, -3270.600, 1568.040, 5.111, 120, 0, 0),
(@GUID + 8, 38951, 1, 616, 5032, 1, 1, 5614.780, -3270.600, 1568.040, 5.111, 120, 0, 0),
(@GUID + 9, 38951, 1, 616, 5032, 1, 1, 5637.646, -3284.836, 1568.072, 0.622, 120, 0, 0),
(@GUID + 10, 38951, 1, 616, 5032, 1, 1, 5638.179, -3280.060, 1568.072, 6.002, 120, 0, 0),
(@GUID + 11, 38951, 1, 616, 5032, 1, 1, 5657.270, -3275.229, 1565.637, 4.211, 120, 0, 0),
(@GUID + 12, 38951, 1, 616, 5032, 1, 1, 5654.254, -3272.039, 1566.222, 4.156, 120, 0, 0);

-- -- Nightmare Terror
UPDATE `creature` SET `phaseMask` = 32768 WHERE `id` = 40134;

-- -- Quest - Through the Dream (25325)
UPDATE `quest_template` SET `SpecialFlags` = 2 WHERE `Id` = 25325;

UPDATE `creature` SET `phaseMask` = 1 + 32768 WHERE `id` = 40139;

DELETE FROM `creature_template_aura` WHERE `entry` = 40180;
INSERT INTO `creature_template_aura` VALUES
(40180, 76236);

DELETE FROM `spell_area` WHERE `spell` = 75243 AND `quest_start` = 25325;
INSERT INTO `spell_area` VALUES
(75243, 5032, 25325, 25578, 0, 0, 2, 1, 74, 69);

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_captain_saynna_stormrunner" WHERE `entry` = 40139;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_barrow_dens_fandral" WHERE `entry` = 40180;
/*---------------------------------------------------------------------------------------------------------------*/
/*                                             THE VERDANT THICKET                                               */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `creature` WHERE `id` = 38913;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 38913, 1, 616, 5622, 1, 1, 0, 1, 5469.510, -2896.410, 1534.150, 3.072, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 2, 38913, 1, 616, 5622, 1, 1, 0, 1, 5475.580, -2912.000, 1535.030, 4.388, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 3, 38913, 1, 616, 5622, 1, 1, 0, 1, 5456.570, -2926.320, 1541.310, 3.418, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 4, 38913, 1, 616, 5622, 1, 1, 0, 1, 5449.150, -2936.220, 1547.340, 4.203, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 5, 38913, 1, 616, 5622, 1, 1, 0, 1, 5405.140, -2962.690, 1546.920, 3.575, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 6, 38913, 1, 616, 5622, 1, 1, 0, 1, 5386.380, -2987.440, 1551.810, 3.795, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 7, 38913, 1, 616, 5622, 1, 1, 0, 1, 5381.270, -3009.010, 1554.190, 5.366, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 8, 38913, 1, 616, 5622, 1, 1, 0, 1, 5395.740, -3015.050, 1557.220, 0.221, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 9, 38913, 1, 616, 5622, 1, 1, 0, 1, 5422.710, -2997.920, 1554.250, 0.245, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 10, 38913, 1, 616, 5622, 1, 1, 0, 1, 5369.440, -3027.780, 1560.700, 3.249, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 11, 38913, 1, 616, 5622, 1, 1, 0, 1, 5336.470, -3023.220, 1556.970, 3.304, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 12, 38913, 1, 616, 5622, 1, 1, 0, 1, 5419.109, -3008.675, 1555.455, 0.995, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 13, 38913, 1, 616, 5622, 1, 1, 0, 1, 5423.936, -2901.494, 1533.004, 2.378, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 14, 38913, 1, 616, 5622, 1, 1, 0, 1, 5415.322, -2895.796, 1531.997, 5.610, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 15, 38913, 1, 616, 5622, 1, 1, 0, 1, 5374.719, -2860.147, 1526.840, 0.250, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 16, 38913, 1, 616, 5622, 1, 1, 0, 1, 5388.099, -2861.557, 1527.390, 2.689, 60, 3, 0, 42, 0, 1, 0, 0, 0, 0, 1);

-- Flamebreaker
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (38896, 40065) AND `source_type` = 0;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_blazebound_elemental" where `entry` = 38896;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_unbound_flame_spirit" where `entry` = 40065;

DELETE FROM `spell_script_names` WHERE `spell_id` = 75206;
INSERT INTO `spell_script_names` VALUES
(75206, "spell_flamebreaker");

UPDATE `quest_template` SET `RequiredSourceItemId1` = 53107, `RequiredSourceItemCount1` = 1 WHERE `ID` = 25323;

-- The Flameseer's Staff
DELETE FROM `gameobject` WHERE `id` = 202846;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
-- (@GUID + 1, 202846, 1, 0, 0, 1, 1, 5578.700, -2902.470, 1526.900, 1.605, 0, 0, 0.719219, 0.694783, 180, 0, 1, 0),
-- (@GUID + 2, 202846, 1, 0, 0, 1, 1, 5612.130, -2935.830, 1542.230, 5.356, 0, 0, 0.44733, -0.894369, 180, 0, 1, 0),
-- (@GUID + 3, 202846, 1, 0, 0, 1, 1, 5519.100, -2907.550, 1525.080, 4.259, 0, 0, 0.847885, -0.53018, 180, 0, 1, 0),
-- (@GUID + 4, 202846, 1, 0, 0, 1, 1, 5483.940, -2902.810, 1532.000, 1.205, 0, 0, 0.566623, 0.823977, 180, 0, 1, 0),
-- (@GUID + 5, 202846, 1, 0, 0, 1, 1, 5468.920, -2810.370, 1517.620, 0.241, 0, 0, 0.120267, 0.992742, 180, 0, 1, 0),
-- (@GUID + 6, 202846, 1, 0, 0, 1, 1, 5470.930, -2792.780, 1518.010, 1.081, 0, 0, 0.514777, 0.857324, 180, 0, 1, 0),
-- (@GUID + 7, 202846, 1, 0, 0, 1, 1, 5450.410, -2778.870, 1516.560, 4.683, 0, 0, 0.717305, -0.696759, 180, 0, 1, 0),
-- (@GUID + 8, 202846, 1, 0, 0, 1, 1, 5460.260, -2765.100, 1516.560, 2.952, 0, 0, 0.995488, 0.0948879, 180, 0, 1, 0),
-- (@GUID + 9, 202846, 1, 0, 0, 1, 1, 5316.420, -2772.290, 1505.890, 1.492, 0, 0, 0.678802, 0.734321, 180, 0, 1, 0),
-- (@GUID + 10, 202846, 1, 0, 0, 1, 1, 5293.170, -2784.540, 1513.880, 3.938, 0, 0, 0.921761, -0.387759, 180, 0, 1, 0),
-- (@GUID + 11, 202846, 1, 0, 0, 1, 1, 5301.450, -2864.060, 1526.170, 4.586, 0, 0, 0.750369, -0.661019, 180, 0, 1, 0),
-- (@GUID + 12, 202846, 1, 0, 0, 1, 1, 5221.380, -2766.010, 1531.110, 2.527, 0, 0, 0.953218, 0.302285, 180, 0, 1, 0),
-- (@GUID + 13, 202846, 1, 0, 0, 1, 1, 5247.510, -2739.960, 1515.330, 0.959, 0, 0, 0.461324, 0.887232, 180, 0, 1, 0),
-- (@GUID + 14, 202846, 1, 0, 0, 1, 1, 5257.280, -2693.280, 1504.730, 1.765, 0, 0, 0.772264, 0.635302, 180, 0, 1, 0),
-- (@GUID + 15, 202846, 1, 0, 0, 1, 1, 5276.370, -2726.170, 1504.600, 5.320, 0, 0, 0.46341, -0.886144, 180, 0, 1, 0),
-- (@GUID + 16, 202846, 1, 0, 0, 1, 1, 5322.620, -2903.090, 1536.020, 4.973, 0, 0, 0.609176, -0.793035, 180, 0, 1, 0),
-- (@GUID + 17, 202846, 1, 0, 0, 1, 1, 5328.060, -2884.690, 1533.190, 1.356, 0, 0, 0.627387, 0.778708, 180, 0, 1, 0),
-- (@GUID + 18, 202846, 1, 0, 0, 1, 1, 5313.280, -2922.040, 1536.280, 4.662, 0, 0, 0.724652, -0.689115, 180, 0, 1, 0),
-- (@GUID + 19, 202846, 1, 0, 0, 1, 1, 5288.550, -2943.370, 1539.500, 3.880, 0, 0, 0.932639, -0.360812, 180, 0, 1, 0),
-- (@GUID + 20, 202846, 1, 0, 0, 1, 1, 5313.470, -2935.410, 1539.540, 0.455, 0, 0, 0.22542, 0.974262, 180, 0, 1, 0),
-- (@GUID + 21, 202846, 1, 0, 0, 1, 1, 5339.370, -2911.420, 1538.150, 6.175, 0, 0, 0.0541645, -0.998532, 180, 0, 1, 0),
-- (@GUID + 22, 202846, 1, 0, 0, 1, 1, 5351.510, -2904.840, 1537.070, 0.365, 0, 0, 0.181593, 0.983374, 180, 0, 1, 0),

(@GUID + 1, 202846, 1, 0, 0, 1, 1, 5458.85, -2803.88, 1516.75, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 2, 202846, 1, 0, 0, 1, 1, 5444.14, -2822.72, 1516.57, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 3, 202846, 1, 0, 0, 1, 1, 5398.59, -2821.6, 1516.6, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 4, 202846, 1, 0, 0, 1, 1, 5459.24, -2770.94, 1516.56, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 5, 202846, 1, 0, 0, 1, 1, 5377.34, -2770.78, 1516.65, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 6, 202846, 1, 0, 0, 1, 1, 5383.81, -2791.08, 1517.06, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 7, 202846, 1, 0, 0, 1, 1, 5389.37, -2972.59, 1549.28, 0, 0, 0, 0, 1, 180, 0, 1, 0),
(@GUID + 8, 202846, 1, 0, 0, 1, 1, 5589.56, -2864.89, 1516.06, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 9, 202846, 1, 0, 0, 1, 1, 5361.3, -2959.37, 1545.07, 0, 0, 0, 0, 1, 180, 0, 1, 0),
(@GUID + 10, 202846, 1, 0, 0, 1, 1, 5350.54, -2998.66, 1550.91, 0, 0, 0, 0, 1, 180, 0, 1, 0),
(@GUID + 11, 202846, 1, 0, 0, 1, 1, 5347.44, -2970.47, 1546.61, 0, 0, 0, 0, 1, 180, 0, 1, 0),
(@GUID + 12, 202846, 1, 0, 0, 1, 1, 5261.6, -2841.29, 1533.22, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 13, 202846, 1, 0, 0, 1, 1, 5579.5, -2965.85, 1544.79, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 14, 202846, 1, 0, 0, 1, 1, 5596.3, -2964.85, 1545.72, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 15, 202846, 1, 0, 0, 1, 1, 5564.59, -2957.01, 1542.17, 0, 0, 0, 0, 1, 180, 0, 1, 0),
(@GUID + 16, 202846, 1, 0, 0, 1, 1, 5564.26, -2939.2, 1536.9, -2.600535, 0, 0, -0.9636297, 0.267241, 180, 0, 1, 0),
(@GUID + 17, 202846, 1, 0, 0, 1, 1, 5590.03, -2935.91, 1537.49, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 18, 202846, 1, 0, 0, 1, 1, 5601.98, -2955.74, 1544.83, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 19, 202846, 1, 0, 0, 1, 1, 5604.98, -2940.15, 1541.86, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 20, 202846, 1, 0, 0, 1, 1, 5569.1, -2925.13, 1532.29, 0.4886912, 0, 0, 0.2419214, 0.9702958, 180, 0, 1, 0),
(@GUID + 21, 202846, 1, 0, 0, 1, 1, 5563.81, -2858.29, 1515.36, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0),
(@GUID + 22, 202846, 1, 0, 0, 1, 1, 5552.38, -2855.06, 1515.98, -1.413715, 0, 0, -0.6494474, 0.7604064, 180, 0, 1, 0);

-- The Return of Baron Geddon
DELETE FROM `spell_script_names` WHERE `spell_id` = 74813;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (40147, 40148) AND `source_type` = 0;
UPDATE `creature_template` SET `MovementType` = 0,  `AIName` = '', `unit_flags` = 0, `ScriptName` = "npc_hyjal_baron_geddon" WHERE `entry` = 40147;
UPDATE `creature_template` SET `unit_flags` = 0, `AIName` = '', `ScriptName` = "npc_galrond_of_the_claw" WHERE `entry` = 40148;
UPDATE `creature_template` SET `unit_flags` = 0, `AIName` = '' WHERE `entry` = 40149;
UPDATE `creature_template` SET `unit_flags` = 512 WHERE `entry` = 40150;

DELETE FROM `creature` WHERE `id` IN (40150, 40148);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 40150, 1, 616, 5623, 1, 1, 0, 1, 5416.120, -2789.170, 1514.860, 5.744, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 40150, 1, 616, 5623, 1, 1, 0, 1, 5425.790, -2781.290, 1515.130, 5.005, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 3, 40150, 1, 616, 5623, 1, 1, 0, 1, 5447.270, -2790.900, 1516.560, 3.533, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 4, 40150, 1, 616, 5623, 1, 1, 0, 1, 5445.380, -2803.220, 1515.410, 2.677, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 5, 40150, 1, 616, 5623, 1, 1, 0, 1, 5439.950, -2814.490, 1516.500, 2.150, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 6, 40150, 1, 616, 5623, 1, 1, 0, 1, 5425.110, -2815.130, 1516.580, 1.420, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 7, 40150, 1, 616, 5623, 1, 1, 0, 1, 5415.920, -2803.450, 1515.740, 0.203, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 8, 40148, 1, 616, 5623, 1, 1, 0, 1, 5430.605, -2804.950, 1516.086, 1.560, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1);

UPDATE `creature` SET `MovementType` = 0, `spawndist` = 0 WHERE `id` = 40147;
/*---------------------------------------------------------------------------------------------------------------*/
/*                                     This Can Only Mean One Thing (28732)                                      */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `gameobject` WHERE `id` = 207327;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@GUID + 1, 207327, 1, 1, 1, 5377.874, -2744.073, 1518.424, 6.189, 0, 0, 1, 1, 90, 0, 1);

DELETE FROM `spell_target_position` WHERE `id` IN (92160, 92247);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(92160, 0, 0, -7554.761, -1307.892, 249.189, 3.318),
(92247, 0, 1, 5380.006, -2746.699, 1518.130, 5.628);

/*---------------------------------------------------------------------------------------------------------------*/
/*                                         Return to Nordrassil (25578)                                          */
/*---------------------------------------------------------------------------------------------------------------*/
UPDATE `creature_template` SET `ScriptName` = "npc_nordrassil_ysera" WHERE `entry` = 40289;

DELETE FROM `creature_text` WHERE `entry` = 40289;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40289, 0, 0, "I fear for Alysra's fate. Fandral's corruption ran deeper than anything I encountered in the nightmare. Yet we can't afford to dwell on this.", 12, 0, 100, 0, 0, 20779, ''),
(40289, 1, 0, "During my stay in the dream I made a vital discovery. The rift that weakens the boundaries of this world has hastened the return of powerful allies.", 12, 0, 100, 0, 0, 20780, ''),
(40289, 2, 0, "The Ancient Guardians are coming back. Cenarius, Aviana, Goldrinn... I can feel their presence. We must make sure we're the ones to usher them into this world. Their timely aid will be indispensable.", 12, 0, 100, 0, 0, 20781, '');

DELETE FROM `gossip_menu_option` WHERE `menu_id` = 11451;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`, `box_text`) VALUES
(11451, 0, 0, "Tell me about the Shrine of Goldrinn.", 1, 1, 11493, 0, 0, 0, 0, ''),
(11451, 1, 0, "What is happening at the Grove of Aessina?", 1, 1, 11494, 0, 0, 0, 0, ''),
(11451, 2, 0, "How can I help at the Shrine of Aviana?", 1, 1, 11495, 0, 0, 0, 0, ''),
(11451, 3, 0, "Is there something I can do at the Sanctuary of Malorne?", 1, 1, 11496, 0, 0, 0, 0, '');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11451;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(15, 11451, 0, 0, 8, 25578, 0, 0, 0, '', ''),
(15, 11451, 1, 0, 8, 25578, 0, 0, 0, '', ''),
(15, 11451, 2, 0, 8, 25578, 0, 0, 0, '', ''),
(15, 11451, 3, 0, 8, 25578, 0, 0, 0, '', '');

-- Ysera's visuals
DELETE FROM `creature_template_aura` WHERE `entry` = 40289;
INSERT INTO `creature_template_aura` VALUES
(40289, 74494);

-- Inciting the Elements
DELETE FROM `smart_scripts` WHERE `entryorguid` = 39921 AND `source_type` = 0;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_hyjal_faerie_dragon" WHERE `entry` = 39921;
DELETE FROM `creature_loot_template` WHERE `Entry` = 39926 AND `Item` = 53009;

-- Flames from Above
DELETE FROM `smart_scripts` WHERE `entryorguid` = 40856 AND `source_type` = 0;
DELETE FROM `waypoints` WHERE `entry` = 40856;
DELETE FROM `spell_target_position` WHERE `id` = 76205;
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='76212');

DELETE FROM `gameobject_template` WHERE `entry` = 301051;
DELETE FROM `gameobject` WHERE `id` = 203087;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(NULL, 203087, 1, 1, 1, 5763.12, -3296.97, 1604.6, 6.14882, 0, 0, 0.0671326, -0.997744, 90, 0, 1);

UPDATE `creature_template` SET `minlevel` = 81, `maxlevel` = 81, `exp` = 3, `faction` = 7, `baseattacktime` = 2000, `VerifiedBuild` = 15595, `InhabitType` = 7, `ScriptName` = "npc_emerald_flameweaver" WHERE `entry` = @ENTRY_EMERALD_FLAMEWEAVER;

DELETE FROM `spell_target_position` WHERE `id` IN (76212, 76205);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(76212, 0, 1, 5726.453, -3306.429, 1626.351, 5.899001),
(76205, 0, 1, 5760.542, -3285.057, 1604.673, 6.016933);

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 40856;
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(40856, 1, 0, 5724.01, -3305.924, 1625.791),
(40856, 1, 1, 5725.01, -3305.924, 1625.791),
(40856, 1, 2, 5742.01, -3310.521, 1630.909),
(40856, 1, 3, 5753.374, -3295.726, 1614.876),
(40856, 1, 4, 5761.196, -3287.415, 1611.663),
(40856, 1, 5, 5766.298, -3290.731, 1616.272),
(40856, 1, 6, 5768.874, -3298.884, 1620.067),
(40856, 1, 7, 5772.097, -3310.894, 1623.15),
(40856, 1, 8, 5758.483, -3328.623, 1639.484);
/*---------------------------------------------------------------------------------------------------------------*/
/*                                              Shrine of Goldrinn                                               */
/*---------------------------------------------------------------------------------------------------------------*/

/*
Phasing:
During Goldrinn Event   - Both:     74095 Phase - Quest Zone-Specific 18
After Lycanthoth Death  - Horde:    74096 Phase - Quest Zone-Specific 19
After Lycanthoth Death  - Alliance: 74097 Phase - Quest Zone-Specific 20
Shared between players  - Both:     74094 Phase - Quest Zone-Specific 17
*/

-- NPCs
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (43547, 39432, 39433, 39434, 39435);
UPDATE `creature` SET `phaseMask` = 8388608 WHERE `id` IN (43548);
DELETE FROM `creature` WHERE `id` IN (43547, 39432, 39433, 39434, 39435);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
-- Beginning
(@GUID + 1, 43547, 1, 616, 4979, 1, 1, 5302.53, -2215.02, 1263.593, 6.126106, 120, 0, 0),
(@GUID + 2, 39432, 1, 616, 4979, 1, 1, 5297.529, -2209.842, 1263.784, 1.32645, 120, 0, 0),
(@GUID + 3, 39433, 1, 616, 4979, 1, 1, 5309.591, -2207.872, 1263.784, 2.286381, 120, 0, 0),
(@GUID + 4, 39434, 1, 616, 4979, 1, 1, 5302.76, -2213.68, 1263.703, 1.361357, 120, 0, 0),
(@GUID + 5, 39435, 1, 616, 4979, 1, 1, 5301.19, -2215.24, 1263.793, 3.420845, 120, 0, 0),
-- Shared between players  - Both:     74094 Phase - Quest Zone-Specific 17
(@GUID + 6, 43547, 1, 616, 4979, 1, 8388608, 5351.459, -2109.169, 1280.522, 3.472, 120, 0, 0),
(@GUID + 7, 39432, 1, 616, 4979, 1, 8388608, 5350.477, -2138.418, 1280.524, 1.59, 120, 0, 0),
(@GUID + 8, 39433, 1, 616, 4979, 1, 8388608, 5353.879, -2127.657, 1280.52, 3.619, 120, 0, 0),
(@GUID + 9, 39434, 1, 616, 4979, 1, 8388608, 5349.519, -2123.868, 1280.52, 4.772, 120, 0, 0),
(@GUID + 10, 39435, 1, 616, 4979, 1, 8388608, 5341.396, -2143.229, 1280.524, 3.485, 120, 0, 2);

-- Ian Duran's Gossip
DELETE FROM `gossip_menu` WHERE `entry` IN (11542, 11543);
INSERT INTO `gossip_menu` VALUES
(11542, 16113),
(11543, 16114);

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (11530, 11542);
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`, `box_text`) VALUES
(11530, 0, 0, "Tell me about Goldrinn.", 1, 1, 11542, 0, 0, 0, 0, ''),
(11542, 0, 0, "What happened to him?", 1, 1, 11543, 0, 0, 0, 0, '');

-- Royce's Waypoints
DELETE FROM `waypoint_data` WHERE `id` = @GUID + 10;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(@GUID + 10, 1, 5344.200, -2141.087, 1280.520, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 2, 5345.617, -2138.837, 1280.520, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 3, 5346.104, -2130.945, 1280.520, 1.479, 12000, 0, 0, 100, 0),
(@GUID + 10, 4, 5345.617, -2138.837, 1280.520, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 5, 5344.200, -2141.087, 1280.520, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 6, 5341.396, -2143.229, 1280.524, 3.485, 15000, 0, 0, 100, 0);

DELETE FROM `creature_path` WHERE `guid` = @GUID + 10;
INSERT INTO `creature_path` VALUES
(@GUID + 10, @GUID + 10);

-- Cages
DELETE FROM `creature_template_aura` WHERE `entry` IN (46924, 46933); 
INSERT INTO `creature_template_aura` VALUES
(46924, 87380),
(46933, 87380);
UPDATE `creature_template` SET `flags_extra` = 128 WHERE `entry` IN (46924, 46933);
DELETE FROM `creature` WHERE `id` IN (46924, 46933);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@GUID + 1, 46924, 1, 616, 4979, 1, 1, 5309.46, -2207.22, 1263.743, 2.653472, 120, 0, 0),
(@GUID + 2, 46924, 1, 616, 4979, 1, 1, 5297.64, -2209.44, 1263.748, 1.538776, 120, 0, 0),
(@GUID + 3, 46933, 1, 616, 4979, 1, 1, 5302.04, -2214.31, 1263.772, 1.738931, 120, 0, 0);

-- Guards
DELETE FROM `creature` WHERE `id` = 39637;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@GUID + 1, 39637, 1, 616, 4979, 1, 8388608, 5341.460, -2104.050, 1280.520, 1.997, 60, 0, 0),
(@GUID + 2, 39637, 1, 616, 4979, 1, 8388608, 5348.140, -2101.930, 1280.520, 1.785, 60, 0, 0),
(@GUID + 3, 39637, 1, 616, 4979, 1, 8388608, 5343.200, -2149.400, 1280.360, 4.341, 60, 0, 0),
(@GUID + 4, 39637, 1, 616, 4979, 1, 8388608, 5352.750, -2157.470, 1279.830, 4.019, 60, 0, 0),
(@GUID + 5, 39637, 1, 616, 4979, 1, 8388608, 5351.250, -2171.620, 1280.320, 2.975, 60, 0, 0),
(@GUID + 6, 39637, 1, 616, 4979, 1, 8388608, 5346.540, -2184.690, 1278.610, 2.719, 60, 0, 0),
(@GUID + 7, 39637, 1, 616, 5064, 1, 1, 5031.230, -2054.120, 1148.980, 0.000, 60, 0, 2),
(@GUID + 8, 39637, 1, 616, 5064, 1, 1, 5024.370, -2079.650, 1148.080, 4.686, 60, 0, 0),
(@GUID + 9, 39637, 1, 616, 5064, 1, 1, 5027.735, -2065.176, 1148.976, 4.429, 60, 0, 0),
(@GUID + 10, 39637, 1, 616, 5064, 1, 1, 5032.070, -2042.480, 1148.980, 0.000, 60, 0, 2),
(@GUID + 11, 39637, 1, 616, 5064, 1, 1, 5012.379, -2054.831, 1148.976, 5.500, 60, 0, 0),
(@GUID + 12, 39637, 1, 616, 5064, 1, 1, 5017.383, -2078.070, 1148.541, 4.862, 60, 0, 0);

DELETE FROM `waypoint_data` WHERE `id` IN (@GUID + 7, @GUID + 10);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(@GUID + 7, 1, 5024.762, -2057.435, 1148.976, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 2, 5021.255, -2055.876, 1148.976, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 3, 5013.971, -2049.307, 1148.976, 0, 7000, 0, 0, 100, 0),
(@GUID + 7, 4, 5021.255, -2055.876, 1148.976, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 5, 5024.762, -2057.435, 1148.976, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 6, 5031.230, -2054.120, 1148.980, 0, 3000, 0, 0, 100, 0),
(@GUID + 10, 1, 5028.871, -2036.864, 1148.975, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 2, 5025.024, -2031.393, 1148.975, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 3, 5012.065, -2022.858, 1148.975, 0, 7000, 0, 0, 100, 0),
(@GUID + 10, 4, 5025.024, -2031.393, 1148.975, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 5, 5028.871, -2036.864, 1148.975, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 6, 5032.070, -2042.480, 1148.980, 0, 7000, 0, 0, 100, 0);

DELETE FROM `creature_path` WHERE `guid` IN (@GUID + 7, @GUID + 10);
INSERT INTO `creature_path` VALUES
(@GUID + 7, @GUID + 7),
(@GUID + 10, @GUID + 10);

-- Dark Iron Laborers
DELETE FROM `creature` WHERE `id` = 40838;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@GUID + 1, 40838, 1, 616, 5064, 1, 1, 5094.200, -2192.040, 1136.690, 3.695, 300, 0, 0),
(@GUID + 2, 40838, 1, 616, 5064, 1, 1, 5037.260, -2131.830, 1136.680, 0.000, 300, 5, 1),
(@GUID + 3, 40838, 1, 616, 5064, 1, 1, 4935.220, -2196.720, 1115.700, 4.992, 300, 0, 0),
(@GUID + 4, 40838, 1, 616, 5064, 1, 1, 4938.710, -2176.640, 1124.870, 0.000, 300, 5, 1),
(@GUID + 5, 40838, 1, 616, 5064, 1, 1, 4997.550, -2167.320, 1133.970, 2.135, 300, 5, 1),
(@GUID + 6, 40838, 1, 616, 5064, 1, 1, 4956.450, -2178.770, 1120.590, 2.394, 300, 0, 0),
(@GUID + 7, 40838, 1, 616, 5064, 1, 1, 4993.850, -2104.780, 1144.760, 0.000, 300, 5, 1),
(@GUID + 8, 40838, 1, 616, 5064, 1, 1, 5092.730, -2192.200, 1136.610, 0.020, 300, 0, 0),
(@GUID + 9, 40838, 1, 616, 5064, 1, 1, 5039.350, -2178.250, 1134.450, 1.833, 300, 0, 0),
(@GUID + 10, 40838, 1, 616, 5064, 1, 1, 4917.500, -2213.700, 1115.850, 5.756, 300, 0, 0),
(@GUID + 11, 40838, 1, 616, 5064, 1, 1, 5087.730, -2138.700, 1136.540, 0.778, 300, 0, 0),
(@GUID + 12, 40838, 1, 616, 5064, 1, 1, 4960.220, -2201.060, 1117.900, 0.381, 300, 0, 0),
(@GUID + 13, 40838, 1, 616, 5064, 1, 1, 4981.710, -2099.870, 1144.760, 0.000, 300, 5, 1),
(@GUID + 14, 40838, 1, 616, 5064, 1, 1, 5060.040, -2158.020, 1136.610, 0.000, 300, 5, 1),
(@GUID + 15, 40838, 1, 616, 5064, 1, 1, 4998.700, -2193.420, 1126.650, 0.000, 300, 5, 1),
(@GUID + 16, 40838, 1, 616, 5064, 1, 1, 5042.050, -2144.690, 1137.060, 4.712, 300, 0, 0),
(@GUID + 17, 40838, 1, 616, 5064, 1, 1, 4945.830, -2198.550, 1116.100, -0.171, 300, 0, 0),
(@GUID + 18, 40838, 1, 616, 5064, 1, 1, 5089.620, -2202.840, 1136.610, 5.224, 300, 0, 0),
(@GUID + 19, 40838, 1, 616, 5064, 1, 1, 4987.698, -2104.685, 1144.760, 3.400, 300, 0, 0),
(@GUID + 20, 40838, 1, 616, 5064, 1, 1, 4930.650, -2180.800, 1124.810, 0.000, 300, 5, 1);

-- Searing Guardian
DELETE FROM `creature` WHERE `id` = 40841;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@GUID + 1, 40841, 1, 616, 5064, 1, 1, 5024.987, -2176.702, 1133.980, 3.746, 300, 5, 1),
(@GUID + 2, 40841, 1, 616, 5064, 1, 1, 4918.290, -2240.740, 1117.790, 3.744, 300, 5, 1),
(@GUID + 3, 40841, 1, 616, 5064, 1, 1, 5084.560, -2152.550, 1136.690, 0.000, 300, 5, 1),
(@GUID + 4, 40841, 1, 616, 5064, 1, 1, 5033.240, -2148.160, 1136.440, 1.284, 300, 5, 1),
(@GUID + 5, 40841, 1, 616, 5064, 1, 1, 4945.680, -2181.240, 1123.150, 0.000, 300, 5, 1),
(@GUID + 6, 40841, 1, 616, 5064, 1, 1, 5043.030, -2131.690, 1136.698, 5.752, 300, 5, 1),
(@GUID + 7, 40841, 1, 616, 5064, 1, 1, 5010.880, -2166.390, 1133.920, 0.000, 300, 5, 1),
(@GUID + 8, 40841, 1, 616, 5064, 1, 1, 5081.430, -2136.150, 1136.210, 0.000, 300, 5, 1),
(@GUID + 9, 40841, 1, 616, 5064, 1, 1, 4973.090, -2197.540, 1119.450, 6.038, 300, 5, 1),
(@GUID + 10, 40841, 1, 616, 5064, 1, 1, 5015.950, -2083.660, 1147.890, 1.334, 300, 5, 1),
(@GUID + 11, 40841, 1, 616, 5064, 1, 1, 5052.420, -2150.530, 1383.850, 1.962, 300, 5, 1),
(@GUID + 12, 40841, 1, 616, 5064, 1, 1, 5074.770, -2289.650, 1400.950, 0.748, 300, 5, 1),
(@GUID + 13, 40841, 1, 616, 5064, 1, 1, 5069.800, -2336.770, 1412.260, 0.505, 300, 5, 1),
(@GUID + 14, 40841, 1, 616, 5064, 1, 1, 5121.980, -2330.440, 1409.990, 4.675, 300, 5, 1),
(@GUID + 15, 40841, 1, 616, 5064, 1, 1, 5072.170, -2259.790, 1397.850, 5.072, 300, 5, 1),
(@GUID + 16, 40841, 1, 616, 5064, 1, 1, 5096.780, -2276.870, 1396.840, 4.078, 300, 5, 1),
(@GUID + 17, 40841, 1, 616, 5064, 1, 1, 4971.130, -2191.160, 1118.930, 0.775, 300, 5, 1),
(@GUID + 18, 40841, 1, 616, 5064, 1, 1, 4919.070, -2226.020, 1115.980, 1.082, 300, 5, 1),
(@GUID + 19, 40841, 1, 616, 5064, 1, 1, 5078.260, -2208.460, 1136.610, 0.000, 300, 5, 1),
(@GUID + 20, 40841, 1, 616, 5064, 1, 1, 5036.405, -2125.468, 1138.049, 1.972, 300, 5, 1),
(@GUID + 21, 40841, 1, 616, 5064, 1, 1, 5053.360, -2161.290, 1136.590, 0.000, 300, 5, 1),
(@GUID + 22, 40841, 1, 616, 5064, 1, 1, 5057.670, -2176.720, 1388.100, 0.807, 300, 5, 1),
(@GUID + 23, 40841, 1, 616, 5064, 1, 1, 5055.920, -2119.010, 1374.780, 0.367, 300, 5, 1),
(@GUID + 24, 40841, 1, 616, 5064, 1, 1, 5066.710, -2093.940, 1371.270, 5.535, 300, 5, 1),
(@GUID + 25, 40841, 1, 616, 5064, 1, 1, 5026.828, -2113.523, 1141.471, 1.862, 300, 5, 1),
(@GUID + 26, 40841, 1, 616, 5064, 1, 1, 5032.340, -2143.900, 1136.670, 1.353, 300, 5, 1),
(@GUID + 27, 40841, 1, 616, 5064, 1, 1, 5061.610, -2194.450, 1136.390, 0.000, 300, 5, 1),
(@GUID + 28, 40841, 1, 616, 5064, 1, 1, 4959.400, -2183.550, 1119.870, 6.245, 300, 5, 1),
(@GUID + 29, 40841, 1, 616, 5064, 1, 1, 5032.129, -2127.315, 1137.693, 1.815, 300, 5, 1),
(@GUID + 30, 40841, 1, 616, 5064, 1, 1, 5077.000, -2150.160, 1136.610, 0.000, 300, 5, 1);

-- Firelands Forgeworks questgivers
DELETE FROM `creature` WHERE `id` = 40834;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@GUID + 1, 40834, 1, 616, 5064, 1, 1, 5009.765, -2043.656, 1148.976, 5.880, 60, 0, 0);

UPDATE `creature_template` SET `unit_flags` = 512 WHERE `entry` IN (40834, 40837);

-- Campfire
DELETE FROM `gameobject` WHERE `id` = 207072;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@GUID + 1, 207072, 1, 616, 4979, 1, 8388608, 5349.826, -2129.693, 1280.519, 5.236, 0, 0, 0.0671326, -0.997744, 90, 0, 1);

-- Lycanthoth Vandals
DELETE FROM `creature` WHERE `id` = 39445;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@GUID + 1, 39445, 1, 616, 4979, 1, 1, 5347.640, -2092.460, 1282.190, 5.514, 42, 5, 1),
(@GUID + 2, 39445, 1, 616, 4979, 1, 1, 5334.850, -2098.700, 1280.520, 2.702, 42, 5, 1),
(@GUID + 3, 39445, 1, 616, 4979, 1, 1, 5339.800, -2086.510, 1282.400, 1.022, 42, 5, 1),
(@GUID + 4, 39445, 1, 616, 4979, 1, 1, 5324.040, -2085.680, 1280.230, 6.188, 42, 5, 1),
(@GUID + 5, 39445, 1, 616, 4979, 1, 1, 5310.790, -2109.500, 1271.470, 1.719, 42, 5, 1),
(@GUID + 6, 39445, 1, 616, 4979, 1, 1, 5302.060, -2104.050, 1271.560, 2.909, 42, 5, 1),
(@GUID + 7, 39445, 1, 616, 4979, 1, 1, 5316.140, -2124.270, 1269.550, 5.626, 42, 5, 1),
(@GUID + 8, 39445, 1, 616, 4979, 1, 1, 5278.250, -2154.120, 1258.690, 3.738, 42, 5, 1),
(@GUID + 9, 39445, 1, 616, 4979, 1, 1, 5268.300, -2153.010, 1259.040, 3.204, 42, 5, 1),
(@GUID + 10, 39445, 1, 616, 4979, 1, 1, 5266.080, -2166.120, 1260.770, 4.786, 42, 5, 1),
(@GUID + 11, 39445, 1, 616, 4979, 1, 1, 5269.400, -2178.910, 1258.800, 5.454, 42, 5, 1),
(@GUID + 12, 39445, 1, 616, 4979, 1, 1, 5338.700, -2157.050, 1273.480, 1.287, 42, 5, 1),
(@GUID + 13, 39445, 1, 616, 4979, 1, 1, 5345.110, -2158.070, 1276.140, 5.976, 42, 5, 1),
(@GUID + 14, 39445, 1, 616, 4979, 1, 1, 5342.070, -2166.930, 1273.470, 0.824, 42, 5, 1),
(@GUID + 15, 39445, 1, 616, 4979, 1, 1, 5338.200, -2166.630, 1272.010, 1.032, 42, 5, 1),
(@GUID + 16, 39445, 1, 616, 4979, 1, 1, 5332.320, -2157.720, 1272.360, 2.249, 42, 5, 1),
(@GUID + 17, 39445, 1, 616, 4979, 1, 1, 5324.540, -2176.740, 1268.900, 4.307, 42, 5, 1),
(@GUID + 18, 39445, 1, 616, 4979, 1, 1, 5316.790, -2171.870, 1267.420, 3.514, 42, 5, 1),
(@GUID + 19, 39445, 1, 616, 4979, 1, 1, 5348.101, -2117.985, 1280.52, 1.346, 42, 5, 1),
(@GUID + 20, 39445, 1, 616, 4979, 1, 1, 5341.536, -2123.989, 1280.52, 2.646, 42, 5, 1),
(@GUID + 21, 39445, 1, 616, 4979, 1, 1, 5341.223, -2131.299, 1280.52, 4.303, 42, 5, 1),
(@GUID + 22, 39445, 1, 616, 4979, 1, 1, 5343.72, -2139.976, 1280.521, 4.492, 42, 5, 1),
(@GUID + 23, 39445, 1, 616, 4979, 1, 1, 5354.758, -2151.176, 1280.535, 4.199, 42, 5, 1),
(@GUID + 24, 39445, 1, 616, 4979, 1, 1, 5352.256, -2131.965, 1280.519, 3.206, 42, 5, 1);

-- Hovel trash
DELETE FROM `creature` WHERE `id` IN (39642, 39643);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 39642, 1, 616, 4988, 1, 8388609, 0, 1, 5172.462, -2150.241, 1277.839, 3.587, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 39642, 1, 616, 4988, 1, 8388609, 0, 1, 5161.930, -2131.580, 1277.840, 2.757, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 3, 39642, 1, 616, 4988, 1, 8388609, 0, 1, 5204.410, -2102.240, 1276.060, 0.314, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 4, 39642, 1, 616, 4988, 1, 8388609, 0, 1, 5198.410, -2130.630, 1270.110, 4.351, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 5, 39642, 1, 616, 4988, 1, 8388609, 0, 1, 5143.350, -2071.090, 1276.920, 3.782, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 6, 39642, 1, 616, 4988, 1, 8388609, 0, 1, 5122.120, -2059.300, 1272.630, 2.309, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 7, 39642, 1, 616, 4988, 1, 8388609, 0, 1, 5105.610, -2023.580, 1272.300, 0.809, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 8, 39642, 1, 616, 4988, 1, 8388609, 0, 1, 5079.620, -2048.140, 1271.540, 3.063, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 9, 39642, 1, 616, 4988, 1, 8388609, 0, 1, 5042.600, -2030.910, 1268.460, 0.950, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 10, 39642, 1, 616, 4988, 1, 8388609, 0, 1, 5077.090, -2070.360, 1274.550, 5.561, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 11, 39643, 1, 616, 4988, 1, 8388609, 0, 1, 5055.430, -2095.120, 1278.680, 3.424, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 12, 39643, 1, 616, 4988, 1, 8388609, 0, 1, 5098.370, -2105.310, 1277.010, 6.063, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 13, 39643, 1, 616, 4988, 1, 8388609, 0, 1, 5089.210, -2058.750, 1272.270, 1.009, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 14, 39643, 1, 616, 4988, 1, 8388609, 0, 1, 5127.790, -2080.850, 1277.090, 5.463, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 15, 39643, 1, 616, 4988, 1, 8388609, 0, 1, 5181.240, -2094.570, 1280.280, 4.497, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 16, 39643, 1, 616, 4988, 1, 8388609, 0, 1, 5181.420, -2125.450, 1277.630, 5.046, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 17, 39643, 1, 616, 4988, 1, 8388609, 0, 1, 5222.620, -2085.750, 1270.660, 1.398, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 18, 39643, 1, 616, 4988, 1, 8388609, 0, 1, 5206.447, -2061.664, 1281.419, 1.850, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 19, 39643, 1, 616, 4988, 1, 8388609, 0, 1, 5192.888, -2079.708, 1281.333, 5.849, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `gameobject` WHERE `id` = 202706;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID + 1, 202706, 1, 616, 4988, 1, 8388609, 5169.720, -2142.120, 1277.840, 4.672, 0, 0, 0.72108, -0.692851, 300, 0, 1, 0);

UPDATE `creature` SET `phaseMask` = 8388608 + 1 WHERE `id` IN (39640, 39644, 39646);

UPDATE `creature_template` SET `ScriptName` = "SmartAI", `unit_class` = 8 WHERE `entry` = 39643;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 39643 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(39643, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3400, 4700, 11, 9613, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hovel Shadowcaster - Cast Shadow Bolt"),
(39643, 0, 1, 0, 0, 0, 100, 0, 0, 8000, 20000, 30000, 11, 16231, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hovel Shadowcaster - Cast Curse of Recklesness");

-- Goldrinn
DELETE FROM `creature` WHERE `id` IN (39627, 39622);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@GUID + 1, 39627, 1, 616, 4979, 1, 67108864, 5367.34, -2187.959, 1291.637, 2.713, 42, 0, 0),
(@GUID + 2, 39622, 1, 616, 4979, 1, 33554432, 5367.34, -2187.959, 1291.637, 2.713, 42, 0, 0);

-- Spell Areas
DELETE FROM `spell_area` WHERE `area` IN (4979, 4988);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(74094, 4979, 25272, 0, -74095, 690, 2, 1, 64, 0),
(74094, 4979, 25273, 0, -74095, 1101, 2, 1, 64, 0),
(74094, 4988, 25272, 0, -74095, 690, 2, 1, 64, 0),
(74094, 4988, 25273, 0, -74095, 1101, 2, 1, 64, 0),
(74096, 4979, 25272, 0, -74095, 690, 2, 1, 64, 0),
(74096, 4988, 25272, 0, -74095, 690, 2, 1, 64, 0),
(74097, 4979, 25273, 0, -74095, 1101, 2, 1, 64, 0),
(74097, 4988, 25273, 0, -74095, 1101, 2, 1, 64, 0);

-- Lycanthoth the Corruptor (25272/25273)
DELETE FROM `spell_target_position` WHERE `id` IN (74077, 74078);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(74077, 0, 1, 5141.061, -2304.8, 1278.444, 0.748),
(74078, 0, 1, 5141.061, -2304.8, 1278.444, 0.748);

UPDATE `quest_template` SET `PrevQuestId` = 25272 WHERE `Id` = 25279;
UPDATE `quest_template` SET `PrevQuestId` = 25273 WHERE `Id` = 25280;

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_lycanthoth" WHERE `entry` = 39446;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 39446 AND `source_type` = 0;
DELETE FROM `event_scripts` WHERE `id` = 24005;

DELETE FROM `spell_script_names` WHERE `spell_id` = 74075;
INSERT INTO `spell_script_names` VALUES
(74075, "spell_burning_incense");

UPDATE `creature_template` SET `VehicleId` = 1227, `ScriptName` = "npc_spirit_of_goldrinn" WHERE `entry` IN (39627, 39622);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 87421;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 87421, 0, 31, 3, 46937, 0, 0, '', "Dash n' Kill Target Entry Condition");

UPDATE `creature_template` SET `ScriptName` = "npc_lycanthoth_vandal_special" WHERE `entry` = 46937;

DELETE FROM `waypoint_spline_data` WHERE `c_entry` IN (39627, 39622, 46912);
INSERT INTO `waypoint_spline_data` VALUES
-- Goldrinn
(39627, 1, 1, 5176.295, -2273.936, 1276.714),
(39627, 2, 1, 5205.79, -2253.73, 1269.85),
(39627, 3, 1, 5232.64, -2234.3, 1266.069),
(39627, 3, 2, 5239.49, -2227.2, 1264.756),
(39627, 3, 3, 5252.78, -2222.24, 1263.425),
(39627, 3, 4, 5271.71, -2218.21, 1260.529),
(39627, 3, 5, 5281.42, -2210.84, 1261.056),
(39627, 4, 1, 5323.839, -2183.684, 1267.271),
(39627, 4, 2, 5329.567, -2176.344, 1269.743),
(39627, 4, 3, 5336.349, -2167.653, 1271.405),
(39627, 4, 4, 5342.664, -2161.523, 1274.089),
(39627, 4, 5, 5350.12, -2155.04, 1278.85),
(39627, 5, 1, 5346.674, -2139.237, 1280.52),
(39627, 5, 2, 5348.132, -2151.955, 1279.116),
(39627, 5, 3, 5343.691, -2169.781, 1275.578),
(39627, 5, 4, 5348.631, -2179.563, 1279.068),
(39627, 5, 5, 5367.26, -2188.07, 1291.65),
-- Lo'Gosh
(39622, 1, 1, 5176.295, -2273.936, 1276.714),
(39622, 2, 1, 5205.79, -2253.73, 1269.85),
(39622, 3, 1, 5232.64, -2234.3, 1266.069),
(39622, 3, 2, 5239.49, -2227.2, 1264.756),
(39622, 3, 3, 5252.78, -2222.24, 1263.425),
(39622, 3, 4, 5271.71, -2218.21, 1260.529),
(39622, 3, 5, 5281.42, -2210.84, 1261.056),
(39622, 4, 1, 5323.839, -2183.684, 1267.271),
(39622, 4, 2, 5329.567, -2176.344, 1269.743),
(39622, 4, 3, 5336.349, -2167.653, 1271.405),
(39622, 4, 4, 5342.664, -2161.523, 1274.089),
(39622, 4, 5, 5350.12, -2155.04, 1278.85),
(39622, 5, 1, 5346.674, -2139.237, 1280.52),
(39622, 5, 2, 5348.132, -2151.955, 1279.116),
(39622, 5, 3, 5343.691, -2169.781, 1275.578),
(39622, 5, 4, 5348.631, -2179.563, 1279.068),
(39622, 5, 5, 5367.26, -2188.07, 1291.65),
-- Camera
(46912, 1, 1, 5172.85, -2261.02, 1286.35),
(46912, 1, 2, 5175.21, -2248.98, 1286.78),
(46912, 1, 3, 5180.5, -2239.43, 1286.87),
(46912, 1, 4, 5191.98, -2231.48, 1285.32),
(46912, 1, 5, 5202.37, -2224.53, 1283.7),
(46912, 1, 6, 5218.15, -2214.25, 1281.53),
(46912, 1, 7, 5235.8, -2203.18, 1280.52),
(46912, 1, 8, 5253.23, -2195.68, 1280.52),
(46912, 1, 9, 5271.11, -2188.06, 1280.52),
(46912, 1, 10, 5291.01, -2173.24, 1280.52),
(46912, 2, 1, 5307.71, -2161.4, 1281.91),
(46912, 2, 2, 5321.28, -2140.15, 1286.73),
(46912, 2, 3, 5325.14, -2127.65, 1289.11),
(46912, 3, 1, 5301.88, -2136.34, 1292.93),
(46912, 3, 2, 5302.56, -2150.07, 1289.13),
(46912, 3, 3, 5307.36, -2161.42, 1289.67),
(46912, 3, 4, 5313.83, -2165.42, 1292.31),
(46912, 3, 5, 5319.66, -2167.06, 1294.94),
(46912, 3, 6, 5326.96, -2169.87, 1297.68),
(46912, 3, 7, 5334.72, -2172.73, 1300.86);

-- Forgemaster Pyrendius
UPDATE `gameobject_template` SET `ScriptName` = "go_pyrendius_portal_rune" WHERE `entry` IN (203092, 203093, 203094, 203095, 203096); 
UPDATE `creature_template` SET `flags_extra` = 128 WHERE `entry` = 34346;

-- Return from the Firelands
UPDATE `creature_template` SET `ScriptName` = "npc_ian_duran_takrik_ragehowl" WHERE `entry` IN (39433, 39432);

DELETE FROM `creature_text` WHERE `entry` = 46987;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(46987, 0, 0, "A vision of Ysera materializes before you.", 16, 0, 100, 0, 0, 0, ''),
(46987, 1, 0, "$N, you have unleashed the wolf ancient and defeated his shadow. Your actions already reverberate across the dream - thank you. But more remains to be done...", 12, 0, 100, 1, 0, 0, '');

DELETE FROM `creature_template_bytes` WHERE `entry` = 46987;
INSERT INTO `creature_template_bytes` VALUES
(46987, 0, 33554432);

-- Gar'gol's Gotta Go / Get Me Outta Here!
UPDATE `quest_template` SET `PrevQuestId` = 25328 WHERE `ID` = 25332;
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `ID` = 25328;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (19, 20) AND `SourceEntry` = 25328;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19, 0, 25328, 1, 8, 25280, 0, 0, 0, '', "Gar'gol's Gotta Go - Quest Requirements"),
(19, 0, 25328, 2, 8, 25279, 0, 0, 0, '', "Gar'gol's Gotta Go - Quest Requirements"),
(20, 0, 25328, 1, 8, 25280, 0, 0, 0, '', "Gar'gol's Gotta Go - Quest Requirements"),
(20, 0, 25328, 2, 8, 25279, 0, 0, 0, '', "Gar'gol's Gotta Go - Quest Requirements");

DELETE FROM `gossip_menu_option` WHERE `menu_id` = 11289;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`, `box_text`) VALUES
(11289, 0, 0, "So how is your research into the Eye coming along?", 1, 1, 11296, 0, 0, 0, 0, ''),
(11289, 1, 0, "Um, no. Would you mind hanging out a little longer? I have some stuff I need to take care of first.", 1, 1, 11298, 0, 0, 0, 0, '');

DELETE FROM `npc_text` WHERE `ID` = 15726;
INSERT INTO `npc_text` (`ID`, `text0_0`, `lang0`, `Probability0`, `em0_0`) VALUES
(15726, "You... WHAT?$B$BCome over here and say that!$B$B<Kristoff kicks and flails his limbs in a frothing rage, his head twisting around to glare at you.>$B$BSo help me, I will - I am going to - I will knock your brains out! I will fill the empty cavity left behind with my boot! Come here! GET BACK HERE!$B$B<Kristoff strains to grasp your neck, his fingers waggling inches from your face.>", 0, 1, 0);

DELETE FROM `gossip_menu` WHERE `entry` = 11298;
INSERT INTO `gossip_menu` VALUES
(11298, 15726);

DELETE FROM `spell_target_position` WHERE `id` IN (74351);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(74351, 0, 1, 5040.93, -2085.54, 1276.21, 6.112);

UPDATE `creature_template` SET `unit_flags` = 512, `ScriptName` = "npc_kristoff_manheim_main" WHERE `entry` = 39640;
UPDATE `creature_template` SET `unit_flags` = 512, `npcflag` = 1, `ScriptName` = "npc_kristoff_manheim_quest" WHERE `entry` = 39797;
UPDATE `creature_template` SET `unit_flags` = 32768, `flags_extra` = 128, `VehicleId` = 705 WHERE `entry` = 39789;

DELETE FROM `areatrigger_scripts` WHERE `entry` = 5799;
INSERT INTO `areatrigger_scripts` VALUES
(5799, "at_gargols_cave_entrance");

DELETE FROM `creature_text` WHERE `entry` = 39797;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39797, 0, 0, "Okay, let's do this! You fight the ogres, and I will...not fight them. Head for the exit!", 12, 0, 100, 5, 0, 0, ''),
(39797, 1, 0, "That one's huge. You shouldn't have made him angry.", 12, 0, 100, 5, 0, 0, ''),
(39797, 1, 1, "He doesn't see me, does he?", 12, 0, 100, 5, 0, 0, ''),
(39797, 1, 2, "Look out!", 12, 0, 100, 5, 0, 0, ''),
(39797, 2, 0, "Is that the Twilight Apocrypha? I'll be boiled alive - it DOES exist!", 12, 0, 100, 5, 0, 0, ''),
(39797, 3, 0, "We made it! I'll find my way back on my own. Do me a favor and go tell Royce Duskwhisper where he can stick his stupid Eye of Twilight.", 12, 5, 100, 0, 0, 0, '');

UPDATE `creature_template` SET `flags_extra` = 128 WHERE `entry` = 34527;

DELETE FROM `creature_template_emote` WHERE `entry` = 39644;
INSERT INTO `creature_template_emote` VALUES
(39644, 173);

UPDATE `gameobject_template` SET `flags` = 4, `data8` = 25328 WHERE `entry` = 204580;
UPDATE `gameobject` SET `phaseMask` = 8388609 WHERE `id` = 204580;

-- The Eye of Twilight
DELETE FROM `gameobject` WHERE `id` = 202697;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID + 1, 202697, 1, 616, 4988, 1, 8388609, 5199.634, -2083.403, 1281.025, 5.637414, 0, 0, -0.3173046, 0.9483237, 300, 0, 1, 0);

UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `ID` = 25300;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (20, 19) AND `SourceEntry` = 25300;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19, 0, 25300, 1, 8, 25280, 0, 0, 0, '', "The Eye of Twilight - Quest Requirements"),
(19, 0, 25300, 2, 8, 25279, 0, 0, 0, '', "The Eye of Twilight - Quest Requirements"),
(20, 0, 25300, 1, 8, 25280, 0, 0, 0, '', "The Eye of Twilight - Quest Requirements"),
(20, 0, 25300, 2, 8, 25279, 0, 0, 0, '', "The Eye of Twilight - Quest Requirements");

-- Mastering Puppets
UPDATE `gameobject` SET `phaseMask` = 8388609 WHERE `id` IN (202712, 202723);
UPDATE `creature` SET `phaseMask` = 8388609 WHERE `id` IN (39730, 39737, 39738, 39736);

-- From the Mouth of Madness
UPDATE `gameobject` SET `phaseMask` = 8388609 WHERE `id` IN (202705, 202703, 202702);
UPDATE `quest_template` SET `ExclusiveGroup` = 0 WHERE `ID` IN (25280, 25279);
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `ID` = 25297;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (19, 20) AND `SourceEntry` = 25297;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19, 0, 25297, 1, 8, 25280, 0, 0, 0, '', "From the Mouth of Madness - Quest Requirements"),
(19, 0, 25297, 2, 8, 25279, 0, 0, 0, '', "From the Mouth of Madness - Quest Requirements"),
(20, 0, 25297, 1, 8, 25280, 0, 0, 0, '', "From the Mouth of Madness - Quest Requirements"),
(20, 0, 25297, 2, 8, 25279, 0, 0, 0, '', "From the Mouth of Madness - Quest Requirements");

-- Into the Maw
UPDATE `quest_template` SET `ExclusiveGroup` = -25352 WHERE `ID` IN (25352, 25353);
UPDATE `quest_template` SET `ExclusiveGroup` = -25354 WHERE `ID` IN (25354, 25355);

UPDATE `quest_template` SET `ExclusiveGroup` = 25618, `PrevQuestId` = 25352 WHERE `ID` IN (25618, 25623);
UPDATE `quest_template` SET `ExclusiveGroup` = 25617, `PrevQuestId` = 25354 WHERE `ID` IN (25617, 25624);

-- Aviana's Legacy
DELETE FROM `creature_queststarter` WHERE `quest` = 27874;
INSERT INTO `creature_queststarter` VALUES
(46987, 27874),
(46998, 27874),
(40289, 27874),
(47002, 27874);

UPDATE `creature_template` SET `npcflag` = 3 WHERE `entry` IN (46987, 46998, 40289, 47002);
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `ID` = 27874;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (20, 19) AND `SourceEntry` = 27874;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19, 0, 27874, 0, 8, 25611, 0, 0, 0, '', "The Fires of Mount Hyjal - Quest Requirements"),
(20, 0, 27874, 0, 8, 25611, 0, 0, 0, '', "The Fires of Mount Hyjal - Quest Requirements");

-- Cindermaul the Portal Master
UPDATE `quest_template` SET `ExclusiveGroup` = -25575 WHERE `ID` IN (25575, 25576, 25577);
UPDATE `quest_template` SET `PrevQuestId` = 25575 WHERE `ID` = 25599;

-- The Fires of Mount Hyjal
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `ID` = 25630;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (20, 19) AND `SourceEntry` = 25630;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19, 0, 25630, 0, 8, 25611, 0, 0, 0, '', "The Fires of Mount Hyjal - Quest Requirements"),
(20, 0, 25630, 0, 8, 25611, 0, 0, 0, '', "The Fires of Mount Hyjal - Quest Requirements");

-- Crushing the Cores / Rage of the Wolf Ancient / Forged of Shadow and Flame
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `ID` IN (25577, 25576, 25575);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (20, 19) AND `SourceEntry` IN (25577, 25576, 25575);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19, 0, 25577, 1, 8, 25618, 0, 0, 0, '', "Crushing the Cores - Quest Requirements"),
(19, 0, 25577, 2, 8, 25623, 0, 0, 0, '', "Crushing the Cores - Quest Requirements"),
(19, 0, 25577, 3, 8, 25617, 0, 0, 0, '', "Crushing the Cores - Quest Requirements"),
(19, 0, 25577, 4, 8, 25624, 0, 0, 0, '', "Crushing the Cores - Quest Requirements"),
(19, 0, 25576, 1, 8, 25618, 0, 0, 0, '', "Rage of the Wolf Ancient - Quest Requirements"),
(19, 0, 25576, 2, 8, 25623, 0, 0, 0, '', "Rage of the Wolf Ancient - Quest Requirements"),
(19, 0, 25576, 3, 8, 25617, 0, 0, 0, '', "Rage of the Wolf Ancient - Quest Requirements"),
(19, 0, 25576, 4, 8, 25624, 0, 0, 0, '', "Rage of the Wolf Ancient - Quest Requirements"),
(19, 0, 25575, 1, 8, 25618, 0, 0, 0, '', "Forged of Shadow and Flame - Quest Requirements"),
(19, 0, 25575, 2, 8, 25623, 0, 0, 0, '', "Forged of Shadow and Flame - Quest Requirements"),
(19, 0, 25575, 3, 8, 25617, 0, 0, 0, '', "Forged of Shadow and Flame - Quest Requirements"),
(19, 0, 25575, 4, 8, 25624, 0, 0, 0, '', "Forged of Shadow and Flame - Quest Requirements"),
(20, 0, 25577, 1, 8, 25618, 0, 0, 0, '', "Crushing the Cores - Quest Requirements"),
(20, 0, 25577, 2, 8, 25623, 0, 0, 0, '', "Crushing the Cores - Quest Requirements"),
(20, 0, 25577, 3, 8, 25617, 0, 0, 0, '', "Crushing the Cores - Quest Requirements"),
(20, 0, 25577, 4, 8, 25624, 0, 0, 0, '', "Crushing the Cores - Quest Requirements"),
(20, 0, 25576, 1, 8, 25618, 0, 0, 0, '', "Rage of the Wolf Ancient - Quest Requirements"),
(20, 0, 25576, 2, 8, 25623, 0, 0, 0, '', "Rage of the Wolf Ancient - Quest Requirements"),
(20, 0, 25576, 3, 8, 25617, 0, 0, 0, '', "Rage of the Wolf Ancient - Quest Requirements"),
(20, 0, 25576, 4, 8, 25624, 0, 0, 0, '', "Rage of the Wolf Ancient - Quest Requirements"),
(20, 0, 25575, 1, 8, 25618, 0, 0, 0, '', "Forged of Shadow and Flame - Quest Requirements"),
(20, 0, 25575, 2, 8, 25623, 0, 0, 0, '', "Forged of Shadow and Flame - Quest Requirements"),
(20, 0, 25575, 3, 8, 25617, 0, 0, 0, '', "Forged of Shadow and Flame - Quest Requirements"),
(20, 0, 25575, 4, 8, 25624, 0, 0, 0, '', "Forged of Shadow and Flame - Quest Requirements");

-- Sweeping the Shelf / Lightning in a Bottle
UPDATE `quest_template` SET `ExclusiveGroup` = 0 WHERE `ID` IN (25278, 25277, 25298, 25312, 25332);
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `ID` IN (25352, 25354);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (20, 19) AND `SourceEntry` IN (25352, 25354, 25353, 25355);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19, 0, 25354, 0, 8, 25332, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(19, 0, 25354, 0, 8, 25312, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(19, 0, 25354, 0, 8, 25298, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(19, 0, 25354, 0, 8, 25277, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(19, 0, 25352, 0, 8, 25332, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(19, 0, 25352, 0, 8, 25312, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(19, 0, 25352, 0, 8, 25298, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(19, 0, 25352, 0, 8, 25278, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(20, 0, 25354, 0, 8, 25332, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(20, 0, 25354, 0, 8, 25312, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(20, 0, 25354, 0, 8, 25298, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(20, 0, 25354, 0, 8, 25277, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(20, 0, 25352, 0, 8, 25332, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(20, 0, 25352, 0, 8, 25312, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(20, 0, 25352, 0, 8, 25298, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),
(20, 0, 25352, 0, 8, 25278, 0, 0, 0, '', "Sweeping the Shelf - Quest Requirements"),

(19, 0, 25355, 0, 8, 25332, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(19, 0, 25355, 0, 8, 25312, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(19, 0, 25355, 0, 8, 25298, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(19, 0, 25355, 0, 8, 25277, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(19, 0, 25353, 0, 8, 25332, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(19, 0, 25353, 0, 8, 25312, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(19, 0, 25353, 0, 8, 25298, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(19, 0, 25353, 0, 8, 25278, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(20, 0, 25355, 0, 8, 25332, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(20, 0, 25355, 0, 8, 25312, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(20, 0, 25355, 0, 8, 25298, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(20, 0, 25355, 0, 8, 25277, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(20, 0, 25353, 0, 8, 25332, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(20, 0, 25353, 0, 8, 25312, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(20, 0, 25353, 0, 8, 25298, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements"),
(20, 0, 25353, 0, 8, 25278, 0, 0, 0, '', "Lightning in a Bottle - Quest Requirements");

-- The Captured Scout
UPDATE `creature_template` SET `unit_flags` = 512 WHERE `entry` = 40096;

DELETE FROM `creature` WHERE `id` = 40096;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 40096, 1, 616, 5033, 1, 1, 0, 1, 5662.06, -2818.45, 1524.383, 2.164208, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `gameobject` WHERE `id` = 202787;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID + 1, 202787, 1, 616, 5033, 1, 1, 5661.92, -2818.38, 1524.3, 2.513274, 0, 0, 0.3090171, 1, 300, 0, 1, 0);

-- End of the Supply Line / In the Rear With the Gear
UPDATE `quest_template` SET `PrevQuestId` = 25584 WHERE `ID` IN (25234, 25233);

DELETE FROM `waypoint_data` WHERE `id` = 39436;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(39436, 1, 5283.044, -2325.044, 1432.699, 0, 2000, 0, 0, 100, 0),
(39436, 2, 5294.783, -2314.616, 1433.411, 0, 0, 0, 0, 100, 0),
(39436, 3, 5321.812, -2303.734, 1436.678, 0, 0, 0, 0, 100, 0),
(39436, 4, 5334.401, -2296.526, 1437.713, 0, 2000, 0, 0, 100, 0),
(39436, 5, 5346.200, -2293.366, 1438.561, 0, 0, 0, 0, 100, 0),
(39436, 6, 5355.185, -2288.922, 1439.617, 0, 0, 0, 0, 100, 0),
(39436, 7, 5375.458, -2286.941, 1442.581, 0, 0, 0, 0, 100, 0),
(39436, 8, 5413.918, -2277.269, 1449.712, 0, 2000, 0, 0, 100, 0),
(39436, 9, 5453.478, -2300.828, 1459.120, 0, 0, 0, 0, 100, 0),
(39436, 10, 5475.909, -2326.878, 1460.977, 0, 0, 0, 0, 100, 0),
(39436, 11, 5489.719, -2374.390, 1463.301, 0, 0, 0, 0, 100, 0),
(39436, 12, 5542.669, -2435.073, 1471.089, 0, 2000, 0, 0, 100, 0),
(39436, 13, 5555.241, -2486.038, 1477.188, 0, 0, 0, 0, 100, 0),
(39436, 14, 5550.523, -2508.901, 1478.882, 0, 0, 0, 0, 100, 0),
(39436, 15, 5544.910, -2565.709, 1480.097, 0, 0, 0, 0, 100, 0),
(39436, 16, 5530.851, -2595.816, 1480.752, 0, 0, 0, 0, 100, 0),
(39436, 17, 5534.576, -2630.017, 1487.357, 0, 2000, 0, 0, 100, 0),
(39436, 18, 5540.424, -2645.878, 1489.496, 0, 0, 0, 0, 100, 0),
(39436, 19, 5573.625, -2692.597, 1491.176, 0, 0, 0, 0, 100, 0),
(39436, 20, 5578.793, -2725.446, 1497.712, 0, 0, 0, 0, 100, 0);

DELETE FROM `creature_template_path` WHERE `entry` = 39436;
INSERT INTO `creature_template_path` VALUES
(39436, 39436);

UPDATE `creature_template` SET `MovementType` = 2, `AIName` = '', `ScriptName` = "npc_twilight_proveditor" WHERE `entry` = 39436;
UPDATE `creature_template` SET `MovementType` = 0, `AIName` = '', `ScriptName` = "npc_twilight_slavedriver" WHERE `entry` = 39438;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (39436, 39438) AND `source_type` = 0;

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '' WHERE `entry` = 39431;
DELETE FROM `creature_template_aura` WHERE `entry` = 39431;
INSERT INTO `creature_template_aura` VALUES
(39431, 73918);

DELETE FROM `creature` WHERE `id` IN (39436, 39438, 39431);
DELETE FROM `gameobject` WHERE `id` = 202652;

DELETE FROM `creature_loot_template` WHERE `Item` = 52568;

-- Twilight Hunters
UPDATE `creature` SET `MovementType` = 1, `spawndist` = 5 WHERE `id` = 39437;
UPDATE `creature` SET `spawntimesecs` = 40 WHERE `id` = 39588;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_twilight_hunter" WHERE `entry` = 39437;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 39437 AND `source_type` = 0;

DELETE FROM `creature_text` WHERE `entry` = 39437;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39437, 0, 0, "De Hammer be hungry for ya, mon.", 12, 0, 100, 0, 0, 0, ''),
(39437, 0, 1, "Ya be lookin' good... in a stew.", 12, 0, 100, 0, 0, 0, ''),
(39437, 0, 2, "Dey gonna make a fine stew outta ya, mon.", 12, 0, 100, 0, 0, 0, ''),
(39437, 0, 3, "Always be room in de pot for more!", 12, 0, 100, 0, 0, 0, ''),
(39437, 0, 4, "If ya be lucky, dey eat your head first....", 12, 0, 100, 0, 0, 0, ''),
(39437, 0, 5, "Me kill you with da truffle shuffle!", 12, 0, 100, 0, 0, 0, ''),
(39437, 0, 6, "Uh oh! You be in double truffle-shuffle trouble now!", 12, 0, 100, 0, 0, 0, ''),
(39437, 1, 0, "Yay! Dinner come to ME!", 12, 0, 100, 0, 0, 0, ''),
(39437, 2, 0, "Mmm... yum yums!", 12, 0, 100, 0, 0, 0, '');

-- Return to Duskwhisper
UPDATE `quest_template` SET `SourceSpellId` = 74334 WHERE `ID` = 25312;

UPDATE `creature_template` SET `unit_flags` = 512, `ScriptName` = "npc_eye_of_twilight_illusion" WHERE `entry` = 39765;

DELETE FROM `spell_target_position` WHERE `id` = 74315;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(74315, 0, 1, 5199.61, -2083.39, 1281.417, 2.744975);

DELETE FROM `creature_text` WHERE `entry` IN (39765, 39643);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39643, 0, 0, "What are your orders, Eye of Twilight?", 12, 0, 100, 0, 0, 0, ''),
(39765, 0, 0, "I am the Eye of Twilight... Behold your new master!", 12, 0, 100, 1, 0, 0, ''),
(39765, 1, 0, "Your work in Hyjal is done - return from whence you came.", 12, 0, 100, 1, 0, 0, ''),
(39765, 2, 0, "Kill anyone who tells you otherwise. So sayeth the Eye!", 12, 0, 100, 1, 0, 0, '');

DELETE FROM `creature_template_aura` WHERE `entry` = 39765;
INSERT INTO `creature_template_aura` VALUES
(39765, 47840),
(39765, 74332);

-- Twilight Stormcaller
UPDATE `creature_template` SET `modelid3` = 0 WHERE `entry` = 39843;
/*---------------------------------------------------------------------------------------------------------------*/
/*                                               Shrine of Aviana                                                */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `creature` WHERE `id` IN (41008, 43494, 41006, 43487, 40997, 43495, 41004, 41005, 43493, 50070, 50080, 50079);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
-- (@GUID + 1, 41008, 1, 1, 1, 5367.34, -2187.959, 1291.637, 2.713, 60, 0, 0),
(@GUID + 2, 41008, 1, 616, 4990, 1, 1, 4874.26, -2801.27, 1441.843, 6.038839, 60, 0, 0),
(@GUID + 3, 41008, 1, 616, 4990, 1, 1, 4872.84, -2808.4, 1441.823, 0, 60, 0, 0),
(@GUID + 4, 41008, 1, 616, 4990, 1, 1, 4857.492, -2842.731, 1469.803, 6.161012, 60, 0, 0),
(@GUID + 5, 41008, 1, 616, 4990, 1, 1, 4895.388, -2803.109, 1437.758, 2.6179940, 60, 0, 0),
(@GUID + 6, 41008, 1, 616, 4990, 1, 1, 4896.383, -2761.731, 1437.686, 0.5235988, 60, 0, 0),
(@GUID + 7, 41008, 1, 616, 4990, 1, 1, 4891.384, -2787.898, 1461.765, 1.413717, 60, 0, 0),
(@GUID + 8, 41008, 1, 616, 4990, 1, 1, 4901.624, -2791.188, 1461.766, 1.413717, 60, 0, 0),
(@GUID + 9, 41008, 1, 616, 4990, 1, 1, 4850.638, -2815.918, 1512.254, 0.8028514, 60, 0, 0),
(@GUID + 10, 41008, 1, 616, 4990, 1, 1, 4914.232, -2813.285, 1495.95, 5.899213, 60, 0, 0),
(@GUID + 11, 41008, 1, 616, 4990, 1, 1, 4900.375, -2759.953, 1452.298, 6.126106, 60, 0, 0),
(@GUID + 12, 41008, 1, 616, 4990, 1, 1, 4897.161, -2745.491, 1437.678, 2.687807, 60, 0, 0),
(@GUID + 13, 41008, 1, 616, 4990, 1, 1, 4907.751, -2771.536, 1437.71, 2.181662, 60, 0, 0),
(@GUID + 14, 41008, 1, 616, 4990, 1, 1, 4902.313, -2761.413, 1452.298, 1.850049, 60, 0, 0),
(@GUID + 15, 41008, 1, 616, 4990, 1, 1, 4929.677, -2715.76, 1435.01, 1.413717, 60, 0, 0),
(@GUID + 16, 41008, 1, 616, 4990, 1, 1, 4915.016, -2710.781, 1434.856, 1.082104, 60, 0, 0),
(@GUID + 17, 41008, 1, 616, 4990, 1, 1, 4969.882, -2833.514, 1441.967, 1.099557, 60, 0, 0),
(@GUID + 18, 41008, 1, 616, 4990, 1, 1, 4955.181, -2747.806, 1434.909, 0.2617994, 60, 0, 0),
(@GUID + 19, 41008, 1, 616, 4990, 1, 1, 4875.723, -2786.224, 1508.231, 1.762783, 60, 0, 0),
(@GUID + 20, 41008, 1, 616, 4990, 1, 1, 4927.207, -2703.62, 1432.659, 1.328415, 60, 0, 2), -- WP
(@GUID + 21, 41008, 1, 616, 4990, 1, 1, 4866.319, -2790.089, 1510.485, 1.902409, 60, 0, 0),
(@GUID + 22, 41008, 1, 616, 4990, 1, 1, 4873.47, -2816.318, 1512.279, 2.495821, 60, 0, 0),
(@GUID + 23, 41008, 1, 616, 4990, 1, 1, 4871.359, -2838.429, 1470.589, 2.499131, 60, 0, 2), -- WP
(@GUID + 24, 41008, 1, 616, 4990, 1, 1, 4958.985, -2767.743, 1436.009, 4.655914, 60, 0, 2), -- WP
(@GUID + 25, 43494, 1, 616, 4990, 1, 1, 4915.56, -2702.52, 1433.493, 0.4712389, 60, 0, 0),
-- (@GUID + 26, 35845, 1, 1, 1, 4879.108, -2804.891, 1443.115, 0.3490658, 60, 0, 0),
(@GUID + 27, 41006, 1, 616, 4990, 1, 1, 4908.729, -2720.05, 1438.58, 0.296706, 60, 0, 0),
(@GUID + 28, 43487, 1, 616, 4990, 1, 1, 4900.89, -2739.06, 1437.683, 5.637414, 60, 0, 0),
(@GUID + 29, 40997, 1, 616, 4990, 1, 1, 4896.813, -2777.96, 1460.659, 0.3316126, 60, 0, 0),
(@GUID + 30, 43495, 1, 616, 4990, 1, 1, 4924.59, -2740.14, 1437.723, 2.076942, 60, 0, 0),
(@GUID + 31, 41004, 1, 616, 4990, 1, 1, 4914.411, -2749.243, 1437.709, 0.5585054, 60, 0, 0),
(@GUID + 32, 41005, 1, 616, 4990, 1, 1, 4886.777, -2815.936, 1437.756, 1.37881, 60, 0, 0),
(@GUID + 33, 43493, 1, 616, 4990, 1, 1, 4881.49, -2804.94, 1437.753, 5.51524, 60, 0, 0),
(@GUID + 34, 41006, 1, 616, 4990, 1, 1, 4192.761, -2321.214, 1148.047, 3.647738, 60, 0, 0);

-- Guards
DELETE FROM `waypoint_data` WHERE `id` IN (@GUID + 20, @GUID + 23, @GUID + 24);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(@GUID + 20, 1, 4963.538, -2671.371, 1425.496, 0, 0, 0, 0, 100, 0),
(@GUID + 20, 2, 4972.533, -2659.927, 1424.326, 0, 0, 0, 0, 100, 0),
(@GUID + 20, 3, 4978.234, -2659.927, 1424.325, 0, 0, 0, 0, 100, 0),
(@GUID + 20, 4, 4976.735, -2600.789, 1423.845, 0, 0, 0, 0, 100, 0),
(@GUID + 20, 5, 4978.234, -2659.927, 1424.325, 0, 8000, 0, 0, 100, 0),
(@GUID + 20, 6, 4972.533, -2659.927, 1424.326, 0, 0, 0, 0, 100, 0),
(@GUID + 20, 7, 4963.538, -2671.371, 1425.496, 0, 0, 0, 0, 100, 0),
(@GUID + 20, 8, 4927.207, -2703.62, 1432.659, 1.328, 8000, 0, 0, 100, 0),
(@GUID + 23, 1, 4884.788, -2843.122, 1476.622, 0, 0, 0, 0, 100, 0),
(@GUID + 23, 2, 4896.474, -2842.22, 1481.163, 0, 0, 0, 0, 100, 0),
(@GUID + 23, 3, 4908.01, -2838.191, 1485.752, 0, 0, 0, 0, 100, 0),
(@GUID + 23, 4, 4914.838, -2833.986, 1488.762, 0, 0, 0, 0, 100, 0),
(@GUID + 23, 5, 4921.34, -2827.872, 1491.813, 0, 0, 0, 0, 100, 0),
(@GUID + 23, 6, 4926.141, -2821.191, 1494.26, 0, 0, 0, 0, 100, 0),
(@GUID + 23, 7, 4928.972, -2815.811, 1495.414, 0, 7000, 0, 0, 100, 0),
(@GUID + 23, 8, 4926.141, -2821.191, 1494.26, 0, 0, 0, 0, 100, 0),
(@GUID + 23, 9, 4921.34, -2827.872, 1491.813, 0, 0, 0, 0, 100, 0),
(@GUID + 23, 10, 4914.838, -2833.986, 1488.762, 0, 0, 0, 0, 100, 0),
(@GUID + 23, 11, 4908.01, -2838.191, 1485.752, 0, 0, 0, 0, 100, 0),
(@GUID + 23, 12, 4896.474, -2842.22, 1481.163, 0, 0, 0, 0, 100, 0),
(@GUID + 23, 13, 4884.788, -2843.122, 1476.622, 0, 0, 0, 0, 100, 0),
(@GUID + 23, 14, 4871.359, -2838.429, 1470.589, 0, 7000, 0, 0, 100, 0),
(@GUID + 24, 1, 4961.768, -2782.498, 1436.892, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 2, 4965.985, -2797.523, 1437.783, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 3, 4969.794, -2812.134, 1439.344, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 4, 4972.303, -2823.297, 1440.933, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 5, 4969.794, -2812.134, 1439.344, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 6, 4965.985, -2797.523, 1437.783, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 7, 4958.985, -2767.743, 1436.009, 0, 0, 0, 0, 100, 0);

DELETE FROM `creature_path` WHERE `guid` IN (@GUID + 20, @GUID + 23, @GUID + 24);
INSERT INTO `creature_path` VALUES
(@GUID + 20, @GUID + 20),
(@GUID + 23, @GUID + 23),
(@GUID + 24, @GUID + 24);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 41008 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(41008, 0, 0, 0, 9, 1, 100, 0, 0, 40, 3400, 4700, 11, 9739, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Cast bolt"),
(41008, 0, 1, 0, 0, 1, 100, 0, 3000, 6000, 17800, 19200, 11, 6950, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Cast Faerie Fire"),
(41008, 0, 2, 0, 0, 1, 100, 0, 9900, 9900, 11200, 21300, 11, 77345, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Cast Stormcall"),
(41008, 0, 3, 0, 2, 1, 100, 1, 0, 45, 0, 0, 11, 77066, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Cast Healing Touch at 45% HP");

UPDATE `creature_template` SET `faction` = 2309, `minlevel` = 82, `maxlevel` = 82 WHERE `entry` = 41008;

-- Thisalee
UPDATE `creature_template` SET `unit_flags` = 33536, `InhabitType` = 4 WHERE `entry` = 41006;

-- -- At Aviana's Shrine
DELETE FROM `creature_bytes` WHERE `guid` = @GUID + 27;
INSERT INTO `creature_bytes` VALUES
(@GUID + 27, 0, 65536);
DELETE FROM `creature_emote` WHERE `guid` = @GUID + 27;
INSERT INTO `creature_emote` VALUES
(@GUID + 27, 426);
DELETE FROM `creature_aura` WHERE `guid` = @GUID + 27;
INSERT INTO `creature_aura` VALUES
(@GUID + 27, 49414); -- Generic Quest Invisibility 1

-- -- At Sethria's Roost
DELETE FROM `creature_bytes` WHERE `guid` = @GUID + 34;
INSERT INTO `creature_bytes` VALUES
(@GUID + 34, 1, 1);

DELETE FROM `creature_emote` WHERE `guid` = @GUID + 34;
INSERT INTO `creature_emote` VALUES
(@GUID + 34, 433);

DELETE FROM `creature_aura` WHERE `guid` = @GUID + 34;
INSERT INTO `creature_aura` VALUES
(@GUID + 34, 49415); -- Generic Quest Invisibility 2

-- Spell Area
DELETE FROM `spell_area` WHERE `area` IN (4990, 5087);
DELETE FROM `spell_area` WHERE `spell` IN (77402, 77403);
INSERT INTO `spell_area` VALUES
(49416, 4990, 0, 25740, 0, 0, 2, 1, 0, 1), -- Thisalee (Shrine of Aviana)
(77402, 4990, 25807, 0, 0, 0, 2, 1, 8, 0), -- Aviana's Egg (Shrine of Aviana)
(77403, 4990, 25807, 0, 0, 0, 2, 1, 66, 0), -- Aviana (Shrine of Aviana)
(49417, 5087, 25740, 0, 0, 0, 2, 1, 74, 0); -- Thisalee (Sethria's Roost)

-- Choluna's Gossip
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (11546, 11547, 11548);
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`, `box_text`) VALUES
(11546, 0, 0, "Tell me about Aviana.", 1, 1, 11547, 0, 0, 0, 0, ''),
(11547, 0, 0, "You speak in the past tense. What happened to her?", 1, 1, 11548, 0, 0, 0, 0, ''),
(11548, 0, 0, "What became of her?", 1, 1, 11549, 0, 0, 0, 0, '');

-- An Offering for Aviana (25663)
UPDATE `creature_template` SET `ScriptName` = "npc_mysterious_winged_spirit" WHERE `entry` = 41068;

DELETE FROM `spell_target_position` WHERE `id` IN (76724);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(76724, 0, 1, 4940.77, -2642.173, 1428.572, 5.694);
 
 DELETE FROM `creature_text` WHERE `entry` = 41068;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(41068, 0, 0, "A %s appears above the circle, hazy and indistinct.", 16, 0, 100, 0, 0, 0, ''),
(41068, 1, 0, "Come ... closer ... $c. They are ... pulling me away ...", 12, 0, 100, 0, 0, 20748, '');

-- A Prayer and a Wing (25664)
DELETE FROM `gameobject` WHERE `id` = 203169;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID + 1, 203169, 1, 616, 5022, 1, 33554433, 5141.39, -2637.58, 1623.29, 0, 0, 0, 0, 1, 300, 0, 1, 0),
(@GUID + 2, 203169, 1, 616, 5022, 1, 33554433, 5144.14, -2594.58, 1637.64, 0, 0, 0, 0, 1, 300, 0, 1, 0),
(@GUID + 3, 203169, 1, 616, 5022, 1, 33554433, 5115.51, -2820.17, 1660.46, 0, 0, 0, 0, 1, 300, 0, 1, 0),
(@GUID + 4, 203169, 1, 616, 5022, 1, 33554433, 4997.45, -2443.52, 1563.31, 0, 0, 0, 0, 1, 300, 0, 1, 0),
(@GUID + 5, 203169, 1, 616, 5022, 1, 33554433, 5019.691, -3032.854, 1725.822, 0, 0, 0, 0, 1, 300, 0, 1, 0);

DELETE FROM `creature` WHERE `id` = 41084;

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_blaithe" WHERE `entry` = 41084;

DELETE FROM `spell_script_names` WHERE `spell_id` = 76759;
INSERT INTO `spell_script_names` VALUES
(76759, "spell_calling_blaithe");

DELETE FROM `spell_target_position` WHERE `id` IN (76787, 76796);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(76787, 0, 1, 4887.21, -2808.92, 1437.753, 4.52082),
(76796, 0, 1, 4870.61, -2811.32, 1437.753, 0.4537856);

DELETE FROM `creature_template_aura` WHERE `entry` IN (41092, 41089);
INSERT INTO `creature_template_aura` VALUES
(41092, 69676),
(41092, 76791),
(41089, 69676);

DELETE FROM `creature_text` WHERE `entry` = 41089;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(41089, 0, 0, "This is the one. The ancient will be ours.", 12, 0, 100, 1, 0, 0, ''),
(41089, 1, 0, "Take the others to the Firelands Hatchery! Soon we will possess the skies.", 12, 0, 100, 25, 0, 20748, '');

DELETE FROM `creature_text` WHERE `entry` = 41005;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(41005, 0, 0, "Mother of all winged creatures, hear my prayer and reveal yourself... a vision! What could this mean, $N? I will report this to Omnuron.", 12, 0, 100, 1, 0, 0, '');

UPDATE `creature_template` SET `ScriptName` = "npc_vision_of_sethria" WHERE `entry` = 41089;

-- The Wormwing Problem
UPDATE `creature` SET `spawndist` = 5, `MovementType` = 1 WHERE `id` = 41027;
UPDATE `creature` SET `spawndist` = 3, `MovementType` = 1 WHERE `id` = 41028;
UPDATE `creature_template` SET `InhabitType` = 5 WHERE `entry` IN (41027, 41028);

-- Scrambling for Eggs
DELETE FROM `gameobject` WHERE `id` = 203143;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID + 1, 203143, 1, 616, 5022, 1, 33554433, 4874.755, -2279.239, 1329.170, 6.216, 0, 0, 0.0336997, -0.999432, 180, 0, 1, 0),
(@GUID + 2, 203143, 1, 616, 5022, 1, 33554433, 4887.160, -2295.170, 1326.250, 5.811, 0, 0, 0.233764, -0.972293, 180, 0, 1, 0),
(@GUID + 3, 203143, 1, 616, 5022, 1, 33554433, 4886.030, -2309.190, 1324.110, 5.458, 0, 0, 0.40105, -0.916056, 180, 0, 1, 0),
(@GUID + 4, 203143, 1, 616, 5022, 1, 33554433, 4874.558, -2340.762, 1318.455, 5.046, 0, 0, 0.580084, -0.814557, 180, 0, 1, 0),
(@GUID + 5, 203143, 1, 616, 5022, 1, 33554433, 4945.940, -2497.270, 1437.440, 5.238, 0, 0, 0.499158, -0.866511, 180, 0, 1, 0),
(@GUID + 6, 203143, 1, 616, 5022, 1, 33554433, 4990.420, -2480.220, 1453.990, 0.054, 0, 0, 0.0271486, 0.999631, 180, 0, 1, 0),
(@GUID + 7, 203143, 1, 616, 5022, 1, 33554433, 4967.480, -2536.400, 1429.850, 4.046, 0, 0, 0.899552, -0.436814, 180, 0, 1, 0),
(@GUID + 8, 203143, 1, 616, 5022, 1, 33554433, 4932.660, -2539.570, 1433.590, 4.317, 0, 0, 0.83231, -0.554311, 180, 0, 1, 0),
(@GUID + 9, 203143, 1, 616, 5022, 1, 33554433, 4923.174, -2569.101, 1430.781, 4.584, 0, 0, 0.751111, -0.660176, 180, 0, 1, 0),
(@GUID + 10, 203143, 1, 616, 5022, 1, 33554433, 4919.710, -2475.120, 1441.480, 1.670, 0, 0, 0.741254, 0.671225, 180, 0, 1, 0),
(@GUID + 11, 203143, 1, 616, 5022, 1, 33554433, 4979.105, -2515.818, 1431.463, 6.114, 0, 0, 0.0845905, -0.996416, 180, 0, 1, 0),
(@GUID + 12, 203143, 1, 616, 5022, 1, 33554433, 4929.540, -2615.292, 1429.969, 5.329, 0, 0, 0.459118, -0.888375, 180, 0, 1, 0),
(@GUID + 13, 203143, 1, 616, 5022, 1, 33554433, 4885.963, -2694.603, 1436.030, 4.669, 0, 0, 0.722125, -0.691763, 180, 0, 1, 0),
(@GUID + 14, 203143, 1, 616, 5022, 1, 33554433, 4932.910, -2448.420, 1441.610, 2.093, 0, 0, 0.865761, 0.500457, 180, 0, 1, 0),
(@GUID + 15, 203143, 1, 616, 5022, 1, 33554433, 4947.530, -2428.210, 1453.520, 4.701, 0, 0, 0.711171, -0.703019, 180, 0, 1, 0),
(@GUID + 16, 203143, 1, 616, 5022, 1, 33554433, 5034.650, -2590.960, 1428.050, 5.255, 0, 0, 0.491933, -0.870633, 180, 0, 1, 0),
(@GUID + 17, 203143, 1, 616, 4990, 1, 33554433, 5031.840, -2635.150, 1428.560, 5.549, 0, 0, 0.358859, -0.933392, 180, 0, 1, 0),
(@GUID + 18, 203143, 1, 616, 5022, 1, 33554433, 4869.450, -2463.240, 1330.570, 4.515, 0, 0, 0.773428, -0.633884, 180, 0, 1, 0);

-- A Bird in Hand (25731)
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 41169, `RequiredNpcOrGo2` = 41170, `RequiredNpcOrGoCount1` = 1, `RequiredNpcOrGoCount2` = 1 WHERE `Id` = 25731;

UPDATE `gameobject_template` SET `AIName` = '', `ScriptName` = "go_harpy_signal_fire" WHERE `entry` = 203187;
UPDATE `creature_template` SET `VehicleId` = 809 WHERE `entry` = 41114;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '' WHERE `entry` = 41114;
UPDATE `creature_template` SET `DamageModifier` = 2 WHERE `entry` = 41112;

DELETE FROM `creature` WHERE `id` = 41114;

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (11461, 11462, 11463, 11464);
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`, `box_text`) VALUES
(11461, 0, 0, "<Soften her up.>", 1, 1, 0, 0, 0, 0, 0, ''),
(11461, 1, 0, "Why are you stealing eggs?", 1, 1, 0, 0, 0, 0, 0, ''),
(11462, 0, 0, "Who? Who are you giving the eggs to?", 1, 1, 0, 0, 0, 0, 0, ''),
(11463, 0, 0, "Brood of the Earth-Warder... you answer to a black dragon? Give me a name!", 1, 1, 0, 0, 0, 0, 0, ''),
(11464, 0, 0, "<Order Thisalee to kill the harpy.>", 1, 1, 0, 0, 0, 0, 0, ''),
(11464, 1, 0, "<Ask Thisalee to release the harpy.>", 1, 1, 0, 0, 0, 0, 0, '');

DELETE FROM `creature_text` WHERE `entry` = 41114;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(41114, 0, 0, "Gotcha Chickenlips! You'd best get talky, or I'll get stabby.", 12, 0, 100, 1, 0, 0, ''),
(41114, 1, 0, "We don't need to tell Omnuron about this.", 12, 0, 100, 1, 0, 0, ''),
(41114, 1, 1, "Easy, $n. We still need the info.", 12, 0, 100, 1, 0, 0, ''),
(41114, 1, 2, "Hey, you don't waste any time.", 12, 0, 100, 1, 0, 0, ''),
(41114, 1, 3, "There's more where that came from, Marion!", 12, 0, 100, 1, 0, 0, ''),
(41114, 1, 4, "Brutal!", 12, 0, 100, 1, 0, 0, ''),
(41114, 1, 5, "Wait, was I supposed to be the good cop?", 12, 0, 100, 1, 0, 0, ''),
(41114, 1, 6, "I'm not sure that's strictly necessary.", 12, 0, 100, 1, 0, 0, ''),
(41114, 2, 0, "You're my kind of $c, $n! We're finished with this filth.", 12, 0, 100, 1, 0, 0, ''),
(41114, 3, 0, "You're a better person than I, $n. But I suppose the harpies are just pawns here.", 12, 0, 100, 1, 0, 0, ''),
(41114, 4, 0, "Meet me back at Aviana's Shrine, $n!", 12, 0, 100, 1, 0, 0, '');

DELETE FROM `creature_text` WHERE `entry` = 41112;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(41112, 0, 0, "Step away from there, $c!", 12, 0, 100, 1, 0, 0, '');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 76893;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 76893, 0, 31, 3, 41112, 0, 0, '', "Backhand Target Entry Condition");

UPDATE `gameobject` SET `phaseMask` = 33554433 WHERE `id` = 203187;

-- Fact-Finding Mission (25740)
UPDATE `quest_template` SET `NextQuestId` = 0, `ExclusiveGroup` = -25664 WHERE `Id` IN (25664, 25731); 
UPDATE `quest_template` SET `PrevQuestId` = 25664 WHERE `Id` = 25740;

-- A Gap in Their Armor (25758)
DELETE FROM `gameobject` WHERE `id` IN (203197, 203198);
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@GUID + 1, 203197, 1, 616, 5087, 1, 1, 4041.858, -2271.472, 1132.151, 1.815142, 0, 0, 0.7880106, 0.6156617, 40, 0, 1),
(@GUID + 2, 203197, 1, 616, 5087, 1, 1, 4026.655, -2238.252, 1130.159, 2.216565, 0, 0, 0.8949337, 0.4461992, 40, 0, 1),
(@GUID + 3, 203197, 1, 616, 5087, 1, 1, 4003.966, -2239.786, 1129.053, 1.815142, 0, 0, 0.7880106, 0.6156617, 40, 0, 1),
(@GUID + 4, 203197, 1, 616, 5087, 1, 1, 4004.490, -2254.892, 1133.921, 2.513274, 0, 0, 0.9510565, 0.3090171, 40, 0, 1),
(@GUID + 5, 203197, 1, 616, 5087, 1, 1, 3942.589, -2237.740, 1124.202, 2.740162, 0, 0, 0.9799242, 0.1993704, 40, 0, 1),
(@GUID + 6, 203197, 1, 616, 5087, 1, 1, 3940.930, -2207.790, 1125.030, 2.303831, 0, 0, 0.9135447, 0.4067384, 40, 0, 1),
(@GUID + 7, 203197, 1, 616, 5087, 1, 1, 3929.779, -2238.889, 1124.212, 1.815142, 0, 0, 0.7880106, 0.6156617, 40, 0, 1),
(@GUID + 8, 203198, 1, 616, 5087, 1, 1, 4031.314, -2269.382, 1133.182, -2.28637, 0, 0, -0.909960, 0.4146944, 40, 0, 1),
(@GUID + 9, 203198, 1, 616, 5087, 1, 1, 4036.068, -2246.516, 1134.126, 1.361356, 0, 0, 0.6293201, 0.7771462, 40, 0, 1),
(@GUID + 10, 203198, 1, 616, 5087, 1, 1, 4039.302, -2215.786, 1133.165, -1.09955, 0, 0, -0.522498, 0.8526405, 40, 0, 1),
(@GUID + 11, 203198, 1, 616, 5087, 1, 1, 3994.245, -2211.566, 1132.189, -2.28637, 0, 0, -0.909960, 0.4146944, 40, 0, 1),
(@GUID + 12, 203198, 1, 616, 5087, 1, 1, 3941.700, -2202.280, 1126.680, 2.583081, 0, 0, 0.9612608, 0.2756405, 40, 0, 1);

-- Disassembly (25761)
DELETE FROM `conditions` WHERE `SourceEntry` = 77231;
DELETE FROM `spell_script_names` WHERE `spell_id` = 77231;
INSERT INTO `spell_script_names` VALUES
(77231, "spell_pry_armor");

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_twilight_juggernaut" WHERE `entry` = 41031;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 41031 AND `source_type` = 0;

-- Egg Hunt (25764)
UPDATE `creature_template` SET `unit_flags` = 32768, `InhabitType` = 4, `AIName` = '', `ScriptName` = "npc_shadow_cloak_generator_controller", `flags_extra` = 128 WHERE `entry` = 41223;
UPDATE `creature_template` SET `unit_flags` = 32768, `InhabitType` = 4, `maxlevel` = 85, `minlevel` = 85, `VehicleId` = 814, `faction` = 2369 WHERE `entry` = 41224;
UPDATE `creature_template` SET `unit_flags` = 32768, `InhabitType` = 4, `maxlevel` = 82, `minlevel` = 82 WHERE `entry` = 41234;
UPDATE `creature_template` SET `unit_flags` = 32768, `InhabitType` = 4, `maxlevel` = 82, `minlevel` = 82 WHERE `entry` = 41243;
UPDATE `creature_template` SET `maxlevel` = 81, `minlevel` = 81, `faction` = 2253 WHERE `entry` = 41226;

DELETE FROM `creature` WHERE `id` = 41223;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@GUID + 1, 41223, 1, 616, 5087, 1, 1, 4015.790, -2205.080, 1141.070, 4.392, 60, 0, 0),
(@GUID + 2, 41223, 1, 616, 5087, 1, 1, 4051.020, -2208.930, 1140.340, 5.494, 60, 0, 0),
(@GUID + 3, 41223, 1, 616, 5087, 1, 1, 4027.230, -2292.670, 1148.960, 3.527, 60, 0, 0),
(@GUID + 4, 41223, 1, 616, 5087, 1, 1, 3964.640, -2262.810, 1141.520, 0.751, 60, 0, 0),
(@GUID + 5, 41223, 1, 616, 5087, 1, 1, 3915.630, -2207.930, 1131.190, 5.095, 60, 0, 0),
(@GUID + 6, 41223, 1, 616, 5087, 1, 1, 3864.670, -2238.080, 1146.160, 0.273, 60, 0, 0),
(@GUID + 7, 41223, 1, 616, 5087, 1, 1, 3726.530, -2258.940, 1138.330, 3.232, 60, 0, 0),
(@GUID + 8, 41223, 1, 616, 5087, 1, 1, 3647.740, -2305.990, 1089.890, 2.607, 60, 0, 0),
(@GUID + 9, 41223, 1, 616, 5087, 1, 1, 3603.600, -2279.680, 1089.120, 0.678, 60, 0, 0),
(@GUID + 10, 41223, 1, 616, 5087, 1, 1, 3605.300, -2323.800, 1099.630, 0.835, 60, 0, 0);

DELETE FROM `creature_template_aura` WHERE `entry` = 41223;
INSERT INTO `creature_template_aura` VALUES
(41223, 77286);

UPDATE `gameobject_template` SET `flags` = 4, `data1` = 25764, `data6` = 60, `ScriptName` = "go_shadow_cloak_generator" WHERE `entry` = 203208;

DELETE FROM `creature_text` WHERE `entry` = 41223;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(41223, 0, 0, "Disabling the shadow cloak reveals Aviana's Egg!", 16, 0, 100, 0, 0, 0, ''),
(41223, 1, 0, "Disabling the shadow cloak reveals one of Sethria's hatchlings!", 16, 0, 100, 0, 0, 0, ''),
(41223, 2, 0, "Defend the Egg!", 41, 0, 100, 0, 0, 0, '');

DELETE FROM `creature_text` WHERE `entry` = 41234;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(41234, 0, 0, "This is it! You've found Aviana's Egg! Keep it safe while I go get help.", 12, 0, 100, 0, 0, 0, '');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 77288;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 77288, 0, 31, 3, 41223, 0, 0, '', "Shadow Cloak Deactivated: Target Entry Condition");

-- Sethria's Demise (25776)
UPDATE `quest_template` SET `ExclusiveGroup` = -25764 WHERE `Id` IN (25764, 25761, 25746); 
UPDATE `quest_template` SET `PrevQuestId` = 25764 WHERE `Id` = 25776;

UPDATE `creature_template` SET `minlevel` = 81, `maxlevel` = 81, `faction` = 2254, `DamageModifier` = 15, `ScriptName` = "npc_sethria" WHERE `entry` IN (41255, 41261);
UPDATE `creature_template` SET `minlevel` = 81, `maxlevel` = 81, `faction` = 2254, `flags_extra` = 128 WHERE `entry` = 41942;
UPDATE `creature_template` SET `minlevel` = 82, `maxlevel` = 82, `unit_flags` = 32768, `unit_class` = 8, `InhabitType` = 4, `AIName` = '', `ScriptName` = "npc_sethria_druid_of_the_talon" WHERE `entry` = 41287;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 41287 AND `source_type` = 0;

DELETE FROM `creature_text` WHERE `entry` IN (41255, 41261, 41287);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(41255, 0, 0, "You are little more than insects! When I am done with you, I will burn your shrine to the ground!", 12, 0, 100, 15, 0, 21682, ''),
(41255, 1, 0, "You buy time... but not your lives... my hatchery remains...", 12, 0, 100, 0, 0, 21683, ''),
(41287, 0, 0, "We're coming, $N! Keep her occupied while we loop around for an attack.", 12, 0, 100, 0, 0, 0, '');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (77355, 77346);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`, `NegativeCondition`, `ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 2, 77355, 0, 31, 1, 3, 41942, 0, 0, '', "Dragon Transform: Target Entry Exclude Condition"),
(13, 2, 77355, 0, 31, 1, 3, 41255, 0, 0, '', "Dragon Transform: Target Entry Exclude Condition"),
(13, 2, 77355, 0, 31, 1, 3, 41261, 0, 0, '', "Dragon Transform: Target Entry Exclude Condition"),
(13, 1, 77346, 0, 31, 0, 3, 41261, 0, 0, '', "Signal Rocket: Target Entry Condition");

DELETE FROM `spell_script_names` WHERE `spell_id` = 77346;
INSERT INTO `spell_script_names` VALUES
(77346, "spell_thisalee_signal_rocket");

UPDATE `creature_template` SET `KillCredit1` = 41255 WHERE `entry` = 41261;

-- An Ancient Reborn (25807)
UPDATE `quest_template` SET `NextQuestIdChain` = 25807 WHERE `Id` = 25795;

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_avianas_egg" WHERE `entry` = 41300;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 41300 AND `source_type` = 0;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 77394;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`, `NegativeCondition`, `ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 2, 77394, 0, 31, 0, 3, 41300, 0, 0, '', "A Prayer for Aviana: Target Entry Condition");

DELETE FROM `creature` WHERE `id` = 41308;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(@GUID + 1, 41308, 1, 616, 4990, 1, 1, 4837.35, -2811.55, 1444.613, 0, 60, 0, 0);

DELETE FROM `creature_template_aura` WHERE `entry` = 41308;
INSERT INTO `creature_template_aura` VALUES
(41308, 60921), -- Generic Quest Invisibility 3
(41308, 76743); -- Light of Aviana

UPDATE `creature_template` SET `ScriptName` = "npc_aviana_shrine" WHERE `entry` = 41308;

DELETE FROM `creature_text` WHERE `entry` = 47002;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(47002, 0, 0, "A vision of Ysera materializes before you.", 16, 0, 100, 0, 0, 0, ''),
(47002, 1, 0, "The guardian of the skies has taken flight again! This is encouraging news, $N. But much remains undone, and we must turn our attention elsewhere...", 12, 0, 100, 1, 0, 0, '');

DELETE FROM `creature_template_bytes` WHERE `entry` = 47002;
INSERT INTO `creature_template_bytes` VALUES
(47002, 0, 33554432);
/*---------------------------------------------------------------------------------------------------------------*/
/*                                                 The Hatchery                                                  */
/*---------------------------------------------------------------------------------------------------------------*/
-- Portal
DELETE FROM `areatrigger_teleport` WHERE `id` IN (6215, 5938, 5939);
INSERT INTO `areatrigger_teleport` (`id`, `name`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(6215, "Mount Hyjal: Firelands Hatchery (Entrance)", 1, 4553.5, -2575.39, 829.58, 0.862193),
(5938, "Mount Hyjal: Firelands Hatchery (Entrance)", 1, 4553.5, -2575.39, 829.58, 0.862193),
(5939, "Mount Hyjal: Firelands Hatchery (Exit)", 1, 4537.4, -2577.99, 1123.78, 2.30204);

-- Quest Structure
UPDATE `quest_template` SET `PrevQuestId` = 25560 WHERE `ID` = 29177;

-- Templates
UPDATE `creature_template` SET `npcflag` = 16777216, `minlevel` = 80, `maxlevel` = 80, `faction` = 2233 WHERE `entry` IN (40720, 40723);
UPDATE `creature_template` SET `VehicleId` = 701, `minlevel` = 82, `maxlevel` = 82, `InhabitType` = 1, `spell1` = 74183 WHERE `entry` = 39710;
UPDATE `creature_template` SET `minlevel` = 82, `maxlevel` = 82, `faction` = 35, `ScriptName` = "npc_farden_talonstrike" WHERE `entry` = 40578;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `faction` = 1925, `InhabitType` = 5, `VehicleId` = 709 WHERE `entry` = 39833;
UPDATE `creature_template` SET `minlevel` = 81, `maxlevel` = 81, `faction` = 1925, `InhabitType` = 5 WHERE `entry` = 39835;
UPDATE `creature_template` SET `minlevel` = 81, `maxlevel` = 81, `faction` = 1925, `InhabitType` = 5, `VehicleId` = 769 WHERE `entry` = 40650;
UPDATE `creature_template` SET `minlevel` = 81, `maxlevel` = 81, `faction` = 1925, `InhabitType` = 5  WHERE `entry` = 40660;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `faction` = 190, `unit_flags` = 33554432 WHERE `entry` = 40708;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `faction` = 35, `unit_flags` = 33554944, `unit_flags2` = 34816, `flags_extra` = 0, `modelid1` = 27823, `ScriptName` = "npc_firelands_egg" WHERE `entry` = 40762;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (40720, 40723, 39833, 40650);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`, `required_seat`) VALUES
(40720, 75935, 3, 0, -1),
(40723, 75935, 3, 0, -1),
(39833, 46598, 1, 0, 0),
(40650, 46598, 1, 0, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceEntry` = 75935;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18, 40720, 75935, 0, 3, 52716, 0, 0, 0, '', "Aviana's Guardian - Spell Click Condition"),
(18, 40723, 75935, 0, 3, 52716, 0, 0, 0, '', "Aviana's Guardian - Spell Click Condition");

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (75943, 75728, 75922);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 2, 75943, 0, 31, 3, 40578, 0, 0, '', "'Mounting' Target Entry Condition"),
(13, 1, 75728, 1, 31, 3, 39833, 0, 0, '', "'Jousting Forward Attack' Target Entry Condition"),
(13, 1, 75728, 2, 31, 3, 39835, 0, 0, '', "'Jousting Forward Attack' Target Entry Condition"),
(13, 1, 75728, 3, 31, 3, 40650, 0, 0, '', "'Jousting Forward Attack' Target Entry Condition"),
(13, 1, 75728, 4, 31, 3, 40660, 0, 0, '', "'Jousting Forward Attack' Target Entry Condition"),
(13, 1, 75728, 5, 31, 3, 40762, 0, 0, '', "'Jousting Forward Attack' Target Entry Condition"),
(13, 1, 75922, 0, 31, 3, 39710, 0, 0, '', "'Searing Stone' Target Entry Condition");

DELETE FROM `areatrigger_scripts` WHERE `entry` IN (5865, 6449, 6450);
INSERT INTO `areatrigger_scripts` VALUES
(5865, "at_guardian_flag"),
(6449, "at_guardian_flag"),
(6450, "at_guardian_flag");

DELETE FROM `spell_script_names` WHERE `spell_id` IN (75729, 75935);
INSERT INTO `spell_script_names` VALUES
(75729, "spell_flying_a_guardian"),
(75935, "spell_mounting_avianas_guardian");

DELETE FROM `creature_text` WHERE `entry` = 40578;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40578, 0, 0, "Grab a Lance from the Racks", 41, 0, 100, 0, 0, 0, ''),
(40578, 1, 0, "Equip the Lance", 41, 0, 100, 0, 0, 0, ''),
(40578, 2, 0, "Mount One of Aviana's Guardians", 41, 0, 100, 0, 0, 0, ''),
(40578, 3, 0, "Press Flap to Flap Your Wings!", 41, 0, 100, 0, 0, 0, ''),
(40578, 4, 0, "Flap Your Wings Rapidly to Re-Gain Altitude!", 41, 0, 100, 0, 0, 0, ''),
(40578, 5, 0, "Wave One:", 41, 0, 100, 0, 0, 0, ''),
(40578, 6, 0, "Prepare to Joust, Buzzard Bait!", 41, 0, 100, 0, 0, 0, ''),
(40578, 7, 0, "Wave Two:", 41, 0, 100, 0, 0, 0, ''),
(40578, 8, 0, "The sky is falling!", 41, 0, 100, 0, 0, 0, ''),
(40578, 9, 0, "Egg Wave:", 41, 0, 100, 0, 0, 0, ''),
(40578, 10, 0, "Destroy the Firelands Eggs!", 41, 0, 100, 0, 0, 0, ''),
(40578, 11, 0, "Daily Wave:", 41, 0, 100, 0, 0, 0, ''),
(40578, 12, 0, "Lance in the pants!", 41, 0, 100, 0, 0, 0, ''),
(40578, 12, 1, "Lance with the devil in the pale Twilight!", 41, 0, 100, 0, 0, 0, ''),
(40578, 12, 2, "Hyjal kids, Hyjal wives! They're lancing everyone in here!", 41, 0, 100, 0, 0, 0, ''),
(40578, 12, 3, "Lancer? I hardly knew her!", 41, 0, 100, 0, 0, 0, ''),
(40578, 12, 4, "Get thee to a hatchery!", 41, 0, 100, 0, 0, 0, ''),
(40578, 12, 5, "Joust!", 41, 0, 100, 0, 0, 0, '');

-- Spawns
DELETE FROM `gameobject` WHERE `areaId` = 5050;
DELETE FROM `creature` WHERE `areaId` = 5050;

SET @PHASE_INTRO = 33554432;
SET @PHASE_WAVE_1 = 16777216;
SET @PHASE_WAVE_2 = 8388608;
SET @PHASE_EGG_WAVE = 4194304;
SET @PHASE_ALL = @PHASE_INTRO + @PHASE_WAVE_1 + @PHASE_WAVE_2 + @PHASE_EGG_WAVE + 1;

SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID + 1, 202972, 1, 616, 5050, 1, @PHASE_ALL, 4666.63, -2407.06, 752.688, 1.012289, 0, 0, 0.4848089, 0.8746201, 180, 0, 1, 0),
(@GUID + 2, 202973, 1, 616, 5050, 1, @PHASE_ALL, 4666.38, -2407.27, 756.628, 0.9773831, 0, 0, 0.469471, 0.8829479, 180, 0, 1, 0),
(@GUID + 3, 202967, 1, 616, 5050, 1, @PHASE_ALL, 4608.13, -2509.4, 828.782, -0.9599299, 0, 0, -0.4617481, 0.8870111, 180, 0, 1, 0),
(@GUID + 4, 202967, 1, 616, 5050, 1, @PHASE_ALL, 4605.44, -2505.96, 828.622, -0.802851, 0, 0, -0.3907309, 0.920505, 180, 0, 1, 0),
(@GUID + 5, 202973, 1, 616, 5050, 1, @PHASE_ALL, 4727.52, -2424.92, 799.452, 0.7504908, 0, 0, 0.3665009, 0.9304177, 180, 0, 1, 0),
(@GUID + 6, 202972, 1, 616, 5050, 1, @PHASE_ALL, 4727.86, -2424.79, 795.291, -0.8726639, 0, 0, -0.4226179, 0.9063079, 180, 0, 1, 0),
(@GUID + 7, 202972, 1, 616, 5050, 1, @PHASE_ALL, 4688.81, -2478.48, 775.846, 0.2268925, 0, 0, 0.113203, 0.9935719, 180, 0, 1, 0),
(@GUID + 8, 202973, 1, 616, 5050, 1, @PHASE_ALL, 4688.46, -2478.52, 780.103, 0.1919852, 0, 0, 0.09584522, 0.9953963, 180, 0, 1, 0);

SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 49780, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4604.621, -2585.797, 827.4847, 1.24051, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 9699, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4608.387, -2584.178, 826.8938, 6.085905, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 3, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4629.04, -2431.32, 681.1423, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 4, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4634.84, -2485.69, 681.1163, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 5, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4662.28, -2409.46, 680.9343, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 6, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4651.26, -2478.74, 680.8943, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 7, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4634.38, -2464.94, 681.0593, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 8, 40720, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4594.55, -2505.92, 828.4083, 5.497787, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 9, 40720, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4605.06, -2525.03, 829.4653, 1.884956, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 10, 40720, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4610.66, -2516.27, 829.1733, 2.600541, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 11, 40723, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4600.11, -2503.3, 827.9763, 5.253441, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 12, 40723, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4589.09, -2508.5, 828.6393, 5.72468, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 13, 40578, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4605.25, -2509.36, 828.8333, 3.944444, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 14, 40723, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4608.4, -2520.72, 829.3383, 2.303835, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 15, 46911, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4687.602, -2573.948, 816.365, 1.387293, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 16, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4644.27, -2338.36, 680.4033, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 17, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4657.14, -2389.66, 680.8163, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 18, 39859, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4692.59, -2439.3, 780.3723, 3.735005, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 19, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4716.24, -2495.97, 681.0603, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 20, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4712.59, -2529.23, 681.0613, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 21, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4686.1, -2530.17, 681.0603, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 22, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4711.9, -2458.7, 681.3633, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 23, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4753.2, -2439.57, 681.0503, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 24, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4720.2, -2428.8, 680.9413, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 25, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4742.37, -2497.59, 681.1503, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 26, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4751.89, -2528.94, 681.3183, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 27, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4698.97, -2487.64, 681.0693, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 28, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4717.4, -2379.53, 681.1393, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 29, 38821, 1, 616, 5050, 1, @PHASE_ALL, 0, 1, 4692.01, -2398.6, 681.1943, 0, 120, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 30, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4568.881, -2408.17, 744.1754, 0.9573683, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 31, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4622.445, -2425.29, 809.6432, 1.12544, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 32, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4656.319, -2425.459, 777.5263, 0.8101659, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 33, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4659.653, -2529.62, 835.9853, 5.609293, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 34, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4737.243, -2406.863, 726.4603, 3.501747, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 35, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4751.281, -2526.424, 788.6152, 2.959745, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 36, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4723.481, -2486.728, 742.9883, 3.530509, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 37, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4687.621, -2451.809, 700.7582, 6.111587, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 38, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4703.612, -2403.067, 753.9343, 3.171845, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 39, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4672.862, -2496.721, 790.5813, 0.3366378, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 40, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4551.695, -2352.998, 801.5213, 4.537572, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 41, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4719.077, -2394.384, 811.6934, 0.7234215, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 42, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4691.86, -2407.804, 703.9793, 3.001298, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 43, 39833, 1, 616, 5050, 1, @PHASE_WAVE_1, 0, 1, 4644.836, -2363.836, 767.2222, 2.730451, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),

(@GUID + 44, 40650, 1, 616, 5050, 1, @PHASE_WAVE_2, 0, 1, 4754.344, -2555.197, 748.1993, 0.1884265, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 45, 40650, 1, 616, 5050, 1, @PHASE_WAVE_2, 0, 1, 4693.89, -2552.317, 811.6863, 0.5121039, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 46, 40650, 1, 616, 5050, 1, @PHASE_WAVE_2, 0, 1, 4653.674, -2462.085, 725.0623, 4.11108, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 47, 40650, 1, 616, 5050, 1, @PHASE_WAVE_2, 0, 1, 4645.775, -2403.818, 712.1243, 3.989, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 48, 40650, 1, 616, 5050, 1, @PHASE_WAVE_2, 0, 1, 4703.167, -2426.847, 754.7483, 4.505718, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 49, 40650, 1, 616, 5050, 1, @PHASE_WAVE_2, 0, 1, 4677.805, -2409.467, 803.6023, 2.558333, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 50, 40650, 1, 616, 5050, 1, @PHASE_WAVE_2, 0, 1, 4780.4, -2502.975, 800.0944, 2.702396, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 51, 40650, 1, 616, 5050, 1, @PHASE_WAVE_2, 0, 1, 4612.106, -2375.729, 766.7963, 4.006491, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 52, 40650, 1, 616, 5050, 1, @PHASE_WAVE_2, 0, 1, 4599.139, -2390.982, 775.7564, 5.938984, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 53, 40650, 1, 616, 5050, 1, @PHASE_WAVE_2, 0, 1, 4700.429, -2370.859, 760.1473, 3.890049, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 54, 40650, 1, 616, 5050, 1, @PHASE_WAVE_2, 0, 1, 4681.416, -2372.677, 787.2563, 3.941926, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 55, 40650, 1, 616, 5050, 1, @PHASE_WAVE_2, 0, 1, 4738.058, -2449.151, 714.9634, 2.827885, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),

(@GUID + 56, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4627.27, -2554.36, 741.1803, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 57, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4608.47, -2559.24, 737.7373, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 58, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4608.79, -2561.52, 738.1013, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 59, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4632.5, -2567.44, 742.5673, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 60, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4632.45, -2562.58, 742.5953, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 61, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4641.85, -2563.93, 744.5833, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 62, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4766.43, -2560.05, 736.9423, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 63, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4774.74, -2553.34, 736.3413, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 64, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4763.39, -2544.93, 733.2913, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 65, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4773.94, -2550.61, 735.8893, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 66, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4663.75, -2499.05, 687.5923, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 67, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4666.36, -2497.31, 687.2283, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 68, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4572.37, -2434.13, 688.1613, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 69, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4588.14, -2437.74, 688.0683, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 70, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4664.67, -2513.07, 688.1663, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 71, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4588.18, -2439.81, 687.9983, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 72, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4592.14, -2439.31, 687.7023, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 73, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4570.93, -2436.17, 688.1793, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 74, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4667, -2508.6, 688.2713, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 75, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4672.02, -2508.44, 687.9853, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 76, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4530.77, -2350.51, 780.3363, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 77, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4529.77, -2346.15, 780.3223, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 78, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4525.67, -2345.09, 780.6713, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 79, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4548.08, -2353.08, 783.4683, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 80, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4589.53, -2339.74, 783.2553, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 81, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4561.1, -2326.83, 781.0523, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 82, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4586.57, -2346.67, 784.4473, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 83, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4565.82, -2336.77, 781.1953, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 84, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4585.37, -2341.45, 783.1003, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 85, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4568.17, -2332.58, 781.0883, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 86, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4590.73, -2381.89, 726.8763, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 87, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4590.54, -2384.98, 726.6293, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 88, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4783.61, -2551, 735.5313, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 89, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4781.11, -2544.45, 733.8463, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 90, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4862.23, -2540.86, 694.2763, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 91, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4855.57, -2539.6, 694.3253, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 92, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4731.26, -2406.48, 687.5343, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 93, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4728.5, -2408.04, 686.9913, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 94, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4727.63, -2405.23, 686.8033, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 95, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4769.05, -2432.93, 681.1776, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 96, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4858.1, -2446.12, 694.3473, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 97, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4862.68, -2441.47, 694.4823, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 98, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4861.88, -2450.05, 694.2423, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 99, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4875.07, -2470.49, 694.4263, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 100, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4846.63, -2532.51, 694.5533, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 101, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4751.31, -2394.02, 687.6383, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 102, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4749.55, -2391.49, 687.4573, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 103, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4813.16, -2386.07, 717.5723, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 104, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4809.84, -2387.02, 717.3693, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 105, 40762, 1, 616, 5050, 1, @PHASE_EGG_WAVE, 0, 1, 4815.19, -2392.54, 715.8283, 0, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (39833, 40650);
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`) VALUES
(39833, 39835, 0, 0, 'Twilight Buzzard', 6, 20000),
(40650, 40660, 0, 0, 'Twilight Firebird', 6, 20000);

DELETE FROM `creature_template_aura` WHERE `entry` IN (38821, 40762);
INSERT INTO `creature_template_aura` VALUES
(38821, 76386),
(40762, 88604);

UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `ID` = 25810;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (20, 19) AND `SourceEntry` = 25810;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19, 0, 25810, 0, 8, 25807, 0, 0, 0, '', "The Hatchery Must Burn - Quest Requirements"),
(20, 0, 25810, 0, 8, 25807, 0, 0, 0, '', "The Hatchery Must Burn - Quest Requirements");

-- Area Spells
DELETE FROM `spell_area` WHERE `area` = 5050;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(75679, 5050, 25810, 25525, 0, 0, 2, 1, 74, 1),
(75703, 5050, 25525, 25544, 0, 0, 2, 1, 10, 1),
(75836, 5050, 25544, 25560, 0, 0, 2, 1, 10, 1),
(76012, 5050, 25560, 0, 0, 0, 2, 1, 10, 0),
(75836, 5050, 25560, 0, 0, 0, 2, 1, 64, 0);

-- The 'Unbeatable?' Pterodactyl: BEATEN.
UPDATE `achievement_criteria_template` SET `type` = 14 WHERE `id` = 17798;

/*---------------------------------------------------------------------------------------------------------------*/
/*                                         The Flamewake / The Inferno                                           */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `creature_terrainswap` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` IN (46910, 39939, 46911, 39974, 41504, 41507, 41396, 40107));
DELETE FROM `creature_terrainswap` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 38915 AND `areaId` = 4861);
DELETE FROM `creature` WHERE `id` IN (46910, 39939, 46911, 39974, 41504, 41507, 40107);
DELETE FROM `creature` WHERE `id` = 38915 AND `areaId` = 4861;
UPDATE `creature` SET `phaseMask` = 33554432 WHERE `areaId` = 4861; 

SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4617.740, -2650.060, 1135.720, 5.450, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 2, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4630.530, -2620.640, 1136.510, 1.649, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 3, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4634.770, -2680.510, 1143.160, 4.296, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 4, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4677.690, -2690.640, 1155.050, 0.263, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 5, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4677.820, -2632.220, 1147.080, 1.350, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 6, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4672.010, -2572.280, 1145.590, 2.886, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 7, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4599.230, -2524.310, 1122.977, 2.316, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 8, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4585.700, -2460.330, 1131.690, 0.942, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 9, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4626.250, -2457.610, 1145.610, 6.098, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 10, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4674.490, -2457.500, 1149.010, 6.255, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 11, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4705.760, -2469.300, 1153.230, 5.827, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 12, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4724.450, -2518.720, 1153.810, 3.949, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 13, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4744.150, -2571.290, 1159.670, 5.206, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 14, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4665.010, -2522.410, 1144.160, 2.669, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 15, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4528.370, -2554.050, 1124.460, 4.040, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 16, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4500.140, -2591.170, 1121.990, 2.693, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 17, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4479.580, -2557.460, 1127.860, 2.005, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 18, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4468.720, -2469.480, 1129.700, 1.530, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 19, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4506.770, -2451.830, 1132.100, 0.639, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 20, 46910, 1, 616, 4861, 1, 33554432, 0, 1, 4525.510, -2401.400, 1137.620, 1.181, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
/*
(@GUID + 21, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5031.950, -1428.340, 1333.850, 3.844, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 22, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5002.790, -1475.540, 1328.060, 4.341, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 23, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 4945.380, -1474.920, 1327.480, 2.503, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 24, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 4955.710, -1510.700, 1333.300, 5.382, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 25, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5015.700, -1529.830, 1331.800, 6.061, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 26, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5038.010, -1490.880, 1334.960, 1.019, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 27, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5081.600, -1501.130, 1342.880, 6.014, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 28, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5084.130, -1459.300, 1343.270, 2.335, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 29, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5055.780, -1403.080, 1338.650, 2.402, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 31, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5046.930, -1366.010, 1342.200, 1.581, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 32, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5069.220, -1342.910, 1348.790, 4.095, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 33, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5093.650, -1381.640, 1346.980, 5.299, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 34, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5133.540, -1463.730, 1345.530, 3.619, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 35, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5117.110, -1441.040, 1344.710, 2.437, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 36, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5123.460, -1406.960, 1347.770, 1.157, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 37, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5128.050, -1328.080, 1357.110, 2.920, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 38, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5156.220, -1329.710, 1360.260, 5.791, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 39, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5153.180, -1357.580, 1357.140, 5.147, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 40, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5185.000, -1395.670, 1356.830, 5.229, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 41, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5177.520, -1416.690, 1356.440, 4.464, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 42, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5171.810, -1460.400, 1348.620, 4.648, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 43, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 4984.910, -1447.280, 1333.690, 2.871, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
*/
(@GUID + 21, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5033.769, -1472.538, 1334.708, 3.844, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 22, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5002.790, -1475.540, 1328.702, 4.341, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 23, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 4945.380, -1474.920, 1329.500, 2.503, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 24, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 4955.710, -1510.700, 1330.727, 5.382, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 25, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5015.700, -1529.830, 1332.971, 6.061, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 26, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5038.010, -1490.880, 1334.960, 1.019, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 27, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5081.600, -1501.130, 1343.274, 6.014, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 28, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5084.130, -1459.300, 1342.115, 2.335, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 29, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5055.780, -1403.080, 1339.428, 2.402, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 31, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5040.011, -1581.459, 1333.741, 1.581, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 32, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5069.220, -1342.910, 1348.790, 4.095, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 33, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5093.650, -1381.640, 1346.809, 5.299, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 34, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5133.540, -1463.730, 1345.530, 3.619, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 35, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5117.110, -1441.040, 1345.275, 2.437, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 36, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5123.460, -1406.960, 1347.770, 1.157, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 37, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5128.050, -1328.080, 1357.110, 2.920, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 38, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5128.340, -1370.661, 1351.814, 2.831, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 39, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5153.180, -1357.580, 1356.199, 5.147, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 40, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5185.000, -1395.670, 1358.293, 5.229, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 41, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5177.520, -1416.690, 1352.970, 4.464, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 42, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 5171.810, -1460.400, 1348.620, 4.648, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 43, 39939, 1, 616, 4861, 1, 33554432, 0, 1, 4984.910, -1447.280, 1333.690, 2.871, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),

(@GUID + 44, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4712.200, -2149.510, 1201.400, 4.371, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 45, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4739.900, -2200.260, 1199.830, 5.248, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 46, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4698.550, -2259.950, 1171.760, 4.423, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 47, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4702.270, -2391.970, 1166.940, 4.961, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 48, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4665.950, -2406.630, 1155.400, 3.653, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 49, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4649.580, -2371.020, 1170.240, 1.034, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 50, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4582.220, -2412.370, 1133.400, 3.481, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 51, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4554.690, -2368.760, 1135.183, 2.149, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 52, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4532.000, -2451.490, 1136.180, 5.845, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 53, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4528.720, -2498.890, 1132.520, 3.602, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 54, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4591.770, -2585.010, 1127.010, 4.364, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 55, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4558.430, -2622.370, 1125.280, 3.873, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 56, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4527.170, -2670.240, 1106.250, 3.889, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 57, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4488.230, -2641.460, 1095.050, 2.444, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 58, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4441.250, -2659.180, 1102.370, 5.570, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 59, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4564.010, -2662.350, 1127.660, 5.915, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 60, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4607.960, -2692.220, 1142.189, 6.159, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 61, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4665.860, -2662.530, 1150.540, 0.677, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 62, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4715.340, -2639.510, 1162.780, 0.641, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 63, 46911, 1, 616, 4861, 1, 33554432, 0, 1, 4715.040, -2580.980, 1154.100, 2.428, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),

/*
(@GUID + 64, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5021.940, -1402.940, 1335.950, 0.309, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 65, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5030.750, -1396.500, 1337.200, 3.918, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 66, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5092.860, -1348.110, 1350.840, 4.985, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 67, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5110.200, -1358.590, 1350.110, 3.230, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 68, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5107.470, -1411.610, 1343.830, 5.173, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 69, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5109.160, -1461.280, 1344.050, 4.467, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 70, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5103.010, -1474.470, 1344.540, 1.235, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 71, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5149.630, -1311.030, 1364.690, 4.294, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 72, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5141.790, -1317.030, 1365.610, 0.551, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 73, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5153.580, -1318.560, 1362.420, 2.542, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
*/

(@GUID + 64, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 4911.436, -1543.447, 1334.056, 1.681, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 65, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 4916.373, -1530.184, 1333.675, 3.916, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 66, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 4903.172, -1533.925, 1334.745, 6.029, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 67, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5171.717, -1332.730, 1359.983, 3.722, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 68, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5154.613, -1335.522, 1359.048, 6.011, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 69, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5167.920, -1346.731, 1359.189, 2.022, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 70, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5023.993, -1432.913, 1334.765, 1.859, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 71, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5029.026, -1415.236, 1336.335, 3.887, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 72, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5011.406, -1417.871, 1335.024, 5.851, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 73, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 4907.615, -1481.890, 1333.197, 5.581, 120, 0, 0, 42, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 74, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5232.315, -1404.699, 1362.383, 2.841, 120, 0, 0, 42, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 75, 39974, 1, 616, 4861, 1, 33554432, 0, 1, 5156.201, -1463.513, 1348.731, 2.766, 120, 0, 0, 42, 0, 2, 0, 0, 0, 0, 1),

(@GUID + 76, 35845, 1, 616, 4861, 1, 33554432, 0, 1, 4910.672, -1535.527, 1338.265, 4.739, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 77, 35845, 1, 616, 4861, 1, 33554432, 0, 1, 5021.178, -1422.458, 1339.690, 3.264, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 78, 35845, 1, 616, 4861, 1, 33554432, 0, 1, 5163.765, -1337.871, 1363.565, 4.619, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 79, 41504, 1, 616, 4861, 1, 1, 0, 1, 4481.057, -2706.741, 1101.394, 4.520403, 300, 0, 0, 210, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 80, 41507, 1, 616, 4861, 1, 1, 0, 1, 4481.057, -2722.88, 1101.626, 2.792527, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 81, 38915, 1, 616, 4861, 1, 1, 0, 1, 4478.86, -2730.15, 1101.733, 3.926991, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `creature_terrainswap` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 81;
INSERT INTO `creature_terrainswap` VALUES
(@GUID + 1, 719),
(@GUID + 2, 719),
(@GUID + 3, 719),
(@GUID + 4, 719),
(@GUID + 5, 719),
(@GUID + 6, 719),
(@GUID + 7, 719),
(@GUID + 8, 719),
(@GUID + 9, 719),
(@GUID + 10, 719),
(@GUID + 11, 719),
(@GUID + 12, 719),
(@GUID + 13, 719),
(@GUID + 14, 719),
(@GUID + 15, 719),
(@GUID + 16, 719),
(@GUID + 17, 719),
(@GUID + 18, 719),
(@GUID + 19, 719),
(@GUID + 20, 719),
(@GUID + 21, 719),
(@GUID + 22, 719),
(@GUID + 23, 719),
(@GUID + 24, 719),
(@GUID + 25, 719),
(@GUID + 26, 719),
(@GUID + 27, 719),
(@GUID + 28, 719),
(@GUID + 29, 719),
(@GUID + 30, 719),
(@GUID + 31, 719),
(@GUID + 32, 719),
(@GUID + 33, 719),
(@GUID + 34, 719),
(@GUID + 35, 719),
(@GUID + 36, 719),
(@GUID + 37, 719),
(@GUID + 38, 719),
(@GUID + 39, 719),
(@GUID + 40, 719),
(@GUID + 41, 719),
(@GUID + 42, 719),
(@GUID + 43, 719),
(@GUID + 44, 719),
(@GUID + 45, 719),
(@GUID + 46, 719),
(@GUID + 47, 719),
(@GUID + 48, 719),
(@GUID + 49, 719),
(@GUID + 50, 719),
(@GUID + 51, 719),
(@GUID + 52, 719),
(@GUID + 53, 719),
(@GUID + 54, 719),
(@GUID + 55, 719),
(@GUID + 56, 719),
(@GUID + 57, 719),
(@GUID + 58, 719),
(@GUID + 59, 719),
(@GUID + 60, 719),
(@GUID + 61, 719),
(@GUID + 62, 719),
(@GUID + 63, 719),
(@GUID + 64, 719),
(@GUID + 65, 719),
(@GUID + 66, 719),
(@GUID + 67, 719),
(@GUID + 68, 719),
(@GUID + 69, 719),
(@GUID + 70, 719),
(@GUID + 71, 719),
(@GUID + 72, 719),
(@GUID + 73, 719),
(@GUID + 74, 719),
(@GUID + 75, 719),
(@GUID + 76, 719),
(@GUID + 77, 719),
(@GUID + 78, 719),
(@GUID + 79, 719),
(@GUID + 80, 719),
(@GUID + 81, 719);

DELETE FROM `waypoint_data` WHERE `id` IN (@GUID + 73, @GUID + 74, @GUID + 75);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(@GUID + 73, 1, 4924.298, -1501.408, 1331.759, 0, 0, 0, 0, 100, 0),
(@GUID + 73, 2, 4940.201, -1513.332, 1332.883, 0, 0, 0, 0, 100, 0),
(@GUID + 73, 3, 4970.228, -1533.305, 1329.971, 0, 0, 0, 0, 100, 0),
(@GUID + 73, 4, 5012.950, -1548.280, 1332.843, 0, 8000, 0, 0, 100, 0),
(@GUID + 73, 5, 4970.228, -1533.305, 1329.971, 0, 0, 0, 0, 100, 0),
(@GUID + 73, 6, 4940.201, -1513.332, 1332.883, 0, 0, 0, 0, 100, 0),
(@GUID + 73, 7, 4924.298, -1501.408, 1331.759, 0, 0, 0, 0, 100, 0),
(@GUID + 73, 8, 4907.615, -1481.890, 1333.197, 0, 0, 0, 0, 100, 0),
(@GUID + 74, 1, 5149.775, -1384.713, 1354.810, 0, 0, 0, 0, 100, 0),
(@GUID + 74, 2, 5108.751, -1392.990, 1347.508, 0, 8000, 0, 0, 100, 0),
(@GUID + 74, 3, 5149.775, -1384.713, 1354.810, 0, 0, 0, 0, 100, 0),
(@GUID + 74, 4, 5232.315, -1404.699, 1362.383, 0, 0, 0, 0, 100, 0),
(@GUID + 75, 1, 5123.486, -1451.098, 1346.874, 0, 0, 0, 0, 100, 0),
(@GUID + 75, 2, 5102.096, -1456.470, 1345.083, 0, 0, 0, 0, 100, 0),
(@GUID + 75, 3, 5086.835, -1483.060, 1344.917, 0, 0, 0, 0, 100, 0),
(@GUID + 75, 4, 5058.490, -1493.312, 1339.659, 0, 0, 0, 0, 100, 0),
(@GUID + 75, 5, 5037.159, -1466.994, 1335.767, 0, 8000, 0, 0, 100, 0),
(@GUID + 75, 6, 5058.490, -1493.312, 1339.659, 0, 0, 0, 0, 100, 0),
(@GUID + 75, 7, 5086.835, -1483.060, 1344.917, 0, 0, 0, 0, 100, 0),
(@GUID + 75, 8, 5102.096, -1456.470, 1345.083, 0, 0, 0, 0, 100, 0),
(@GUID + 75, 9, 5102.096, -1456.470, 1345.083, 0, 0, 0, 0, 100, 0),
(@GUID + 75, 10, 5123.486, -1451.098, 1346.874, 0, 0, 0, 0, 100, 0),
(@GUID + 75, 11, 5156.201, -1463.513, 1348.731, 0, 0, 0, 0, 100, 0);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 73 AND @GUID + 75;
INSERT INTO `creature_path` VALUES
(@GUID + 73, @GUID + 73),
(@GUID + 74, @GUID + 74),
(@GUID + 75, @GUID + 75);

DELETE FROM `creature_bytes` WHERE `guid` BETWEEN @GUID + 64 AND @GUID + 71;
INSERT INTO `creature_bytes` VALUES
(@GUID + 64, 0, 8),
(@GUID + 65, 0, 8),
(@GUID + 67, 0, 8),
(@GUID + 68, 0, 8),
(@GUID + 70, 0, 8),
(@GUID + 71, 0, 8);

UPDATE `creature_template` SET `AIName` = "SmartAI", `modelid1` = 11686, `modelid2` = 11686 WHERE `entry` = 35845;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 35845 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(35845, 0, 0, 0, 1, 0, 100, 0, 1000, 1000, 10000, 10000, 86, 74587, 0, 10, @GUID + 66, 0, 0, 1, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, "Southern Firestone Bunny - OOC - Cross Cast Fire Channelling"),
(35845, 0, 1, 0, 1, 0, 100, 0, 1000, 1000, 10000, 10000, 86, 74587, 0, 10, @GUID + 69, 0, 0, 1, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, "Northern Firestone Bunny - OOC - Cross Cast Fire Channelling"),
(35845, 0, 2, 0, 1, 0, 100, 0, 1000, 1000, 10000, 10000, 86, 74587, 0, 10, @GUID + 72, 0, 0, 1, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, "Central Firestone Bunny - OOC - Cross Cast Fire Channelling");

DELETE FROM `creature_template_aura` WHERE `entry` = 35845;

DELETE FROM `gameobject` WHERE `areaId` = 4861;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID + 1, 202747, 1, 616, 4861, 1, 1, 4581.920, -2705.290, 1140.980, 5.504, 0, 0, 0.379589, -0.925155, 300, 0, 1, 0),
(@GUID + 2, 202747, 1, 616, 4861, 1, 1, 4614.120, -2706.600, 1144.390, 6.278, 0, 0, 0.00254527, -0.999997, 300, 0, 1, 0),
(@GUID + 3, 202748, 1, 616, 4861, 1, 1, 5138.150, -1501.900, 1356.000, 6.226, 0, 0, 0.0284663, -0.999595, 300, 0, 1, 0),
(@GUID + 4, 202748, 1, 616, 4861, 1, 1, 4670.960, -2430.970, 1155.690, 4.317, 0, 0, 0.832232, -0.554427, 300, 0, 1, 0),
(@GUID + 5, 202748, 1, 616, 4861, 1, 1, 4654.420, -2411.650, 1154.940, 2.463, 0, 0, 0.943056, 0.332634, 300, 0, 1, 0),
(@GUID + 6, 202748, 1, 616, 4861, 1, 1, 4651.640, -2353.700, 1167.510, 2.071, 0, 0, 0.860242, 0.509886, 300, 0, 1, 0),
(@GUID + 7, 202748, 1, 616, 4861, 1, 1, 4688.350, -2469.240, 1150.200, 3.528, 0, 0, 0.981431, -0.191816, 300, 0, 1, 0),
(@GUID + 8, 202748, 1, 616, 4861, 1, 1, 4437.240, -2395.430, 1094.110, 0.359, 0, 0, 0.178691, 0.983905, 300, 0, 1, 0),
(@GUID + 9, 202748, 1, 616, 4861, 1, 1, 4463.520, -2368.410, 1100.860, 0.321, 0, 0, 0.159727, 0.987161, 300, 0, 1, 0),
(@GUID + 11, 202748, 1, 616, 4861, 1, 1, 4442.800, -2337.340, 1110.310, 1.895, 0, 0, 0.811891, 0.58381, 300, 0, 1, 0),
(@GUID + 12, 202736, 1, 616, 4861, 1, 1, 5162.430, -1324.030, 1361.490, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 13, 202736, 1, 616, 4861, 1, 1, 5165.260, -1328.270, 1360.490, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 14, 202736, 1, 616, 4861, 1, 1, 5219.050, -1366.490, 1373.310, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 15, 202736, 1, 616, 4861, 1, 1, 5221.880, -1370.730, 1373.690, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 16, 202736, 1, 616, 4861, 1, 1, 5221.880, -1374.980, 1371.320, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 17, 202736, 1, 616, 4861, 1, 1, 5219.050, -1374.980, 1370.890, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 18, 202736, 1, 616, 4861, 1, 1, 4882.130, -1476.880, 1351.110, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 19, 202736, 1, 616, 4861, 1, 1, 4879.300, -1476.880, 1353.110, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 20, 202736, 1, 616, 4861, 1, 1, 5165.260, -1485.370, 1349.600, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 21, 202736, 1, 616, 4861, 1, 1, 5159.600, -1489.620, 1349.300, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 22, 202736, 1, 616, 4861, 1, 1, 5097.310, -1553.300, 1345.700, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 23, 202736, 1, 616, 4861, 1, 1, 4856.650, -1561.800, 1334.160, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 24, 202736, 1, 616, 4861, 1, 1, 4910.450, -1659.450, 1327.200, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 25, 202736, 1, 616, 4861, 1, 1, 4907.610, -1659.450, 1327.400, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 26, 202736, 1, 616, 4861, 1, 1, 4884.960, -1676.430, 1323.730, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 27, 202736, 1, 616, 4861, 1, 1, 4879.300, -1676.430, 1323.130, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 28, 202736, 1, 616, 4861, 1, 1, 4746.230, -2105.260, 1221.700, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 29, 202736, 1, 616, 4861, 1, 1, 4669.790, -2126.490, 1152.380, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 30, 202736, 1, 616, 4861, 1, 1, 4553.710, -2168.950, 1179.130, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 31, 202736, 1, 616, 4861, 1, 1, 4607.500, -2190.180, 1156.400, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 32, 202736, 1, 616, 4861, 1, 1, 4754.730, -2198.670, 1209.360, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 33, 202736, 1, 616, 4861, 1, 1, 4632.980, -2215.650, 1154.620, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 34, 202736, 1, 616, 4861, 1, 1, 4446.120, -2321.800, 1113.380, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 35, 202736, 1, 616, 4861, 1, 1, 4414.980, -2321.800, 1153.900, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 36, 202736, 1, 616, 4861, 1, 1, 4310.220, -2321.800, 1161.630, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 37, 202736, 1, 616, 4861, 1, 1, 4327.210, -2326.050, 1149.700, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 38, 202736, 1, 616, 4861, 1, 1, 4737.740, -2334.540, 1186.930, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 39, 202736, 1, 616, 4861, 1, 1, 4740.570, -2338.780, 1187.700, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 40, 202736, 1, 616, 4861, 1, 1, 4632.980, -2377.000, 1154.320, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 41, 202736, 1, 616, 4861, 1, 1, 4344.200, -2406.720, 1146.500, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 42, 202736, 1, 616, 4861, 1, 1, 4341.360, -2406.720, 1146.800, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 43, 202736, 1, 616, 4861, 1, 1, 4400.820, -2419.450, 1091.990, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 44, 202736, 1, 616, 4861, 1, 1, 4397.990, -2419.450, 1093.530, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 45, 202736, 1, 616, 4861, 1, 1, 4751.900, -2457.670, 1172.960, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 46, 202736, 1, 616, 4861, 1, 1, 4692.440, -2470.400, 1151.550, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 47, 202736, 1, 616, 4861, 1, 1, 4536.720, -2474.650, 1134.320, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 48, 202736, 1, 616, 4861, 1, 1, 4757.560, -2517.110, 1162.970, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 49, 202736, 1, 616, 4861, 1, 1, 4635.810, -2517.110, 1132.750, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 50, 202736, 1, 616, 4861, 1, 1, 4641.480, -2521.350, 1139.920, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 51, 202736, 1, 616, 4861, 1, 1, 4533.890, -2529.850, 1134.070, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 52, 202736, 1, 616, 4861, 1, 1, 4451.780, -2563.810, 1130.510, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 53, 202736, 1, 616, 4861, 1, 1, 4344.200, -2580.800, 1119.550, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 54, 202736, 1, 616, 4861, 1, 1, 4341.360, -2580.800, 1119.940, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 55, 202736, 1, 616, 4861, 1, 1, 4734.910, -2640.240, 1172.200, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 56, 202736, 1, 616, 4861, 1, 1, 4375.340, -2640.240, 1121.300, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 57, 202736, 1, 616, 4861, 1, 1, 4369.680, -2640.240, 1125.760, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 58, 202736, 1, 616, 4861, 1, 1, 4531.060, -2686.940, 1111.230, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 59, 202736, 1, 616, 4861, 1, 1, 4403.650, -2686.940, 1105.530, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 60, 202736, 1, 616, 4861, 1, 1, 4531.060, -2691.190, 1114.550, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 61, 202736, 1, 616, 4861, 1, 1, 4403.650, -2691.190, 1107.200, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 62, 202884, 1, 616, 4861, 1, 1, 4724.110, -2292.530, 1183.120, 4.382, 0, 0, 0.813862, -0.581058, 300, 0, 1, 0),
(@GUID + 63, 202884, 1, 616, 4861, 1, 1, 4689.210, -2272.470, 1169.300, 2.069, 0, 0, 0.859518, 0.511106, 300, 0, 1, 0),
(@GUID + 64, 202884, 1, 616, 4861, 1, 1, 4673.250, -2222.360, 1151.940, 1.912, 0, 0, 0.816767, 0.576968, 300, 0, 1, 0),
(@GUID + 65, 202884, 1, 616, 4861, 1, 1, 4636.380, -2204.920, 1151.090, 2.768, 0, 0, 0.982572, 0.185881, 300, 0, 1, 0),
(@GUID + 66, 202884, 1, 616, 4861, 1, 1, 4646.460, -2165.570, 1142.720, 1.350, 0, 0, 0.624902, 0.780703, 300, 0, 1, 0),
(@GUID + 67, 202884, 1, 616, 4861, 1, 1, 4613.110, -2168.010, 1143.950, 3.215, 0, 0, 0.99932, -0.0368613, 300, 0, 1, 0),
(@GUID + 68, 202884, 1, 616, 4861, 1, 1, 4613.360, -2195.030, 1158.080, 4.166, 0, 0, 0.871749, -0.489954, 300, 0, 1, 0),
(@GUID + 69, 202884, 1, 616, 4861, 1, 1, 4591.270, -2213.350, 1165.320, 3.961, 0, 0, 0.917147, -0.398549, 300, 0, 1, 0),
(@GUID + 70, 202884, 1, 616, 4861, 1, 1, 4565.320, -2207.500, 1170.420, 2.167, 0, 0, 0.883561, 0.468315, 300, 0, 1, 0),
(@GUID + 71, 202884, 1, 616, 4861, 1, 1, 4518.540, -2282.120, 1143.480, 3.463, 0, 0, 0.987136, -0.159882, 300, 0, 1, 0),
(@GUID + 72, 202884, 1, 616, 4861, 1, 1, 4494.990, -2304.270, 1139.520, 3.761, 0, 0, 0.952395, -0.304866, 300, 0, 1, 0),
(@GUID + 73, 202884, 1, 616, 4861, 1, 1, 4476.140, -2320.790, 1138.720, 4.723, 0, 0, 0.70324, -0.710953, 300, 0, 1, 0),
(@GUID + 74, 202884, 1, 616, 4861, 1, 1, 4522.740, -2367.240, 1134.760, 5.210, 0, 0, 0.511105, -0.859518, 300, 0, 1, 0),
(@GUID + 75, 202884, 1, 616, 4861, 1, 1, 4549.590, -2389.880, 1135.310, 5.634, 0, 0, 0.318752, -0.947838, 300, 0, 1, 0),
(@GUID + 76, 202884, 1, 616, 4861, 1, 1, 4588.840, -2389.270, 1133.020, 0.631, 0, 0, 0.31047, 0.950583, 300, 0, 1, 0),
(@GUID + 77, 202884, 1, 616, 4861, 1, 1, 4608.530, -2416.630, 1147.420, 6.039, 0, 0, 0.121869, -0.992546, 300, 0, 1, 0),
(@GUID + 78, 202884, 1, 616, 4861, 1, 1, 4629.080, -2388.650, 1151.200, 0.969, 0, 0, 0.465808, 0.884886, 300, 0, 1, 0),
(@GUID + 79, 202884, 1, 616, 4861, 1, 1, 4650.390, -2429.470, 1152.820, 5.324, 0, 0, 0.461362, -0.887212, 300, 0, 1, 0),
(@GUID + 80, 202884, 1, 616, 4861, 1, 1, 4693.410, -2437.970, 1154.400, 6.247, 0, 0, 0.0181087, -0.999836, 300, 0, 1, 0),
(@GUID + 81, 202884, 1, 616, 4861, 1, 1, 4717.440, -2419.270, 1166.410, 0.745, 0, 0, 0.364062, 0.931375, 300, 0, 1, 0),
(@GUID + 82, 202884, 1, 616, 4861, 1, 1, 4734.680, -2445.050, 1163.810, 5.375, 0, 0, 0.43857, -0.898697, 300, 0, 1, 0),
(@GUID + 83, 202884, 1, 616, 4861, 1, 1, 4725.080, -2465.090, 1156.320, 4.688, 0, 0, 0.715696, -0.698412, 300, 0, 1, 0),
(@GUID + 84, 202884, 1, 616, 4861, 1, 1, 4719.680, -2482.290, 1153.230, 4.013, 0, 0, 0.906677, -0.421825, 300, 0, 1, 0),
(@GUID + 85, 202884, 1, 616, 4861, 1, 1, 4710.820, -2503.130, 1150.580, 4.873, 0, 0, 0.64829, -0.761393, 300, 0, 1, 0),
(@GUID + 86, 202884, 1, 616, 4861, 1, 1, 4695.700, -2519.510, 1146.800, 3.286, 0, 0, 0.997394, -0.0721444, 300, 0, 1, 0),
(@GUID + 87, 202884, 1, 616, 4861, 1, 1, 4682.210, -2534.520, 1146.100, 4.393, 0, 0, 0.810429, -0.585837, 300, 0, 1, 0),
(@GUID + 88, 202765, 1, 616, 4861, 1, 33554432, 5163.708, -1337.95, 1359.054, 2.82743, 0, 0, 0.9876881, 0.1564362, 300, 0, 1, 0),
(@GUID + 89, 202764, 1, 616, 4861, 1, 33554432, 5021.087, -1422.514, 1335.065, 5.288348, 0, 0, -0.4771585, 0.8788173, 300, 0, 1, 0),
(@GUID + 90, 202763, 1, 616, 4861, 1, 33554432, 4910.644, -1535.701, 1333.632, 2.199115, 0, 0, 0.8910065, 0.4539906, 300, 0, 1, 0),
(@GUID + 91, 202902, 1, 616, 4861, 1, 33554432, 4367.254, -2331.873, 1151.107, 5.777041, 0, 0, -0.2503796, 0.9681478, 300, 0, 1, 0),
(@GUID + 92, 202927, 1, 616, 4861, 1, 33554432, 4385.719, -2555.906, 1120.519, 5.777041, 0, 0, -0.2503796, 0.9681478, 300, 0, 1, 0),
(@GUID + 93, 202928, 1, 616, 4861, 1, 33554432, 4606.799, -2705.431, 1145.125, 5.777041, 0, 0, -0.2503796, 0.9681478, 300, 0, 1, 0),
(@GUID + 94, 202929, 1, 616, 4861, 1, 33554432, 4691.402, -2649.061, 1153.027, 5.777041, 0, 0, -0.2503796, 0.9681478, 300, 0, 1, 0),
(@GUID + 95, 202930, 1, 616, 4861, 1, 33554432, 4702.419, -2405.51, 1164.2, 5.777041, 0, 0, -0.2503796, 0.9681478, 300, 0, 1, 0),
(@GUID + 96, 202884, 1, 616, 4861, 1, 33554432, 4589.166, -2217.177, 1161.195, 2.129301, 0, 0, 0.8746195, 0.4848101, 300, 0, 1, 0),
(@GUID + 97, 202884, 1, 616, 4861, 1, 33554432, 4502.75, -2278.017, 1141.395, 2.111848, 0, 0, 0.8703556, 0.4924237, 300, 0, 1, 0),
(@GUID + 98, 202884, 1, 616, 4861, 1, 33554432, 4538.863, -2302.585, 1141.41, 3.560473, 0, 0, -0.9781475, 0.2079121, 300, 0, 1, 0),
(@GUID + 99, 202884, 1, 616, 4861, 1, 33554432, 4630.029, -2210.594, 1153.186, 2.024579, 0, 0, 0.8480473, 0.5299206, 300, 0, 1, 0),
(@GUID + 100, 202884, 1, 616, 4861, 1, 33554432, 4557.054, -2360.34, 1134.936, 2.565632, 0, 0, 0.9588194, 0.2840165, 300, 0, 1, 0),
(@GUID + 101, 202884, 1, 616, 4861, 1, 33554432, 4516.301, -2377.868, 1133.36, 3.892087, 0, 0, -0.9304171, 0.3665025, 300, 0, 1, 0),
(@GUID + 102, 202884, 1, 616, 4861, 1, 33554432, 4481.833, -2345.747, 1141.101, 3.036838, 0, 0, 0.9986286, 0.05235322, 300, 0, 1, 0),
(@GUID + 103, 202884, 1, 616, 4861, 1, 33554432, 4589.829, -2398.953, 1133.619, 4.852017, 0, 0, -0.6560583, 0.7547102, 300, 0, 1, 0),
(@GUID + 104, 202884, 1, 616, 4861, 1, 33554432, 4581.169, -2414.8, 1133.512, 3.298687, 0, 0, -0.9969168, 0.07846643, 300, 0, 1, 0),
(@GUID + 105, 202884, 1, 616, 4861, 1, 33554432, 4634.878, -2386.615, 1157.187, 2.024579, 0, 0, 0.8480473, 0.5299206, 300, 0, 1, 0),
(@GUID + 106, 202884, 1, 616, 4861, 1, 33554432, 4586.778, -2447.111, 1134.47, 3.054327, 0, 0, 0.9990482, 0.04361926, 300, 0, 1, 0),
(@GUID + 107, 202884, 1, 616, 4861, 1, 33554432, 4509.742, -2470.688, 1131.214, 2.844883, 0, 0, 0.9890156, 0.1478114, 300, 0, 1, 0),
(@GUID + 108, 202884, 1, 616, 4861, 1, 33554432, 4627.773, -2441.625, 1146.603, 5.288348, 0, 0, -0.4771585, 0.8788173, 300, 0, 1, 0),
(@GUID + 109, 202884, 1, 616, 4861, 1, 33554432, 4645.902, -2362.056, 1165.698, 1.692969, 0, 0, 0.7489557, 0.6626201, 300, 0, 1, 0),
(@GUID + 110, 202884, 1, 616, 4861, 1, 33554432, 4680.969, -2435.118, 1152.685, 2.146753, 0, 0, 0.8788166, 0.4771597, 300, 0, 1, 0),
(@GUID + 111, 202884, 1, 616, 4861, 1, 33554432, 4582.488, -2513.478, 1122.964, 3.560473, 0, 0, -0.9781475, 0.2079121, 300, 0, 1, 0),
(@GUID + 112, 202884, 1, 616, 4861, 1, 33554432, 4528.595, -2508.295, 1134.986, 1.204277, 0, 0, 0.5664063, 0.8241262, 300, 0, 1, 0),
(@GUID + 113, 202884, 1, 616, 4861, 1, 33554432, 4509.661, -2512.163, 1130.053, 4.32842, 0, 0, -0.8290367, 0.5591941, 300, 0, 1, 0),
(@GUID + 114, 202884, 1, 616, 4861, 1, 33554432, 4419.905, -2416.976, 1086.289, 2.024579, 0, 0, 0.8480473, 0.5299206, 300, 0, 1, 0),
(@GUID + 115, 202884, 1, 616, 4861, 1, 33554432, 4428.076, -2393.51, 1090.571, 3.769912, 0, 0, -0.9510565, 0.3090171, 300, 0, 1, 0),
(@GUID + 116, 202884, 1, 616, 4861, 1, 33554432, 4494.595, -2542.865, 1124.656, 2.775069, 0, 0, 0.9832544, 0.182238, 300, 0, 1, 0),
(@GUID + 117, 202884, 1, 616, 4861, 1, 33554432, 4442.899, -2538.462, 1124.323, 2.321287, 0, 0, 0.9170599, 0.3987495, 300, 0, 1, 0),
(@GUID + 118, 202884, 1, 616, 4861, 1, 33554432, 4465.446, -2565.741, 1128.655, 2.722713, 0, 0, 0.9781475, 0.2079121, 300, 0, 1, 0),
(@GUID + 119, 202884, 1, 616, 4861, 1, 33554432, 4494.569, -2569.122, 1121.507, 2.129301, 0, 0, 0.8746195, 0.4848101, 300, 0, 1, 0),
(@GUID + 120, 202884, 1, 616, 4861, 1, 33554432, 4406.135, -2503.118, 1112.656, 3.769912, 0, 0, -0.9510565, 0.3090171, 300, 0, 1, 0),
(@GUID + 121, 202884, 1, 616, 4861, 1, 33554432, 4519.452, -2605.821, 1121.327, 1.902409, 0, 0, 0.8141155, 0.580703, 300, 0, 1, 0),
(@GUID + 122, 202884, 1, 616, 4861, 1, 33554432, 4653.108, -2519.96, 1141.147, 0.03490625, 0, 0, 0.01745224, 0.9998477, 300, 0, 1, 0),
(@GUID + 123, 202884, 1, 616, 4861, 1, 33554432, 4655.949, -2583.49, 1139.383, 5.096362, 0, 0, -0.5591927, 0.8290377, 300, 0, 1, 0),
(@GUID + 124, 202884, 1, 616, 4861, 1, 33554432, 4684.449, -2494.681, 1147.616, 2.565632, 0, 0, 0.9588194, 0.2840165, 300, 0, 1, 0),
(@GUID + 125, 202884, 1, 616, 4861, 1, 33554432, 4701.471, -2475.646, 1151.177, 5.323256, 0, 0, -0.4617481, 0.8870111, 300, 0, 1, 0),
(@GUID + 126, 202747, 1, 616, 4861, 1, 33554432, 4581.920, -2705.290, 1141.664, 5.504, 0, 0, 0.379589, -0.925155, 300, 0, 1, 0),
(@GUID + 127, 202747, 1, 616, 4861, 1, 33554432, 4614.120, -2706.600, 1145.925, 6.278, 0, 0, 0.00254527, -0.999997, 300, 0, 1, 0),
(@GUID + 128, 202747, 1, 616, 4861, 1, 33554432, 4354.194, -2362.32, 1149.462, 0, 0, 0, 0, 1, 300, 0, 1, 0),
(@GUID + 129, 202748, 1, 616, 4861, 1, 33554432, 5138.150, -1501.900, 1352.223, 6.226, 0, 0, 0.0284663, -0.999595, 300, 0, 1, 0),
(@GUID + 130, 202748, 1, 616, 4861, 1, 33554432, 4670.960, -2430.970, 1154.112, 4.317, 0, 0, 0.832232, -0.554427, 300, 0, 1, 0),
(@GUID + 131, 202748, 1, 616, 4861, 1, 33554432, 4654.420, -2411.650, 1154.564, 2.463, 0, 0, 0.943056, 0.332634, 300, 0, 1, 0),
(@GUID + 132, 202748, 1, 616, 4861, 1, 33554432, 4651.640, -2353.700, 1167.510, 2.071, 0, 0, 0.860242, 0.509886, 300, 0, 1, 0),
(@GUID + 133, 202748, 1, 616, 4861, 1, 33554432, 4688.350, -2469.240, 1149.651, 3.528, 0, 0, 0.981431, -0.191816, 300, 0, 1, 0),
(@GUID + 134, 202748, 1, 616, 4861, 1, 33554432, 4437.240, -2395.430, 1094.110, 0.359, 0, 0, 0.178691, 0.983905, 300, 0, 1, 0),
(@GUID + 135, 202748, 1, 616, 4861, 1, 33554432, 4463.520, -2368.410, 1100.859, 0.321, 0, 0, 0.159727, 0.987161, 300, 0, 1, 0),
(@GUID + 136, 202748, 1, 616, 4861, 1, 33554432, 4442.800, -2337.340, 1109.423, 1.895, 0, 0, 0.811891, 0.58381, 300, 0, 1, 0),
(@GUID + 137, 202736, 1, 616, 4861, 1, 33554432, 5160.898, -1319.014, 1362.626, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 138, 202736, 1, 616, 4861, 1, 33554432, 5165.260, -1328.270, 1362.192, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 139, 202736, 1, 616, 4861, 1, 33554432, 5219.050, -1366.490, 1373.310, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 140, 202736, 1, 616, 4861, 1, 33554432, 5221.880, -1370.730, 1373.690, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 141, 202736, 1, 616, 4861, 1, 33554432, 5221.880, -1374.980, 1371.320, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 142, 202736, 1, 616, 4861, 1, 33554432, 5219.050, -1374.980, 1370.890, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 143, 202736, 1, 616, 4861, 1, 33554432, 4882.130, -1476.880, 1351.110, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 144, 202736, 1, 616, 4861, 1, 33554432, 4879.300, -1476.880, 1353.110, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 145, 202736, 1, 616, 4861, 1, 33554432, 5165.260, -1485.370, 1349.600, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 146, 202736, 1, 616, 4861, 1, 33554432, 5159.600, -1489.620, 1349.300, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 147, 202736, 1, 616, 4861, 1, 33554432, 5097.310, -1553.300, 1345.700, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 148, 202736, 1, 616, 4861, 1, 33554432, 4856.650, -1561.800, 1334.160, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 149, 202736, 1, 616, 4861, 1, 33554432, 4910.450, -1659.450, 1327.200, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 150, 202736, 1, 616, 4861, 1, 33554432, 4907.610, -1659.450, 1327.400, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 151, 202736, 1, 616, 4861, 1, 33554432, 4884.960, -1676.430, 1323.730, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 152, 202736, 1, 616, 4861, 1, 33554432, 4879.300, -1676.430, 1323.130, 3.018, 0, 0, 0.998099, 0.0616267, 3600, 0, 1, 0),
(@GUID + 153, 202736, 1, 616, 4861, 1, 33554432, 4746.230, -2105.260, 1220.057, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 154, 202736, 1, 616, 4861, 1, 33554432, 4669.790, -2126.490, 1152.380, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 155, 202736, 1, 616, 4861, 1, 33554432, 4553.710, -2168.950, 1179.130, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 156, 202736, 1, 616, 4861, 1, 33554432, 4607.500, -2190.180, 1156.400, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 157, 202736, 1, 616, 4861, 1, 33554432, 4754.730, -2198.670, 1209.360, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 158, 202736, 1, 616, 4861, 1, 33554432, 4632.980, -2215.650, 1154.620, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 159, 202736, 1, 616, 4861, 1, 33554432, 4446.120, -2321.800, 1113.380, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 160, 202736, 1, 616, 4861, 1, 33554432, 4414.980, -2321.800, 1153.900, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 161, 202736, 1, 616, 4861, 1, 33554432, 4310.220, -2321.800, 1161.630, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 162, 202736, 1, 616, 4861, 1, 33554432, 4327.210, -2326.050, 1149.700, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 163, 202736, 1, 616, 4861, 1, 33554432, 4737.740, -2334.540, 1186.930, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 164, 202736, 1, 616, 4861, 1, 33554432, 4740.570, -2338.780, 1187.700, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 165, 202736, 1, 616, 4861, 1, 33554432, 4632.980, -2377.000, 1157.266, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 166, 202736, 1, 616, 4861, 1, 33554432, 4344.200, -2406.720, 1146.500, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 167, 202736, 1, 616, 4861, 1, 33554432, 4341.360, -2406.720, 1146.800, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 168, 202736, 1, 616, 4861, 1, 33554432, 4400.820, -2419.450, 1091.990, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 169, 202736, 1, 616, 4861, 1, 33554432, 4397.990, -2419.450, 1093.530, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 170, 202736, 1, 616, 4861, 1, 33554432, 4751.900, -2457.670, 1172.960, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 171, 202736, 1, 616, 4861, 1, 33554432, 4692.440, -2470.400, 1150.170, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 172, 202736, 1, 616, 4861, 1, 33554432, 4536.720, -2474.650, 1134.320, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 173, 202736, 1, 616, 4861, 1, 33554432, 4757.560, -2517.110, 1162.970, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 174, 202736, 1, 616, 4861, 1, 33554432, 4635.810, -2517.110, 1132.750, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 175, 202736, 1, 616, 4861, 1, 33554432, 4641.480, -2521.350, 1139.920, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 176, 202736, 1, 616, 4861, 1, 33554432, 4533.890, -2529.850, 1132.229, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 177, 202736, 1, 616, 4861, 1, 33554432, 4451.780, -2563.810, 1129.301, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 178, 202736, 1, 616, 4861, 1, 33554432, 4344.200, -2580.800, 1119.550, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 179, 202736, 1, 616, 4861, 1, 33554432, 4341.360, -2580.800, 1119.940, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 180, 202736, 1, 616, 4861, 1, 33554432, 4734.910, -2640.240, 1172.200, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 181, 202736, 1, 616, 4861, 1, 33554432, 4375.340, -2640.240, 1121.300, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 182, 202736, 1, 616, 4861, 1, 33554432, 4369.680, -2640.240, 1125.760, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 183, 202736, 1, 616, 4861, 1, 33554432, 4531.060, -2686.940, 1111.230, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 184, 202736, 1, 616, 4861, 1, 33554432, 4404.455, -2686.713, 1106.344, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 185, 202736, 1, 616, 4861, 1, 33554432, 4531.060, -2691.190, 1114.550, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 186, 202736, 1, 616, 4861, 1, 33554432, 4405.853, -2692.711, 1109.622, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0);

UPDATE `creature` SET `phaseMask` = 33554433 WHERE `areaId` IN (5022, 5781, 5018, 5016);
UPDATE `gameobject` SET `phaseMask` = 33554433 WHERE `areaId` IN (5022, 5781, 5018, 5019, 5016);

DELETE FROM `spell_area` WHERE `spell` = 74535;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(74535, 4861, 25372, 0, 0, 0, 2, 1, 11, 0),
(74535, 5022, 25372, 0, 0, 0, 2, 1, 11, 0),
(74535, 5781, 25372, 0, 0, 0, 2, 1, 11, 0),
(74535, 5018, 25372, 0, 0, 0, 2, 1, 11, 0),
(74535, 5019, 25372, 0, 0, 0, 2, 1, 11, 0),
(74535, 5016, 25372, 0, 0, 0, 2, 1, 11, 0);
/*---------------------------------------------------------------------------------------------------------------*/
/*                                               Grove of Aessina                                                */
/*---------------------------------------------------------------------------------------------------------------*/
-- Laina Nightsky
DELETE FROM `creature` WHERE `id` = 39927;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 39927, 1, 616, 5022, 1, 33554433, 0, 1, 5036.9, -1735.09, 1322.753, 1.623156, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `creature_template_mount` WHERE `entry` = 39927;
INSERT INTO `creature_template_mount` VALUES
(39927, 14332);

-- Grove NPCs/Objects
DELETE FROM `creature` WHERE `areaId` = 4989;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 41860, 1, 616, 4989, 1, 33554433, 0, 1, 5167.300, -1761.360, 1339.090, 2.923, 180, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 39929, 1, 616, 4989, 1, 33554433, 0, 1, 5136.565, -1772.677, 1336.422, 2.879793, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 3, 41480, 1, 616, 4989, 1, 1, 0, 1, 5125.255, -1758.526, 1334.547, 3.420845, 300, 0, 0, 57, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 4, 43379, 1, 616, 4989, 1, 33554433, 0, 1, 5170.25, -1752.89, 1338.663, 2.775074, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 5, 43378, 1, 616, 4989, 1, 33554433, 0, 1, 5140.66, -1721.69, 1336.103, 4.660029, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 6, 43381, 1, 616, 4989, 1, 33554433, 0, 1, 5184, -1717.68, 1340.043, 2.6529, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 7, 39928, 1, 616, 4989, 1, 33554433, 31626, 1, 5147.999, -1737.047, 1337.01, 4.118977, 300, 0, 0, 44679, 8338, 0, 0, 0, 0, 0, 1),
(@GUID + 8, 39930, 1, 616, 4989, 1, 33554433, 0, 1, 5123.135, -1745.403, 1334.41, 5.5676, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 9, 39931, 1, 616, 4989, 1, 33554433, 0, 1, 5092.978, -1777.637, 1333.082, 3.141593, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 10, 39931, 1, 616, 4989, 1, 33554433, 0, 1, 5089.705, -1759.663, 1332.758, 3.333579, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 11, 39931, 1, 616, 4989, 1, 33554433, 0, 1, 5111.306, -1786.733, 1334.786, 0.7361646, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 12, 39931, 1, 616, 4989, 1, 33554433, 0, 1, 5108.853, -1757.618, 1333.623, 4.546458, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 13, 39931, 1, 616, 4989, 1, 33554433, 0, 1, 5156.017, -1780.247, 1337.995, 0.1173153, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 14, 39931, 1, 616, 4989, 1, 33554433, 0, 1, 5068.707, -1729, 1328.554, 2.996199, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 15, 40034, 1, 616, 4989, 1, 33554433, 0, 1, 5116.339, -1747.09, 1334.373, 4.598454, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 16, 40034, 1, 616, 4989, 1, 33554433, 0, 1, 5113.835, -1739.453, 1333.666, 5.166174, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 17, 40034, 1, 616, 4989, 1, 33554433, 0, 1, 5119.106, -1736.701, 1333.769, 0.08726646, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 18, 721, 1, 616, 4989, 1, 33554432, 0, 1, 5154.767, -1762.779, 1337.402, 1.492945, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 19, 721, 1, 616, 4989, 1, 33554432, 0, 1, 5122.758, -1787.434, 1336.325, 3.313315, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 20, 721, 1, 616, 4989, 1, 33554432, 0, 1, 5103.146, -1786.677, 1333.825, 4.325959, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 21, 721, 1, 616, 4989, 1, 33554432, 0, 1, 5110.589, -1757.37, 1333.748, 2.688765, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 22, 721, 1, 616, 4989, 1, 33554432, 0, 1, 5102.344, -1752.311, 1333.873, 1.901383, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 23, 721, 1, 616, 4989, 1, 33554432, 0, 1, 5070.434, -1734.33, 1328.388, 1.477195, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 24, 721, 1, 616, 4989, 1, 33554432, 0, 1, 5164.95, -1735.072, 1338.152, 2.972457, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 25, 721, 1, 616, 4989, 1, 33554432, 0, 1, 5114.792, -1718.556, 1333.654, 1.628486, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 26, 49779, 1, 616, 4989, 1, 33554432, 0, 1, 5114.644, -1824.225, 1333.14, 0.9274452, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 27, 49779, 1, 616, 4989, 1, 33554432, 0, 1, 5126.012, -1763.928, 1334.498, 1.715527, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 28, 49728, 1, 616, 4989, 1, 33554432, 0, 1, 5087.33, -1740.09, 1332.637, 4.407639, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 29, 49728, 1, 616, 4989, 1, 33554432, 0, 1, 5161.577, -1738.109, 1337.777, 3.177582, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
-- (@GUID + , 39941, 1, 616, 4989, 1, 33554433, 0, 1, 5032.054, -1683.29, 1324.621, 1.769341, 120, 0, 0, 42, 0, 2, 0, 0, 0, 0, 1),
-- (@GUID + , 39941, 1, 616, 4989, 1, 33554433, 0, 1, 5025.587, -1686.814, 1324.289, 1.841848, 120, 0, 0, 42, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 30, 43380, 1, 616, 4989, 1, 33554433, 0, 1, 5180.91, -1716.01, 1340.043, 5.759586, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 31, 39858, 1, 616, 4989, 1, 33554432, 0, 1, 5125.255, -1758.526, 1334.547, 3.420845, 300, 0, 0, 57, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `gameobject` WHERE `areaId` = 4989;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID + 1, 202387, 1, 616, 4989, 1, 1, 5136.15, -1721.62, 1335.92, -2.696529, 0, 0, -0.9753418, 0.2206997, 300, 0, 1, 0);

DELETE FROM `spell_area` WHERE `area` = 4989;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(74096, 4989, 25385, 0, 0, 0, 2, 1, 64, 0),
(74535, 4989, 25372, 0, 0, 0, 2, 1, 11, 0);

DELETE FROM `creature_template_aura` WHERE `entry` = 39941;
INSERT INTO `creature_template_aura` VALUES
(39941, 5811);

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (11319, 11320, 11321);
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`, `box_text`) VALUES
(11319, 0, 0, "Who is Tryus Blackhorn?", 1, 1, 11320, 0, 0, 0, 0, ''),
(11319, 1, 0, "Tell me about the spirit of Aessina.", 1, 1, 11550, 0, 0, 0, 0, ''),
(11320, 0, 0, "Blackhorn is a demon?", 1, 1, 11321, 0, 0, 0, 0, '');

-- Save the Wee Animals / Oh, Deer!
UPDATE `quest_template` SET `PrevQuestId` = 29066 WHERE `ID` = 25385;

DELETE FROM `creature_terrainswap` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` IN (39997, 39998, 39999));
DELETE FROM `creature` WHERE `id` IN (39997, 39998, 39999);

SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 4916.398, -1659.536, 1327.323, 2.792527, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 4876.082, -1608.509, 1318.406, 4.08407, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 3, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 4888.412, -1552.991, 1335.519, 1.186824, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 4, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 4849.49, -1585.09, 1314.82, 4.468043, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 5, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 4890.203, -1528.969, 1338.228, 0.02016869, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 6, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 4867.674, -1520.995, 1344.237, 3.577925, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 7, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 4954.108, -1492.571, 1329.113, 2.949606, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 8, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 4986.075, -1464.167, 1328.77, 4.799655, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 9, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 4994.697, -1403.505, 1338.797, 5.480334, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 10, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 4873.216, -1565.21, 1333.384, 5.026548, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 11, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5049.392, -1538.28, 1337.774, 0.9599311, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 12, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5046.241, -1550.099, 1336.609, 4.834562, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 13, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 4922.259, -1465.189, 1331.295, 3.874631, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 14, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 4928.33, -1458.938, 1331.992, 0.6981317, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 15, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5022.304, -1394.599, 1337.239, 4.415683, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 16, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5029.938, -1386.023, 1338.112, 0.5061455, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 17, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5065.931, -1398.589, 1340.671, 4.712389, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 18, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5036.253, -1363.783, 1341.111, 5.637414, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 19, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5081.887, -1393.184, 1343.825, 0.4537856, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 20, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5102.452, -1381.486, 1347.415, 6.178465, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 21, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5095.304, -1380.432, 1347.033, 2.670354, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 22, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5084.705, -1340.938, 1351.542, 5.026548, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 23, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5108.857, -1353.595, 1351.076, 5.77704, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 24, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5126.04, -1474.288, 1344.829, 0.6806784, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 25, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5106.385, -1493.832, 1345.356, 2.617994, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 26, 39999, 1, 616, 4861, 1, 33554432, 0, 1, 5139.041, -1498.648, 1352.346, 1.53589, 60, 0, 0, 126, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 27, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 4924.737, -1558.83, 1334.064, 6.13726, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 28, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5001.567, -1520.883, 1328.677, 2.202968, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 29, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 4986.241, -1537.262, 1328.901, 6.125149, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 30, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 4908.063, -1540.692, 1333.809, 1.439367, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 31, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 4957.93, -1505.182, 1329.09, 0.8302885, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 32, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 4917.597, -1492.931, 1332.255, 3.283718, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 33, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 4978.474, -1534.026, 1329.046, 4.961395, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 34, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 4949.854, -1496.425, 1329.842, 5.728956, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 35, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5000.193, -1525.29, 1328.905, 5.24778, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 36, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 4970.396, -1538.352, 1329.523, 3.314286, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 37, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 4998.436, -1518.575, 1328.146, 1.556766, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 38, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5012.151, -1480.826, 1330.159, 4.186438, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 39, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5038.021, -1499.479, 1335.298, 5.465922, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 40, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5024.208, -1467.84, 1333.379, 4.698718, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 41, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5095.151, -1492.028, 1344.377, 3.252153, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 42, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5085.26, -1469.469, 1343.202, 5.407127, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 43, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5075.447, -1454.615, 1340.468, 2.356211, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 44, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5111.082, -1486.332, 1345.156, 5.961435, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 45, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5090.786, -1443.855, 1342.95, 3.519706, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 46, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5121.121, -1445.604, 1346.599, 4.657928, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 47, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5089.047, -1375.088, 1346.143, 1.91954, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 48, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5132.046, -1409.23, 1349.25, 0.1011502, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 49, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5114.627, -1356.297, 1350.918, 3.53035, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 50, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5121.114, -1446.109, 1346.693, 3.984735, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 51, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 4990.163, -1493.992, 1329.38, 1.165836, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 52, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5092.9, -1493.666, 1344.254, 3.482818, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 53, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5148.925, -1425.651, 1350.431, 3.561455, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 54, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5122.434, -1356.858, 1351.289, 5.064862, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 55, 39998, 1, 616, 4861, 1, 33554432, 0, 1, 5127.083, -1439.584, 1346.564, 0.2573563, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),

(@GUID + 56, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 4891.676, -1591.471, 1325.72, 3.322959, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 57, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 4996.887, -1556.51, 1329.807, 3.521737, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 58, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 4953.942, -1571.564, 1327.967, 6.281157, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 59, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 4897.684, -1564.449, 1331.587, 1.621183, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 60, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 4898.563, -1515.313, 1335.615, 1.021507, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 61, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 4941.686, -1474.822, 1329.406, 5.473641, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 62, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 4987.706, -1480.494, 1329.535, 1.556005, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 63, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 4987.809, -1477.625, 1329.191, 1.860021, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 64, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5013.197, -1436.701, 1333.726, 0.9258913, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 65, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5004.467, -1438.487, 1333.581, 3.359909, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 66, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5010.289, -1430.766, 1334.381, 5.240745, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 67, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5066.115, -1506.689, 1339.998, 3.006461, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 68, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5041.426, -1449.473, 1336.116, 1.446441, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 69, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5009.718, -1425.402, 1335.239, 3.291875, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 70, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5061.081, -1440.71, 1338.443, 0.182895, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 71, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5040.729, -1398.436, 1338.46, 6.17749, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 72, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5079.44, -1412.612, 1342.008, 0.7699302, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 73, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5078.8, -1363.288, 1347.713, 5.317892, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 74, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5065.854, -1509.066, 1339.879, 3.101642, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 75, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5136.646, -1389.006, 1352.442, 0.2995045, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 76, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5128.531, -1455.674, 1346.515, 1.962, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 77, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 5013.875, -1551.435, 1332.839, 3.467502, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 78, 39997, 1, 616, 4861, 1, 33554432, 0, 1, 4987.589, -1486.601, 1329.813, 1.563623, 60, 10, 0, 126, 0, 1, 0, 0, 0, 0, 1);

DELETE FROM `creature_terrainswap` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 78;
INSERT INTO `creature_terrainswap` VALUES
(@GUID + 1, 719),
(@GUID + 2, 719),
(@GUID + 3, 719),
(@GUID + 4, 719),
(@GUID + 5, 719),
(@GUID + 6, 719),
(@GUID + 7, 719),
(@GUID + 8, 719),
(@GUID + 9, 719),
(@GUID + 10, 719),
(@GUID + 11, 719),
(@GUID + 12, 719),
(@GUID + 13, 719),
(@GUID + 14, 719),
(@GUID + 15, 719),
(@GUID + 16, 719),
(@GUID + 17, 719),
(@GUID + 18, 719),
(@GUID + 19, 719),
(@GUID + 20, 719),
(@GUID + 21, 719),
(@GUID + 22, 719),
(@GUID + 23, 719),
(@GUID + 24, 719),
(@GUID + 25, 719),
(@GUID + 26, 719),
(@GUID + 27, 719),
(@GUID + 28, 719),
(@GUID + 29, 719),
(@GUID + 30, 719),
(@GUID + 31, 719),
(@GUID + 32, 719),
(@GUID + 33, 719),
(@GUID + 34, 719),
(@GUID + 35, 719),
(@GUID + 36, 719),
(@GUID + 37, 719),
(@GUID + 38, 719),
(@GUID + 39, 719),
(@GUID + 40, 719),
(@GUID + 41, 719),
(@GUID + 42, 719),
(@GUID + 43, 719),
(@GUID + 44, 719),
(@GUID + 45, 719),
(@GUID + 46, 719),
(@GUID + 47, 719),
(@GUID + 48, 719),
(@GUID + 49, 719),
(@GUID + 50, 719),
(@GUID + 51, 719),
(@GUID + 52, 719),
(@GUID + 53, 719),
(@GUID + 54, 719),
(@GUID + 55, 719),
(@GUID + 56, 719),
(@GUID + 57, 719),
(@GUID + 58, 719),
(@GUID + 59, 719),
(@GUID + 60, 719),
(@GUID + 61, 719),
(@GUID + 62, 719),
(@GUID + 63, 719),
(@GUID + 64, 719),
(@GUID + 65, 719),
(@GUID + 66, 719),
(@GUID + 67, 719),
(@GUID + 68, 719),
(@GUID + 69, 719),
(@GUID + 70, 719),
(@GUID + 71, 719),
(@GUID + 72, 719),
(@GUID + 73, 719),
(@GUID + 74, 719),
(@GUID + 75, 719),
(@GUID + 76, 719),
(@GUID + 77, 719),
(@GUID + 78, 719);

UPDATE `creature_template` SET `minlevel` = 6, `maxlevel` = 6, `faction` = 2028, `speed_walk` = 2, `speed_run` = 2, `npcflag` = 16777216, `ScriptName` = "npc_hyjal_wee_animal" WHERE `entry` IN (39997, 39998);
UPDATE `creature_template` SET `minlevel` = 9, `maxlevel` = 9, `npcflag` = 16777216, `faction` = 2028, `ScriptName` = "npc_hyjal_injured_fawn" WHERE `entry`  = 39999;
UPDATE `creature_template` SET `minlevel` = 9, `maxlevel` = 9, `faction` = 1629, `unit_flags` = 512, `ScriptName` = "npc_hyjal_injured_fawn_follower" WHERE `entry`  = 40000;

DELETE FROM `creature_template_bytes` WHERE `entry` = 39999;
INSERT INTO `creature_template_bytes` VALUES
(39999, 0, 7);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (39997, 39998, 39999);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`, `required_seat`) VALUES
(39997, 74618, 3, 0, -1),
(39998, 74618, 3, 0, -1),
(39999, 74654, 3, 0, -1);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceEntry` IN (74618, 74654);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18, 39997, 74618, 0, 9, 25385, 0, 0, 0, '', "Panicked Bunny - Spell Click Condition"),
(18, 39998, 74618, 0, 9, 25385, 0, 0, 0, '', "Terrified Squirrel - Spell Click Condition"),
(18, 39999, 74654, 0, 9, 25392, 0, 0, 0, '', "Injured Fawn - Spell Click Condition");

-- Disrupting the Rituals
UPDATE `quest_template` SET `PrevQuestId` = 25408 WHERE `ID` = 25382;

-- The Black Heart of Flame
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_tholembaar_summon_bunny", `VehicleId` = 721 WHERE `entry` = 40121;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_tholembaar" WHERE `entry` = 40107;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_tyrus_blackhorn" WHERE `entry` = 39933;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (40121, 40107, 39933) AND `source_type` = 0;

DELETE FROM `spell_script_names` WHERE `spell_id` = 74793;
INSERT INTO `spell_script_names` VALUES
(74793, "spell_tholembaar_summoning_ritual");

DELETE FROM `creature_template_aura` WHERE `entry` = 39933;
INSERT INTO `creature_template_aura` VALUES
(39933, 49414); 

DELETE FROM `creature` WHERE `id` = 40169;
DELETE FROM `creature_template_aura` WHERE `entry` = 40169;
UPDATE `creature_template` SET `flags_extra` = 128 WHERE `entry` = 40169;

DELETE FROM `spell_area` WHERE `spell` = 74862;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(74862, 5013, 25428, 0, 0, 0, 2, 1, 11, 0);

DELETE FROM `creature_text` WHERE `entry` = 40172;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40172, 0, 0, "The dark ashes swirl around Tyrus Blackhorn, who utters an incantation:", 16, 0, 100, 0, 0, 0, "Tyrus Blackhorn Freed"),
(40172, 1, 0, "Ashes from the plane below, scattered by the hand of foe...", 12, 0, 100, 0, 0, 20773, "Tyrus Blackhorn Freed"),
(40172, 2, 0, "Gods of terror, quake and thunder, tear these mortal bonds asunder!", 12, 0, 100, 0, 0, 20774, "Tyrus Blackhorn Freed"),
(40172, 3, 0, "Tyrus Blackhorn barks a cruel laugh.", 16, 0, 100, 0, 0, 20775, "Tyrus Blackhorn Freed"),
(40172, 4, 0, "Thank you, mortal! Your heroism in The Inferno has made my escape possible.", 12, 0, 100, 0, 0, 20776, "Tyrus Blackhorn Freed"),
(40172, 5, 0, "As a reward, I will allow you to live.", 12, 0, 100, 0, 0, 20777, "Tyrus Blackhorn Freed"),
(40172, 6, 0, "But your time will come soon enough. Yes, mortal. Soon enough...", 12, 0, 100, 0, 0, 20778, "Tyrus Blackhorn");

DELETE FROM `creature_queststarter` WHERE `quest` = 29066;

-- Fighting Fire With ... Anything
UPDATE `quest_template` SET `PrevQuestId` = 25408 WHERE `ID` = 25381;

-- Last Stand at Whistling Grove
UPDATE `quest_template` SET `ExclusiveGroup` = -25381 WHERE `ID` IN (25381, 25382, 25392, 29066);
UPDATE `quest_template` SET `PrevQuestId` = 25381 WHERE `ID` = 25940;

-- Whistling Grove

DELETE FROM `creature` WHERE id IN (40190, 40240, 40250, 40819, 40242);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`) VALUES
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5227.436, -1522.309, 1376.341, 4.171337, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5227.389, -1469.328, 1381.323, 6.073746, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5227.585, -1471.613, 1366.897, 5.148721, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5226.897, -1518.313, 1378.047, 2.583087, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5230.172, -1516.929, 1372.149, 1.186824, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5231.46, -1521.439, 1358.68, 2.408554, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5230.545, -1522.688, 1370.942, 4.886922, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5225.532, -1470.859, 1376.926, 4.29351, 120, 0, 0), -- 40240 (Area: 5014) 
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5231.844, -1520.585, 1376.343, 5.951573, 120, 0, 0), -- 40240 (Area: 5014)
-- (NULL, 40250, -1, 1, 1, 5, 0, 65, 1.719585, 120, 0, 0), -- 40250 (Area: 5014) (Auras: 46598 - 46598, 101386 - 101386)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5223.052, -1468.99, 1369.75, 3.543018, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5228.243, -1470.922, 1374.221, 5.5676, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5225.617, -1520.238, 1368.173, 3.281219, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5232.708, -1519.083, 1366.378, 0.1047198, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40819, 1, 616, 5014, 1, 33554433, 5225.458, -1508.104, 1356.005, 0.5950447, 120, 10, 1), -- 40819 (Area: 5014) (possible waypoints or random movement)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5227.822, -1517.188, 1357.478, 5.044002, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5231.685, -1521.922, 1368.444, 5.5676, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5230.583, -1520.019, 1382.933, 0.1570796, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5225.366, -1467.392, 1382.678, 2.199115, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5231.478, -1518.04, 1357.736, 3.647738, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5228.127, -1520.941, 1381.615, 3.961897, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5223.316, -1469.807, 1375.745, 3.612832, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5254.562, -1536.917, 1361.515, 0.1570796, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5227.344, -1466.229, 1358.125, 4.34587, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40819, 1, 616, 5014, 1, 33554433, 5240.104, -1547.396, 1370.175, 3.141593, 120, 10, 1), -- 40819 (Area: 5014) (possible waypoints or random movement)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5225.493, -1465.91, 1375.731, 1.727876, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5255.822, -1538.179, 1380.846, 3.804818, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5253.913, -1536.399, 1372.503, 3.159046, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5256.414, -1534.167, 1382.123, 1.832596, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5225.278, -1465.799, 1369.654, 1.832596, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5260.071, -1536.637, 1362.767, 3.001966, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5228.057, -1470.306, 1357.66, 2.426008, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5228.605, -1467.741, 1368.593, 0.4363323, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5259.939, -1535.309, 1373.814, 0.3665192, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5257.866, -1533.972, 1377.833, 1.343904, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5259.461, -1537.722, 1380.995, 5.916666, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5258.569, -1535.925, 1388.085, 0.5235988, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5255.68, -1536.684, 1384.038, 3.036873, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5255.41, -1532.71, 1370.023, 2.129302, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5258.083, -1539.698, 1376.032, 4.502949, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5251.487, -1434.608, 1389.464, 5.009095, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5287.604, -1535.038, 1391.455, 2.513274, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5288.77, -1534.953, 1395.116, 1.466077, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5285.886, -1534.911, 1387.822, 3.01942, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5252.866, -1435.943, 1377.245, 5.5676, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5287.339, -1538.405, 1368.478, 1.27409, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5251.712, -1433.894, 1392.731, 0.06981317, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5248.115, -1433.712, 1361.961, 6.248279, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5248.708, -1432.531, 1378.231, 2.617994, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40819, 1, 616, 5014, 1, 33554433, 5250.832, -1456.282, 1361.109, 4.190253, 120, 10, 1), -- 40819 (Area: 5014) (possible waypoints or random movement)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5250.826, -1432.701, 1383.775, 1.919862, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5287.051, -1533.411, 1368.571, 5.096361, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5285.564, -1537.384, 1379.757, 3.612832, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5254.288, -1433.634, 1371.646, 0.3316126, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5250.092, -1436.045, 1379.982, 3.595378, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5286.874, -1537.96, 1386.412, 4.29351, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5250.583, -1437.024, 1373.364, 4.625123, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5253.184, -1433.747, 1383.544, 0.1396263, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5290.155, -1532.405, 1379.038, 0.9773844, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5286.396, -1533.125, 1380.895, 1.937315, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40819, 1, 616, 5014, 1, 33554433, 5275.51, -1525.196, 1367.422, 4.443581, 120, 10, 1), -- 40819 (Area: 5014) (possible waypoints or random movement)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5299.8, -1485.224, 1381.339, 3.263766, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5252.354, -1431.368, 1373.315, 0.9250245, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5288.248, -1449.444, 1380.02, 3.892084, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5289.634, -1537.833, 1391.177, 5.288348, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5300.674, -1483.16, 1385.482, 1.884956, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5300.458, -1488.42, 1379.728, 4.014257, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5301.397, -1482.231, 1368.452, 5.061455, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5291.174, -1534.142, 1386.323, 0.6981317, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5289.196, -1538.422, 1382.622, 4.834562, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40819, 1, 616, 5014, 1, 33554433, 5299.491, -1509.127, 1382.423, 3.024142, 120, 10, 1), -- 40819 (Area: 5014) (possible waypoints or random movement)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5254.155, -1434.406, 1362.276, 3.054326, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40819, 1, 616, 5014, 1, 33554433, 5288.854, -1483.628, 1367.117, 5.736904, 120, 10, 1), -- 40819 (Area: 5014) (possible waypoints or random movement)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5299.749, -1487.498, 1368.265, 0.7330383, 120, 10, 1), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915) (possible waypoints or random movement)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5250.103, -1431.45, 1361.959, 5.113815, 120, 0, 0), -- 40190 (Area: 5014) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5298.54, -1482.75, 1377.003, 2.670354, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40819, 1, 616, 5014, 1, 33554433, 5293.786, -1514.543, 1372.604, 1.894371, 120, 10, 1), -- 40819 (Area: 5014) (possible waypoints or random movement)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5300.772, -1485.948, 1389.589, 4.031711, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5303.708, -1487.483, 1386.231, 5.235988, 120, 0, 0), -- 40240 (Area: 5014)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5303.53, -1484.146, 1389.879, 0.6283185, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5289.332, -1446.457, 1389.086, 2.373648, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5289.552, -1450.045, 1368.314, 1.239184, 120, 0, 0), -- 40190 (Area: 5016) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40819, 1, 616, 5014, 1, 33554433, 5311.186, -1420.191, 1384.055, 1.635323, 120, 10, 1), -- 40819 (Area: 5016) (possible waypoints or random movement)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5305.259, -1485.88, 1382.65, 6.021386, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5291.582, -1450.385, 1376.879, 4.852015, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5287.734, -1447.191, 1384.447, 3.089233, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5290.664, -1449.41, 1389.195, 5.078908, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5303.411, -1481.92, 1379.648, 1.27409, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5290.669, -1445.778, 1387.146, 0.8726646, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5303.21, -1485.672, 1394.867, 6.021386, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5293.259, -1448.432, 1383.212, 6.056293, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5288.385, -1448.46, 1386.116, 3.455752, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5291.82, -1445.156, 1378.965, 0.6981317, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40190, 1, 616, 5014, 1, 33554433, 5287.799, -1446.219, 1369.144, 5.8294, 120, 0, 0), -- 40190 (Area: 5016) (Auras: 101386 - 101386, 74915 - 74915)
(NULL, 40240, 1, 616, 5014, 1, 33554433, 5288.983, -1443.345, 1377.788, 1.850049, 120, 0, 0), -- 40240 (Area: 5016)
(NULL, 40242, 1, 616, 5014, 1, 33554433, 5254.456, -1505.632, 1364.67, 2.687807, 120, 0, 0); -- 40242 (Area: 5014)

DELETE FROM npc_spellclick_spells WHERE npc_entry IN (40240, 40190);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(40240, 75140, 3, 0),
(40190, 43671, 1, 0);

UPDATE creature_template SET 
VehicleId = 729, 
IconName = 'vehichleCursor',
spell1 = 74922, 
spell2 = 74974, 
type_flags = 1074790400, 
unit_flags2 = 0x04000000,
modelid1 = 31729, 
modelid2 = 0,
unit_flags = 516,
ScriptName = 'npc_climbing_tree'
WHERE entry = 40190;
UPDATE creature_template SET IconName = 'LootAll', InhabitType = 4, ScriptName = "npc_hyjal_bear_cub" WHERE entry = 40240;
UPDATE creature_template SET VehicleId = 734, modelid1 = 32815, modelid2 = 0, spell2 = 75070, spell4 = 75139, type_flags = 1074790400, ScriptName = "npc_treetop" WHERE entry = 40250;
UPDATE creature_template SET modelid1 = 31379, modelid2 = 0, type_flags = 1572864, ScriptName = 'npc_soft_bunny' WHERE entry = 40242;
UPDATE creature_template SET ScriptName = "npc_rescued_bear_cub" WHERE entry = 40288;

UPDATE creature_template SET type_flags = 1, type = 1, family = 4, minlevel = maxlevel = 80, faction = 2136, unit_flags = 32768, unit_flags2 = 2048, baseattacktime = 2000, rangeattacktime = 2000 WHERE entry = 40819;

UPDATE creature_model_info SET BoundingRadius = 37.5, CombatReach = 50 WHERE DisplayID = 36863;

DELETE FROM spell_linked_spell WHERE spell_trigger IN (43671);
INSERT INTO spell_linked_spell VALUES
(43671, 74920, 0, "Cast Climbing Tree aura on passenger");

DELETE FROM creature_template_aura WHERE entry = 40190;
INSERT INTO creature_template_aura VALUES
(40190, 74915);

DELETE FROM spell_script_names WHERE spell_id IN (74922, 74974, 75070, 76120);
INSERT INTO spell_script_names VALUES
(74922, "spell_climb_up_down"),
(74974, "spell_climb_up_down"),
(75070, "spell_climb_up_down"),
(76120, "spell_get_rid_of_bear");

DELETE FROM item_script_names WHERE Id IN (54439);
INSERT INTO item_script_names VALUES
(54439, "item_hyjal_bear_cub");

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`='21' AND `SourceGroup`='40250' AND `SourceEntry`='75139';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`) VALUES 
('21', '40250', '75139', '2', '54439', '1');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`='13' AND `SourceGroup` = '1' AND `SourceEntry`='75139';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`) VALUES 
('13', '1', '75139', '31', '0', '3', '40242');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND (`SourceGroup` = 40240 OR `SourceGroup` = 40190);
INSERT INTO `conditions` (SourceTypeOrReferenceId,SourceGroup,SourceEntry,SourceId,ElseGroup,ConditionTypeOrReference,ConditionTarget,ConditionValue1,ConditionValue2,ConditionValue3,NegativeCondition,ErrorTextId,ScriptName,Comment) VALUES
(18, 40190, 43671, 0, 0, 9, 0, 25462, 0, 0, 0, 0, '', 'Npc_spellclick_spells-QuestMustBeAccepted'),
(18, 40240, 75140, 0, 0, 9, 0, 25462, 0, 0, 0, 0, '', 'Npc_spellclick_spells-QuestMustBeAccepted');

/*---------------------------------------------------------------------------------------------------------------*/
/*                                             Sanctuary of Malorne                                              */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `creature_terrainswap` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `areaId` = 5019);
DELETE FROM `creature` WHERE `areaId` = 5019;

SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 54392, 1, 616, 5019, 1, 33554432, 38781, 1, 4394.140, -2107.480, 1204.520, 6.231, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 39858, 1, 616, 5019, 1, 33554432, 0, 1, 4422.33, -2080.43, 1211.123, 5.654867, 300, 0, 0, 57, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 3, 43550, 1, 616, 5019, 1, 33554432, 0, 1, 4421.68, -2095.55, 1205.883, 4.904375, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 4, 43551, 1, 616, 5019, 1, 33554432, 0, 1, 4422.02, -2098.77, 1205.823, 1.675516, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 5, 40331, 1, 616, 5019, 1, 33554432, 0, 1, 4411.69, -2077.85, 1210.783, 5.497787, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 6, 9699, 1, 616, 5019, 1, 33554432, 0, 1, 4379.674, -2052.662, 1216.819, 3.316208, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 7, 9699, 1, 616, 5019, 1, 33554432, 0, 1, 4492.197, -2042.197, 1202.817, 5.722659, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 8, 49780, 1, 616, 5019, 1, 33554432, 0, 1, 4454.699, -2034.963, 1209.874, 3.017555, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 9, 49780, 1, 616, 5019, 1, 33554432, 0, 1, 4489.276, -2089.473, 1196.93, 2.357557, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 10, 49780, 1, 616, 5019, 1, 33554432, 0, 1, 4400.021, -2123.55, 1200.363, 4.227775, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 11, 49780, 1, 616, 5019, 1, 33554432, 0, 1, 4408.87, -2006.491, 1219.701, 5.750471, 120, 10, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 12, 40333, 1, 616, 5019, 1, 33554432, 0, 1, 4399.672, -2022.083, 1218.45, 1.099557, 300, 0, 0, 210, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 13, 40333, 1, 616, 5019, 1, 33554432, 0, 1, 4461.713, -2074.417, 1206.177, 6.248279, 300, 0, 0, 210, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 14, 40333, 1, 616, 5019, 1, 33554432, 0, 1, 4429.152, -2030.417, 1213.74, 1.361357, 300, 0, 0, 210, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 15, 40333, 1, 616, 5019, 1, 33554432, 0, 1, 4447.337, -2099.932, 1204.597, 5.51524, 300, 0, 0, 210, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 16, 40333, 1, 616, 5019, 1, 33554432, 0, 1, 4403.605, -2116.026, 1202.876, 4.956735, 300, 0, 0, 210, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 17, 54393, 1, 616, 5019, 1, 1, 38781, 1, 4394.140, -2107.480, 1204.520, 6.231, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 18, 52671, 1, 616, 5019, 1, 1, 25082, 0, 4439.890, -2079.850, 1206.100, 5.393, 300, 0, 0, 77490, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 19, 54320, 1, 616, 5019, 1, 1, 0, 1, 4407.390, -2052.170, 1319.040, 1.116, 64800, 0, 0, 387450, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 20, 41480, 1, 616, 5019, 1, 1, 0, 1, 4439.270, -2081.830, 1205.980, 5.139, 300, 0, 0, 57, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 21, 40333, 1, 616, 5019, 1, 1, 0, 1, 4474.150, -2098.520, 1198.860, 6.075, 300, 0, 0, 210, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 22, 40333, 1, 616, 5019, 1, 1, 0, 1, 4472.670, -2106.630, 1199.400, 6.170, 300, 0, 0, 210, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 23, 40333, 1, 616, 5019, 1, 1, 0, 1, 4435.260, -2096.150, 1205.730, 5.702, 300, 0, 0, 210, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 24, 40333, 1, 616, 5019, 1, 1, 0, 1, 4441.100, -2088.600, 1205.840, 5.588, 300, 0, 0, 210, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 25, 43550, 1, 616, 5019, 1, 1, 0, 1, 4422.820, -2093.820, 1205.830, 5.875, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 26, 43551, 1, 616, 5019, 1, 1, 0, 1, 4424.900, -2100.330, 1205.660, 0.189, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 27, 40331, 1, 616, 5019, 1, 1, 0, 1, 4423.340, -2082.870, 1210.660, 5.549, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `creature_terrainswap` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 16;
INSERT INTO `creature_terrainswap` VALUES
(@GUID + 1, 719),
(@GUID + 2, 719),
(@GUID + 3, 719),
(@GUID + 4, 719),
(@GUID + 5, 719),
(@GUID + 6, 719),
(@GUID + 7, 719),
(@GUID + 8, 719),
(@GUID + 9, 719),
(@GUID + 10, 719),
(@GUID + 11, 719),
(@GUID + 12, 719),
(@GUID + 13, 719),
(@GUID + 14, 719),
(@GUID + 15, 719),
(@GUID + 16, 719);

DELETE FROM `creature_emote` WHERE `guid` BETWEEN @GUID + 12 AND @GUID + 16;
INSERT INTO `creature_emote` VALUES
(@GUID + 12, 375),
(@GUID + 13, 375),
(@GUID + 14, 375),
(@GUID + 15, 375),
(@GUID + 16, 375);

-- Prepping the Soil
UPDATE `gameobject_template` SET `ScriptName` = "go_flameward", `data2` = 60000 WHERE `entry` IN (202902, 202927, 202928, 202929, 202930);
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `unit_flags` = 0, `modelid1` = 33947, `modelid2` = 0, `faction` = 2252, `ScriptName` = "npc_activated_flameward" WHERE `entry` = 40460;
UPDATE `creature_template` SET `faction` = 2146, `unit_flags` = 0, `AIName` = '', `ScriptName` = "npc_hyjal_ashbearer" WHERE `entry` = 46925;

DELETE FROM `creature_text` WHERE `entry` = 40460;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40460, 0, 0, "Defend the flameward!", 41, 0, 100, 0, 0, 0, "Activated Flameward"),
(40460, 1, 0, "Victory! The flameward has been defended.", 41, 0, 100, 0, 0, 0, "Activated Flameward");

DELETE FROM `creature_template_aura` WHERE `entry` = 40460;
INSERT INTO `creature_template_aura` VALUES
(40460, 75454);

-- Hell's Shells
UPDATE `creature_template` SET `VehicleId` = 750, `faction` = 2147, `minlevel` = 81, `maxlevel` = 81, `ScriptName` = "npc_nemesis" WHERE `entry` = 40340;
UPDATE `creature_template` SET `faction` = 35, `modelid1` = 31171, `modelid2` = 0, `unit_flags` = 33555200, `flags_extra` = 0, `ScriptName` = "npc_heap_of_core_hound_innards" WHERE `entry` = 40500;

DELETE FROM `creature_template_aura` WHERE `entry` = 40500;
INSERT INTO `creature_template_aura` VALUES
(40500, 75537);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 40340;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`, `required_seat`) VALUES
(40340, 75570, 3, 0, -1);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 75570;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 75570, 0, 31, 3, 40340, 0, 0, '', "Retrieving Shell Target Entry Condition");

DELETE FROM `creature_terrainswap` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` IN (40340));
DELETE FROM `creature` WHERE `id` = 40340;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 40340, 1, 616, 4861, 1, 33554432, 0, 1, 4513.817, -2440.759, 1134.390, 4.131, 180, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1);

DELETE FROM `creature_terrainswap` WHERE `guid` IN (@GUID + 1, @GUID + 2);
INSERT INTO `creature_terrainswap` VALUES
(@GUID + 1, 719),
(@GUID + 2, 719);

DELETE FROM `waypoint_data` WHERE `id` = @GUID + 1;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(@GUID + 1, 1, 4484.020, -2470.057, 1129.416, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 2, 4481.750, -2509.103, 1130.037, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 3, 4509.037, -2546.690, 1125.417, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 4, 4559.783, -2569.884, 1122.590, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 5, 4605.869, -2576.590, 1125.653, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 6, 4634.175, -2570.056, 1135.447, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 7, 4666.371, -2551.483, 1142.521, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 8, 4681.108, -2531.843, 1146.149, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 9, 4716.868, -2498.020, 1153.473, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 10, 4713.847, -2467.871, 1154.275, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 11, 4683.058, -2449.308, 1153.115, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 12, 4659.772, -2425.919, 1154.051, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 13, 4683.058, -2449.308, 1153.115, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 14, 4713.847, -2467.871, 1154.275, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 15, 4716.868, -2498.020, 1153.473, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 16, 4681.108, -2531.843, 1146.149, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 17, 4666.371, -2551.483, 1142.521, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 18, 4634.175, -2570.056, 1135.447, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 19, 4605.869, -2576.590, 1125.653, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 20, 4559.783, -2569.884, 1122.590, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 21, 4509.037, -2546.690, 1125.417, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 22, 4481.750, -2509.103, 1130.037, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 23, 4484.020, -2470.057, 1129.416, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 24, 4513.817, -2440.759, 1134.390, 0, 0, 0, 0, 100, 0);

DELETE FROM `creature_path` WHERE `guid` = @GUID + 1;
INSERT INTO `creature_path` VALUES
(@GUID + 1, @GUID + 1);

DELETE FROM `creature_text` WHERE `entry` = 40340;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40340, 0, 0, "%s is distracted by the odor of fresh meat.", 16, 0, 100, 0, 0, 0, "Nemesis"),
(40340, 1, 0, "%s roars in fury!", 16, 0, 100, 0, 0, 0, "Nemesis"),
(40340, 2, 0, "%s is angry - run for it!", 41, 0, 100, 0, 0, 0, "Nemesis");

DELETE FROM `spell_script_names` WHERE `spell_id` = 75576;
INSERT INTO `spell_script_names` VALUES
(75576, "spell_force_player_to_take_shell_fragment");

DELETE FROM `creature_loot_template` WHERE `Item` = 54745;

-- Tortolla Speaks
DELETE FROM `creature_terrainswap` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` IN (40341));
DELETE FROM `creature` WHERE `id` = 40341;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 40341, 1, 616, 5018, 1, 33554432, 0, 1, 4620.516, -1975.476, 1193.59, 3.508112, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `creature_terrainswap` WHERE `guid` IN (@GUID + 1);
INSERT INTO `creature_terrainswap` VALUES
(@GUID + 1, 719);

UPDATE `creature_template` SET `modelid1` = 34371, `faction` = 2252 WHERE `entry` = 40341;

-- Children of Tortolla
DELETE FROM `creature` WHERE `id` IN (40561, 40555);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4844.128, -1720.368, 1207.956, 3.253535, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4825.584, -1679.516, 1198.256, 3.254556, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 3, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4836.798, -1784.231, 1189.239, 2.180244, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 4, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4815.577, -1756.028, 1193.41, 0.07644036, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 5, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4819.272, -1803.092, 1199.121, 2.215548, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 6, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4780.97, -1786.937, 1194.648, 2.854217, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 7, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4777.739, -1758.896, 1185.927, 6.075, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 8, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4792.224, -1681.092, 1188.349, 5.161215, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 9, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4761.485, -1696.251, 1181.505, 2.778707, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 10, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4717.549, -1712.243, 1171.213, 2.05048, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 11, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4689.053, -1733.175, 1178.222, 0.4261986, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 12, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4650.484, -1755.106, 1182.323, 3.560216, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 13, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4684.255, -1768.342, 1178.336, 3.301308, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 14, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4602.91, -1800.37, 1211.339, 5.179031, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 15, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4626.11, -1797.564, 1192.889, 1.634467, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 16, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4602.995, -1758.056, 1196.108, 5.709576, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 17, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4576.585, -1769.702, 1195.61, 0.5717336, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 18, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4724.863, -1747.1, 1168.884, 5.957301, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 19, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4570.65, -1788.701, 1199.728, 2.410986, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 20, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4585.148, -1809.459, 1224.948, 4.995095, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 21, 40561, 1, 616, 5018, 1, 33554432, 0, 1, 4588.645, -1877.448, 1160.17, 5.002351, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1);

UPDATE `creature_template` SET `faction` = 2146, `unit_flags` = 32768, `InhabitType` = 3, `AIName` = '', `ScriptName` = "npc_hyjal_deep_corruptor" WHERE `entry` = 40561;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `faction` = 35, `unit_flags` = 768, `AIName` = '', `ScriptName` = '' WHERE `entry` = 40555;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `faction` = 35, `unit_flags` = 33536, `AIName` = '', `ScriptName` = '' WHERE `entry` = 40555;

-- Breaking the Bonds
DELETE FROM `creature_terrainswap` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` IN (42389));
DELETE FROM `creature` WHERE `id` = 42389;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 42389, 1, 616, 5018, 1, 33554432, 0, 1, 4635.74, -1990.613, 1198.568, 2.234021, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 42389, 1, 616, 5018, 1, 33554432, 0, 1, 4618.175, -1956.542, 1197.545, 5.061455, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `creature_terrainswap` WHERE `guid` IN (@GUID + 1, @GUID + 2);
INSERT INTO `creature_terrainswap` VALUES
(@GUID + 1, 719),
(@GUID + 2, 719);

UPDATE `creature_template` SET `modelid1` = 32832, `modelid2` = 0, `unit_flags` = 33554432, `InhabitType` = 4, `flags_extra` = 0 WHERE `entry` = 42389;

DELETE FROM `creature_template_aura` WHERE `entry` = 42389;

INSERT INTO `creature_aura` VALUES
(@GUID + 1, 75602),
(@GUID + 1, 83305),
(@GUID + 2, 75602),
(@GUID + 2, 80852);

DELETE FROM `gameobject` WHERE `id` IN (202954, 202955);
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID + 1, 202954, 1, 616, 5018, 1, 33554432, 4613.743, -1944.292, 1191.002, 6.126106, 0, 0, -0.07845879, 0.9969174, 300, 0, 1, 0),
(@GUID + 2, 202955, 1, 616, 5018, 1, 33554432, 4643.527, -2001.189, 1192.032, 3.438303, 0, 0, -0.9890156, 0.1478114, 300, 0, 1, 0);

UPDATE `gameobject_template` SET `data6` = 30, `ScriptName` = "go_hyjal_rod_of_subjugation" WHERE `entry` IN (202954, 202955);

DELETE FROM `spell_area` WHERE `spell` IN (75605, 75606);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(75605, 5018, 25514, 0, 0, 0, 2, 1, 9, 0),
(75605, 5022, 25514, 0, 0, 0, 2, 1, 9, 0),
(75605, 5019, 25514, 0, 0, 0, 2, 1, 9, 0),
(75605, 5020, 25514, 0, 0, 0, 2, 1, 9, 0),
(75606, 5018, 25514, 0, 0, 0, 2, 1, 9, 0),
(75606, 5022, 25514, 0, 0, 0, 2, 1, 9, 0),
(75606, 5019, 25514, 0, 0, 0, 2, 1, 9, 0),
(75606, 5020, 25514, 0, 0, 0, 2, 1, 9, 0);

DELETE FROM `creature_text` WHERE `entry` = 40551;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40551, 0, 0, "Mortal! You overreach.", 12, 0, 100, 0, 0, 0, "Twilight Dominator"),
(40551, 0, 1, "No - No! This one is ours...", 12, 0, 100, 0, 0, 0, "Twilight Dominator"),
(40551, 0, 2, "The master will not suffer this insult!", 12, 0, 100, 0, 0, 0, "Twilight Dominator"),
(40551, 0, 3, "The master's grasp is not so easily severed...", 12, 0, 100, 0, 0, 0, "Twilight Dominator"),
(40551, 0, 4, "Wretched... bag of ... flesh!", 12, 0, 100, 0, 0, 0, "Twilight Dominator");

UPDATE `creature_template` SET `faction` = 2146, `minlevel` = 80, `maxlevel` = 80, `modelid1` = 22702, `AIName` = '', `ScriptName` = "npc_hyjal_twilight_dominator" WHERE `entry` = 40551;

-- An Ancient Awakens
UPDATE `quest_template` SET `ExclusiveGroup` = -25514 WHERE `ID` IN (25514, 25519);
UPDATE `quest_template` SET `PrevQuestId` = 25514 WHERE `ID` = 25520;

UPDATE `creature_template` SET `ScriptName` = "npc_hyjal_hamuul_runetotem" WHERE `entry` = 39858;

DELETE FROM `creature_text` WHERE `entry` = 46998;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(46998, 0, 0, "A vision of Ysera materializes before you.", 16, 0, 100, 0, 0, 0, ''),
(46998, 1, 0, "So Tortolla has risen to fight at our side. You are wise, $n; it is difficult to earn that ancient's trust. He will be a stalwart companion.", 12, 0, 100, 1, 0, 0, '');

DELETE FROM `creature_template_bytes` WHERE `entry` = 46998;
INSERT INTO `creature_template_bytes` VALUES
(46998, 0, 33554432);

DELETE FROM `creature_queststarter` WHERE `quest` = 25830;
INSERT INTO `creature_queststarter` VALUES
(46987, 25830),
(46998, 25830),
(40289, 25830),
(47002, 25830);

-- Hamuul Runetotem
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (11379, 11551, 11552);
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`, `box_text`) VALUES
(11379, 0, 0, "Tell me about Tortolla.", 1, 1, 11551, 0, 0, 0, 0, ''),
(11551, 0, 0, "Then what happened?", 1, 1, 11552, 0, 0, 0, 0, '');

-- The Last Living Lorekeeper
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `faction` = 35, `ScriptName` = "npc_nordu" WHERE `entry` = 41381;

DELETE FROM `creature_terrainswap` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` IN (41381, 41396));
DELETE FROM `creature` WHERE `id` IN (41381, 41396);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 41396, 1, 616, 5781, 1, 33554432, 0, 1, 4692.471, -2047.073, 1222.301, 3.519911, 60, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 2, 41396, 1, 616, 5781, 1, 33554432, 0, 1, 4696.358, -2065.497, 1220.260, 3.735899, 60, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 3, 41396, 1, 616, 5781, 1, 33554432, 0, 1, 4714.687, -2069.948, 1219.698, 6.056749, 60, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 4, 41396, 1, 616, 5781, 1, 33554432, 0, 1, 4718.500, -2045.900, 1224.068, 1.446735, 60, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 5, 41396, 1, 616, 5781, 1, 33554432, 0, 1, 4710.102, -2056.756, 1220.316, 3.329333, 60, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 6, 41396, 1, 616, 5781, 1, 33554432, 0, 1, 4683.918, -2061.050, 1222.544, 3.293990, 60, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 7, 41396, 1, 616, 5781, 1, 33554432, 0, 1, 4734.755, -2076.660, 1222.452, 3.576737, 60, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 8, 41396, 1, 616, 5781, 1, 33554432, 0, 1, 4728.002, -2091.092, 1216.567, 2.068768, 60, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 9, 41396, 1, 616, 5781, 1, 33554432, 0, 1, 4752.284, -2106.138, 1223.221, 5.548082, 60, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 10, 41396, 1, 616, 5781, 1, 33554432, 0, 1, 4726.804, -2117.729, 1209.841, 4.232540, 60, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 11, 41396, 1, 616, 5781, 1, 33554432, 0, 1, 4675.897, -2067.070, 1223.931, 0.353389, 60, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 12, 41381, 1, 616, 5781, 1, 33554432, 0, 1, 4627.089, -2088.879, 1237.790, 0.324000, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `creature_terrainswap` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 11;
INSERT INTO `creature_terrainswap` VALUES
(@GUID + 1, 719),
(@GUID + 2, 719),
(@GUID + 3, 719),
(@GUID + 4, 719),
(@GUID + 5, 719),
(@GUID + 6, 719),
(@GUID + 7, 719),
(@GUID + 8, 719),
(@GUID + 9, 719),
(@GUID + 10, 719),
(@GUID + 11, 719),
(@GUID + 12, 719);

DELETE FROM `creature_template_aura` WHERE `entry` = 41381;
INSERT INTO `creature_template_aura` VALUES
(41381, 77490);

UPDATE `quest_template` SET `ExclusiveGroup` = -25807 WHERE `ID` IN (25807, 25611, 25520);
UPDATE `quest_template` SET `PrevQuestId` = 25807 WHERE `ID` = 25830;

-- Aessina's Miracle
UPDATE `creature_template` SET `VehicleId` = 825, `minlevel` = 82, `maxlevel` = 82, `faction` = 1, `unit_flags` = 33554952, `InhabitType` = 4, `modelid1` = 11686, `modelid2` = 11686 WHERE `entry` = 41459;
UPDATE `creature_template` SET `minlevel` = 82, `maxlevel` = 82, `faction` = 1, `unit_flags` = 776, `InhabitType` = 4, `ScriptName` = '' WHERE `entry` = 41406;

DELETE FROM `creature_template_aura` WHERE `entry` = 41459;
INSERT INTO `creature_template_aura` VALUES
(41459, 77589);

DELETE FROM `creature_text` WHERE `entry` = 41406;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(41406, 0, 0, "Who are you, $c, to bear such a burden?", 12, 0, 100, 0, 0, 20733, ''),
(41406, 1, 0, "Protector of the animals...  Slayer of dragons...  Champion of the ancients...", 12, 0, 100, 0, 0, 20734, ''),
(41406, 2, 0, "My dearest old friend Nordu has bestowed to you a great gift, $r. The gift of life.", 12, 0, 100, 0, 0, 20735, ''),
(41406, 3, 0, "Now I entrust you with an even greater responsibility.", 12, 0, 100, 0, 0, 20736, ''),
(41406, 4, 0, "By your hand, this mountain will bloom again. It is yours to protect and defend.", 12, 0, 100, 0, 0, 20737, ''),
(41406, 5, 0, "See that it thrives. Drive out those who would do it harm. Do this in my name.", 12, 0, 100, 0, 0, 20738, ''),
(41406, 6, 0, "There will be no second chances, $r.", 12, 0, 100, 0, 0, 20739, '');

DELETE FROM `creature_text` WHERE `entry` = 41480;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(41480, 0, 0, "$n! You did it! I can't believe my eyes... the Inferno is gone... What has Aessina done!?", 12, 0, 100, 1, 0, 0, '');

/*---------------------------------------------------------------------------------------------------------------*/
/*                                              The Scorched Plain                                               */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `creature` WHERE `id` IN (41492, 41497, 41501, 41509, 41500);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 41492, 1, 616, 5017, 1, 1, 0, 1, 4611.859, -3354.493, 1020.523, 4.869469, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 41497, 1, 616, 5017, 1, 1, 0, 1, 4610.041, -3342.807, 1025.64, 2.199115, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 3, 41509, 1, 616, 5017, 1, 1, 0, 1, 4613.180, -3380.520, 1019.220, 4.291, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 4, 41509, 1, 616, 5017, 1, 1, 0, 1, 4600.530, -3373.540, 1019.100, 4.382, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 5, 41509, 1, 616, 5017, 1, 1, 0, 1, 4624.340, -3357.410, 1035.670, 5.780, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 6, 41509, 1, 616, 5017, 1, 1, 0, 1, 4628.180, -3351.270, 1035.670, 5.772, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 7, 41509, 1, 616, 5017, 1, 1, 0, 1, 4643.960, -3347.700, 1022.210, 0.062, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 8, 41509, 1, 616, 5017, 1, 1, 0, 1, 4646.570, -3340.650, 1023.370, 6.259, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 9, 41509, 1, 616, 5017, 1, 1, 0, 1, 4634.130, -3376.600, 1018.350, 5.775, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 10, 41509, 1, 616, 5017, 1, 1, 0, 1, 4636.950, -3372.040, 1018.990, 5.838, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 11, 41509, 1, 616, 5017, 1, 1, 0, 1, 4601.570, -3340.600, 1025.560, 2.779, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 12, 41509, 1, 616, 5017, 1, 1, 0, 1, 4603.710, -3338.680, 1025.560, 2.712, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 13, 41509, 1, 616, 5017, 1, 1, 0, 1, 4604.970, -3335.920, 1025.560, 2.712, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 14, 41509, 1, 616, 5017, 1, 1, 0, 1, 4606.090, -3333.350, 1025.560, 2.732, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 15, 41500, 1, 616, 5017, 1, 1, 0, 1, 4541.950, -3304.850, 1009.410, 6.055, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 16, 41500, 1, 616, 5017, 1, 1, 0, 1, 4554.200, -3341.740, 1009.280, 5.163, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 17, 41500, 1, 616, 5017, 1, 1, 0, 1, 4538.840, -3365.850, 1009.150, 3.989, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 18, 41500, 1, 616, 5017, 1, 1, 0, 1, 4547.480, -3407.890, 1007.660, 5.737, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 19, 41500, 1, 616, 5017, 1, 1, 0, 1, 4667.470, -3401.820, 1022.840, 5.764, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 20, 41500, 1, 616, 5017, 1, 1, 0, 1, 4598.860, -3278.800, 1015.770, 2.332, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 21, 41500, 1, 616, 5017, 1, 1, 0, 1, 4595.440, -3249.210, 1013.140, 1.664, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 22, 41500, 1, 616, 5017, 1, 1, 0, 1, 4568.880, -3289.810, 1009.790, 4.335, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 23, 41500, 1, 616, 5017, 1, 1, 0, 1, 4643.310, -3224.230, 1037.270, 1.032, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 24, 41500, 1, 616, 5017, 1, 1, 0, 1, 4614.790, -3196.190, 1035.300, 2.057, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 25, 41500, 1, 616, 5017, 1, 1, 0, 1, 4615.540, -3151.890, 997.518, 1.715, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 26, 41500, 1, 616, 5017, 1, 1, 0, 1, 4629.670, -3128.830, 1003.880, 1.291, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 27, 41500, 1, 616, 5017, 1, 1, 0, 1, 4588.880, -3108.620, 992.812, 2.414, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 28, 41500, 1, 616, 5017, 1, 1, 0, 1, 4575.840, -3088.830, 992.300, 4.543, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 29, 41500, 1, 616, 5017, 1, 1, 0, 1, 4572.450, -3061.040, 994.866, 2.646, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 30, 41500, 1, 616, 5017, 1, 1, 0, 1, 4508.370, -3086.160, 991.752, 3.604, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 31, 41500, 1, 616, 5017, 1, 1, 0, 1, 4527.980, -3133.460, 994.519, 5.360, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 32, 41500, 1, 616, 5017, 1, 1, 0, 1, 4660.170, -3036.450, 1064.340, 0.844, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 33, 41500, 1, 616, 5017, 1, 1, 0, 1, 4630.950, -3007.840, 1066.720, 2.167, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 34, 41500, 1, 616, 5017, 1, 1, 0, 1, 4611.400, -2963.390, 1068.340, 2.242, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 35, 41500, 1, 616, 5017, 1, 1, 0, 1, 4659.310, -2934.630, 1084.440, 0.109, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 36, 41500, 1, 616, 5017, 1, 1, 0, 1, 4685.640, -2971.370, 1081.590, 5.438, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 37, 41500, 1, 616, 5017, 1, 1, 0, 1, 4697.600, -2995.790, 1077.640, 5.473, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 38, 41500, 1, 616, 5017, 1, 1, 0, 1, 4689.410, -3062.700, 1065.190, 4.236, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 39, 41500, 1, 616, 5017, 1, 1, 0, 1, 4676.720, -3073.940, 1062.170, 3.734, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 40, 41500, 1, 616, 5017, 1, 1, 0, 1, 4721.600, -3123.320, 1063.780, 6.217, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 41, 41500, 1, 616, 5017, 1, 1, 0, 1, 4747.370, -3117.320, 1076.500, 0.178, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 42, 41500, 1, 616, 5017, 1, 1, 0, 1, 4672.740, -3164.330, 1048.570, 3.932, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 43, 41500, 1, 616, 5017, 1, 1, 0, 1, 4694.390, -3193.770, 1050.140, 5.027, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 44, 41500, 1, 616, 5017, 1, 1, 0, 1, 4718.840, -3218.770, 1055.670, 0.323, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 45, 41500, 1, 616, 5017, 1, 1, 0, 1, 4663.270, -3243.700, 1037.490, 4.403, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 46, 41500, 1, 616, 5017, 1, 1, 0, 1, 4580.210, -2915.640, 1072.350, 1.552, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 47, 41500, 1, 616, 5017, 1, 1, 0, 1, 4564.570, -2954.880, 1063.290, 4.028, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 48, 41500, 1, 616, 5017, 1, 1, 0, 1, 4549.550, -2951.960, 1061.510, 3.282, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 49, 41500, 1, 616, 5017, 1, 1, 0, 1, 4543.560, -2969.550, 1061.470, 4.543, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 50, 41500, 1, 616, 5017, 1, 1, 0, 1, 4663.838, -3343.640, 1025.097, 4.1618, 20, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 51, 41500, 1, 616, 5017, 1, 1, 0, 1, 4657.422, -3358.128, 1022.802, 3.7702, 20, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 52, 41500, 1, 616, 5017, 1, 1, 0, 1, 4650.292, -3377.664, 1019.850, 4.113, 20, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 53, 41500, 1, 616, 5017, 1, 1, 0, 1, 4627.977, -3392.523, 1016.700, 3.7244, 20, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1);

UPDATE `creature_template` SET `npcflag` = 0, `unit_flags` = 0, `DamageModifier` = 5, `ArmorModifier` = 10 WHERE `entry` = 41509;

UPDATE `creature_template` SET `AIName` = "SmartAI", `ScriptName` = '', `faction` = 2253, `unit_class` = 8 WHERE `entry` = 41500;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 41500 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(41500, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3000, 4700, 11, 9053, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Twilight Scorchlord - On Reached Home - Cast Fireball (SmartCast)"),
(41500, 0, 1, 0, 25, 0, 100, 0, 0, 0, 0, 0, 11, 77627, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Twilight Scorchlord - On Reset - Cast Summon Fiery Minion");

-- Lost Wardens
UPDATE `quest_template` SET `PrevQuestId` = 25843 WHERE `ID` = 25881;

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_lost_warden" WHERE `entry` = 41499;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 41499 AND `source_type` = 0;

DELETE FROM `creature_text` WHERE `entry` = 41499;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(41499, 0, 0, "We're still in this fight? I've got to report to Irontree!", 12, 0, 100, 0, 0, 0, ''),
(41499, 0, 1, "Thank you, $c! Back to the fight!", 12, 0, 100, 0, 0, 0, ''),
(41499, 0, 2, "The tide has turned? I've got to get back to the fight!", 12, 0, 100, 0, 0, 0, ''),
(41499, 0, 3, "I... I think I can make it back to Irontree. We can win this!", 12, 0, 100, 0, 0, 0, ''),
(41499, 0, 4, "Go on ahead, I'll catch up at Irontree's emcampment. Thank you!", 12, 0, 100, 0, 0, 0, ''),
(41499, 0, 5, "Twilight's Hammer is on the run? I've got to get back to the front!", 12, 0, 100, 0, 0, 0, ''),
(41499, 0, 6, "My weapons are nearby - we can regroup with Irontree.", 12, 0, 100, 0, 0, 0, '');

-- Hyjal Recycling Program
UPDATE `quest_template` SET `PrevQuestId` = 25899 WHERE `ID` = 25901;
UPDATE `creature_template` SET `npcflag` = 3 WHERE `entry` = 41497;

-- The Strength of Tortolla / Finish Nemesis
UPDATE `creature_template` SET `unit_flags` = 520 WHERE `entry` = 41581;
DELETE FROM `creature` WHERE `id` IN (41557, 41581);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 41557, 1, 616, 5099, 1, 1, 0, 1, 4675.819, -3649.001, 695.401, 0.056876, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 41557, 1, 616, 5099, 1, 1, 0, 1, 4671.522, -3650.743, 695.561, 4.798326, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `spell_script_names` WHERE `spell_id` = 77736;
INSERT INTO `spell_script_names` VALUES
(77736, "spell_turtle_power");

/*---------------------------------------------------------------------------------------------------------------*/
/*                                               Darkwhisper Gorge                                               */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `creature` WHERE `id` IN (39621, 39879, 39618, 39619);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 39621, 1, 616, 4991, 1, 1, 0, 1, 4551.661, -3982.54, 944.1094, 3.647738, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 39879, 1, 616, 4991, 1, 1, 0, 1, 4553.56, -3979.674, 944.1095, 3.176499, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 3, 39618, 1, 616, 4991, 1, 1, 0, 1, 4478.538, -4058.049, 935.9963, 1.029744, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 4, 39619, 1, 616, 4991, 1, 1, 0, 1, 4477.752, -4052.363, 936.1326, 4.886922, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 5, 39619, 1, 616, 4991, 1, 1, 0, 1, 4479.179, -4054.017, 936.1663, 3.717551, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 6, 39619, 1, 616, 4991, 1, 1, 0, 1, 4483.355, -4053.228, 935.7129, 3.717551, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 7, 39619, 1, 616, 4991, 1, 1, 0, 1, 4479.26, -4046.425, 936.4553, 4.747295, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 8, 39619, 1, 616, 4991, 1, 1, 0, 1, 4480.463, -4052.266, 936.1483, 4.380776, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 9, 39619, 1, 616, 4991, 1, 1, 0, 1, 4482.689, -4056.689, 935.7598, 3.717551, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 10, 39619, 1, 616, 4991, 1, 1, 0, 1, 4476.71, -4054.448, 936.1667, 4.956735, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 11, 39619, 1, 616, 4991, 1, 1, 0, 1, 4479.008, -4050.309, 935.9877, 4.572762, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 12, 39619, 1, 616, 4991, 1, 1, 0, 1, 4480.722, -4055.514, 935.9777, 3.717551, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 13, 39619, 1, 616, 4991, 1, 1, 0, 1, 4482.179, -4054.842, 935.7932, 3.717551, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 14, 39619, 1, 616, 4991, 1, 1, 0, 1, 4484.46, -4055.922, 935.5449, 3.717551, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 15, 39619, 1, 616, 4991, 1, 1, 0, 1, 4485.927, -4052.917, 935.5359, 3.717551, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 16, 39619, 1, 616, 4991, 1, 1, 0, 1, 4482.26, -4049.858, 935.9769, 3.717551, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 17, 39619, 1, 616, 4991, 1, 1, 0, 1, 4485.74, -4050.267, 935.717, 3.717551, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 18, 39619, 1, 616, 4991, 1, 1, 0, 1, 4474.683, -4049.684, 936.6363, 5.270895, 120, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `creature_template_bytes` WHERE `entry` = 39621;
INSERT INTO `creature_template_bytes` VALUES
(39621, 0, 8);

DELETE FROM `creature_template_aura` WHERE `entry` = 39618;
INSERT INTO `creature_template_aura` VALUES
(39618, 74073);

-- Signed in Blood
UPDATE `creature_template` SET `faction` = 35 WHERE `entry` = 39618;
UPDATE `creature_template` SET `faction` = 1770, `npcflag` = 1, `ScriptName` = "npc_hyjal_twilight_recruit" WHERE `entry` = 39619;

DELETE FROM `creature_text` WHERE `entry` = 39619;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39619, 0, 0, "You want something?", 12, 0, 100, 0, 0, 0, ''),
(39619, 0, 1, "You have something to show me?", 12, 0, 100, 0, 0, 0, ''),
(39619, 0, 2, "Fine.  I'll come with you.  This had better be important.", 12, 0, 100, 0, 0, 0, ''),
(39619, 1, 0, "Lead the Twilight Recruit away from the group and use the Blackjack to knock him out.", 41, 0, 100, 0, 0, 0, '');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 74087;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`, `NegativeCondition`, `ErrorTextId`,`ScriptName`,`Comment`) VALUES
(17, 0, 74087, 0, 31, 1, 3, 39619, 0, 0, 0, '', "Knock Out Recruit - Target Recruit");

/*---------------------------------------------------------------------------------------------------------------*/
/*                                            The Twilight Gauntlet                                              */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `creature` WHERE `id` IN (39348, 39344, 39342, 39453, 40564);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 39348, 1, 616, 4984, 1, 1, 0, 1, 4390.053, -4228.302, 916.9584, 0.1569574, 180, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),

(@GUID + 2, 39344, 1, 616, 4984, 1, 1, 0, 1, 4423.031, -4134.244, 939.6682, 5.715493, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 3, 39344, 1, 616, 4984, 1, 1, 0, 1, 4371.97, -4180.251, 935.1658, 3.540238, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 4, 39344, 1, 616, 4984, 1, 1, 0, 1, 4406.399, -4226.171, 915.8185, 4.22632, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 5, 39344, 1, 616, 4984, 1, 1, 0, 1, 4458.459, -4293.425, 908.025, 2.741792, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 6, 39344, 1, 616, 4984, 1, 1, 0, 1, 4356.232, -4285.064, 908.9053, 6.268982, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 7, 39344, 1, 616, 4984, 1, 1, 0, 1, 4371.375, -4336.844, 902.4692, 3.465505, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 8, 39344, 1, 616, 4984, 1, 1, 0, 1, 4346.764, -4344.799, 902.8716, 0.9253698, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 9, 39344, 1, 616, 4984, 1, 1, 0, 1, 4384.839, -4389.935, 898.8477, 0.3214738, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 10, 39344, 1, 616, 4984, 1, 1, 0, 1, 4400.869, -4376.727, 900.1355, 6.165734, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 11, 39344, 1, 616, 4984, 1, 1, 0, 1, 4340.684, -4419.088, 899.7774, 4.516718, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 12, 39344, 1, 616, 4984, 1, 1, 0, 1, 4309.577, -4374.07, 906.2821, 6.060704, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 13, 39344, 1, 616, 4984, 1, 1, 0, 1, 4401.468, -4451.476, 896.686, 5.498477, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 14, 39344, 1, 616, 4984, 1, 1, 0, 1, 4398.059, -4485.312, 895.12, 3.059505, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 15, 39344, 1, 616, 4984, 1, 1, 0, 1, 4358.323, -4489.096, 900.2631, 0.80127, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 16, 39344, 1, 616, 4984, 1, 1, 0, 1, 4391.037, -4514.24, 892.7906, 0.4120748, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 17, 39344, 1, 616, 4984, 1, 1, 0, 1, 4438.03, -4500.294, 893.1905, 1.038924, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 18, 39344, 1, 616, 4984, 1, 1, 0, 1, 4427.394, -4533.172, 888.7565, 4.76908, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 19, 39344, 1, 616, 4984, 1, 1, 0, 1, 4399.115, -4543.943, 891.0982, 3.401922, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 20, 39344, 1, 616, 4984, 1, 1, 0, 1, 4502.747, -4546.324, 881.9398, 0.5290127, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 21, 39344, 1, 616, 4984, 1, 1, 0, 1, 4416.5, -4424.588, 899.1115, 3.308347, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 22, 39344, 1, 616, 4984, 1, 1, 0, 1, 4522.039, -4506.958, 883.478, 0.9131055, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 23, 39344, 1, 616, 4984, 1, 1, 0, 1, 4526.986, -4503.501, 883.692, 0.6099855, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 24, 39344, 1, 616, 4984, 1, 1, 0, 1, 4557.656, -4554.398, 888.0759, 3.8793, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 25, 39344, 1, 616, 4984, 1, 1, 0, 1, 4559.458, -4585.829, 887.5151, 1.381251, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 36, 39344, 1, 616, 4984, 1, 1, 0, 1, 4421.056, -4503.279, 893.0085, 6.104555, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 37, 39344, 1, 616, 4984, 1, 1, 0, 1, 4390.69, -4492.813, 896.0903, 3.52609, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),

(@GUID + 38, 39342, 1, 616, 4984, 1, 1, 0, 1, 4426.009, -4301.042, 904.0894, 1.553343, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 39, 39342, 1, 616, 4984, 1, 1, 0, 1, 4403.821, -4231.059, 914.5039, 1.553343, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 40, 39342, 1, 616, 4984, 1, 1, 0, 1, 4368.593, -4181.674, 935.3036, 5.72468, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 41, 39342, 1, 616, 4984, 1, 1, 0, 1, 4358.982, -4285.104, 908.9133, 3.127426, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 42, 39342, 1, 616, 4984, 1, 1, 0, 1, 4391.438, -4376.686, 899.4877, 1.553343, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 43, 39342, 1, 616, 4984, 1, 1, 0, 1, 4413.878, -4421.871, 899.3458, 2.493412, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 44, 39342, 1, 616, 4984, 1, 1, 0, 1, 4358.559, -4488.854, 900.1291, 3.943564, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 45, 39342, 1, 616, 4984, 1, 1, 0, 1, 4440.749, -4495.675, 894.2526, 4.502949, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 46, 39342, 1, 616, 4984, 1, 1, 0, 1, 4339.382, -4421.668, 899.5341, 3.787364, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 47, 39342, 1, 616, 4984, 1, 1, 0, 1, 4411.351, -4419.219, 899.0972, 3.787364, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 48, 39342, 1, 616, 4984, 1, 1, 0, 1, 4439.251, -4498.22, 893.6512, 4.180516, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 49, 39342, 1, 616, 4984, 1, 1, 0, 1, 4459.884, -4508.814, 890.7452, 1.553343, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 50, 39342, 1, 616, 4984, 1, 1, 0, 1, 4427.581, -4536.486, 888.4641, 1.627487, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 51, 39342, 1, 616, 4984, 1, 1, 0, 1, 4395.663, -4544.863, 891.8702, 1.553343, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 52, 39342, 1, 616, 4984, 1, 1, 0, 1, 4372.424, -4475.957, 897.1564, 3.787364, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 53, 39342, 1, 616, 4984, 1, 1, 0, 1, 4504.008, -4545.586, 881.8732, 3.669907, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 54, 39342, 1, 616, 4984, 1, 1, 0, 1, 4367.995, -4406.958, 898.5673, 1.553343, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 55, 39342, 1, 616, 4984, 1, 1, 0, 1, 4530.775, -4557.545, 883.1616, 4.443686, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 56, 39342, 1, 616, 4984, 1, 1, 0, 1, 4549.216, -4517.991, 884.3346, 3.787364, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 57, 39342, 1, 616, 4984, 1, 1, 0, 1, 4565.156, -4557.849, 886.5259, 1.553343, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 58, 39342, 1, 616, 4984, 1, 1, 0, 1, 4411.351, -4419.219, 899.0972, 3.787364, 120, 10, 0, 232470, 0, 1, 0, 0, 0, 0, 1),

(@GUID + 59, 39453, 1, 616, 4984, 1, 1, 0, 1, 4405.038, -4293.583, 905.1371, 0.4673995, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 60, 39453, 1, 616, 4984, 1, 1, 0, 1, 4379.83, -4276.889, 908.2941, 2.682141, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 61, 39453, 1, 616, 4984, 1, 1, 0, 1, 4387.269, -4283.926, 906.9199, 3.290531, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 62, 39453, 1, 616, 4984, 1, 1, 0, 1, 4378.034, -4281.793, 907.722, 6.084641, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 63, 39453, 1, 616, 4984, 1, 1, 0, 1, 4405.763, -4282.912, 906.2674, 1.87135, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 64, 39453, 1, 616, 4984, 1, 1, 0, 1, 4396.579, -4346.2, 901.2372, 1.968058, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 65, 39453, 1, 616, 4984, 1, 1, 0, 1, 4411.841, -4487.168, 894.2551, 5.099715, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 66, 39453, 1, 616, 4984, 1, 1, 0, 1, 4396.268, -4450.929, 896.4735, .787364, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 67, 39453, 1, 616, 4984, 1, 1, 0, 1, 4398.544, -4421.338, 898.0502, 3.787364, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 68, 39453, 1, 616, 4984, 1, 1, 0, 1, 4431.685, -4309.297, 903.5512, 0.09772325, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 69, 39453, 1, 616, 4984, 1, 1, 0, 1, 4351.476, -4310.129, 905.9641, 4.235642, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 70, 39453, 1, 616, 4984, 1, 1, 0, 1, 4376.175, -4215.342, 925.7111, 3.787364, 60, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1);

UPDATE `creature_template` SET `faction` = 2102 WHERE `entry` = 39344;
UPDATE `creature_template` SET `faction` = 1770, `minlevel` = 80, `maxlevel` = 80, `ArmorModifier` = 10 WHERE `entry` = 39342;

DELETE FROM `waypoint_data` WHERE `id` = @GUID + 1;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(@GUID + 1, 1, 4387.438, -4256.667, 910.407, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 2, 4353.270, -4321.735, 905.233, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 3, 4322.042, -4374.572, 904.380, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 4, 4316.710, -4404.867, 902.598, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 5, 4372.784, -4467.122, 897.067, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 6, 4425.370, -4495.661, 892.866, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 7, 4434.295, -4518.553, 889.947, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 8, 4454.930, -4537.035, 884.603, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 9, 4500.772, -4539.303, 882.164, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 10, 4454.930, -4537.035, 884.603, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 11, 4434.295, -4518.553, 889.947, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 12, 4425.370, -4495.661, 892.866, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 13, 4372.784, -4467.122, 897.067, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 14, 4316.710, -4404.867, 902.598, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 15, 4322.042, -4374.572, 904.380, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 16, 4353.270, -4321.735, 905.233, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 17, 4387.438, -4256.667, 910.407, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 18, 4390.053, -4228.302, 916.958, 0, 0, 0, 0, 100, 0);

DELETE FROM `creature_path` WHERE `guid` = @GUID + 1;
INSERT INTO `creature_path` VALUES
(@GUID + 1, @GUID + 1);

DELETE FROM `gameobject` WHERE `areaId` = 4984;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID + 1, 202747, 1, 616, 4984, 1, 1, 4482.390, -4554.670, 882.102, 2.815, 0, 0, 0.986719, 0.162439, 300, 0, 1, 0),
(@GUID + 2, 202747, 1, 616, 4984, 1, 1, 4410.870, -4535.180, 890.081, 2.157, 0, 0, 0.881276, 0.472601, 300, 0, 1, 0),
(@GUID + 3, 202747, 1, 616, 4984, 1, 1, 4401.800, -4511.290, 892.650, 1.874, 0, 0, 0.805894, 0.59206, 300, 0, 1, 0),
(@GUID + 4, 202747, 1, 616, 4984, 1, 1, 4412.260, -4464.390, 896.712, 1.423, 0, 0, 0.652881, 0.75746, 300, 0, 1, 0),
(@GUID + 5, 202747, 1, 616, 4984, 1, 1, 4335.020, -4284.210, 912.836, 2.423, 0, 0, 0.936208, 0.351446, 300, 0, 1, 0),
(@GUID + 6, 202747, 1, 616, 4984, 1, 1, 4437.180, -4237.220, 918.583, 0.354, 0, 0, 0.175998, 0.98439, 300, 0, 1, 0),
(@GUID + 7, 202747, 1, 616, 4984, 1, 1, 4435.020, -4189.660, 930.567, 1.387, 0, 0, 0.639396, 0.768878, 300, 0, 1, 0),
(@GUID + 8, 202736, 1, 616, 4984, 1, 1, 4366.850, -4245.160, 919.429, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 9, 202736, 1, 616, 4984, 1, 1, 4324.380, -4440.470, 904.750, 0.617, 0, 0, 0.3034, 0.952863, 3600, 0, 1, 0),
(@GUID + 10, 202619, 1, 616, 4984, 1, 1, 4381.230, -4269.660, 908.218, 4.698, 0, 0, 0.712321, -0.701854, 300, 0, 1, 0),
(@GUID + 11, 202619, 1, 616, 4984, 1, 1, 4403.330, -4287.970, 905.648, 5.946, 0, 0, 0.167613, -0.985853, 300, 0, 1, 0),
(@GUID + 12, 202619, 1, 616, 4984, 1, 1, 4385.340, -4312.620, 904.748, 4.018, 0, 0, 0.905469, -0.424412, 300, 0, 1, 0),
(@GUID + 13, 202619, 1, 616, 4984, 1, 1, 4379.330, -4341.170, 900.991, 4.863, 0, 0, 0.652089, -0.758143, 300, 0, 1, 0),
(@GUID + 14, 202619, 1, 616, 4984, 1, 1, 4355.200, -4364.710, 902.870, 3.916, 0, 0, 0.925948, -0.377651, 300, 0, 1, 0),
(@GUID + 15, 202619, 1, 616, 4984, 1, 1, 4384.500, -4390.590, 898.838, 5.738, 0, 0, 0.269118, -0.963107, 300, 0, 1, 0),
(@GUID + 16, 202619, 1, 616, 4984, 1, 1, 4405.060, -4373.040, 900.190, 0.692, 0, 0, 0.33916, 0.940729, 300, 0, 1, 0),
(@GUID + 17, 202619, 1, 616, 4984, 1, 1, 4419.570, -4345.810, 901.753, 0.590, 0, 0, 0.290714, 0.95681, 300, 0, 1, 0),
(@GUID + 18, 202619, 1, 616, 4984, 1, 1, 4443.750, -4319.050, 902.058, 0.857, 0, 0, 0.415498, 0.909594, 300, 0, 1, 0),
(@GUID + 19, 202619, 1, 616, 4984, 1, 1, 4427.850, -4386.630, 900.511, 4.057, 0, 0, 0.896963, -0.442106, 300, 0, 1, 0),
(@GUID + 20, 202619, 1, 616, 4984, 1, 1, 4397.650, -4401.850, 899.638, 4.360, 0, 0, 0.820143, -0.572159, 300, 0, 1, 0),
(@GUID + 21, 202619, 1, 616, 4984, 1, 1, 4420.030, -4427.640, 899.680, 4.961, 0, 0, 0.614101, -0.789227, 300, 0, 1, 0),
(@GUID + 22, 202619, 1, 616, 4984, 1, 1, 4407.420, -4450.960, 897.421, 4.234, 0, 0, 0.85445, -0.519533, 300, 0, 1, 0),
(@GUID + 23, 202619, 1, 616, 4984, 1, 1, 4421.910, -4477.990, 896.529, 5.648, 0, 0, 0.312319, -0.949977, 300, 0, 1, 0),
(@GUID + 24, 202619, 1, 616, 4984, 1, 1, 4435.020, -4494.480, 895.144, 5.393, 0, 0, 0.430693, -0.902499, 300, 0, 1, 0),
(@GUID + 25, 202619, 1, 616, 4984, 1, 1, 4411.870, -4513.710, 890.911, 3.300, 0, 0, 0.996882, -0.0789103, 300, 0, 1, 0);

-- Waste of Flesh
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_immolated_supplicant" WHERE `entry` = 39453;

DELETE FROM `creature_template_aura` WHERE `entry` = 39453;
INSERT INTO `creature_template_aura` VALUES
(39453, 73876);

DELETE FROM `creature_text` WHERE `entry` = 39453;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39453, 0, 0, "I've been given another chance to serve?  I will not fail again!", 12, 0, 100, 0, 0, 0, 'Immolated Supplicant');

-- Twilight Training
UPDATE `quest_template` SET `ExclusiveGroup` = -25330 WHERE `ID` IN (25330, 25224, 25223);

/*---------------------------------------------------------------------------------------------------------------*/
/*                                           The Forge of Supplicants                                            */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `creature` WHERE `id` = 36198;
DELETE FROM `creature` WHERE `id` IN (39391, 39828, 40536, 43564, 46974, 39413, 39406, 39412, 43565) AND `areaId` = 4994;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 39391, 1, 616, 4994, 1, 1, 0, 1, 4528.876, -4732.033, 887.3992, 3.071779, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 39391, 1, 616, 4994, 1, 1, 0, 1, 4522.116, -4728.903, 888.0658, 5.183628, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 3, 39391, 1, 616, 4994, 1, 1, 0, 1, 4524.683, -4730.393, 887.8115, 3.944444, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 4, 39391, 1, 616, 4994, 1, 1, 0, 1, 4526.207, -4728.712, 887.18, 3.961897, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 5, 39391, 1, 616, 4994, 1, 1, 0, 1, 4526.471, -4732.577, 887.9816, 2.827433, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 6, 39391, 1, 616, 4994, 1, 1, 0, 1, 4523.488, -4726.719, 887.6569, 4.712389, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 7, 39391, 1, 616, 4994, 1, 1, 0, 1, 4593.876, -4748.55, 888.6945, 4.729842, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 8, 39391, 1, 616, 4994, 1, 1, 0, 1, 4603.239, -4747.71, 888.6794, 4.729842, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 9, 39391, 1, 616, 4994, 1, 1, 0, 1, 4596.951, -4748.323, 888.6891, 4.729842, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 10, 39391, 1, 616, 4994, 1, 1, 0, 1, 4599.814, -4748.12, 888.7047, 4.729842, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 11, 39391, 1, 616, 4994, 1, 1, 0, 1, 4593.78, -4751.045, 889.0636, 4.729842, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 12, 39391, 1, 616, 4994, 1, 1, 0, 1, 4596.726, -4750.764, 889.0349, 4.729842, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 13, 39391, 1, 616, 4994, 1, 1, 0, 1, 4567.993, -4682.228, 883.9725, 1.396263, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 14, 39391, 1, 616, 4994, 1, 1, 0, 1, 4577.13, -4678.634, 883.3334, 2.548181, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 15, 39391, 1, 616, 4994, 1, 1, 0, 1, 4572.401, -4680.25, 883.166, 1.972222, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 16, 39391, 1, 616, 4994, 1, 1, 0, 1, 4570.564, -4676.663, 883.2727, 1.884956, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 17, 39391, 1, 616, 4994, 1, 1, 0, 1, 4566.931, -4678.285, 883.4065, 1.082104, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 18, 39391, 1, 616, 4994, 1, 1, 0, 1, 4574.354, -4675.018, 883.4761, 2.827433, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 19, 39391, 1, 616, 4994, 1, 1, 0, 1, 4606.389, -4748.073, 888.6968, 4.729842, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 20, 39391, 1, 616, 4994, 1, 1, 0, 1, 4600.037, -4750.677, 889.0369, 4.729842, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 21, 39391, 1, 616, 4994, 1, 1, 0, 1, 4606.929, -4750.993, 889.0306, 4.729842, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 22, 39391, 1, 616, 4994, 1, 1, 0, 1, 4603.471, -4750.566, 889.0164, 4.729842, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 23, 39406, 1, 616, 4994, 1, 1, 0, 1, 4599.397, -4756.908, 889.7876, 1.553343, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 24, 39828, 1, 616, 4994, 1, 1, 0, 1, 4564.03, -4695.279, 882.91, 0.4980739, 180, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 25, 40536, 1, 616, 4994, 1, 1, 0, 1, 4618.032, -4726.811, 883.622, 0.488, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 26, 40536, 1, 616, 4994, 1, 1, 0, 1, 4619.921, -4726.038, 883.641, 3.490, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 27, 40536, 1, 616, 4994, 1, 1, 0, 1, 4556.41, -4730.42, 883.5173, 1.27409, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 28, 40536, 1, 616, 4994, 1, 1, 0, 1, 4545.37, -4700.906, 883.4658, 4.729842, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 29, 40536, 1, 616, 4994, 1, 1, 0, 1, 4562.492, -4703.276, 883.47, 5.654867, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 30, 40536, 1, 616, 4994, 1, 1, 0, 1, 4561.787, -4707.229, 883.517, 0.05235988, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 31, 40536, 1, 616, 4994, 1, 1, 0, 1, 4566.355, -4714.33, 883.4334, 1.099557, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 32, 40536, 1, 616, 4994, 1, 1, 0, 1, 4571.155, -4714.252, 883.4451, 1.448623, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 33, 40536, 1, 616, 4994, 1, 1, 0, 1, 4545.168, -4702.905, 883.4459, 1.186824, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 34, 43564, 1, 616, 4994, 1, 1, 0, 1, 4610.84, -4729.36, 883.7813, 1.727876, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 35, 43565, 1, 616, 4994, 1, 1, 0, 1, 4617.89, -4706.24, 883.5123, 3.228859, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 36, 46974, 1, 616, 4994, 1, 1, 0, 1, 4610.49, -4689.64, 887.7153, 4.171337, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 37, 39413, 1, 616, 4994, 1, 1, 0, 1, 4522.829, -4732.38, 888.4071, 0.8552113, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 38, 39412, 1, 616, 4994, 1, 1, 0, 1, 4568.811, -4672.049, 883.4445, 5.183628, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 39, 36198, 1, 616, 4994, 1, 1, 0, 1, 4536.385, -4677.274, 885.6218, 0, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1);

UPDATE `creature_template` SET `minlevel` = 81, `maxlevel` = 81 WHERE `entry` IN (39413, 39412);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 40536 AND `source_type` = 0;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 40536;

DELETE FROM `creature_aura` WHERE `guid` BETWEEN @GUID + 29 AND @GUID + 32;
INSERT INTO `creature_aura` VALUES
(@GUID + 29, 74919),
(@GUID + 30, 74919),
(@GUID + 31, 74919),
(@GUID + 32, 74919);

UPDATE `creature_template` SET `unit_flags` = 32768, `InhabitType` = 4 WHERE `entry` = 46974;

DELETE FROM `creature_template_emote` WHERE `entry` = 46974;
INSERT INTO `creature_template_emote` VALUES
(46974, 420);

DELETE FROM `creature_template_bytes` WHERE `entry` = 46974;
INSERT INTO `creature_template_bytes` VALUES
(46974, 0, 50331648);

DELETE FROM `waypoint_data` WHERE `id` = @GUID + 24;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(@GUID + 24, 1, 4573.012, -4690.761, 882.656, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 2, 4585.951, -4691.296, 882.798, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 3, 4591.011, -4684.452, 882.962, 0, 7000, 0, 0, 100, 0),
(@GUID + 24, 4, 4591.115, -4691.192, 882.753, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 5, 4601.884, -4697.501, 882.665, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 6, 4607.770, -4703.145, 882.671, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 7, 4607.699, -4709.780, 882.753, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 8, 4601.354, -4716.783, 882.728, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 9, 4589.256, -4716.279, 882.940, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 10, 4578.661, -4720.515, 882.863, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 11, 4569.416, -4722.972, 882.783, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 12, 4554.673, -4717.855, 882.993, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 13, 4552.551, -4707.329, 882.898, 0, 0, 0, 0, 100, 0),
(@GUID + 24, 14, 4564.030, -4695.279, 882.910, 0, 0, 0, 0, 100, 0);

DELETE FROM `creature_path` WHERE `guid` = @GUID + 24;
INSERT INTO `creature_path` VALUES
(@GUID + 24, @GUID + 24);

-- Physical Training: Forced Labor
DELETE FROM `gameobject` WHERE `id` = 202952;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID + 1, 202952, 1, 616, 4991, 1, 1, 4408.246, -4033.295, 961.2061, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 2, 202952, 1, 616, 4991, 1, 1, 4557.92, -4112.096, 945.3454, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 3, 202952, 1, 616, 4991, 1, 1, 4406.877, -4102.88, 949.3711, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 4, 202952, 1, 616, 4991, 1, 1, 4464.325, -4162.643, 930.3496, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 5, 202952, 1, 616, 4991, 1, 1, 4492.213, -4208.821, 917.1732, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 6, 202952, 1, 616, 4991, 1, 1, 4428.524, -4268.228, 909.5555, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 7, 202952, 1, 616, 4991, 1, 1, 4366.484, -4243.95, 919.6738, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 8, 202952, 1, 616, 4991, 1, 1, 4497.551, -4273.281, 904.8445, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 9, 202952, 1, 616, 4991, 1, 1, 4462.398, -4331.257, 900.5831, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 10, 202952, 1, 616, 4991, 1, 1, 4300.242, -4360.622, 909.6339, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 11, 202952, 1, 616, 4991, 1, 1, 4299.672, -4420.851, 909.6024, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 12, 202952, 1, 616, 4991, 1, 1, 4498.132, -4463.372, 889.267, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 13, 202952, 1, 616, 4991, 1, 1, 4358.516, -4509.535, 903.3046, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 14, 202952, 1, 616, 4991, 1, 1, 4396.203, -4569.547, 899.1417, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 15, 202952, 1, 616, 4991, 1, 1, 4526.454, -4573.938, 883.5504, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 16, 202952, 1, 616, 4991, 1, 1, 4607.82, -4450.257, 884.2547, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 17, 202952, 1, 616, 4991, 1, 1, 4507.292, -4343.708, 904.4334, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 18, 202952, 1, 616, 4991, 1, 1, 4635.484, -4561.696, 888.2448, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 19, 202952, 1, 616, 4991, 1, 1, 4640.839, -4652.755, 883.4282, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 20, 202952, 1, 616, 4991, 1, 1, 4668.813, -4736.84, 883.9556, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 21, 202952, 1, 616, 4991, 1, 1, 4688.688, -4743.266, 882.9263, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 22, 202952, 1, 616, 4991, 1, 1, 4693.057, -4574.307, 890.4346, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 23, 202952, 1, 616, 4991, 1, 1, 4665.603, -4480.802, 892.7896, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 24, 202952, 1, 616, 4991, 1, 1, 4694.906, -4380.592, 896.3793, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 25, 202952, 1, 616, 4991, 1, 1, 4720.452, -4363.967, 898.4398, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 26, 202952, 1, 616, 4991, 1, 1, 4648.758, -4320.132, 902.1305, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 27, 202952, 1, 616, 4991, 1, 1, 4728.71, -4339.391, 895.6419, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 28, 202952, 1, 616, 4991, 1, 1, 4721.423, -4652.09, 881.9202, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 29, 202952, 1, 616, 4991, 1, 1, 4799.094, -4734.71, 880.5033, 0, 0, 0, 0, 1, 120, 0, 1, 0),
(@GUID + 30, 202952, 1, 616, 4991, 1, 1, 4809.415, -4749.12, 881.6194, 0, 0, 0, 0, 1, 120, 0, 1, 0);

UPDATE `gameobject_template` SET `data5` = 1 WHERE `entry` = 202952;
UPDATE `quest_template` SET `RequiredNpcOrGo1` = -202952, `RequiredNpcOrGoCount1` = 5, `RequiredSpellCast1` = 75594 WHERE `ID` = 25509;

DELETE FROM `creature_queststarter` WHERE `quest` = 29000 AND `id` = 39413;

-- Agility Training: Run Like Hell
UPDATE `creature_template` SET `faction` = 14, `speed_run` = 0.7, `ScriptName` = "npc_blazing_trainer" WHERE `entry` = 40434;

DELETE FROM `creature_text` WHERE `entry` = 40434;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40434, 0, 0, "Run away from the Blazing Trainer", 41, 0, 100, 0, 0, 0, 'Blazing Trainer');

-- Mental Training: Speaking the Truth
UPDATE `creature_template` SET `minlevel` = 100, `maxlevel` = 100, `faction` = 6, `ScriptName` = "npc_orb_of_ascension" WHERE `entry` = 39601;

DELETE FROM `creature_text` WHERE `entry` = 39601;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39601, 0, 0, "Do dogs bark?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 1, 0, "Is vinegar sour?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 2, 0, "Is fire hot?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 3, 0, "Are the oceans filled with water?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 4, 0, "Are slaves free?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 5, 0, "Are deserts lush?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 6, 0, "Do liars speak the truth?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 7, 0, "Do rivers flow upstream?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 8, 0, "Is blood red?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 9, 0, "Do wolves howl?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 10, 0, "Do murderers kill?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 11, 0, "Do maggots feast on corpses?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 12, 0, "Do giants tread lightly?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 13, 0, "Does fire consume stone?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 14, 0, "Is ice hot?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension'),
(39601, 15, 0, "Do rocks float on water?", 12, 0, 100, 0, 0, 0, 'Orb of Ascension');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (74008, 74009, 74010, 74011, 74012, 74013);
INSERT INTO `spell_script_names` VALUES
(74008, "spell_answer_the_question"),
(74009, "spell_answer_the_question"),
(74010, "spell_answer_yes_no"),
(74011, "spell_answer_yes_no"),
(74012, "spell_answer_yes_no"),
(74013, "spell_answer_yes_no");

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 76643;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 76643, 0, 31, 3, 39601, 0, 0, '', "Dismiss Orb of Ascension Target Entry Condition");

-- Walking the Dog
UPDATE `quest_template` SET `PrevQuestId` = 25291 WHERE `ID` = 25294;

-- Grudge Match
UPDATE `quest_template` SET `PrevQuestId` = 25494 WHERE `ID` = 25496;
UPDATE `quest_template` SET `NextQuestIdChain` = 25496 WHERE `ID` = 25494;

UPDATE `creature_template` SET `faction` = 35, `ScriptName` = "npc_grommko" WHERE `entry` = 40409;
UPDATE `creature_template` SET `faction` = 2101 WHERE `entry` = 40412;
UPDATE `creature_template` SET `faction` = 1770, `minlevel` = 81, `maxlevel` = 81, `AIName` = '', `ScriptName` = "npc_spawn_of_smolderos_duel" WHERE `entry` = 40427;

DELETE FROM `creature` WHERE `id` IN (40427, 40412);

DELETE FROM `creature_text` WHERE `entry` = 40409;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40409, 0, 0, "You!  Your mutt killed my Butcher!  I will crush you!", 14, 0, 100, 0, 0, 0, "Gromm'Ko");

-- Gather the Intelligence
UPDATE `quest_template` SET `PrevQuestId` = 25296 WHERE `ID` = 25291;

UPDATE `gameobject_template` SET `ScriptName` = "go_outhouse_hideout" WHERE `entry` = 202701;
UPDATE `gameobject_template` SET `ScriptName` = "go_gather_the_intelligence_docs", `data8` = 25296, `flags` = 4 WHERE `entry` IN (202968, 202969);
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_twilight_guard" WHERE `entry` = 39828;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 39828 AND `source_type` = 0;

DELETE FROM `creature_text` WHERE `entry` = 36198;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(36198, 0, 0, "Avoid the Twilight Guards while gathering the intelligence!", 41, 0, 100, 0, 0, 0, '');

-- Seeds of Discord
DELETE FROM `gameobject` WHERE `id` = 202701 AND `areaId` = 4995;

DELETE FROM `creature` WHERE `id` IN (40489, 40491);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 40489, 1, 616, 4995, 1, 1, 0, 1, 4806.363, -4179.269, 897.6142, 4.764749, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 40491, 1, 616, 4995, 1, 1, 0, 1, 4810.658, -4182.63, 897.6142, 3.054326, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1);

UPDATE `creature_template` SET `ScriptName` = "npc_karrgonn" WHERE `entry` = 40489;
UPDATE `creature_template` SET `faction` = 35, `unit_class` = 8, `ScriptName` = "npc_high_cultist_azennios" WHERE `entry` = 40491;

DELETE FROM `creature_text` WHERE `entry` IN (40489, 40491);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40489, 0, 0, "What? I'll show that pipsqueak!", 12, 0, 100, 0, 0, 0, ''),
(40489, 1, 0, "Curses! Who killed the human!? This is not good!", 12, 0, 100, 0, 0, 0, ''),
(40491, 0, 0, "I've got a bad feeling about this.", 12, 0, 100, 0, 0, 0, '');

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 40489;
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(40489, 1, 0, 4802.806, -4195.348, 898.691),
(40489, 1, 1, 4783.600, -4231.614, 893.116);

-- The Greater of Two Evils / Twilight Territory
UPDATE `quest_template` SET `ExclusiveGroup` = -25308 WHERE `ID` IN (25308, 25496, 25309);
UPDATE `quest_template` SET `PrevQuestId` = 25308 WHERE `ID` IN (25310, 25311);

-- Speech Writing for Dummies
DELETE FROM `creature` WHERE `id` = 40922;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 40922, 1, 616, 4995, 1, 1, 0, 1, 4758.893, -4300.714, 896.465, 2.527183, 120, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1);

DELETE FROM `waypoint_data` WHERE `id` = @GUID + 1;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(@GUID + 1, 1, 4745.383, -4289.546, 897.095, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 2, 4735.392, -4283.291, 897.702, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 3, 4726.840, -4280.916, 898.427, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 4, 4718.637, -4279.733, 899.121, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 5, 4694.976, -4280.527, 901.500, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 6, 4670.683, -4286.788, 902.789, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 7, 4651.187, -4288.380, 902.814, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 8, 4621.673, -4288.823, 902.814, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 9, 4600.056, -4281.365, 902.814, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 10, 4586.362, -4275.415, 902.814, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 11, 4577.099, -4272.578, 902.814, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 12, 4559.323, -4270.936, 902.921, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 13, 4577.099, -4272.578, 902.814, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 14, 4586.362, -4275.415, 902.814, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 15, 4600.056, -4281.365, 902.814, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 16, 4621.673, -4288.823, 902.814, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 17, 4651.187, -4288.380, 902.814, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 18, 4670.683, -4286.788, 902.789, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 19, 4694.976, -4280.527, 901.500, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 20, 4718.637, -4279.733, 899.121, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 21, 4726.840, -4280.916, 898.427, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 22, 4735.392, -4283.291, 897.702, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 23, 4745.383, -4289.546, 897.095, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 24, 4731.394, -4864.177, 883.200, 0, 0, 0, 0, 100, 0);

DELETE FROM `creature_path` WHERE `guid` = @GUID + 1;
INSERT INTO `creature_path` VALUES
(@GUID + 1, @GUID + 1);

/*---------------------------------------------------------------------------------------------------------------*/
/*                                                 Doom's Vigil                                                  */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `creature` WHERE `areaId` = 4996;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 39828, 1, 616, 4996, 1, 1, 0, 1, 4799.908, -4853.481, 884.117, 0.4014257, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 39828, 1, 616, 4996, 1, 1, 0, 1, 4799.586, -4828.531, 883.4963, 5.934119, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 3, 39828, 1, 616, 4996, 1, 1, 0, 1, 4799.643, -4848.436, 883.3239, 0.2792527, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 4, 39828, 1, 616, 4996, 1, 1, 0, 1, 4799.252, -4833.76, 883.5771, 0, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 5, 39828, 1, 616, 4996, 1, 1, 0, 1, 4716.722, -4876.624, 883.541, 0.722, 60, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),

(@GUID + 6, 39752, 1, 616, 4996, 1, 1, 0, 1, 4833.320, -4832.410, 881.063, 3.393, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 7, 39752, 1, 616, 4996, 1, 1, 0, 1, 4832.410, -4836.080, 881.137, 3.169, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 8, 39752, 1, 616, 4996, 1, 1, 0, 1, 4833.750, -4840.310, 880.664, 2.898, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 9, 39752, 1, 616, 4996, 1, 1, 0, 1, 4829.550, -4844.410, 881.099, 2.714, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 10, 39752, 1, 616, 4996, 1, 1, 0, 1, 4830.240, -4839.500, 881.220, 3.024, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 11, 39752, 1, 616, 4996, 1, 1, 0, 1, 4827.070, -4843.150, 881.527, 2.953, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 12, 39752, 1, 616, 4996, 1, 1, 0, 1, 4825.310, -4847.680, 881.560, 2.698, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 13, 39752, 1, 616, 4996, 1, 1, 0, 1, 4825.250, -4839.450, 882.039, 3.079, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 14, 39752, 1, 616, 4996, 1, 1, 0, 1, 4828.110, -4833.270, 881.876, 3.342, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 15, 39752, 1, 616, 4996, 1, 1, 0, 1, 4822.020, -4844.180, 882.120, 3.311, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 16, 39752, 1, 616, 4996, 1, 1, 0, 1, 4819.410, -4840.480, 882.409, 1.759, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 17, 39752, 1, 616, 4996, 1, 1, 0, 1, 4822.500, -4837.620, 882.250, 3.244, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 18, 39752, 1, 616, 4996, 1, 1, 0, 1, 4820.010, -4842.780, 882.348, 3.545, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 19, 39752, 1, 616, 4996, 1, 1, 0, 1, 4817.680, -4837.190, 882.427, 3.568, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 20, 39752, 1, 616, 4996, 1, 1, 0, 1, 4816.630, -4841.980, 882.485, 3.474, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 21, 39752, 1, 616, 4996, 1, 1, 0, 1, 4813.510, -4832.940, 882.674, 3.474, 10, 0, 0, 42, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 22, 39749, 1, 616, 4996, 1, 1, 0, 1, 4736.801, -4971.974, 907.6105, 1.239184, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 23, 39749, 1, 616, 4996, 1, 1, 0, 1, 4709.958, -4969.651, 906.7405, 0.6632251, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 24, 39749, 1, 616, 4996, 1, 1, 0, 1, 4747.784, -4972.479, 907.2249, 2.059489, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 25, 39749, 1, 616, 4996, 1, 1, 0, 1, 4770.686, -4977.749, 906.3068, 2.513274, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 26, 40185, 1, 616, 4996, 1, 1, 0, 1, 4748.168, -4967.894, 907.0171, 4.206244, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 27, 40185, 1, 616, 4996, 1, 1, 0, 1, 4735.722, -4969.41, 907.604, 5.410521, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 28, 40185, 1, 616, 4996, 1, 1, 0, 1, 4751.121, -4968.434, 906.5654, 3.979351, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 29, 40185, 1, 616, 4996, 1, 1, 0, 1, 4752.436, -4971.401, 906.2723, 3.717551, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 30, 40185, 1, 616, 4996, 1, 1, 0, 1, 4749.248, -4969.088, 906.8705, 4.066617, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 31, 40185, 1, 616, 4996, 1, 1, 0, 1, 4753.719, -4967.538, 906.1979, 3.892084, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 32, 40185, 1, 616, 4996, 1, 1, 0, 1, 4755.349, -4968.663, 905.9296, 3.752458, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 33, 40185, 1, 616, 4996, 1, 1, 0, 1, 4751.924, -4969.55, 906.422, 3.857178, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 34, 40185, 1, 616, 4996, 1, 1, 0, 1, 4734.01, -4967.295, 907.6109, 5.410521, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 35, 40185, 1, 616, 4996, 1, 1, 0, 1, 4744.249, -4967.609, 907.3305, 4.555309, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 36, 40185, 1, 616, 4996, 1, 1, 0, 1, 4745.938, -4967.387, 907.2384, 4.415683, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 37, 40185, 1, 616, 4996, 1, 1, 0, 1, 4735.815, -4967.193, 907.5782, 5.288348, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 38, 40185, 1, 616, 4996, 1, 1, 0, 1, 4741.294, -4967.306, 907.4531, 4.852015, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 39, 40185, 1, 616, 4996, 1, 1, 0, 1, 4733.05, -4966.83, 907.6174, 5.445427, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 40, 40185, 1, 616, 4996, 1, 1, 0, 1, 4737.599, -4967.007, 907.5464, 5.166174, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 41, 40185, 1, 616, 4996, 1, 1, 0, 1, 4739.689, -4967.069, 907.4923, 4.991642, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 42, 40185, 1, 616, 4996, 1, 1, 0, 1, 4751.873, -4966.606, 906.4872, 4.014257, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 43, 40185, 1, 616, 4996, 1, 1, 0, 1, 4750.035, -4966.573, 906.7408, 4.13643, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 44, 40185, 1, 616, 4996, 1, 1, 0, 1, 4755.694, -4965.92, 905.998, 3.874631, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 45, 40185, 1, 616, 4996, 1, 1, 0, 1, 4753.638, -4965.549, 906.2922, 3.979351, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 46, 40185, 1, 616, 4996, 1, 1, 0, 1, 4744.982, -4965.963, 907.2662, 4.520403, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 47, 40185, 1, 616, 4996, 1, 1, 0, 1, 4733.272, -4965.427, 907.6111, 5.358161, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 48, 40185, 1, 616, 4996, 1, 1, 0, 1, 4747.47, -4965.512, 907.0298, 4.34587, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 49, 40185, 1, 616, 4996, 1, 1, 0, 1, 4750.148, -4965.272, 906.7313, 4.171337, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 50, 40185, 1, 616, 4996, 1, 1, 0, 1, 4743.404, -4965.452, 907.339, 4.660029, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 51, 40185, 1, 616, 4996, 1, 1, 0, 1, 4731.963, -4964.585, 907.6476, 5.393067, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 52, 40185, 1, 616, 4996, 1, 1, 0, 1, 4755.868, -4964.109, 906.0481, 3.944444, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 53, 40185, 1, 616, 4996, 1, 1, 0, 1, 4739.148, -4965.021, 907.4666, 4.991642, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 54, 40185, 1, 616, 4996, 1, 1, 0, 1, 4734.102, -4964.712, 907.5847, 5.288348, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 55, 40185, 1, 616, 4996, 1, 1, 0, 1, 4741.482, -4965.031, 907.3982, 4.817109, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 56, 40185, 1, 616, 4996, 1, 1, 0, 1, 4737.143, -4964.877, 907.5067, 5.113815, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 57, 40185, 1, 616, 4996, 1, 1, 0, 1, 4735.16, -4964.677, 907.5565, 5.235988, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 58, 40185, 1, 616, 4996, 1, 1, 0, 1, 4749.921, -4963.458, 906.7471, 4.24115, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 59, 40185, 1, 616, 4996, 1, 1, 0, 1, 4757.69, -4962.49, 905.6758, 4.45059, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 60, 40185, 1, 616, 4996, 1, 1, 0, 1, 4751.964, -4963.236, 906.5562, 4.13643, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 61, 40185, 1, 616, 4996, 1, 1, 0, 1, 4746.472, -4963.542, 907.0265, 4.45059, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 62, 40185, 1, 616, 4996, 1, 1, 0, 1, 4740.528, -4963.486, 907.3917, 4.869469, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 63, 40185, 1, 616, 4996, 1, 1, 0, 1, 4748.396, -4963.075, 906.8718, 4.34587, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 64, 40185, 1, 616, 4996, 1, 1, 0, 1, 4744.397, -4963.198, 907.1765, 4.590216, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 65, 40185, 1, 616, 4996, 1, 1, 0, 1, 4732.294, -4962.549, 907.6414, 5.305801, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 66, 40619, 1, 616, 4996, 1, 1, 0, 1, 4742.941, -4977.507, 909.3387, 1.623156, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 67, 35374, 1, 616, 4996, 1, 1, 0, 1, 4738.007, -4975.819, 909.1628, 0, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 68, 35374, 1, 616, 4996, 1, 1, 0, 1, 4747.551, -4976.099, 909.126, 0, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 69, 40536, 1, 616, 4996, 1, 1, 0, 1, 4760.930, -4918.204, 884.249, 2.13433, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 70, 40536, 1, 616, 4996, 1, 1, 0, 1, 4756.839, -4920.523, 884.176, 1.8076, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 71, 40536, 1, 616, 4996, 1, 1, 0, 1, 4751.119, -4919.451, 884.375, 1.24683, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 72, 40536, 1, 616, 4996, 1, 1, 0, 1, 4747.358, -4916.983, 884.429, 0.745749, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 73, 39749, 1, 616, 4996, 1, 1, 0, 1, 4736.801, -4971.974, 907.6105, 1.239184, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 74, 39749, 1, 616, 4996, 1, 1, 0, 1, 4709.958, -4969.651, 906.7405, 0.6632251, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 75, 39749, 1, 616, 4996, 1, 1, 0, 1, 4747.784, -4972.479, 907.2249, 2.059489, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 76, 39749, 1, 616, 4996, 1, 1, 0, 1, 4770.686, -4977.749, 906.3068, 2.513274, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 77, 40185, 1, 616, 4996, 1, 1, 0, 1, 4748.168, -4967.894, 907.0171, 4.206244, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 78, 40185, 1, 616, 4996, 1, 1, 0, 1, 4735.722, -4969.41, 907.604, 5.410521, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 79, 40185, 1, 616, 4996, 1, 1, 0, 1, 4751.121, -4968.434, 906.5654, 3.979351, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 80, 40185, 1, 616, 4996, 1, 1, 0, 1, 4752.436, -4971.401, 906.2723, 3.717551, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 81, 40185, 1, 616, 4996, 1, 1, 0, 1, 4749.248, -4969.088, 906.8705, 4.066617, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 82, 40185, 1, 616, 4996, 1, 1, 0, 1, 4753.719, -4967.538, 906.1979, 3.892084, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 83, 40185, 1, 616, 4996, 1, 1, 0, 1, 4755.349, -4968.663, 905.9296, 3.752458, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 84, 40185, 1, 616, 4996, 1, 1, 0, 1, 4751.924, -4969.55, 906.422, 3.857178, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 85, 40185, 1, 616, 4996, 1, 1, 0, 1, 4734.01, -4967.295, 907.6109, 5.410521, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 86, 40185, 1, 616, 4996, 1, 1, 0, 1, 4744.249, -4967.609, 907.3305, 4.555309, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 87, 40185, 1, 616, 4996, 1, 1, 0, 1, 4745.938, -4967.387, 907.2384, 4.415683, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 88, 40185, 1, 616, 4996, 1, 1, 0, 1, 4735.815, -4967.193, 907.5782, 5.288348, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 89, 40185, 1, 616, 4996, 1, 1, 0, 1, 4741.294, -4967.306, 907.4531, 4.852015, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 90, 40185, 1, 616, 4996, 1, 1, 0, 1, 4733.05, -4966.83, 907.6174, 5.445427, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 91, 40185, 1, 616, 4996, 1, 1, 0, 1, 4737.599, -4967.007, 907.5464, 5.166174, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 92, 40185, 1, 616, 4996, 1, 1, 0, 1, 4739.689, -4967.069, 907.4923, 4.991642, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 93, 40185, 1, 616, 4996, 1, 1, 0, 1, 4751.873, -4966.606, 906.4872, 4.014257, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 94, 40185, 1, 616, 4996, 1, 1, 0, 1, 4750.035, -4966.573, 906.7408, 4.13643, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 95, 40185, 1, 616, 4996, 1, 1, 0, 1, 4755.694, -4965.92, 905.998, 3.874631, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 96, 40185, 1, 616, 4996, 1, 1, 0, 1, 4753.638, -4965.549, 906.2922, 3.979351, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 97, 40185, 1, 616, 4996, 1, 1, 0, 1, 4744.982, -4965.963, 907.2662, 4.520403, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 98, 40185, 1, 616, 4996, 1, 1, 0, 1, 4733.272, -4965.427, 907.6111, 5.358161, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 99, 40185, 1, 616, 4996, 1, 1, 0, 1, 4747.47, -4965.512, 907.0298, 4.34587, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 100, 40185, 1, 616, 4996, 1, 1, 0, 1, 4750.148, -4965.272, 906.7313, 4.171337, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 101, 40185, 1, 616, 4996, 1, 1, 0, 1, 4743.404, -4965.452, 907.339, 4.660029, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 102, 40185, 1, 616, 4996, 1, 1, 0, 1, 4731.963, -4964.585, 907.6476, 5.393067, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 103, 40185, 1, 616, 4996, 1, 1, 0, 1, 4755.868, -4964.109, 906.0481, 3.944444, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 104, 40185, 1, 616, 4996, 1, 1, 0, 1, 4739.148, -4965.021, 907.4666, 4.991642, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 105, 40185, 1, 616, 4996, 1, 1, 0, 1, 4734.102, -4964.712, 907.5847, 5.288348, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 106, 40185, 1, 616, 4996, 1, 1, 0, 1, 4741.482, -4965.031, 907.3982, 4.817109, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 107, 40185, 1, 616, 4996, 1, 1, 0, 1, 4737.143, -4964.877, 907.5067, 5.113815, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 108, 40185, 1, 616, 4996, 1, 1, 0, 1, 4735.16, -4964.677, 907.5565, 5.235988, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 109, 40185, 1, 616, 4996, 1, 1, 0, 1, 4749.921, -4963.458, 906.7471, 4.24115, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 110, 40185, 1, 616, 4996, 1, 1, 0, 1, 4757.69, -4962.49, 905.6758, 4.45059, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 111, 40185, 1, 616, 4996, 1, 1, 0, 1, 4751.964, -4963.236, 906.5562, 4.13643, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 112, 40185, 1, 616, 4996, 1, 1, 0, 1, 4746.472, -4963.542, 907.0265, 4.45059, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 113, 40185, 1, 616, 4996, 1, 1, 0, 1, 4740.528, -4963.486, 907.3917, 4.869469, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 114, 40185, 1, 616, 4996, 1, 1, 0, 1, 4748.396, -4963.075, 906.8718, 4.34587, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 115, 40185, 1, 616, 4996, 1, 1, 0, 1, 4744.397, -4963.198, 907.1765, 4.590216, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 116, 40185, 1, 616, 4996, 1, 1, 0, 1, 4732.294, -4962.549, 907.6414, 5.305801, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `creature_aura` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 116;
INSERT INTO `creature_aura` VALUES
(@GUID + 22, 60921),
(@GUID + 23, 60921),
(@GUID + 24, 60921),
(@GUID + 25, 60921),
(@GUID + 26, 60921),
(@GUID + 27, 60921),
(@GUID + 28, 60921),
(@GUID + 29, 60921),
(@GUID + 30, 60921),
(@GUID + 31, 60921),
(@GUID + 32, 60921),
(@GUID + 33, 60921),
(@GUID + 34, 60921),
(@GUID + 35, 60921),
(@GUID + 36, 60921),
(@GUID + 37, 60921),
(@GUID + 38, 60921),
(@GUID + 39, 60921),
(@GUID + 40, 60921),
(@GUID + 41, 60921),
(@GUID + 42, 60921),
(@GUID + 43, 60921),
(@GUID + 44, 60921),
(@GUID + 45, 60921),
(@GUID + 46, 60921),
(@GUID + 47, 60921),
(@GUID + 48, 60921),
(@GUID + 49, 60921),
(@GUID + 50, 60921),
(@GUID + 51, 60921),
(@GUID + 52, 60921),
(@GUID + 53, 60921),
(@GUID + 54, 60921),
(@GUID + 55, 60921),
(@GUID + 56, 60921),
(@GUID + 57, 60921),
(@GUID + 58, 60921),
(@GUID + 59, 60921),
(@GUID + 60, 60921),
(@GUID + 61, 60921),
(@GUID + 62, 60921),
(@GUID + 63, 60921),
(@GUID + 64, 60921),
(@GUID + 65, 60921),
(@GUID + 66, 49414),
(@GUID + 66, 75224),
(@GUID + 67, 49416),
(@GUID + 68, 49416),
(@GUID + 69, 74919),
(@GUID + 70, 74919),
(@GUID + 71, 74919),
(@GUID + 72, 74919),

(@GUID + 73, 92181),
(@GUID + 74, 92181),
(@GUID + 75, 92181),
(@GUID + 76, 92181),
(@GUID + 77, 92181),
(@GUID + 78, 92181),
(@GUID + 79, 92181),
(@GUID + 80, 92181),
(@GUID + 81, 92181),
(@GUID + 82, 92181),
(@GUID + 83, 92181),
(@GUID + 84, 92181),
(@GUID + 85, 92181),
(@GUID + 86, 92181),
(@GUID + 87, 92181),
(@GUID + 88, 92181),
(@GUID + 89, 92181),
(@GUID + 90, 92181),
(@GUID + 91, 92181),
(@GUID + 92, 92181),
(@GUID + 93, 92181),
(@GUID + 94, 92181),
(@GUID + 95, 92181),
(@GUID + 96, 92181),
(@GUID + 97, 92181),
(@GUID + 98, 92181),
(@GUID + 99, 92181),
(@GUID + 100, 92181),
(@GUID + 101, 92181),
(@GUID + 102, 92181),
(@GUID + 103, 92181),
(@GUID + 104, 92181),
(@GUID + 105, 92181),
(@GUID + 106, 92181),
(@GUID + 107, 92181),
(@GUID + 108, 92181),
(@GUID + 109, 92181),
(@GUID + 110, 92181),
(@GUID + 111, 92181),
(@GUID + 112, 92181),
(@GUID + 113, 92181),
(@GUID + 114, 92181),
(@GUID + 115, 92181),
(@GUID + 116, 92181);

DELETE FROM `creature_emote` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 116;
INSERT INTO `creature_emote` VALUES
(@GUID + 1, 375),
(@GUID + 2, 375),
(@GUID + 3, 375),
(@GUID + 4, 375);

DELETE FROM `creature_template_emote` WHERE `entry` = 39752;
INSERT INTO `creature_template_emote` VALUES
(39752, 431);

DELETE FROM `spell_area` WHERE `area` = 4996;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(60922, 4996, 25315, 0, 0, 0, 2, 1, 8, 0),
(49416, 4996, 25315, 25531, 0, 0, 2, 1, 74, 11),
(92183, 4996, 25315, 0, 0, 0, 2, 1, 66, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-(@GUID + 67), -(@GUID + 68));
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(-(@GUID + 67), 0, 0, 0, 1, 0, 100, 0, 1000, 1000, 60000, 60000, 11, 75844, 0, 0, 0, 0, 0, 11, 40619, 5, 0, 0.0, 0.0, 0.0, 0.0, "Graduation Speech Bunny - OOC - Cast Cosmetic Chains"),
(-(@GUID + 68), 0, 0, 0, 1, 0, 100, 0, 1000, 1000, 60000, 60000, 11, 75843, 0, 0, 0, 0, 0, 11, 40619, 5, 0, 0.0, 0.0, 0.0, 0.0, "Graduation Speech Bunny - OOC - Cast Cosmetic Chains");

DELETE FROM `waypoint_data` WHERE `id` = @GUID + 5;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(@GUID + 5, 1, 4731.394, -4864.177, 883.200, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 2, 4756.834, -4858.186, 883.552, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 3, 4778.012, -4859.675, 883.273, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 4, 4789.407, -4882.808, 883.481, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 5, 4787.410, -4897.958, 883.822, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 6, 4783.110, -4910.299, 883.754, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 7, 4765.498, -4921.720, 883.995, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 8, 4739.794, -4925.032, 884.090, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 9, 4728.245, -4916.685, 884.391, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 10, 4717.586, -4904.937, 884.335, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 11, 4713.113, -4888.745, 884.204, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 12, 4716.722, -4876.624, 883.541, 0, 0, 0, 0, 100, 0);

DELETE FROM `creature_path` WHERE `guid` = @GUID + 5;
INSERT INTO `creature_path` VALUES
(@GUID + 5, @GUID + 5);

UPDATE `creature_template` SET `InhabitType` = 4, `unit_flags` = 32768 WHERE `entry` = 40619;
UPDATE `creature_template` SET `faction` = 35 WHERE `entry` = 39749;
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = 35374;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_failed_supplicant", `faction` = 7 WHERE `entry` = 39752;

DELETE FROM `creature_text` WHERE `entry` = 39752;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39752, 0, 0, "I should be the one learning the secrets of the Old Gods! I'll show you!", 12, 0, 100, 0, 0, 0, "Failed Supplicant"),
(39752, 0, 1, "I was chosen! I will prevail!", 12, 0, 100, 0, 0, 0, "Failed Supplicant"),
(39752, 0, 2, "I'll kill you and take your place, scum!", 12, 0, 100, 0, 0, 0, "Failed Supplicant"),
(39752, 0, 3, "It should be me in your place! I'll show you!", 12, 0, 100, 0, 0, 0, "Failed Supplicant"),
(39752, 0, 4, "We live or die in THEIR service!", 12, 0, 100, 0, 0, 0, "Failed Supplicant");

DELETE FROM `gameobject` WHERE `id` = 202996;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID + 1, 202996, 1, 616, 4996, 1, 1, 4742.507, -4971.333, 907.4194, 4.71239, 0, 0, -0.7071066,  0.7071069, 120, 0, 1, 0);

-- Graduation Speech
DELETE FROM `creature_text` WHERE `entry` IN (40619, 40185, 39749);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
-- Inspire
(40619, 0, 0, "There will be no surrender! There will be no escape! There will be no quarter!", 12, 0, 100, 0, 0, 0, ""),
(40619, 0, 1, "Look at how far we've come! Yesterday we lived in the shadows of civilization... hunted like rats! But today! HYJAL BURNS!!!", 12, 0, 100, 0, 0, 0, ""),
(40619, 0, 2, "It is truly a great time for the Twilight's Hammer. The greatest of times. First, Lord Deathwing's arrival. And now... now great Ragnaros has returned!", 12, 0, 100, 0, 0, 0, ""),
(40619, 0, 3, "Not all of you will ascend to glory. Look to your left. Look to your right. THEY will perish in the end times. But YOU will become immortal.", 12, 0, 100, 0, 0, 0, ""),
(40619, 0, 4, "It is in this moment, friends, that we should ask ourselves. What would the Old Gods want us to do?", 12, 0, 100, 0, 0, 0, ""),
(40619, 0, 5, "One by one... our enemies will perish! One by one... they will be destroyed!", 12, 0, 100, 0, 0, 0, ""),
(40619, 0, 6, "I look upon the symbol that unites us. This hammer. It is the hammer that builds and creates. But it is also the hammer that bludgeons and destroys!", 12, 0, 100, 0, 0, 0, ""),
(40619, 0, 7, "Eons ago, the \"Titans\" came here and cast down our Masters. But this is NOT their world, and it never was! Judgment comes at last!", 12, 0, 100, 0, 0, 0, ""),
-- Incite
(40619, 1, 0, "But always remember that our movement cannot stay pure if some traitors among you still draw breath. You know who I mean.", 12, 0, 100, 0, 0, 0, ""),
(40619, 1, 1, "But a bitter stench blows into our ranks. The answer is to purge! PURGE! Purge until the Twilight's Hammer is pure again!", 12, 0, 100, 0, 0, 0, ""),
(40619, 1, 2, "We walk the edge of a precipice. Some of us must be pushed over for the rest of us to continue.", 12, 0, 100, 0, 0, 0, ""),
(40619, 1, 3, "And to those who call for harmony among our ranks... to them I ask: \"Does not ALL strife please our masters? Does not ALL bloodlet feed their thirst?\"", 12, 0, 100, 0, 0, 0, ""),
(40619, 1, 4, "Remember the words of C'thun! Remember them well! \"Your friends will betray you!\" And betray us they have!", 12, 0, 100, 0, 0, 0, ""),
(40619, 1, 5, "And some will preach unity! But does unity prevent a chain from breaking at its weakest link?", 12, 0, 100, 0, 0, 0, ""),
(40619, 1, 6, "And these incidents... these divisive acts of hate against other members of our organization. They were cowardly and ugly, yes. But maybe... they were NECESSARY!", 12, 0, 100, 0, 0, 0, ""),
(40619, 1, 7, "And yes, Cho'gall might have founded the Twilight's Hammer, but who made it what it is today? Who preached the truth and faced persecution in the orc and human cities?", 12, 0, 100, 0, 0, 0, ""),
-- Pander
(40619, 2, 0, "Do not think it is luck that brought you here. Luck had nothing to do with it. Our MASTERS' WILL brought us here!", 12, 0, 100, 0, 0, 0, ""),
(40619, 2, 1, "And there is no hope! There is no hope but in the loss of all hope. That's right, brothers and sisters. Only hopelessness can grant true hope!", 12, 0, 100, 0, 0, 0, ""),
(40619, 2, 2, "The blood we shed speaks to us. It says \"Thank you.\"", 12, 0, 100, 0, 0, 0, ""),
(40619, 2, 3, "Place a plam across your heart and reach forward with your other hand to touch the infinite. Does it feel soft? NO! It feels... immense.", 12, 0, 100, 0, 0, 0, ""),
(40619, 2, 4, "Yes, my fellow initiates. The friend of my enemy's enemy... well he is also the enemy of my friend. And yes... he shall perish too!", 12, 0, 100, 0, 0, 0, ""),
(40619, 2, 5, "And sometimes you have to ask yourself: \"Is it worth it?\" And the answer is plain: \"Pain is not the cost, but the reward!\"", 12, 0, 100, 0, 0, 0, ""),
(40619, 2, 6, "F'tagh nah'hat! I'mmathan! Sha'lub nahab! Sha'lub nahab, my friends!", 12, 0, 100, 0, 0, 0, ""),
-- Inspire
(40185, 0, 0, "Meh.", 12, 0, 100, 0, 0, 0, ""),
(40185, 0, 1, "Yea... I don't know about this.", 12, 0, 100, 0, 0, 0, ""),
(40185, 0, 2, "I'm not quite convinced.", 12, 0, 100, 0, 0, 0, ""),
(40185, 0, 3, "*yawn*", 12, 0, 100, 0, 0, 0, ""),
-- Incite
(40185, 1, 0, "Raaahhh!!!!", 12, 0, 100, 0, 0, 0, ""),
(40185, 1, 1, "Blood!", 12, 0, 100, 0, 0, 0, ""),
(40185, 1, 2, "Kill!!!", 12, 0, 100, 0, 0, 0, ""),
(40185, 1, 3, "Kill them all!", 12, 0, 100, 0, 0, 0, ""),
(40185, 1, 4, "Crush!", 12, 0, 100, 0, 0, 0, ""),
(40185, 1, 5, "Death!", 12, 0, 100, 0, 0, 0, ""),
-- Pander
(40185, 2, 0, "It's like... it's like the void just touched my mind.", 12, 0, 100, 0, 0, 0, ""),
(40185, 2, 1, "The end is nigh! The end is a new beginning!", 12, 0, 100, 0, 0, 0, ""),
(40185, 2, 2, "Immalanath, yasoth nalarub!!!", 12, 0, 100, 0, 0, 0, ""),
(40185, 2, 3, "I hear the voices!", 12, 0, 100, 0, 0, 0, ""),
-- Right Answer
(40185, 3, 0, "It's like I'm hearing the Old Gods themselves!", 14, 0, 100, 0, 0, 0, ""),
(40185, 3, 1, "This $gguy:girl; gets it!", 14, 0, 100, 0, 0, 0, ""),
(40185, 3, 2, "Tell it like it is, $g brother:sister;!", 14, 0, 100, 0, 0, 0, ""),
(40185, 3, 3, "$ndamus, you're a born leader!", 14, 0, 100, 0, 0, 0, ""),
(40185, 3, 4, "That's how it's done! Yeah!", 14, 0, 100, 0, 0, 0, ""),
(40185, 3, 5, "History in the making!", 14, 0, 100, 0, 0, 0, ""),
(40185, 3, 6, "Truer words were never spoken!", 14, 0, 100, 0, 0, 0, ""),
-- Wrong Answer
(40185, 4, 0, "Huh?", 14, 0, 100, 0, 0, 0, ""),
(40185, 4, 1, "You lie!", 14, 0, 100, 0, 0, 0, ""),
(40185, 4, 2, "What are you talking about?", 14, 0, 100, 0, 0, 0, ""),
(40185, 4, 3, "Who is this guy?", 14, 0, 100, 0, 0, 0, ""),
-- Combat
(39749, 0, 0, "Agghh! So many of them!", 14, 0, 100, 0, 0, 0, ""),
(39749, 0, 1, "I knew the puny ones weren't to be trusted! Smash them!", 14, 0, 100, 0, 0, 0, ""),
(39749, 0, 2, "You runts want to riot? I'll show you!", 14, 0, 100, 0, 0, 0, "");

DELETE FROM `spell_target_position` WHERE `id` IN (74948);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(74948, 2, 1, 4742.48, -4972.12, 907.45, 1.611611);

UPDATE `creature_template` SET `ScriptName` = "npc_captive_jarod_shadowsong" WHERE `entry` = 40619;
UPDATE `creature_template` SET `faction` = 2101, `ScriptName` = "npc_hyjal_twilight_enforcer" WHERE `entry` = 39749;
UPDATE `creature_template` SET `faction` = 1770, `ScriptName` = "npc_hyjal_twilight_initiate" WHERE `entry` = 40185;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (39749, 40185) AND `source_type` = 0;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (74934, 74935, 74937);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 74934, 0, 31, 3, 40185, 0, 0, '', "Inspire! Target Entry Condition"),
(13, 1, 74935, 0, 31, 3, 40185, 0, 0, '', "Incite! Target Entry Condition"),
(13, 1, 74937, 0, 31, 3, 40185, 0, 0, '', "Pander! Target Entry Condition");

DELETE FROM `spell_script_names` WHERE `spell_id` IN (74961, 74963, 74962, 74948);
INSERT INTO `spell_script_names` VALUES
(74961, "spell_graduation_speech"),
(74963, "spell_graduation_speech"),
(74962, "spell_graduation_speech"),
(74948, "spell_twilight_speech");

/*---------------------------------------------------------------------------------------------------------------*/
/*                                               Gates of Sothann                                                */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `creature` WHERE `id` = 38952 AND `areaId` = 4998;
DELETE FROM `creature` WHERE `id` IN (40934, 40931, 41026, 40816, 40773, 40928, 43555, 43554, 40772, 43549);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 40934, 1, 616, 4998, 1, 10, 0, 1, 4070.348, -4009.712, 973.5629, 0.1570796, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 40934, 1, 616, 4998, 1, 10, 0, 1, 4068.98, -3980.153, 974.7377, 0.2094395, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 3, 40931, 1, 616, 4998, 1, 14, 0, 1, 4074.82, -3992.212, 972.566, 0.418879, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 4, 40772, 1, 616, 4998, 1, 2, 0, 1, 4080.992, -3995.512, 971.816, 1.553343, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 5, 40928, 1, 616, 4998, 1, 2, 0, 1, 4079.161, -3990.408, 972.0408, 3.647738, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 6, 41026, 1, 616, 4998, 1, 2, 0, 1, 4074.374, -3992.349, 972.6423, 0.3490658, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),

(@GUID + 7, 38952, 1, 616, 4998, 1, 4, 0, 1, 4084.65, -4003.168, 971.1857, 0.3490658, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 8, 38952, 1, 616, 4998, 1, 4, 0, 1, 4084.567, -3999.47, 971.3264, 6.178465, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 9, 38952, 1, 616, 4998, 1, 4, 0, 1, 4084.836, -4006.557, 971.0607, 6.126106, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 10, 38952, 1, 616, 4998, 1, 4, 0, 1, 4088.315, -4003.068, 971.0816, 0.3490658, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 11, 38952, 1, 616, 4998, 1, 4, 0, 1, 4088.126, -3999.359, 971.1458, 0.06981317, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 12, 38952, 1, 616, 4998, 1, 4, 0, 1, 4088.544, -4006.318, 971.0121, 0.2443461, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 13, 38952, 1, 616, 4998, 1, 4, 0, 1, 4091.548, -4002.689, 971.0295, 0.3490658, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 14, 38952, 1, 616, 4998, 1, 4, 0, 1, 4091.631, -4006.203, 970.9982, 0.3490658, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 15, 38952, 1, 616, 4998, 1, 4, 0, 1, 4091.548, -3999.082, 971.033, 0.3490658, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 16, 38952, 1, 616, 4998, 1, 4, 0, 1, 4084.468, -4013.453, 970.8993, 6.178465, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 17, 38952, 1, 616, 4998, 1, 4, 0, 1, 4088.027, -4013.344, 970.7899, 0.06981317, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 18, 38952, 1, 616, 4998, 1, 4, 0, 1, 4091.449, -4013.064, 970.8134, 0.3490658, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 19, 38952, 1, 616, 4998, 1, 4, 0, 1, 4084.551, -4017.151, 970.741, 0.3490658, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 20, 38952, 1, 616, 4998, 1, 4, 0, 1, 4088.216, -4017.052, 970.5781, 0.3490658, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 21, 38952, 1, 616, 4998, 1, 4, 0, 1, 4091.449, -4016.672, 970.6041, 0.3490658, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 22, 38952, 1, 616, 4998, 1, 4, 0, 1, 4084.737, -4020.542, 970.3694, 6.126106, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 23, 38952, 1, 616, 4998, 1, 4, 0, 1, 4088.445, -4020.3, 970.2361, 0.2443461, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 24, 38952, 1, 616, 4998, 1, 4, 0, 1, 4081.137, -3984.247, 971.3906, 0.2617994, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 25, 38952, 1, 616, 4998, 1, 4, 0, 1, 4091.532, -4020.186, 970.3524, 0.3490658, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 26, 38952, 1, 616, 4998, 1, 4, 0, 1, 4084.364, -3982.401, 970.9496, 0.6632251, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 27, 38952, 1, 616, 4998, 1, 4, 0, 1, 4079.48, -3981.285, 971.1059, 0.7679449, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 28, 38952, 1, 616, 4998, 1, 4, 0, 1, 4087.087, -3980.943, 970.6423, 0.7679449, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 29, 38952, 1, 616, 4998, 1, 4, 0, 1, 4082.732, -3979.583, 970.743, 0.7679449, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 30, 38952, 1, 616, 4998, 1, 4, 0, 1, 4085.469, -3977.825, 970.507, 0.7679449, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 31, 38952, 1, 616, 4998, 1, 4, 0, 1, 4077.784, -3977.998, 970.6719, 0.3141593, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 32, 38952, 1, 616, 4998, 1, 4, 0, 1, 4080.932, -3976.335, 970.5139, 0.4886922, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 33, 38952, 1, 616, 4998, 1, 4, 0, 1, 4083.882, -3974.582, 970.3976, 0.7679449, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 34, 38952, 1, 616, 4998, 1, 4, 0, 1, 4075.085, -3971.641, 970.3092, 0.2617994, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 35, 38952, 1, 616, 4998, 1, 4, 0, 1, 4078.31, -3969.799, 970.3982, 0.6632251, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 36, 38952, 1, 616, 4998, 1, 4, 0, 1, 4081.033, -3968.337, 970.401, 0.7679449, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 37, 38952, 1, 616, 4998, 1, 4, 0, 1, 4073.428, -3968.677, 970.3945, 0.7679449, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 38, 38952, 1, 616, 4998, 1, 4, 0, 1, 4076.676, -3966.978, 970.4298, 0.7679449, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 39, 38952, 1, 616, 4998, 1, 4, 0, 1, 4079.414, -3965.219, 970.4965, 0.7679449, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 40, 38952, 1, 616, 4998, 1, 4, 0, 1, 4071.73, -3965.391, 970.398, 0.3141593, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 41, 38952, 1, 616, 4998, 1, 4, 0, 1, 4074.878, -3963.731, 970.4236, 0.4886922, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 42, 38952, 1, 616, 4998, 1, 4, 0, 1, 4077.83, -3961.979, 970.5035, 0.7679449, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 43, 43555, 1, 616, 4998, 1, 4, 0, 1, 4084.59, -3996.44, 971.4243, 0.01745329, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 44, 40780, 1, 616, 4998, 1, 4, 0, 1, 4070.348, -4009.712, 978.2181, 0.1570796, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 45, 43554, 1, 616, 4998, 1, 4, 0, 1, 4082.43, -3986.6, 971.5273, 0.3839724, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 46, 40816, 1, 616, 4998, 1, 4, 0, 1, 4102.198, -3996.401, 970.9264, 1.553343, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 47, 40772, 1, 616, 4998, 1, 4, 0, 1, 4100.155, -3989.434, 970.6701, 1.047198, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 48, 40773, 1, 616, 4998, 1, 4, 0, 1, 4098.448, -3982.623, 970.4547, 5.637414, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 49, 43549, 1, 616, 4998, 1, 4, 0, 1, 4062.76, -3969.84, 970.3983, 2.216568, 180, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1);

UPDATE `creature_template` SET `faction` = 2233, `minlevel` = 80, `maxlevel` = 80, `unit_flags` = 32768, `npcflag` = 16777216 WHERE `entry` = 40934;
UPDATE `creature_template` SET `faction` = 2233, `minlevel` = 80, `maxlevel` = 80, `unit_flags` = 32768 WHERE `entry` = 40780;
UPDATE `creature_template` SET `faction` = 2233, `minlevel` = 80, `maxlevel` = 80, `unit_flags` = 32768, `InhabitType` = 5 WHERE `entry` = 49453;
UPDATE `creature_template` SET `faction` = 35, `minlevel` = 88, `maxlevel` = 88, `unit_flags` = 32768 WHERE `entry` = 40772;
UPDATE `creature_template` SET `faction` = 2252, `minlevel` = 88, `maxlevel` = 88, `unit_flags` = 33024 WHERE `entry` = 40928;
UPDATE `creature_template` SET `faction` = 35, `minlevel` = 88, `maxlevel` = 88, `unit_flags` = 32768 WHERE `entry` = 40772;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `VehicleId` = 756, `InhabitType` = 5, `spell1` = 75637, `spell2` = 75668, `spell3` = 0, `spell4` = 76460, `unit_class` = 2, `ScriptName` = "" WHERE `entry` = 40025;

DELETE FROM `creature_template_bytes` WHERE `entry` IN (40934, 40780, 49453);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(40934, 0, 50331648),
(40780, 0, 50331648),
(49453, 0, 50331648);

DELETE FROM `creature_template_aura` WHERE `entry` IN (40928, 40931, 40025);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(40928, 28892),
(40931, 61722),
(40025, 75639);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 40934;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`, `required_seat`) VALUES
(40934, 75638, 3, 0, -1);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 40934;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 40934, 75638, 0, 0, 9, 0, 25608, 0, 0, 0, 0, '', '');

DELETE FROM `spell_area` WHERE `quest_start` IN (25531, 25608);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(59073, 4998, 25531, 25608, 0, 0, 2, 1, 66, 11),
(59073, 4984, 25531, 25608, 0, 0, 2, 1, 66, 11),
(59073, 4991, 25531, 25608, 0, 0, 2, 1, 66, 11),
(59074, 4998, 25608, 0, 0, 0, 2, 1, 64, 0),
(59074, 4984, 25608, 0, 0, 0, 2, 1, 64, 0),
(59074, 4991, 25608, 0, 0, 0, 2, 1, 64, 0);

-- Slash and Burn
DELETE FROM `creature` WHERE `id` IN (40573, 40575, 40563, 40564, 40562);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 40573, 1, 616, 4984, 1, 2, 0, 1, 4396.289, -4259.021, 948.117, 4.651824, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 2, 40573, 1, 616, 4984, 1, 2, 0, 1, 4477.369, -4111.035, 962.8382, 3.790838, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 3, 40573, 1, 616, 4984, 1, 2, 0, 1, 4484.395, -4184.084, 997.8893, 2.204227, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 4, 40573, 1, 616, 4984, 1, 2, 0, 1, 4515.777, -4122.786, 953.0289, 2.940666, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 5, 40573, 1, 616, 4984, 1, 2, 0, 1, 4396.76, -4375.221, 922.0907, 1.580054, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 6, 40573, 1, 616, 4984, 1, 2, 0, 1, 4452.523, -4133.146, 976.9036, 3.892432, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 7, 40573, 1, 616, 4984, 1, 2, 0, 1, 4418.372, -4142.469, 962.325, 3.595993, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 8, 40573, 1, 616, 4984, 1, 2, 0, 1, 4400.036, -4219.824, 951.1194, 4.591331, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 9, 40573, 1, 616, 4984, 1, 2, 0, 1, 4324.086, -4350.488, 920.2067, 4.45059, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 10, 40573, 1, 616, 4984, 1, 2, 0, 1, 4569.87, -4292.545, 936.5995, 3.401429, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 11, 40573, 1, 616, 4984, 1, 2, 0, 1, 4435.012, -4289.584, 930.2664, 4.762325, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 12, 40573, 1, 616, 4984, 1, 2, 0, 1, 4529.985, -4382.468, 1032.306, 5.260584, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 13, 40573, 1, 616, 4984, 1, 2, 0, 1, 4502.187, -4311.076, 918.6535, 0.8698672, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 14, 40573, 1, 616, 4984, 1, 2, 0, 1, 4402.793, -4376.046, 899.9661, 2.121545, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),
(@GUID + 15, 40573, 1, 616, 4984, 1, 2, 0, 1, 4369.962, -4411.337, 955.2532, 5.058182, 20, 0, 0, 232470, 0, 2, 0, 0, 0, 0, 1),

(@GUID + 16, 40563, 1, 616, 4991, 1, 2, 0, 1, 4690.110, -4268.980, 898.610, 5.956, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 17, 40563, 1, 616, 4995, 1, 2, 0, 1, 4700.870, -4293.370, 897.748, 6.227, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 18, 40563, 1, 616, 4995, 1, 2, 0, 1, 4708.520, -4268.340, 896.525, 2.182, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 19, 40563, 1, 616, 4995, 1, 2, 0, 1, 4713.660, -4277.740, 899.466, 5.080, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 20, 40563, 1, 616, 4995, 1, 2, 0, 1, 4722.330, -4299.080, 895.815, 5.261, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 21, 40563, 1, 616, 4995, 1, 2, 0, 1, 4731.870, -4272.140, 897.870, 1.271, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 22, 40563, 1, 616, 4995, 1, 2, 0, 1, 4746.150, -4277.730, 897.163, 5.547, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 23, 40563, 1, 616, 4995, 1, 2, 0, 1, 4742.360, -4304.690, 892.970, 4.338, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 24, 40563, 1, 616, 4995, 1, 2, 0, 1, 4753.930, -4313.960, 892.871, 0.187, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 25, 40563, 1, 616, 4995, 1, 2, 0, 1, 4768.860, -4310.200, 896.294, 6.117, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 26, 40563, 1, 616, 4995, 1, 2, 0, 1, 4776.710, -4318.800, 896.381, 5.712, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 27, 40563, 1, 616, 4995, 1, 2, 0, 1, 4794.450, -4330.030, 895.002, 5.700, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 28, 40563, 1, 616, 4995, 1, 2, 0, 1, 4806.630, -4339.660, 896.340, 5.197, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 29, 40563, 1, 616, 4995, 1, 2, 0, 1, 4806.280, -4348.390, 897.090, 4.185, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 30, 40563, 1, 616, 4995, 1, 2, 0, 1, 4797.120, -4364.700, 898.838, 3.007, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 31, 40563, 1, 616, 4995, 1, 2, 0, 1, 4781.970, -4357.230, 897.419, 1.891, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 32, 40563, 1, 616, 4995, 1, 2, 0, 1, 4787.390, -4345.510, 898.310, 2.402, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 33, 40563, 1, 616, 4995, 1, 2, 0, 1, 4771.080, -4345.460, 896.314, 2.763, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 34, 40563, 1, 616, 4995, 1, 2, 0, 1, 4766.320, -4332.850, 892.464, 6.203, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 35, 40563, 1, 616, 4991, 1, 2, 0, 1, 4756.140, -4336.150, 894.205, 3.270, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 36, 40563, 1, 616, 4991, 1, 2, 0, 1, 4736.740, -4340.170, 894.258, 3.812, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 37, 40563, 1, 616, 4995, 1, 2, 0, 1, 4735.650, -4327.600, 893.137, 1.208, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 38, 40563, 1, 616, 4995, 1, 2, 0, 1, 4738.840, -4294.410, 894.901, 2.009, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),

(@GUID + 39, 40564, 1, 616, 4984, 1, 2, 0, 1, 4389.323, -4254.168, 910.3016, 3.439318, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 40, 40564, 1, 616, 4984, 1, 2, 0, 1, 4381.219, -4274.355, 908.0179, 1.350328, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 41, 40564, 1, 616, 4984, 1, 2, 0, 1, 4431.554, -4322.916, 902.9385, 3.739789, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 42, 40564, 1, 616, 4984, 1, 2, 0, 1, 4422.066, -4322.638, 903.6625, 4.064969, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 43, 40564, 1, 616, 4984, 1, 2, 0, 1, 4424.666, -4295.576, 904.8224, 1.154821, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 44, 40564, 1, 616, 4984, 1, 2, 0, 1, 4409.454, -4349.497, 901.9564, 5.992805, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 45, 40564, 1, 616, 4984, 1, 2, 0, 1, 4338.116, -4347.437, 902.9561, 3.489604, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 46, 40564, 1, 616, 4984, 1, 2, 0, 1, 4403.773, -4369.787, 900.2945, 5.412228, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 47, 40564, 1, 616, 4984, 1, 2, 0, 1, 4395.957, -4374.99, 900.2302, 3.645571, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 48, 40564, 1, 616, 4984, 1, 2, 0, 1, 4339.199, -4346.731, 903.024, 1.027339, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 49, 40564, 1, 616, 4984, 1, 2, 0, 1, 4397.178, -4374.43, 900.0837, 5.635873, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 50, 40564, 1, 616, 4984, 1, 2, 0, 1, 4405.25, -4366.272, 900.5383, 0.8224024, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 51, 40564, 1, 616, 4984, 1, 2, 0, 1, 4373.064, -4412.946, 897.8486, 5.982265, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 52, 40564, 1, 616, 4984, 1, 2, 0, 1, 4331.589, -4359.168, 903.7473, 2.339257, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 53, 40564, 1, 616, 4984, 1, 2, 0, 1, 4331.072, -4377.001, 903.1668, 3.041204, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 54, 40564, 1, 616, 4984, 1, 2, 0, 1, 4369.966, -4380.967, 899.4456, 6.239329, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 55, 40564, 1, 616, 4984, 1, 2, 0, 1, 4360.164, -4378.162, 900.1663, 1.034838, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 56, 40564, 1, 616, 4984, 1, 2, 0, 1, 4360.701, -4391.22, 899.0929, 3.526157, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 57, 40564, 1, 616, 4984, 1, 2, 0, 1, 4408.873, -4376.209, 900.2838, 2.009133, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 58, 40564, 1, 616, 4984, 1, 2, 0, 1, 4431.892, -4323.838, 902.8979, 5.708576, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 59, 40564, 1, 616, 4984, 1, 2, 0, 1, 4423.413, -4295.591, 904.6769, 4.925265, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 60, 40564, 1, 616, 4984, 1, 2, 0, 1, 4421.306, -4323.667, 903.6625, 5.603134, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 61, 40564, 1, 616, 4984, 1, 2, 0, 1, 4379.887, -4273.826, 908.0634, 5.059289, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 62, 40564, 1, 616, 4984, 1, 2, 0, 1, 4397.464, -4374.646, 900.0494, 5.635873, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 63, 40564, 1, 616, 4984, 1, 2, 0, 1, 4403.87, -4368.896, 900.3356, 4.22837, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 64, 40564, 1, 616, 4984, 1, 2, 0, 1, 4408.577, -4375.578, 900.2125, 5.009829, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 65, 40564, 1, 616, 4984, 1, 2, 0, 1, 4408.543, -4348.823, 901.9105, 3.301493, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 66, 40564, 1, 616, 4984, 1, 2, 0, 1, 4392.022, -4253.079, 909.9202, 2.99993, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 67, 40564, 1, 616, 4984, 1, 2, 0, 1, 4374.252, -4414.308, 897.8085, 4.145879, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 68, 40564, 1, 616, 4984, 1, 2, 0, 1, 4340.111, -4345.222, 902.9609, 1.027861, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),

(@GUID + 69, 40562, 1, 616, 4984, 1, 2, 0, 1, 4432.163, -4160.825, 933.7543, 2.356194, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 70, 40562, 1, 616, 4984, 1, 2, 0, 1, 4425.508, -4171.007, 933.5518, 2.356194, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 71, 40562, 1, 616, 4984, 1, 2, 0, 1, 4418.257, -4178.811, 931.6744, 2.356194, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 72, 40562, 1, 616, 4984, 1, 2, 0, 1, 4415.473, -4156.853, 936.9467, 2.356194, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 73, 40562, 1, 616, 4984, 1, 2, 0, 1, 4424.018, -4157.175, 935.7661, 2.356194, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 74, 40562, 1, 616, 4984, 1, 2, 0, 1, 4452.795, -4170.943, 932.651, 2.356194, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 75, 40562, 1, 616, 4984, 1, 2, 0, 1, 4440.974, -4157.109, 934.7028, 2.356194, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 76, 40562, 1, 616, 4984, 1, 2, 0, 1, 4436.589, -4184.488, 931.9529, 2.356194, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 77, 40562, 1, 616, 4984, 1, 2, 0, 1, 4441.562, -4163.417, 933.9325, 2.356194, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 78, 40562, 1, 616, 4984, 1, 2, 0, 1, 4430.001, -4181.231, 932.5547, 2.356194, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 79, 40562, 1, 616, 4984, 1, 2, 0, 1, 4437.377, -4167.833, 932.9493, 2.356194, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 80, 40562, 1, 616, 4984, 1, 2, 0, 1, 4556.633, -4272.997, 902.948, 2.338741, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 81, 40562, 1, 616, 4984, 1, 2, 0, 1, 4546.616, -4277.931, 902.8987, 2.111848, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 82, 40562, 1, 616, 4984, 1, 2, 0, 1, 4544.809, -4283.049, 902.7252, 2.024582, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 83, 40562, 1, 616, 4984, 1, 2, 0, 1, 4545.796, -4266.257, 902.0958, 2.251475, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 84, 40562, 1, 616, 4984, 1, 2, 0, 1, 4584.022, -4292.215, 899.9493, 2.408554, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 85, 40562, 1, 616, 4984, 1, 2, 0, 1, 4564.268, -4270.499, 902.9471, 2.478368, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 86, 40562, 1, 616, 4984, 1, 2, 0, 1, 4584.106, -4279.785, 902.9379, 2.548181, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 87, 40562, 1, 616, 4984, 1, 2, 0, 1, 4571.249, -4274.068, 902.8987, 2.495821, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 88, 40562, 1, 616, 4984, 1, 2, 0, 1, 4581.976, -4270.925, 902.8987, 2.635447, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 89, 40562, 1, 616, 4984, 1, 2, 0, 1, 4556.554, -4261.299, 903.8052, 2.548181, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 90, 40562, 1, 616, 4984, 1, 2, 0, 1, 4606.652, -4285.118, 902.8987, 2.635447, 120, 5, 0, 42, 0, 1, 0, 0, 0, 0, 1);

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 15;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(@GUID + 1, 1, 4405.001, -4400.158, 922.6823, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 2, 4399.929, -4354.021, 917.6356, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 3, 4401.033, -4273.486, 917.6356, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 4, 4408.972, -4213.981, 932.1825, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 5, 4430.553, -4186.682, 942.7382, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 6, 4469.294, -4143.592, 942.7382, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 7, 4476.61, -4098.241, 951.0712, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 8, 4412.706, -4077.981, 959.1822, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 9, 4414.305, -4114.846, 959.1822, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 10, 4396.192, -4292.122, 945.849, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 11, 4438.047, -4398.378, 942.0156, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 12, 4443.983, -4452.84, 942.0156, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 13, 4417.721, -4459.405, 942.0156, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 14, 4405.001, -4400.158, 922.6823, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 15, 4399.929, -4354.021, 917.6356, 0, 0, 0, 0, 100, 0),
(@GUID + 1, 16, 4401.033, -4273.486, 917.6356, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 1, 4513.782, -4017.068, 955.5482, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 2, 4507.804, -4030.774, 953.071, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 3, 4491.913, -4093.458, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 4, 4460.86, -4121.927, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 5, 4404.229, -4150.764, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 6, 4391.8, -4177.276, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 7, 4423.639, -4183.287, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 8, 4475.74, -4136.462, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 9, 4524.253, -4037.674, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 10, 4540.524, -3991.892, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 11, 4539.548, -3979.575, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 12, 4524.5, -3985.714, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 13, 4513.782, -4017.068, 955.5482, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 14, 4507.804, -4030.774, 953.071, 0, 0, 0, 0, 100, 0),
(@GUID + 2, 15, 4491.913, -4093.458, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 1, 4396.957, -4054.135, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 2, 4416.328, -4058.95, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 3, 4431.767, -4063.675, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 4, 4454.335, -4085.132, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 5, 4501.031, -4118.757, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 6, 4568.081, -4224.276, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 7, 4488.467, -4188.877, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 8, 4462.583, -4117.427, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 9, 4441.049, -4068.981, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 10, 4390.055, -4022.788, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 11, 4364.633, -4027.403, 1004.751, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 12, 4372.984, -4046.981, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 13, 4396.957, -4054.135, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 14, 4416.328, -4058.95, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 3, 15, 4431.767, -4063.675, 997.8893, 0, 0, 0, 0, 100, 0),
(@GUID + 4, 1, 4512.039, -4121.514, 954.0005, 0, 0, 0, 0, 100, 0),
(@GUID + 4, 2, 4491.471, -4115.165, 963.4728, 0, 0, 0, 0, 100, 0),
(@GUID + 4, 3, 4454.04, -4131.755, 976.4172, 0, 0, 0, 0, 100, 0),
(@GUID + 4, 4, 4417.656, -4181.578, 986.7228, 0, 0, 0, 0, 100, 0),
(@GUID + 4, 5, 4411.68, -4241.217, 971.7784, 0, 0, 0, 0, 100, 0),
(@GUID + 4, 6, 4451.389, -4304.682, 955.3618, 0, 0, 0, 0, 100, 0),
(@GUID + 4, 7, 4528.412, -4273.033, 947.973, 0, 0, 0, 0, 100, 0),
(@GUID + 4, 8, 4543.028, -4143.465, 947.973, 0, 0, 0, 0, 100, 0),
(@GUID + 4, 9, 4512.039, -4121.514, 954.0005, 0, 0, 0, 0, 100, 0),
(@GUID + 4, 10, 4491.471, -4115.165, 963.4728, 0, 0, 0, 0, 100, 0),
(@GUID + 4, 11, 4454.04, -4131.755, 976.4172, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 1, 4433.835, -4275.172, 931.4702, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 2, 4430.614, -4470.019, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 3, 4429.566, -4515.014, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 4, 4418.769, -4518.271, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 5, 4409.097, -4504.662, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 6, 4398.421, -4464.762, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 7, 4400.259, -4231.306, 934.3029, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 8, 4433.835, -4275.172, 931.4702, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 9, 4430.614, -4470.019, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 5, 10, 4429.566, -4515.014, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 6, 1, 4510.27, -4128.016, 954.5719, 0, 0, 0, 0, 100, 0),
(@GUID + 6, 2, 4509.627, -4127.25, 954.5719, 0, 0, 0, 0, 100, 0),
(@GUID + 6, 3, 4491.471, -4115.165, 963.4728, 0, 0, 0, 0, 100, 0),
(@GUID + 6, 4, 4454.04, -4131.755, 976.4172, 0, 0, 0, 0, 100, 0),
(@GUID + 6, 5, 4417.656, -4181.578, 986.7228, 0, 0, 0, 0, 100, 0),
(@GUID + 6, 6, 4411.68, -4241.217, 971.7784, 0, 0, 0, 0, 100, 0),
(@GUID + 6, 7, 4451.389, -4304.682, 955.3618, 0, 0, 0, 0, 100, 0),
(@GUID + 6, 8, 4454.04, -4131.755, 976.4172, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 1, 4520.604, -4018.249, 956.2926, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 2, 4520.294, -4019.2, 956.2926, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 3, 4507.804, -4030.774, 953.071, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 4, 4491.913, -4093.458, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 5, 4460.86, -4121.927, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 6, 4404.229, -4150.764, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 7, 4391.8, -4177.276, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 8, 4423.639, -4183.287, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 9, 4475.74, -4136.462, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 10, 4524.253, -4037.674, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 11, 4540.524, -3991.892, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 12, 4539.548, -3979.575, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 13, 4524.5, -3985.714, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 14, 4513.782, -4017.068, 955.5482, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 15, 4507.804, -4030.774, 953.071, 0, 0, 0, 0, 100, 0),
(@GUID + 7, 16, 4491.913, -4093.458, 962.325, 0, 0, 0, 0, 100, 0),
(@GUID + 8, 1, 4407.379, -4381.71, 913.6829, 0, 0, 0, 0, 100, 0),
(@GUID + 8, 2, 4406.737, -4380.944, 913.6829, 0, 0, 0, 0, 100, 0),
(@GUID + 8, 3, 4399.929, -4354.021, 917.6356, 0, 0, 0, 0, 100, 0),
(@GUID + 8, 4, 4469.294, -4143.592, 942.7382, 0, 0, 0, 0, 100, 0),
(@GUID + 8, 5, 4476.61, -4098.241, 951.0712, 0, 0, 0, 0, 100, 0),
(@GUID + 8, 6, 4412.706, -4077.981, 959.1822, 0, 0, 0, 0, 100, 0),
(@GUID + 8, 7, 4414.305, -4114.846, 959.1822, 0, 0, 0, 0, 100, 0),
(@GUID + 8, 8, 4396.192, -4292.122, 945.849, 0, 0, 0, 0, 100, 0),
(@GUID + 8, 9, 4438.047, -4398.378, 942.0156, 0, 0, 0, 0, 100, 0),
(@GUID + 9, 1, 4323.793, -4349.531, 920.2067, 0, 0, 0, 0, 100, 0),
(@GUID + 9, 2, 4324.086, -4350.488, 920.2067, 0, 0, 0, 0, 100, 0),
(@GUID + 9, 3, 4312.676, -4393.069, 919.8696, 0, 0, 0, 0, 100, 0),
(@GUID + 9, 4, 4358.672, -4456.13, 919.8696, 0, 0, 0, 0, 100, 0),
(@GUID + 9, 5, 4364.613, -4326.356, 923.0081, 0, 0, 0, 0, 100, 0),
(@GUID + 9, 6, 4312.289, -4335.707, 923.0081, 0, 0, 0, 0, 100, 0),
(@GUID + 9, 7, 4305.522, -4370.74, 919.2302, 0, 0, 0, 0, 100, 0),
(@GUID + 9, 8, 4312.676, -4393.069, 919.8696, 0, 0, 0, 0, 100, 0),
(@GUID + 9, 9, 4358.672, -4456.13, 919.8696, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 1, 4575.559, -4291.158, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 2, 4491.576, -4327.215, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 3, 4457.288, -4374.068, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 4, 4445.147, -4422.497, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 5, 4453.288, -4472.087, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 6, 4523.539, -4489.934, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 7, 4611.092, -4476.021, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 8, 4694.534, -4417.649, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 9, 4676.913, -4354.686, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 10, 4631.681, -4296.59, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 11, 4575.559, -4291.158, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 12, 4491.576, -4327.215, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 10, 13, 4457.288, -4374.068, 936.5995, 0, 0, 0, 0, 100, 0),
(@GUID + 11, 1, 4423.276, -4505.198, 914.1948, 0, 0, 0, 0, 100, 0),
(@GUID + 11, 2, 4422.634, -4504.432, 914.1948, 0, 0, 0, 0, 100, 0),
(@GUID + 11, 3, 4398.421, -4464.762, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 11, 4, 4400.259, -4231.306, 934.3029, 0, 0, 0, 0, 100, 0),
(@GUID + 11, 5, 4433.835, -4275.172, 931.4702, 0, 0, 0, 0, 100, 0),
(@GUID + 11, 6, 4430.614, -4470.019, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 11, 7, 4429.566, -4515.014, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 11, 8, 4418.769, -4518.271, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 11, 9, 4409.097, -4504.662, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 11, 10, 4398.421, -4464.762, 914.9427, 0, 0, 0, 0, 100, 0),
(@GUID + 11, 11, 4400.259, -4231.306, 934.3029, 0, 0, 0, 0, 100, 0),
(@GUID + 12, 1, 4651.596, -4373.696, 1032.306, 0, 0, 0, 0, 100, 0),
(@GUID + 12, 2, 4630.988, -4351.045, 1032.306, 0, 0, 0, 0, 100, 0),
(@GUID + 12, 3, 4581.661, -4300.347, 1032.306, 0, 0, 0, 0, 100, 0),
(@GUID + 12, 4, 4521.663, -4301.037, 1032.306, 0, 0, 0, 0, 100, 0),
(@GUID + 12, 5, 4524.529, -4372.694, 1032.306, 0, 0, 0, 0, 100, 0),
(@GUID + 12, 6, 4599.843, -4458.108, 1032.306, 0, 0, 0, 0, 100, 0),
(@GUID + 12, 7, 4680.22, -4470.674, 1032.306, 0, 0, 0, 0, 100, 0),
(@GUID + 12, 8, 4651.596, -4373.696, 1032.306, 0, 0, 0, 0, 100, 0),
(@GUID + 12, 9, 4630.988, -4351.045, 1032.306, 0, 0, 0, 0, 100, 0),
(@GUID + 12, 10, 4581.661, -4300.347, 1032.306, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 1, 4547.427, -4204.217, 921.662, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 2, 4546.928, -4226.799, 918.6536, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 3, 4541.51, -4263.899, 918.6536, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 4, 4489.581, -4337.493, 918.6536, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 5, 4446.076, -4385.413, 918.6536, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 6, 4447.387, -4373.368, 918.6536, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 7, 4473.444, -4344.443, 918.6536, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 8, 4521.883, -4286.493, 918.6536, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 9, 4545.313, -4245.658, 918.6536, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 10, 4536.163, -4214.168, 918.6536, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 11, 4519.439, -4161.274, 931.1882, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 12, 4519.147, -4140.752, 935.2731, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 13, 4543.705, -4177.672, 926.5511, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 14, 4547.427, -4204.217, 921.662, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 15, 4546.928, -4226.799, 918.6536, 0, 0, 0, 0, 100, 0),
(@GUID + 13, 16, 4541.51, -4263.899, 918.6536, 0, 0, 0, 0, 100, 0),
(@GUID + 14, 1, 4305.522, -4370.74, 919.2302, 0, 0, 0, 0, 100, 0),
(@GUID + 14, 2, 4312.676, -4393.069, 919.8696, 0, 0, 0, 0, 100, 0),
(@GUID + 14, 3, 4358.672, -4456.13, 919.8696, 0, 0, 0, 0, 100, 0),
(@GUID + 14, 4, 4391.263, -4465.349, 923.0082, 0, 0, 0, 0, 100, 0),
(@GUID + 14, 5, 4421.091, -4439.835, 923.0081, 0, 0, 0, 0, 100, 0),
(@GUID + 14, 6, 4425.762, -4416.807, 923.0081, 0, 0, 0, 0, 100, 0),
(@GUID + 14, 7, 4364.613, -4326.356, 923.0081, 0, 0, 0, 0, 100, 0),
(@GUID + 14, 8, 4312.289, -4335.707, 923.0081, 0, 0, 0, 0, 100, 0),
(@GUID + 14, 9, 4305.522, -4370.74, 919.2302, 0, 0, 0, 0, 100, 0),
(@GUID + 14, 10, 4312.676, -4393.069, 919.8696, 0, 0, 0, 0, 100, 0),
(@GUID + 14, 11, 4358.672, -4456.13, 919.8696, 0, 0, 0, 0, 100, 0),
(@GUID + 15, 1, 4399.412, -4277.679, 955.2532, 0, 0, 0, 0, 100, 0),
(@GUID + 15, 2, 4363.073, -4301.274, 955.2533, 0, 0, 0, 0, 100, 0),
(@GUID + 15, 3, 4360.824, -4372.05, 955.2532, 0, 0, 0, 0, 100, 0),
(@GUID + 15, 4, 4385.651, -4425.486, 955.2532, 0, 0, 0, 0, 100, 0),
(@GUID + 15, 5, 4445.748, -4323.733, 955.2532, 0, 0, 0, 0, 100, 0),
(@GUID + 15, 6, 4638.598, -4255.168, 955.2532, 0, 0, 0, 0, 100, 0),
(@GUID + 15, 7, 4679.67, -4290.948, 955.2532, 0, 0, 0, 0, 100, 0),
(@GUID + 15, 8, 4597.442, -4296.28, 955.2532, 0, 0, 0, 0, 100, 0),
(@GUID + 15, 9, 4480.411, -4299.276, 955.2532, 0, 0, 0, 0, 100, 0),
(@GUID + 15, 10, 4399.412, -4277.679, 955.2532, 0, 0, 0, 0, 100, 0),
(@GUID + 15, 11, 4363.073, -4301.274, 955.2533, 0, 0, 0, 0, 100, 0),
(@GUID + 15, 12, 4360.824, -4372.05, 955.2532, 0, 0, 0, 0, 100, 0);

DELETE FROM `waypoint_data_addon` WHERE `path_id` BETWEEN @GUID + 1 AND @GUID + 15;
INSERT INTO `waypoint_data_addon` (`path_id`, `fly`, `walk`, `catmullRom`, `speed`) VALUES
(@GUID + 1, 1, 0, 1, 8),
(@GUID + 2, 1, 0, 1, 8),
(@GUID + 3, 1, 0, 1, 8),
(@GUID + 4, 1, 0, 1, 8),
(@GUID + 5, 1, 0, 1, 8),
(@GUID + 6, 1, 0, 1, 8),
(@GUID + 7, 1, 0, 1, 8),
(@GUID + 8, 1, 0, 1, 8),
(@GUID + 9, 1, 0, 1, 8),
(@GUID + 10, 1, 0, 1, 8),
(@GUID + 11, 1, 0, 1, 8),
(@GUID + 12, 1, 0, 1, 8),
(@GUID + 13, 1, 0, 1, 8),
(@GUID + 14, 1, 0, 1, 8),
(@GUID + 15, 1, 0, 1, 8);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 15;
INSERT INTO `creature_path` VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3),
(@GUID + 4, @GUID + 4),
(@GUID + 5, @GUID + 5),
(@GUID + 6, @GUID + 6),
(@GUID + 7, @GUID + 7),
(@GUID + 8, @GUID + 8),
(@GUID + 9, @GUID + 9),
(@GUID + 10, @GUID + 10),
(@GUID + 11, @GUID + 11),
(@GUID + 12, @GUID + 12),
(@GUID + 13, @GUID + 13),
(@GUID + 14, @GUID + 14),
(@GUID + 15, @GUID + 15);

DELETE FROM `vehicle_template_accessory` WHERE `entry` = 40573;
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`) VALUES
(40573, 40575, 1, 1, 'Twilight Stormwaker', 5, 0);

UPDATE `creature_template` SET `faction` = 2253, `minlevel` = 81, `maxlevel` = 81 WHERE `entry` = 40575;
UPDATE `creature_template` SET `faction` = 2253, `minlevel` = 81, `maxlevel` = 81, `VehicleId` = 759, `npcflag` = 0, `InhabitType` = 4, `AIName` = '', `DamageModifier` = 1, `ScriptName` = "npc_twilight_stormwaker" WHERE `entry` = 40573;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 40573;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`, `required_seat`) VALUES
(40573, 46598, 1, 0, 1);

UPDATE `creature_template` SET `faction` = 2254, `minlevel` = 80, `maxlevel` = 80 WHERE `entry` IN (40564, 40562, 40563);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 75636;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 75636, 1, 31, 3, 40564, 0, 0, '', "Acid Blast Target Entry Condition"),
(13, 1, 75636, 2, 31, 3, 40562, 0, 0, '', "Acid Blast Target Entry Condition"),
(13, 1, 75636, 3, 31, 3, 40563, 0, 0, '', "Acid Blast Target Entry Condition");

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 75668;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`, `NegativeCondition`, `ErrorTextId`,`ScriptName`,`Comment`) VALUES
(17, 0, 75668, 0, 31, 1, 3, 40573, 0, 0, 0, '', "Aerial Swipe - Target Recruit");

-- -- After Event
UPDATE `creature_template` SET `faction` = 6, `minlevel` = 82, `maxlevel` = 82, `unit_flags` = 50331656, `VehicleId` = 1394, `InhabitType` = 5, `ScriptName` = "npc_cenarius_event_camera" WHERE `entry` = 49413;
UPDATE `creature_template` SET `faction` = 35, `modelid1` = 36552, `modelid2` = 0, `InhabitType` = 5, `ScriptName` = "npc_hyjal_ce_cyclone", `unit_flags` = 33554432 WHERE `entry` = 49559;
UPDATE `creature_template` SET `unit_flags` = 32768, `InhabitType` = 3 WHERE `entry` = 49641;

DELETE FROM `creature_template_bytes` WHERE `entry` IN (49413, 49559);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(49413, 0, 50331648),
(49559, 0, 50331648);

DELETE FROM `creature_template_aura` WHERE `entry` IN (49413, 49446);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(49413, 43775),
(49446, 28892);

DELETE FROM `spell_target_position` WHERE `id` IN (92064, 92348);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(92064, 0, 1, 4099.791, -3992.365, 971.62, 3.333579),
(92348, 0, 1, 4090.576, -3993.08, 966.5858, 0.1919862);

DELETE FROM `spell_script_names` WHERE `spell_id` = 92371;
INSERT INTO `spell_script_names` VALUES
(92371, "spell_hyjal_ce_cyclone");

DELETE FROM `waypoint_spline_data` WHERE `c_entry` IN (49452, 49450, 49641, 49448, 49413, 49446);
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(49452, 1, 0, 4079.989, -3966.786, 971.3488),
(49452, 1, 1, 4079.89, -3966.874, 971.4968),
(49452, 1, 2, 4072.474, -3977.866, 971.5367),
(49452, 2, 0, 4099.983, -3986.387, 971.4132),
(49452, 2, 1, 4100.228, -3986.45, 971.5864),
(49452, 2, 2, 4111.451, -3989.293, 971.7192),
(49450, 1, 0, 4079.366, -3977.262, 970.5577),
(49450, 1, 1, 4078.885, -3981.846, 971.3079),
(49450, 1, 2, 4078.312, -3983.347, 971.538),
(49450, 2, 0, 4081.841, -3980.821, 971.1148),
(49450, 2, 1, 4102.37, -3967.295, 970.6917),
(49450, 2, 2, 4111.013, -3968.302, 971.0667),
(49641, 1, 0, 4072.773, -3934.191, 964.54),
(49641, 1, 1, 4084.311, -3930.58, 964.572),
(49641, 1, 2, 4099.295, -3931.898, 964.572),
(49448, 1, 0, 4085.821, -3990.065, 971.3303),
(49448, 1, 1, 4091.571, -3983.565, 971.0803),
(49448, 1, 2, 4096.14, -3978.51, 970.3488),
(49448, 1, 3, 4107.673, -3975.615, 970.5667),
(49413, 1, 0, 4089.523, -3993.073, 974.2305),
(49413, 1, 1, 4083.161, -4002.868, 974.5179),
(49446, 1, 0, 4082.873, -3985.453, 971.4551),
(49446, 1, 1, 4085.873, -3980.953, 971.2051),
(49446, 1, 2, 4091.682, -3972.701, 970.3488),
(49446, 2, 0, 4088.91, -3969.44, 981.911),
(49446, 2, 1, 4113.43, -3941.29, 1027.883);

DELETE FROM `creature_text` WHERE `entry` IN (49448, 49450, 49452, 49563, 49446);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(49448, 0, 0, "Just a few more minutes...  Cenarius is almost here!", 12, 0, 100, 1, 0, 0, ""),
(49448, 1, 0, "Goldrinn!  It's true then... the Ancients walk among us again!", 12, 0, 100, 66, 0, 0, ""),
(49448, 2, 0, "Quick!  Do not let them disrupt Ysera's magic!", 12, 0, 100, 0, 0, 0, ""),
(49448, 3, 0, "Hold them back as long as you can!", 12, 0, 100, 25, 0, 0, ""),
(49448, 4, 0, "Cenarius!  Excellent!  With the portal active, we can move our forces to the frontlines unfettered.", 12, 0, 100, 1, 0, 0, ""),
(49448, 5, 0, "You are a most welcome sight, son of Malorne!  We  must preserve your power so you can spearhead the attack against the Firelord.", 12, 0, 100, 1, 0, 0, ""),
(49450, 0, 0, "You might not have that long.  Enemy reinforcements are already underway.", 12, 0, 100, 0, 0, 0, ""),
(49452, 0, 0, "There will be time to celebrate later, commander.  Twilight dragons approach!", 12, 0, 100, 0, 0, 0, ""),
(49563, 0, 0, "That... will not be necessary.", 12, 0, 100, 0, 0, 0, ""),
(49563, 1, 0, "What about the Twilight dragons?  There will be more where those came from.", 12, 0, 100, 66, 0, 0, ""),
(49446, 0, 0, "Leave that to me.", 12, 0, 100, 1, 0, 0, "");

-- The Gatekeeper
DELETE FROM `creature` WHERE `id` IN (40956, 40955);

DELETE FROM `creature_text` WHERE `entry` IN (40814, 40955);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40814, 0, 0, "Feel the fury of Ragnaros!", 14, 0, 100, 0, 0, 0, ""),
(40955, 0, 0, "You know nothing of fury, worm!", 14, 0, 100, 0, 0, 19638, ""),
(40955, 1, 0, "Let this be a lesson to those who would defile Hyjal.", 14, 0, 100, 0, 0, 19639, "");

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_azralon_the_gatekeeper" WHERE `entry` = 40814;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_tgk_goldrinn", `unit_flags` = 512 WHERE `entry` = 40955;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (40814, 40955) AND `source_type` = 0;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 76421;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 2, 76421, 0, 31, 3, 40814, 0, 0, '', "Horn of Cenarius Target Entry Condition");

-- Death to the Broodmother
DELETE FROM `creature` WHERE `id` IN (40974, 40982);
DELETE FROM `event_scripts` WHERE `id` = 24603;

DELETE FROM `creature_text` WHERE `entry` IN (40816, 40982);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40816, 0, 0, "Show yourself, beast! We will destroy you and your corrupt spawn no matter where you hide!", 14, 0, 100, 0, 0, 20947, ""),
(40816, 1, 0, "Slay her now, before Aviana's magic wears off!", 14, 0, 100, 0, 0, 20948, ""),
(40982, 0, 0, "You will not defile the winds of Hyjal, monster!", 14, 0, 100, 0, 0, 20740, "");

DELETE FROM `waypoint_spline_data` WHERE `c_entry` IN (40816, 40974);
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(40816, 1, 0, 3748.415, -3259.356, 992.4061),
(40816, 1, 1, 3757.128, -3239.76, 985.8503),
(40816, 1, 2, 3766.179, -3233.293, 982.2666),
(40974, 1, 0, 3836.629, -3097.675, 1038.902),
(40974, 1, 1, 3836.175, -3098.566, 1038.902),
(40974, 1, 2, 3798.781, -3191.807, 984.8845),
(40974, 1, 3, 3782.344, -3227.22, 977.1905);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 76531;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 76531, 0, 31, 3, 40974, 0, 0, '', "Winds of Aviana Target Entry Condition");

UPDATE `creature_template` SET `AIName` = '', `unit_flags` = 33536, `faction` = 2233, `minlevel` = 80, `maxlevel` = 80, `ScriptName` = "npc_dttbm_aronus" WHERE `entry` = 40816;
UPDATE `creature_template` SET `AIName` = '', `unit_flags` = 33536, `faction` = 2253, `minlevel` = 82, `maxlevel` = 82, `ScriptName` = "" WHERE `entry` = 40974;
UPDATE `creature_template` SET `AIName` = '', `unit_flags` = 0, `faction` = 35, `minlevel` = 82, `maxlevel` = 82, `ScriptName` = "" WHERE `entry` = 40982;

DELETE FROM `spell_script_names` WHERE `spell_id` = 76559;
INSERT INTO `spell_script_names` VALUES
(76559, "spell_place_drake_skull");

DELETE FROM `creature_template_bytes` WHERE `entry` IN (40816, 40974);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`)VALUES
(40816, 0, 50331648),
(40974, 0, 50331648);

-- Magma Monarch
DELETE FROM `creature` WHERE `id` IN (40464, 40998, 40999);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 40998, 1, 616, 5040, 1, 1, 0, 1, 3839.964, -2770.528, 998.8609, 6.091199, 360, 0, 0, 232470, 0, 0, 0, 0, 0, 0, 1),
(@GUID + 2, 40464, 1, 616, 5040, 1, 1, 0, 1, 4022.043, -3415.507, 985.5344, 5.026548, 120, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 3, 40464, 1, 616, 5040, 1, 1, 0, 1, 4072.109, -3405.389, 980.4523, 4.433136, 120, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 4, 40464, 1, 616, 5040, 1, 1, 0, 1, 3747.37, -3154.357, 977.7921, 2.65781, 120, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 5, 40464, 1, 616, 5040, 1, 1, 0, 1, 3753.203, -2905.091, 997.5485, 6.256674, 120, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 6, 40464, 1, 616, 5040, 1, 1, 0, 1, 3723.841, -2840.236, 998.3027, 1, 120, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 7, 40464, 1, 616, 5040, 1, 1, 0, 1, 3789.68, -2835.012, 997.7284, 2.141534, 120, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 8, 40464, 1, 616, 5040, 1, 1, 0, 1, 3728.255, -2780.081, 997.9257, 0.3638502, 120, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 9, 40464, 1, 616, 5040, 1, 1, 0, 1, 3791.661, -2772.26, 998.4532, 2.637305, 120, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 10, 40464, 1, 616, 5040, 1, 1, 0, 1, 3729.215, -2780.26, 997.7058, 3.040719, 120, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 11, 40464, 1, 616, 5040, 1, 1, 0, 1, 3744.015, -2719.978, 997.577, 1.651628, 120, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1),
(@GUID + 12, 40464, 1, 616, 5040, 1, 1, 0, 1, 3747.081, -2720.345, 997.577, 4.810522, 120, 5, 0, 232470, 0, 1, 0, 0, 0, 0, 1);

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_king_moltron" WHERE `entry` = 40998;
UPDATE `creature_template` SET `faction` = 2233, `unit_flags` = 512, `minlevel` = 82, `maxlevel` = 82, `exp` = 3, `DamageModifier` = 2.5, `ArmorModifier` = 20, `ScriptName` = "npc_mm_tortolla" WHERE `entry` = 40999;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 40998 AND `source_type` = 0;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 76607;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 2, 76607, 0, 31, 3, 40998, 0, 0, '', "Drums of the Turtle God Target Entry Condition");

UPDATE `creature_model_info` SET `BoundingRadius` = 6, `CombatReach` = 6 WHERE `DisplayID` IN (32246, 34372);

-- The Firelord
UPDATE `quest_template` SET `ExclusiveGroup` = -25555 WHERE `ID` IN (25555, 25553, 25550);
UPDATE `quest_template` SET `PrevQuestId` = 25555 WHERE `ID` = 25551;

DELETE FROM `creature` WHERE `id` IN (40803, 40793, 40812);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES
(@GUID + 1, 40812, 1, 616, 5067, 1, 1, 0, 1, 3888.617, -2896.189, 572.109, 1.681899, 10, 10, 0, 232470, 0, 0, 1, 0, 0, 0, 1),
(@GUID + 2, 40812, 1, 616, 5067, 1, 1, 0, 1, 3868.511, -2881.742, 571.574, 2.999806, 10, 10, 0, 232470, 0, 0, 1, 0, 0, 0, 1),
(@GUID + 3, 40812, 1, 616, 5067, 1, 1, 0, 1, 4063.441, -2926.391, 571.818, 5.588195, 10, 10, 0, 232470, 0, 0, 1, 0, 0, 0, 1),
(@GUID + 4, 40812, 1, 616, 5067, 1, 1, 0, 1, 4025.187, -2830.779, 571.8199, 5.917497, 10, 10, 0, 232470, 0, 0, 1, 0, 0, 0, 1);

DELETE FROM `gameobject` WHERE `id` = 203135;

UPDATE `creature_template` SET `unit_flags` = 33280, `faction` = 2233, `npcflag` = 1, `minlevel` = 82, `maxlevel` = 82, `DamageModifier` = 1, `ScriptName` = "npc_the_firelord_cenarius" WHERE `entry` = 40803;
UPDATE `creature_template` SET `unit_flags` = 33555200, `faction` = 2234, `minlevel` = 82, `maxlevel` = 82, `exp` = 3, `DamageModifier` = 35, `ScriptName` = "npc_the_firelord_ragnaros" WHERE `entry` = 40793;
UPDATE `creature_template` SET `unit_flags` = 33554432, `modelid1` = 11686, `modelid2` = 0, `minlevel` = 83, `maxlevel` = 83, `faction` = 14, `MovementType` = 1 WHERE `entry` = 40812;
UPDATE `creature_template` SET `unit_flags` = 33280, `faction` = 2233, `minlevel` = 81, `maxlevel` = 81, `DamageModifier` = 1, `unit_class` =  2,`ScriptName` = "npc_the_firelord_hamuul_malfurion" WHERE `entry` IN (40804, 40805);
UPDATE `creature_template` SET `unit_flags` = 33554432, `unit_flags2` = 2099200, `faction` = 2234, `minlevel` = 85, `maxlevel` = 85, `modelid1` = 16946, `modelid2` = 0 WHERE `entry` = 40938;
UPDATE `creature_template` SET `faction` = 2234, `minlevel` = 81, `maxlevel` = 81, `ScriptName` = "npc_the_firelord_son_of_flame" WHERE `entry` = 40794;

DELETE FROM `creature_template_bytes` WHERE `entry` = 40793;

DELETE FROM `creature_template_aura` WHERE `entry` IN (40793, 40812, 40803, 40938, 40794);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(40793, 56512),
(40812, 76157),
(40803, 76395),
(40938, 57494),
(40938, 76431),
(40794, 21857);

UPDATE `creature_model_info` SET `BoundingRadius` = 30, `CombatReach` = 32 WHERE `DisplayID` = 31188;

DELETE FROM `creature_text` WHERE `entry` IN (40803, 40804, 40805, 40793);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(40803, 0, 0, "Once Hamuul and Malfurion arrive, we shall begin...", 12, 0, 100, 0, 0, 0, ""),
(40803, 1, 0, "We shall face the Firelord and drive every ember of his being out of our realm!", 12, 0, 100, 0, 0, 21639, ""),
(40803, 2, 0, "I shall call upon the chilling mountain winds to protect us from Ragnaros' flame. Malfurion and Hamuul will shatter the Firelord's defenses, allowing us to force him back.", 12, 0, 100, 0, 0, 21641, ""),
(40803, 3, 0, "Let us begin.  It is only a matter of time before the Firelord becomes aware of our presence and comes to the spire's defense.", 12, 0, 100, 0, 0, 21642, ""),
(40803, 4, 0, "Quickly, everyone move into position! Force him back into the Firelands!", 14, 0, 100, 0, 0, 21640, ""),
(40803, 5, 0, "Help Cenarius defeat Ragnaros!", 41, 0, 100, 0, 0, 0, ""),
(40803, 6, 0, "Ragnaros's assault has taxed my strength... Heal me!", 41, 0, 100, 0, 0, 0, ""),
(40803, 7, 0, "It took all of our combined strength, but we have pushed Ragnaros back into the Firelands.", 12, 0, 100, 0, 0, 21643, ""),
(40803, 8, 0, "Let us leave this place for now.  We must return to the surface and restore the damage our enemies have caused.", 12, 0, 100, 0, 0, 21644, ""),
(40803, 9, 0, "Defeat the fire elementals attacking %n!", 41, 0, 100, 0, 0, 0, ""),
(40804, 0, 0, "We are ready, Cenarius.", 12, 0, 100, 0, 0, 20805, ""),
(40804, 1, 0, "Defeat these sons of Ragnaros so that I can aid Cenarius!", 12, 0, 100, 0, 0, 20806, ""),
(40804, 2, 0, "We must not let down our guard.  It's only a matter of time before he regains his strength and returns to turn Nordrassil into ash.", 12, 0, 100, 0, 0, 20807, ""),
(40805, 0, 0, "I am under assault! Assist me!", 12, 0, 100, 0, 0, 20765, ""),
(40805, 1, 0, "We must confer with the leaders of the Horde and the Alliance.  Ragnaros must be defeated in his home realm.  Only then will he forever be vanquished.", 12, 0, 100, 0, 0, 20766, ""),
(40793, 0, 0, "WHO DARES TO DEFILE THE HALLS OF LIVING FLAME? I SHALL SEAR YOUR ESSENCE FROM YOUR FLESH!", 14, 0, 100, 0, 0, 22574, ""),
(40793, 1, 0, "FACE ME, INSECTS. I SHALL CRUSH YOU FIRSTHAND!", 14, 0, 100, 0, 0, 22575, ""),
(40793, 2, 0, "BE BATHED IN FLAME!", 14, 0, 100, 0, 0, 22576, ""),
(40793, 2, 1, "BURN IN LIQUID FLAME!", 14, 0, 100, 0, 0, 22577, ""),
(40793, 3, 0, "ASSIST ME, MY CHILDREN!", 14, 0, 100, 0, 0, 22578, ""),
(40793, 3, 1, "BURN THEIR FLESH AND SEAR THEIR BONES!", 14, 0, 100, 0, 0, 22579, ""),
(40793, 4, 0, "YOUR FAILURE TODAY MORTALS HERALDS THE END OF YOUR WORLD. MY CHILDREN USHER IN A NEW ERA, RULED  BY THE FLAME!", 14, 0, 100, 0, 0, 22580, ""),
(40793, 5, 0, "YOU HAVE ONLY DELAYED THE INEVITABLE, CENARIUS. FROM THE FIRELANDS SHALL MY ARMIES BE REBORN...", 14, 0, 100, 0, 0, 22581, ""),
(40793, 6, 0, "Avoid the lava waves!", 41, 0, 100, 0, 0, 0, "");

DELETE FROM `waypoint_spline_data` WHERE `c_entry` IN (40803, 40804, 40805, 40794);
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(40803, 1, 0, 3962.67, -2859.49, 614.078),
(40803, 1, 1, 3970.82, -2876.05, 610.5956),
(40803, 1, 2, 3978.032, -2887.498, 606.707),
(40803, 1, 3, 3985.78, -2906.24, 600.933),
(40803, 1, 4, 3988.97, -2924.12, 597.3712),
(40803, 1, 5, 3991.59, -2936.31, 592.6652),
(40803, 1, 6, 3995.56, -2955.18, 583.2582),
(40803, 1, 7, 4003.28, -2977.17, 577.2958),
(40803, 1, 8, 4012.65, -3002, 575.3962),
(40803, 2, 0, 4019.871, -3033.174, 575.1606),
(40804, 1, 0, 3954.42, -2861.69, 614.0984),
(40804, 1, 1, 3961.68, -2880.01, 610.409),
(40804, 1, 2, 3966.56, -2890.01, 608.1651),
(40804, 1, 3, 3977.47, -2910.26, 601.5322),
(40804, 1, 4, 3981.47, -2923.63, 598.9012),
(40804, 1, 5, 3981.88, -2938.01, 594.4509),
(40804, 1, 6, 3986.22, -2955.82, 586.4354),
(40804, 1, 7, 3993.13, -2976.06, 579.5347),
(40804, 1, 8, 4000.45, -2999.05, 575.3356),
(40804, 2, 0, 3998.065, -3006.991, 575.6871),
(40804, 2, 1, 3992.315, -3025.741, 575.9371),
(40804, 2, 2, 3988.565, -3038.491, 575.6871),
(40804, 2, 3, 3987.315, -3042.241, 576.6871),
(40804, 2, 4, 3984.815, -3050.991, 579.1871),
(40804, 2, 5, 3982.815, -3057.991, 580.1871),
(40804, 2, 6, 3981.065, -3063.741, 581.1871),
(40804, 2, 7, 3979.815, -3067.741, 581.1871),
(40804, 2, 8, 3979.065, -3070.241, 581.1871),
(40804, 2, 9, 3978.315, -3072.491, 582.1871),
(40804, 2, 10, 3977.815, -3074.241, 582.6871),
(40804, 2, 11, 3977.065, -3076.741, 582.6871),
(40804, 2, 12, 3975.565, -3081.991, 582.6871),
(40804, 2, 13, 3973.68, -3087.433, 582.5387),
(40804, 3, 0, 3975.985, -3082.336, 582.7142),
(40804, 3, 1, 3977.985, -3077.086, 582.7142),
(40804, 3, 2, 3978.985, -3074.586, 582.7142),
(40804, 3, 3, 3979.735, -3072.836, 582.2142),
(40804, 3, 4, 3980.735, -3070.586, 581.7142),
(40804, 3, 5, 3981.235, -3069.336, 581.2142),
(40804, 3, 6, 3983.485, -3063.336, 581.2142),
(40804, 3, 7, 3988.235, -3052.336, 579.4642),
(40804, 3, 8, 3988.485, -3051.586, 579.2142),
(40804, 3, 9, 3990.735, -3040.086, 575.9642),
(40804, 3, 10, 3990.985, -3039.586, 575.7142),
(40804, 3, 11, 3998.235, -3030.586, 575.9642),
(40804, 3, 12, 3998.485, -3030.086, 575.9642),
(40804, 3, 13, 4004.29, -3022.74, 575.3898),
(40805, 1, 0, 3971.77, -2854.25, 614.1261),
(40805, 1, 1, 3980.11, -2872.6, 610.8879),
(40805, 1, 2, 3986.94, -2886.66, 607.5067),
(40805, 1, 3, 3998.38, -2910.14, 600.0174),
(40805, 1, 4, 3999.98, -2928.39, 595.3773),
(40805, 1, 5, 4002.02, -2939.16, 591.5535),
(40805, 1, 6, 4006.65, -2953.24, 584.645),
(40805, 1, 7, 4014.8, -2975.86, 576.6583),
(40805, 1, 8, 4022.57, -2991.84, 575.3542),
(40805, 2, 0, 4028.108, -2995.97, 575.6964),
(40805, 2, 1, 4042.858, -3007.72, 575.6964),
(40805, 2, 2, 4053.608, -3016.22, 575.6964),
(40805, 2, 3, 4058.608, -3020.22, 577.4464),
(40805, 2, 4, 4064.358, -3024.47, 579.1964),
(40805, 2, 5, 4072.608, -3031.22, 580.6964),
(40805, 2, 6, 4075.108, -3033.22, 581.1964),
(40805, 2, 7, 4079.858, -3036.97, 581.1964),
(40805, 2, 8, 4081.608, -3038.22, 582.1964),
(40805, 2, 9, 4082.608, -3038.97, 582.4464),
(40805, 2, 10, 4083.608, -3039.97, 582.6964),
(40805, 2, 11, 4086.108, -3041.97, 582.6964),
(40805, 2, 12, 4087.858, -3043.22, 582.6964),
(40805, 2, 13, 4089.358, -3044.47, 582.6964),
(40805, 2, 14, 4093.646, -3048.099, 582.5387),
(40805, 3, 0, 4089.349, -3044.928, 582.7211),
(40805, 3, 1, 4086.599, -3043.178, 582.7211),
(40805, 3, 2, 4083.599, -3041.178, 582.7211),
(40805, 3, 3, 4082.599, -3040.428, 582.7211),
(40805, 3, 4, 4081.099, -3039.428, 582.2211),
(40805, 3, 5, 4078.849, -3037.928, 581.7211),
(40805, 3, 6, 4073.349, -3034.178, 581.2211),
(40805, 3, 7, 4066.849, -3030.178, 579.9711),
(40805, 3, 8, 4062.099, -3026.928, 579.2211),
(40805, 3, 9, 4051.849, -3020.428, 575.9711),
(40805, 3, 10, 4051.099, -3020.428, 575.7211),
(40805, 3, 11, 4040.099, -3017.428, 575.7211),
(40805, 3, 12, 4029.29, -3015.05, 575.4034),
(40794, 1, 0, 4060.929, -2978.169, 574.287),
(40794, 1, 1, 4061.392, -2999.157, 575.051),
(40794, 1, 2, 4077.885, -3021.771, 579.817),
(40794, 1, 3, 4088.741, -3041.969, 582.539),
(40794, 2, 0, 3958.745, -3013.520, 575.351),
(40794, 2, 1, 3970.198, -3031.001, 575.020),
(40794, 2, 2, 3971.498, -3051.932, 579.311),
(40794, 2, 3, 3974.987, -3079.981, 582.539);

DELETE FROM `spell_target_position` WHERE `id` IN (76597, 76598);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES
(76597, 0, 1, 4013.77, -3007.88, 575.39, 2.708809),
(76598, 0, 1, 4078, -3992.38, 972.1, 0.331613);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 76253;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 7, 76253, 0, 31, 3, 40793, 0, 0, '', "Icecrown's Chill Target Entry Condition");

-- The Battle Is Won, The War Goes On
UPDATE `quest_template` SET `PrevQuestId` = 25551 WHERE `ID` IN (27398, 27399);