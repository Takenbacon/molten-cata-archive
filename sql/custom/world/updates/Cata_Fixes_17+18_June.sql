-- n° spawns: 12
SET @CGUID := (SELECT MAX(guid) FROM creature) + 1;

/* Deathmaw spawns mechanic fixed */
-- https://www.warmane.com/bugtracker/report/1020
UPDATE `creature_template` SET `faction_A` = 14, `faction_H` = 14, `speed_walk` = 1, `mindmg` = 163.4, `maxdmg` = 216.6, `attackpower` = 399, `dmg_multiplier` = 1, `baseattacktime` = 1200, `unit_flags` = 67141632, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0 WHERE `entry` = 10077;
DELETE FROM `creature` WHERE `id` = 10077;
DELETE FROM `pool_template` WHERE `entry` = 1043;
DELETE FROM `pool_creature` WHERE `pool_entry` = 1043;
INSERT INTO `pool_template` VALUES
(1043,1,'Deathmaw');
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@CGUID+1, 10077, 0, 1, 1, 0, 0, -8137.99, -2654.29, 133.44, 1.93005, 7200, 20, 0, 3189, 0, 1, 0, 0, 0),
(@CGUID+2, 10077, 0, 1, 1, 0, 0, -7673.32, -2479.38, 140.85, 4.54857, 7200, 20, 0, 3189, 0, 1, 0, 0, 0),
(@CGUID+3, 10077, 0, 1, 1, 0, 0, -7623.64, -2689.91, 132.95, 1.49023, 7200, 20, 0, 3189, 0, 1, 0, 0, 0),
(@CGUID+4, 10077, 0, 1, 1, 0, 0, -8016.11, -2825.60, 133.66, 2.51282, 7200, 20, 0, 3189, 0, 1, 0, 0, 0);
INSERT INTO `pool_creature` VALUES
(@CGUID+1, 1043,0,'Deathmaw - 1'),
(@CGUID+2, 1043,0,'Deathmaw - 2'),
(@CGUID+3, 1043,0,'Deathmaw - 3'),
(@CGUID+4, 1043,0,'Deathmaw - 4');

/* Whale Shark fixed */
-- https://www.warmane.com/bugtracker/report/1055
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `faction_A` = 14, `faction_H` = 14, `mindmg` = 1007, `maxdmg` = '1354.7', `attackpower` = 1571, `baseattacktime` = 2000, `unit_flags` = 32768, `unit_flags2` = 2048, `AIName` = 'SmartAI', `InhabitType` = 2 WHERE `entry` = 40728;
DELETE FROM `creature` WHERE `id` = 40728;
DELETE FROM `pool_template` WHERE `entry` = 40728;
DELETE FROM `pool_creature` WHERE `pool_entry` = 40728;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 40728 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(40728, 0, 0, 0, 0, 0, 100, 0, 3000, 4000, 14000, 19000, 11, 33661, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Whale Shark - Cast Crush Armor'),
(40728, 0, 1, 0, 0, 0, 100, 0, 3000, 4000, 5000, 5000, 11, 16495, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Whale Shark - Cast Fatal Bite'),
(40728, 0, 2, 0, 0, 0, 100, 0, 9000, 12000, 28000, 35000, 11, 69203, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Whale Shark - Cast Vicious Bite'),
(40728, 0, 3, 0, 0, 0, 100, 0, 15000, 20000, 25000, 35000, 11, 27990, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Whale Shark - Cast Fear');
INSERT INTO `pool_template` VALUES
(40728,1,'Whale Shark');
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`AreaID`) VALUES
(@CGUID+5,  40728, 0, 1, 1, 0, 0, -7310.783, 4545.924, -630.435, 2.638, 300, 0, 0, 9686250, 0, 0, 0, 0, 0, 0),
(@CGUID+6,  40728, 0, 1, 1, 0, 0, -6887.912, 5396.613, -633.575, 0.203, 300, 0, 0, 9686250, 0, 0, 0, 0, 0, 0),
(@CGUID+7,  40728, 0, 1, 1, 0, 0, -6338.951, 5201.392, -418.247, 5.494, 300, 0, 0, 9686250, 0, 0, 0, 0, 0, 0),
(@CGUID+8,  40728, 0, 1, 1, 0, 0, -6185.588, 4922.776, -454.968, 4.352, 300, 0, 0, 9686250, 0, 0, 0, 0, 0, 0),
(@CGUID+9,  40728, 0, 1, 1, 0, 0, -6146.125, 4023.654, -399.169, 4.742, 300, 0, 0, 9686250, 0, 0, 0, 0, 0, 0),
(@CGUID+10, 40728, 0, 1, 1, 0, 0, -5997.534, 3576.704, -327.541, 4.183, 300, 0, 0, 9686250, 0, 0, 0, 0, 0, 0),
(@CGUID+11, 40728, 0, 1, 1, 0, 0, -6748.393, 3305.317, -392.364, 2.449, 300, 0, 0, 9686250, 0, 0, 0, 0, 0, 0),
(@CGUID+12, 40728, 0, 1, 1, 0, 0, -6999.53, 4102.617, -346.807, 1.655, 300, 0, 0, 9686250, 0, 0, 0, 0, 0, 0);
INSERT INTO `pool_creature` VALUES
(@CGUID+5,  40728,0,'Whale Shark - 1'),
(@CGUID+6,  40728,0,'Whale Shark - 2'),
(@CGUID+7,  40728,0,'Whale Shark - 3'),
(@CGUID+8,  40728,0,'Whale Shark - 4'),
(@CGUID+9,  40728,0,'Whale Shark - 5'),
(@CGUID+10, 40728,0,'Whale Shark - 6'),
(@CGUID+11, 40728,0,'Whale Shark - 7'),
(@CGUID+12, 40728,0,'Whale Shark - 8');

/* Vekgar random dailies fixed */
-- https://www.warmane.com/bugtracker/report/1030
UPDATE `quest_template` SET `RequiredRaces` = 0 WHERE `Id` IN (12703,12759,12760);
DELETE FROM `pool_template` WHERE `entry` = 12703;
DELETE FROM `pool_quest` WHERE `pool_entry` = 12703;
INSERT INTO `pool_template` VALUES
(12703,1,'FrenzyHeart Tribe 1');
INSERT INTO `pool_quest` VALUES
(12703, 12703,'Kartak\'s Rampage'),
(12759, 12703,'Tools of War'),
(12760, 12703,'Secret Strength of the Frenzyheart');

/* Quest: Distract Them for Me fixed */
-- https://www.warmane.com/bugtracker/report/1048
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` = 46342;
UPDATE `creature_template` SET `unit_flags` = 32768, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0 WHERE `entry` IN (46341,46342,46343);
DELETE FROM `creature` WHERE `id` IN (46341,46343);
INSERT INTO `creature` (`id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES 
(46341, 0, 1, 1, 0, 0, -5256.828, -4713.403, 369.786, 0.811, 300, 0, 0, 387450, 0, 0, 0, 0, 0),
(46343, 0, 1, 1, 0, 1, -5093.089, -4660.566, 356.409, 2.028, 300, 0, 0, 322480, 0, 0, 0, 0, 0);

/* Quest: Dragon, Unchained fixed */
-- https://www.warmane.com/bugtracker/report/1049
UPDATE `item_template` SET `spellcooldown_1` = 10000 WHERE `entry` = 62248;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `mindmg` = 12852, `maxdmg` = 14280, `attackpower` = 24000, `baseattacktime` = 2000, `unit_flags` = 33536, `rank` = 0, `type_flags` = 4, `minrangedmg` = 0, `maxrangedmg` = 0, `AIName` = 'SmartAI', `InhabitType` = 4 WHERE `entry` IN (46452,46456);
DELETE FROM `creature` WHERE `id` IN (46456,464561);
DELETE FROM `creature_template_aura` WHERE `entry` = 46456;
DELETE FROM `creature_template` WHERE `entry` = 464561;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (46452,46456) AND `source_type` = 0;
DELETE FROM `gameobject` WHERE `id`=301084;
DELETE FROM `creature_text` WHERE `entry` IN (46452,46456);
DELETE FROM `waypoints` WHERE `entry`= 46452;
DELETE FROM `creature_template_bytes` WHERE `entry` = 46452;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=17 AND `SourceGroup`=0 AND `SourceEntry`=86466;
INSERT INTO `gameobject` (`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`AreaID`) VALUES
(301084, 0, 1, 1, -4570.579, -4145.490, 330.139, 4.939, 0, 0, 0.622625, -0.78252, 300, 0, 1, 0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(46452, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 11, 13567, 0, 0, 0, 0, 0, 9, 46456, 0, 100, 0, 0, 0, 0, "Lirastrasza - Despawn chained"),
(46452, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 60, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lirastrasza - Set Fly"),
(46452, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 3000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Lirastrasza - Say1"),
(46452, 0, 3, 0, 52, 0, 100, 0, 0, 46452, 0, 0, 53, 1, 46452, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lirastrasza - Fly"),
(46452, 0, 4, 5, 40, 0, 100, 0, 1, 46452, 0, 0, 54, 6000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lirastrasza - Fly"),
(46452, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 2000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Lirastrasza - Say2"),
(46452, 0, 6, 0, 1, 0, 100, 0, 15000, 15000, 15000, 15000, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lirastrasza - Despawn"),
(46456, 0, 0, 0, 1, 0, 100, 0, 1, 1, 1, 1, 11, 90106, 0, 0, 0, 0, 0, 9, 464561, 0, 100, 0, 0, 0, 0, 'Lirastrsza - Cast Chain on Lirastrasza Chain (Target)'),
(46456, 0, 1, 0, 8, 0, 100, 0, 13567, 0, 1, 1, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Lirastrsza - Despawn'),
(46456, 0, 2, 0, 10, 0, 100, 0, 1, 50, 20000, 20000, 1, 0, 2000, 0, 0, 0, 0, 21, 50, 0, 0, 0, 0, 0, 0, "Lirastrsza - Say1 on near players");
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `modelid1`, `modelid2`, `modelid3`, `modelid4`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction_A`, `faction_H`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `rank`, `mindmg`, `maxdmg`, `dmgschool`, `attackpower`, `dmg_multiplier`, `baseattacktime`, `rangeattacktime`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `trainer_type`, `trainer_class`, `trainer_race`, `minrangedmg`, `maxrangedmg`, `rangedattackpower`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `resistance1`, `resistance2`, `resistance3`, `resistance4`, `resistance5`, `resistance6`, `spell1`, `spell2`, `spell3`, `spell4`, `spell5`, `spell6`, `spell7`, `spell8`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `InhabitType`, `HoverHeight`, `Health_mod`, `Mana_mod`, `Armor_mod`, `RacialLeader`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `movementId`, `RegenHealth`, `mechanic_immune_mask`, `flags_extra`, `ScriptName`, `WDBVerified`) VALUES 
(464561, 0, 0, 0, 0, 0, 11686, 0, 0, 0, 'Lirastrasza Chain (Target)', '', '', 0, 85, 85, 0, 35, 35, 0, 1, 1.14286, 1, 1, 0, 0, 0, 0, 1, 0, 0, 1, 33554432, 2048, 0, 0, 0, 0, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 4, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, '', 1);
INSERT INTO `creature_template_aura` VALUES
(46456,64393);
INSERT INTO `creature` (`id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES 
(46456, 0, 1, 1, 0, 0, -4573.939, -4135.014, 329.984, 4.939, 1, 0, 0, 774900, 0, 0, 0, 0, 0),
(464561, 0, 1, 1, 0, 0, -4564.66, -4144.42, 332, 3.097, 1, 0, 0, 6141, 0, 0, 0, 0, 0),
(464561, 0, 1, 1, 0, 0, -4563.835, -4142.603, 347.852, 0.858, 1, 0, 0, 6141, 0, 0, 0, 0, 0),
(464561, 0, 1, 1, 0, 0, -4584.617, -4142.932, 345.759, 5.77, 1, 0, 0, 6141, 0, 0, 0, 0, 0),
(464561, 0, 1, 1, 0, 0, -4581.92, -4146.797, 332.5, 2.119, 1, 0, 0, 6141, 0, 0, 0, 0, 0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(17, 0, 86466, 0, 0, 29, 0, 46456, 30, 0, 0, 0, '', 'Lirastrasza Quest Item Condition');
INSERT INTO `creature_template_bytes` VALUES
(46452,0,33554432);
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(46452, 1, -4573.56, -4144.39, 352.132, "Lirastrasza - Move1 on Quest: Dragon, Unchained"),
(46452, 2, -4543.48, -4043.07, 384.510, "Lirastrasza - Move2 on Quest: Dragon, Unchained");
INSERT INTO `creature_text` VALUES 
(46452, 0, 0, 'I am eternally grateful to you, $n.', 12, 0, 100, 0, 0, 0, 'Lirastrasza Free - Say 1'),
(46452, 1, 0, 'I\'ll take care of the drakes. You worry about the rest of the Twilight rubbish.', 12, 0, 100, 0, 0, 0, 'Lirastrasza Free - Say2'),
(46456, 0, 0, '$n, is that you? Please free me from these chains.', 12, 0, 100, 0, 0, 0, 'Lirastrasza Chained - Say 1');

/* Private Garnoth fixed */
-- https://www.warmane.com/bugtracker/report/1050
UPDATE `creature_template` SET `faction_A` = 2355, `faction_H` = 2355, `npcflag` = 3, `mindmg` = 1007, `maxdmg` = '1354.7', `attackpower` = 1571, `unit_flags` = 33536, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0, `InhabitType` = 4 WHERE `entry` = 48071;
DELETE FROM `creature_template_mount` WHERE `entry` = 48071;
DELETE FROM `creature` WHERE `id` = 48071;
DELETE FROM `creature_template_bytes` WHERE `entry` = 48071;
INSERT INTO `creature` (`id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES 
(48071, 732, 1, 1, 0, 0, -1226.87, 966.735, 119.728, 2.271, 10, 0, 0, 77490, 0, 0, 0, 0, 0);
INSERT INTO `creature_template_mount` VALUES
(48071,17719);
INSERT INTO `creature_template_bytes` VALUES
(48071,0,33554432);

/* Commander Zanoth fixed */
-- https://www.warmane.com/bugtracker/report/1051
UPDATE `creature_template` SET `faction_A` = 2355, `faction_H` = 2355, `npcflag` = 3, `mindmg` = 1007, `maxdmg` = '1354.7', `attackpower` = 1571, `unit_flags` = 33536, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0, `InhabitType` = 4 WHERE `entry` = 48069;
DELETE FROM `creature_template_mount` WHERE `entry` = 48069;
DELETE FROM `creature` WHERE `id` = 48069;
DELETE FROM `creature_template_bytes` WHERE `entry` = 48069;
INSERT INTO `creature` (`id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES 
(48069, 732, 1, 1, 0, 0, -1226.679, 987.498, 119.634, 3.594, 300, 0, 0, 77490, 0, 0, 0, 0, 0);
INSERT INTO `creature_template_mount` VALUES
(48069,17719);
INSERT INTO `creature_template_bytes` VALUES
(48069,0,33554432);

/* Master Mathias Shaw fixed */
-- https://www.warmane.com/bugtracker/report/1052
UPDATE `creature_template` SET `faction_A` = 12, `faction_H` = 12, `npcflag` = 3, `mindmg` = 1007, `maxdmg` = '1354.7', `attackpower` = 1571, `baseattacktime` = 1000, `unit_flags` = 33536, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0, `Health_mod` = 12 WHERE `entry` = 45796;
DELETE FROM `creature` WHERE `id`= 45796;
DELETE FROM `creature_template_aura` WHERE `entry`= 45796;
INSERT INTO `creature` (`id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES 
(45796, 0, 1, 1, 0, 0, -4477.251, -4354.091, 322.376, 6.047, 300, 0, 0, 929880, 0, 0, 0, 0, 0);
INSERT INTO `creature_template_aura` VALUES
(45796, 84442);

/* Fargo Flintlocke fixed */
-- https://www.warmane.com/bugtracker/report/1054
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` = 49020;

/* Quest: The Codex of Shadows fixed */
-- https://www.warmane.com/bugtracker/report/1056
DELETE FROM `gameobject` WHERE `id` IN (202711,203207);
DELETE FROM `gameobject_queststarter` WHERE `quest` = 25763;
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES 
(203207, 25763);
INSERT INTO `gameobject` (`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(202711, 1, 1, 1, 4013.23, -2257.42, 1131.97, 2.58308, 0, 0, 0.961261, 0.27564, 300, 255, 1),
(203207, 1, 1, 1, 4013.26, -2257.37, 1133.35, 1.01229, 0, 0, 0.484809, 0.87462, 300, 255, 1);

/* Quest: Pure Twilight Egg fixed */
-- https://www.warmane.com/bugtracker/report/1057
DELETE FROM `gameobject` WHERE `id`=207359;
INSERT INTO `gameobject` (`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(207359, 1, 1, 1, 3820.85, -3439.58, 1023.34, 0, 0, 0, 0, 1, 300, 255, 1);

/* Narkrall fixed */
-- https://www.warmane.com/bugtracker/report/1058
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` = 46313;

/* Titanic Guardian fixed */
-- https://www.warmane.com/bugtracker/report/1059
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `faction_A` = 14, `faction_H` = 14, `mindmg` = 1007, `maxdmg` = '1354.7', `attackpower` = 1571, `baseattacktime` = 2000, `minrangedmg` = 0, `maxrangedmg` = 0 WHERE `entry` = 48437;
DELETE FROM `creature` WHERE `id`=48437;
INSERT INTO `creature` (`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(48437, 1, 1, 1, 0, 0, -9034.34, -68.3681, -21.4639, 0.977384, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

/* Mangy Hyena fixed */
-- https://www.warmane.com/bugtracker/report/1060
UPDATE `creature_template` SET `minlevel` = 83, `exp` = 3, `faction_H` = 14, `npcflag` = 0, `mindmg` = '967.1', `maxdmg` = '1297.7', `attackpower` = 1530, `unit_flags` = 67141632, `dynamicflags` = 0, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0 WHERE `entry` = 45202;
DELETE FROM `creature` WHERE `id`=45202;
INSERT INTO `creature` (`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(45202, 1, 1, 1, 0, 0, -9220.02, -1495.70, 65.4523, 2.250440, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9222.36, -1613.76, 65.4526, 0.200555, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9180.34, -1662.18, 66.9956, 0.440103, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9178.68, -1738.69, 76.8592, 4.912950, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9220.20, -1767.64, 72.4504, 3.762340, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9236.36, -1779.20, 77.3263, 3.762340, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9253.21, -1759.48, 70.2281, 1.641760, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9219.52, -1713.10, 72.8558, 0.962394, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9145.22, -1667.66, 66.2088, 0.718921, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9145.93, -1645.79, 67.5565, 1.736010, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9156.36, -1576.21, 66.7128, 1.684960, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9254.50, -1601.06, 67.5479, 5.761170, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9276.99, -1465.16, 65.4658, 1.830260, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9340.78, -1460.72, 65.6926, 3.499230, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9363.53, -1546.23, 65.4540, 4.382820, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9358.08, -1618.56, 66.8925, 4.865820, 120, 10, 0, 42, 0, 1, 0, 0, 0),
(45202, 1, 1, 1, 0, 0, -9224.05, -1670.36, 68.0089, 5.792590, 120, 10, 0, 42, 0, 1, 0, 0, 0);

/* Myzerian fixed */
-- https://www.warmane.com/bugtracker/report/1062
UPDATE `creature_template` SET `mindmg` = '619.2', `maxdmg` = '835.2', `attackpower` = 976, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0 WHERE `entry` = 48428;
DELETE FROM `creature_loot_template` WHERE `entry` = 48428 AND `item` = 63700;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES 
(48428, 63700, '85.71', 1, 0, 1, 1);

/* Farstad Stonegrip fixed */
-- https://www.warmane.com/bugtracker/report/1064
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` = 47147;
UPDATE `creature_template` SET `faction_A` = 2339, `faction_H` = 2339, `mindmg` = 1007, `maxdmg` = '1354.7', `attackpower` = 1571, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0 WHERE `entry` = 47147;

/* Moat Monster Feeding Kit fixed */
-- https://www.warmane.com/bugtracker/report/452
DELETE FROM `item_loot_template` WHERE (`entry`=69999);
INSERT INTO `item_loot_template` VALUES 
(69999, 69995, 65535, 100, 1, 0, 0),
(69999, 69998, 65535, 100, 1, 0, 0);

/* Rok'tar fixed */
-- https://www.warmane.com/bugtracker/report/662
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` = 46089;
UPDATE `creature_template` SET `faction_A` = 2305, `faction_H` = 2305, `npcflag` = 3, `mindmg` = 1007, `maxdmg` = '1354.7', `attackpower` = 1571, `unit_flags` = 33536, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0, `Health_mod` = '1.31784' WHERE `entry` = 46089;

/* Katie Stokx <Horse Breeder> fixed */
-- https://www.warmane.com/bugtracker/report/838
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (14,15) AND `SourceGroup` = 4004;
INSERT INTO `conditions` VALUES
(15,4004,0,0,0,5,0,72,128,0,0,0,0,'','');

/* Chicken fixed */
-- https://www.warmane.com/bugtracker/report/1357
DELETE FROM `creature` WHERE `id`=620;
INSERT INTO `creature` (`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(620, 0, 1, 1, 304, 1, 2326.63, 1351.72, 33.4583, 5.00745, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, 2222.98, 282.697, 35.2775, 5.41645, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, 2293.08, 310.279, 35.611, 3.29253, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, 2279.84, 1312.77, 32.5179, 6.04756, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, 2141.23, 640.716, 34.2212, 5.15441, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, 2143.53, 676.102, 35.4279, 1.15347, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, 2364.21, 1314.57, 33.4123, 1.35871, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10137.3, 1213.84, 36.7591, 4.26919, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10101.1, 1053.31, 36.5544, 1.38766, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10090.8, 1049.47, 38.0079, 2.01546, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10093.3, 1053.26, 37.1329, 5.03173, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10134.1, 1068.69, 36.4085, 5.22293, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10142.5, 1048.42, 36.8772, 2.92152, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10997.5, 1451.06, 43.3267, 3.21287, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10324, 1419.24, 39.9909, 1.01209, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -11023.9, 1426.91, 43.8726, 6.2012, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -9842.73, 1269.92, 41.3237, 0.834495, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10722.2, 1669.9, 44.0413, 1.1882, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10988.5, 1451.04, 43.3267, 1.11714, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -9861.1, 1290.83, 41.8237, 1.62479, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -9885.44, 1302.93, 42.0221, 6.12205, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -9877.59, 1295.1, 42.1903, 3.43758, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10129.8, 1213.53, 36.1332, 2.53744, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -11031.6, 1436.69, 43.8064, 0.632789, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -9854.85, 1275.5, 40.9487, 3.8068, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10303.4, 1414.66, 40.7905, 0.566039, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10314.4, 1417.72, 40.3659, 1.51624, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10722.7, 1653.89, 43.7517, 1.0455, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -11023.7, 1429.76, 43.6226, 3.60857, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10729.9, 1657.28, 44.3767, 4.40374, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10731.8, 1678.61, 45.4163, 3.35598, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10128.8, 1206.65, 35.6332, 5.28986, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10145.4, 1059.4, 36.4085, 3.94727, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10119.9, 1069.4, 36.5335, 0.124861, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -9897.53, 1311.06, 42.2721, 2.52486, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10673.1, -1157.5, 25.833, 4.35659, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10513.2, -1280.64, 39.8991, 4.05852, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10685.1, -1230.96, 28.7227, 4.70232, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9255.37, -2021.22, 77.1152, 5.61236, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9239.24, -2022.36, 77.1153, 3.55803, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9256.85, -2010.68, 77.1152, 0.849259, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9239.87, -2053.85, 77.099, 3.93069, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10692, -1131.07, 25.7383, 4.23023, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10728.2, -1212.57, 28.1144, 1.45764, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10704.2, -1251.19, 29.555, 1.5708, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10555, -1323.78, 45.8228, 4.36963, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, 2324.88, 1354, 33.4583, 5.37771, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -554.698, -1479.5, 52.5659, 2.42408, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -829.133, -534.499, 14.1157, 6.19592, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -906.17, -1012.46, 30.4729, 1.52121, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -770.813, -546.134, 18.4657, 2.89725, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -816.161, -616.04, 13.8808, 3.7001, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -807.514, -584.948, 15.2036, 3.05433, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -890.923, -979.044, 30.4711, 3.02766, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10324.8, 1417.55, 40.1159, 2.48207, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10729.6, 1659.43, 44.1267, 3.57423, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10721.1, 1655.19, 43.2517, 1.37579, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10131, 1213.83, 36.2582, 3.73475, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10994.8, 1451.07, 43.3267, 5.72974, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9886.99, 1301.5, 42.0221, 4.85383, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10989, 1447.01, 43.3267, 4.63094, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10312.6, 1416.81, 40.4909, 5.48746, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10131.6, 1208.6, 36.1332, 3.33641, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10729, 1680.08, 45.4163, 6.22202, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10138.6, 1213.49, 36.7591, 3.81154, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10722.2, 1668.33, 43.9163, 5.76801, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9853.21, 1276.14, 40.9487, 6.14412, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -10305.6, 1414.26, 40.2409, 5.07455, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -9246.32, -2010.21, 77.1152, 3.59324, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9456.54, -1160.68, 52.9803, 4.11778, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9478.55, -1166.22, 50.4518, 4.10283, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9471.61, -1157.88, 51.5768, 5.19697, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9480.22, -1159.73, 50.8268, 0.586483, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9472.75, -1179.3, 49.3829, 3.86421, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9475.52, -1161.98, 50.9518, 4.90971, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9504.65, -1217.94, 47.3471, 1.73711, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9507.4, -1209.39, 47.8715, 3.73257, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9946.96, -144.214, 24.7581, 5.4159, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9944.64, -150.41, 25.0081, 1.68865, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9942.3, -147.547, 25.0081, 0.581317, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9470.22, 54.0639, 57.2775, 2.38564, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9472.62, 47.3926, 56.7775, 5.34535, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9429.7, 129.086, 59.3006, 5.70503, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9427.15, 129.176, 59.4742, 2.84226, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9331.25, 285.416, 68.7347, 5.96252, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9332.22, 272.505, 68.1097, 1.01197, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9323.52, 275.141, 68.6325, 3.57932, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9325.21, 269.797, 67.8272, 5.27587, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 0, 1, -9340.95, 285.349, 67.4902, 0.602206, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9948.05, -144.273, 24.7581, 3.55769, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9452.68, -1158.54, 53.8553, 3.81044, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9479.02, -1158.85, 51.0768, 3.14159, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9339.17, 287.135, 67.657, 4.1159, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9324.11, 271.733, 68.2347, 5.28562, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9945.37, -141.842, 24.8831, 1.8924, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9473.24, -1156.72, 51.5768, 2.16162, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9428.94, 135.5, 58.8337, 4.955, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9342.81, 275.456, 67.532, 5.64035, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9480.86, -1162.06, 50.7018, 2.70314, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9471.02, -1180.16, 49.3829, 2.6442, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9505.28, -1213.61, 47.6215, 1.50798, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9473.47, -1164.62, 50.7018, 5.96907, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9471.08, 51.9494, 57.1525, 5.27368, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9327, 268.849, 67.7347, 6.25572, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9453.5, -1160.8, 53.3553, 1.57385, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9331.25, 289.584, 68.8597, 1.59485, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, -9461.35, 49.1051, 56.645, 2.89376, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, 2092.12, 252.295, 58.5139, 2.05978, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, 2319.05, 381.756, 33.9347, 0.435014, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, 2148.24, 627.614, 34.7356, 5.31905, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, 2269.14, 1303.08, 33.1429, 6.27244, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 2, 2361.69, 1315.64, 33.4123, 0.953521, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -790.13, -605.027, 22.1652, 4.44376, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -548.025, -1473.82, 53.6909, 1.41287, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -506.071, -1459.12, 51.0499, 5.32325, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -814.948, -616.612, 13.8203, 1.96799, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10581.3, -1272.92, 36.0592, 1.37753, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10694.7, -1130.38, 25.5715, 3.55496, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10716.4, -1250.04, 29.5194, 2.82924, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10561.6, -1320.52, 47.1949, 2.26275, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10730.6, -1211.44, 27.6144, 1.63981, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10683.7, -1233.15, 28.7227, 5.27282, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10513.2, -1269.27, 41.0241, 3.36179, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -10672.2, -1153.13, 25.833, 1.41593, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -9256.64, -2011.83, 77.1152, 6.15256, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -9238.75, -2055.19, 77.099, 4.86356, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -908.8, -959.17, 30.4945, 0.763091, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -903.757, -999.386, 30.4715, 1.60168, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -479.589, 4.75845, 55.4283, 4.72252, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -463.237, 110.916, 57.4473, 3.3575, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -526.007, 18.1682, 49.3176, 3.12987, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -463.58, -86.7091, 54.5478, 6.03821, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -753.823, -573.231, 19.5524, 1.55322, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -605.529, -52.7843, 46.0306, 2.89662, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 0, 1, 1, 304, 1, -816.533, -537.25, 15.3231, 2.77414, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -3785.42, -4331.25, 9.86194, 4.3043, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, 8.78987, -3622.67, 27.3235, 1.52124, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -3.14563, -3637.42, 27.4868, 5.44621, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -2223.01, -3716.29, 91.8053, 3.83362, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -2011.36, -3635.41, 22.5931, 5.10824, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -1.60994, -3636.86, 27.4868, 1.27318, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -27.2613, -3621.9, 27.8321, 3.7023, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -2136.48, -3534.57, 91.7034, 0.968994, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -2219.84, -3730.83, 91.693, 4.70469, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, 7.62982, -3632.44, 27.3235, 4.67577, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -2039.09, -3685.45, 22.1343, 6.16645, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -22.831, -3664.09, 27.5595, 4.5351, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -2004.06, -3587.73, 21.8843, 4.83495, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -1989.99, -3628.78, 22.2682, 4.9761, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -1.51041, -3656.38, 27.4868, 4.58248, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -3731.39, -4462.01, 26.8537, 3.53623, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, 263.977, -2841.18, 91.9143, 4.52691, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, 228.286, -2947.62, 91.9202, 2.30487, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, 230.699, -2944.3, 92.1702, 1.64426, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, 217.693, -2860.77, 91.6704, 1.25729, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, 235.676, -2945.32, 92.437, 3.53267, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, -3771.47, -4413.15, 26.7372, 3.08781, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, -3808.49, -4518.95, 9.98722, 4.57519, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, -3804.7, -4403.79, 12.07, 2.09837, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, -3639.04, -4485.44, 13.2148, 0.299505, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, -3701.37, -4357.26, 11.4343, 3.50153, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, -3792.3, -4336.49, 10.643, 4.33137, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, -3728.67, -4462.4, 26.7384, 0.367217, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -3810.2, -4525.65, 9.96813, 0, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -3764.68, -4414.57, 26.991, 0.046932, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -3694.88, -4356.64, 11.5288, 2.0384, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -3806.33, -4405.18, 12.378, 5.00759, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 1, -3647.24, -4482.5, 11.7186, 1.50046, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, 262.828, -2841.56, 91.7893, 4.30664, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, 171.052, -2823.52, 93.1692, 2.35778, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 1, 1, 1, 304, 2, 152.962, -2819.93, 91.7917, 1.19508, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 530, 1, 1, 0, 1, -4683.33, -12405.8, 12.2686, 1.5708, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 530, 1, 1, 0, 1, -4642.27, -12421.9, 13.4961, 3.1455, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 530, 1, 1, 0, 1, -4665.44, -12439.4, 15.7795, 4.57833, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 530, 1, 1, 0, 1, -4689.74, -12445.5, 15.3294, 4.7439, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 530, 1, 1, 0, 1, -4682.96, -12452.2, 16.7968, 1.52949, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 530, 1, 1, 0, 1, -4711.46, -12416.4, 12.1009, 3.52269, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 530, 1, 1, 0, 1, -4708.91, -12442, 14.3466, 0.483503, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 530, 1, 1, 0, 1, -4718.48, -12461.5, 7.40281, 3.02716, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 530, 1, 1, 0, 1, -4700.8, -12432.1, 12.9736, 1.6725, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 530, 1, 1, 0, 1, -4712.89, -12451.6, 11.7216, 2.13308, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 530, 1, 1, 0, 1, -4708.07, -12456.4, 11.9521, 3.15698, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 530, 1, 1, 0, 1, -4714.08, -12375.3, 11.7246, 0.878926, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 571, 1, 1, 304, 1, 1418.9, -3297.99, 168.579, 3.83996, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 571, 1, 1, 304, 1, 1408.56, -3242.06, 161.623, 2.90372, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 571, 1, 1, 304, 1, 1477.26, -3248.89, 157.125, 5.7809, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 571, 1, 1, 304, 1, 1457.88, -3318.42, 168.882, 5.89082, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 571, 1, 1, 304, 1, 1452.43, -3323.68, 170.312, 4.78622, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 571, 1, 1, 304, 1, 1456.36, -3321.98, 168.924, 2.30383, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 571, 1, 1, 304, 1, 1438.16, -3296.85, 168.767, 3.24072, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 571, 1, 1, 304, 1, 1413.84, -3343.19, 168.695, 2.70396, 60, 0, 0, 1, 0, 0, 0, 0, 0), 
(620, 571, 1, 1, 304, 1, 1309.16, -3250.26, 174.235, 2.43291, 60, 0, 0, 1, 0, 0, 0, 0, 0); 

/* Quest: A Mangled Journal fixed */
-- https://www.warmane.com/bugtracker/report/1397
DELETE FROM `creature_loot_template` WHERE `item` = 11116;

/* Quest: The Cleansing Of Jintha'kalar fixed */
-- https://www.warmane.com/bugtracker/report/1695
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` IN (26942,26946,26948,26965);
UPDATE `creature_template` SET `faction_A` = 21, `faction_H` = 21, `mindmg` = '306.9', `maxdmg` = '448.8', `attackpower` = 174, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0 WHERE `entry` = 26942;
UPDATE `creature_template` SET `mindmg` = '623.2', `maxdmg` = '887.3', `attackpower` = 673, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0 WHERE `entry` = 26943;
UPDATE `creature_template` SET `faction_A` = 974, `faction_H` = 974, `mindmg` = '623.2', `maxdmg` = '887.3', `attackpower` = 673, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0 WHERE `entry` = 26946;
UPDATE `creature_template` SET `faction_A` = 1814, `faction_H` = 1814, `speed_run` = '1.28968', `mindmg` = '623.2', `maxdmg` = '887.3', `attackpower` = 673, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0 WHERE `entry` = 26948;
UPDATE `creature_template` SET `mindmg` = '623.2', `maxdmg` = '887.3', `attackpower` = 673, `unit_flags` = 32768, `minrangedmg` = 0, `maxrangedmg` = 0, `rangedattackpower` = 0 WHERE `entry` = 26965;
DELETE FROM `creature` WHERE `id` = 26943;
INSERT INTO `creature` (`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(26943, 571, 1, 1, 0, 0, 4795.55, -1166.66, 170.544, 4.68933, 120, 5, 0, 10282, 0, 1, 0, 0, 0),
(26943, 571, 1, 1, 0, 0, 4519.6, -1377.45, 156.684, 6.27583, 120, 5, 0, 10282, 0, 1, 0, 0, 0),
(26943, 571, 1, 1, 0, 0, 4843.07, -1252.74, 168.051, 3.57407, 120, 5, 0, 10282, 0, 1, 0, 0, 0);