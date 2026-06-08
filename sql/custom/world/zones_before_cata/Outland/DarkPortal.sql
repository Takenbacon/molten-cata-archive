/*---------------------------------------------------------------------------------------------------------------*/
/*                                                  DARK PORTAL                                                  */
/*---------------------------------------------------------------------------------------------------------------*/

-- Entrance NPCs setted Not Attackable, Pacified and fixed the factions
UPDATE `creature_template` SET `unit_flags` = 163842 WHERE `entry` IN (16580, 16582, 16831, 16864, 19229, 19253);
UPDATE `creature_template` SET `faction` = 1758 WHERE `entry` IN (16580, 16582, 19253);
UPDATE `creature_template` SET `faction` = 1755 WHERE `entry` IN (16831, 16864, 19229);
-- HP Fixes
UPDATE `creature_template` SET `HealthModifier` = 35 WHERE `entry` IN (18948,18949,18950,18965,18970,18971,18972,18986);
UPDATE `creature_template` SET `HealthModifier` = 45 WHERE `entry` IN (18966,18969);

-- Alliance Fight Stuff


/*---------------------------------------------------------------------------------------------------------------*/
-- Darnassian Archer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id`=18965;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+1, 18965, 530, 3483, 3539, 1, 65535, 0, 1, -269.663, 1086.26, 46.2537, 1.5708, 1, 0, 0, 12652, 0, 0, 0, 0, 0, 0),
(@GUID+2, 18965, 530, 3483, 3539, 1, 65535, 0, 1, -269.932, 1083.31, 48.2155, 1.5708, 1, 0, 0, 12652, 0, 0, 0, 0, 0, 0),
(@GUID+3, 18965, 530, 3483, 3539, 1, 65535, 0, 1, -260.593, 1083.48, 48.1924, 1.5708, 1, 0, 0, 12652, 0, 0, 0, 0, 0, 0),
(@GUID+4, 18965, 530, 3483, 3539, 1, 65535, 0, 1, -265.322, 1083.37, 48.2152, 1.4859, 1, 0, 0, 12652, 0, 0, 0, 0, 0, 0),
(@GUID+5, 18965, 530, 3483, 3539, 1, 65535, 0, 1, -265.187, 1086.36, 46.2301, 1.5708, 1, 0, 0, 12652, 0, 0, 0, 0, 0, 0),
(@GUID+6, 18965, 530, 3483, 3539, 1, 65535, 0, 1, -260.781, 1086.28, 46.3278, 1.6315, 1, 0, 0, 12652, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `speed_walk` = 0.0001, `speed_run` = 0.0001, `unit_flags` = 33024, `AIName` = 'SmartAI' WHERE `entry` = 18965;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=18965 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18965, 0, 0, 1, 0, 0, 100, 1, 1, 1, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Darnassian Archer - Disable Melee Attacks"),
(18965, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Darnassian Archer - Disable Movements on Aggro"),
(18965, 0, 2, 0, 0, 0, 100, 0, 1700, 2000, 0, 0, 11, 22411, 68, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Darnassian Archer - Cast Shoot");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 18965;
INSERT INTO `creature_equip_template` VALUES 
(18965, 1, 0, 0, 14105, 18019);

DELETE FROM `creature_template_bytes` WHERE `entry` = 18965;
INSERT INTO `creature_template_bytes` VALUES 
(18965, 1, 2);

DELETE FROM `creature_template_emote` WHERE `entry` = 18965;
INSERT INTO `creature_template_emote` VALUES 
(18965, 48);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Stormwind Mage
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id`=18949;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+1, 18949, 530, 3483, 3539, 1, 65535, 0, 1, -272.632, 1075.01, 54.3557, 1.5708, 5, 0, 0, 9466, 70310, 0, 0, 0, 0, 0),
(@GUID+2, 18949, 530, 3483, 3539, 1, 65535, 0, 1, -275.911, 1083.75, 54.3343, 1.5708, 5, 0, 0, 9466, 70310, 0, 0, 0, 0, 0),
(@GUID+3, 18949, 530, 3483, 3539, 1, 65535, 0, 1, -269.442, 1072.06, 54.3074, 1.5684, 5, 0, 0, 9466, 70310, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `speed_walk` = 0.0001, `speed_run` = 0.0001, `unit_flags` = 33024, `AIName` = 'SmartAI' WHERE `entry` = 18949;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=18949 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18949, 0, 0, 1, 0, 0, 100, 1, 1, 1, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Stormwind Mage - Disable Melee Attacks"),
(18949, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Stormwind Mage - Disable Movements on Aggro"),
(18949, 0, 2, 0, 0, 0, 100, 0, 4000, 10000, 8000, 15000, 11, 33624, 68, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Stormwind Mage - Cast Blizzard"),
(18949, 0, 3, 0, 0, 0, 100, 0, 1000, 10000, 2000, 10000, 11, 33417, 68, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Stormwind Mage - Cast Fireball"),
(18949, 0, 4, 0, 0, 0, 100, 0, 3000, 10000, 4000, 15000, 11, 22272, 68, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Stormwind Mage - Cast Arcane Missiles");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Stormwind Soldier
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id`=18948;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+1, 18948, 530, 3483, 3539, 1, 65535, 0, 1, -268.158, 1093.13, 41.7708, 1.55023, 5, 0, 0, 12652, 0, 0, 0, 0, 0, 0),
(@GUID+2, 18948, 530, 3483, 3539, 1, 65535, 0, 1, -264.063, 1093.28, 41.6668, 1.57812, 5, 0, 0, 12652, 0, 0, 0, 0, 0, 0),
(@GUID+3, 18948, 530, 3483, 3539, 1, 65535, 0, 1, -321.577, 1009.27, 54.2265, 1.18111, 5, 0, 0, 12652, 0, 0, 0, 0, 0, 0),
(@GUID+4, 18948, 530, 3483, 3539, 1, 65535, 0, 1, -259.165, 1093.24, 41.7244, 1.57419, 5, 0, 0, 12652, 0, 0, 0, 0, 0, 0),
(@GUID+5, 18948, 530, 3483, 3539, 1, 65535, 0, 1, -259.345, 1097.81, 41.6668, 1.58363, 5, 0, 0, 13084, 0, 0, 0, 0, 0, 0),
(@GUID+6, 18948, 530, 3483, 3539, 1, 65535, 0, 1, -268.301, 1097.98, 41.7479, 1.59541, 5, 0, 0, 13084, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `unit_flags` = 33024, `AIName` = 'SmartAI' WHERE `entry` = 18948;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=18948 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18948, 0, 0, 0, 0, 0, 100, 0, 1000, 10000, 2000, 10000, 11, 33626, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Stormwind Soldier - Cast Strike");

DELETE FROM `creature_template_emote` WHERE `entry` = 18948;
INSERT INTO `creature_template_emote` VALUES 
(18948, 333);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Ironforge Paladin
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id`=18986;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+1, 18986, 530, 3483, 3539, 1, 65535, 0, 1, -271.569, 1097.89, 41.9007, 1.59934, 5, 0, 0, 12650, 29330, 0, 0, 0, 0, 0),
(@GUID+2, 18986, 530, 3483, 3539, 1, 65535, 0, 1, -254.586, 1098.19, 41.6669, 1.56751, 5, 0, 0, 13083, 29910, 0, 0, 0, 0, 0),
(@GUID+3, 18986, 530, 3483, 3539, 1, 65535, 0, 1, -254.702, 1092.92, 41.979, 1.56871, 5, 0, 0, 13083, 29910, 0, 0, 0, 0, 0),
(@GUID+4, 18986, 530, 3483, 3539, 1, 65535, 0, 1, -271.418, 1093.17, 41.9991, 1.58243, 5, 0, 0, 13083, 29910, 0, 0, 0, 0, 0),
(@GUID+5, 18986, 530, 3483, 3539, 1, 65535, 0, 1, -314.189, 1020.64, 54.2497, 0.146198, 5, 5, 0, 12650, 29330, 1, 0, 0, 0, 0),
(@GUID+6, 18986, 530, 3483, 3539, 1, 65535, 0, 1, -319.582, 1014.12, 54.2262, 1.18111, 5, 5, 0, 12650, 29330, 1, 0, 0, 0, 0);

UPDATE `creature_template` SET `unit_flags` = 33024, `AIName` = 'SmartAI' WHERE `entry` = 18986;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=18986 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18986, 0, 0, 0, 0, 0, 100, 0, 1000, 2000, 2000, 4000, 11, 33632, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Ironforge Paladin - Cast Exorcism"),
(18986, 0, 1, 0, 2, 0, 100, 0, 0, 80, 40000, 60000, 11, 13903, 0, 0, 0, 0, 0, 26, 20, 0, 0, 0, 0, 0, 0, "Ironforge Paladin - Cast Seal of Sacrifice"),
(18986, 0, 2, 0, 0, 0, 100, 0, 15000, 15000, 15000, 15000, 11, 13005, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Ironforge Paladin - Cast Hammer of Justice");

DELETE FROM `creature_template_emote` WHERE `entry` = 18986;
INSERT INTO `creature_template_emote` VALUES 
(18986, 333);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Justinius the Harbinger
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id`=18966;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+1, 18966, 530, 3483, 3539, 1, 65535, 0, 1, -263.966, 1098.16, 41.6713, 1.59577, 5, 0, 0, 111780, 47325, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `unit_flags` = 33024, `AIName` = 'SmartAI' WHERE `entry` = 18966;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=18966 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18966, 0, 0, 0, 0, 0, 100, 0, 1000, 10000, 2000, 10000, 11, 33554, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Justinius the Harbinger - Cast Judgment of Command"),
(18966, 0, 1, 0, 2, 0, 100, 0, 0, 30, 12000, 15000, 11, 33581, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Justinius the Harbinger - Cast Divine Shield");

DELETE FROM `creature_template_emote` WHERE `entry` = 18966;
INSERT INTO `creature_template_emote` VALUES 
(18966, 333);
/*---------------------------------------------------------------------------------------------------------------*/


-- Horde Fight Stuff


/*---------------------------------------------------------------------------------------------------------------*/
-- Darkspear Axe Thrower
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id`=18970;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+1, 18970, 530, 0, 0, 1, 65535, 0, 1, -239.342, 1084.89, 47.4693, 1.54412, 5, 0, 0, 13084, 0, 0, 0, 0, 0, 0),
(@GUID+2, 18970, 530, 0, 0, 1, 65535, 0, 1, -232.039, 1085.18, 47.3552, 1.56376, 5, 0, 0, 13084, 0, 0, 0, 0, 0, 0),
(@GUID+3, 18970, 530, 0, 0, 1, 65535, 0, 1, -235.416, 1084.97, 47.4569, 1.66193, 5, 0, 0, 13084, 0, 0, 0, 0, 0, 0),
(@GUID+4, 18970, 530, 0, 0, 1, 65535, 0, 1, -239.397, 1087.51, 45.7283, 1.59251, 5, 0, 0, 13084, 0, 0, 0, 0, 0, 0),
(@GUID+5, 18970, 530, 0, 0, 1, 65535, 0, 1, -235.653, 1087.59, 45.7129, 1.59251, 5, 0, 0, 13084, 0, 0, 0, 0, 0, 0),
(@GUID+6, 18970, 530, 0, 0, 1, 65535, 0, 1, -232.161, 1087.67, 45.6989, 1.59251, 5, 0, 0, 13084, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `speed_walk` = 0.0001, `speed_run` = 0.0001, `unit_flags` = 33024, `AIName` = 'SmartAI' WHERE `entry` = 18970;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=18970 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18970, 0, 0, 1, 0, 0, 100, 1, 1, 1, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Darkspear Axe Thrower - Disable Melee Attacks"),
(18970, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Darkspear Axe Thrower - Disable Movements on Aggro"),
(18970, 0, 2, 0, 0, 0, 100, 0, 200, 500, 0, 0, 11, 38561, 68, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Darkspear Axe Thrower - Cast Throw");

DELETE FROM `creature_template_bytes` WHERE `entry` = 18970;
INSERT INTO `creature_template_bytes` VALUES 
(18970, 1, 2);

DELETE FROM `creature_template_emote` WHERE `entry` = 18970;
INSERT INTO `creature_template_emote` VALUES 
(18970, 48);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Undercity Mage
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id`=18971;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+1, 18971, 530, 3483, 3539, 1, 65535, 0, 1, -230.335, 1071.95, 54.3076, 1.63216, 5, 0, 0, 9466, 70310, 0, 0, 0, 0, 0),
(@GUID+2, 18971, 530, 3483, 3539, 1, 65535, 0, 1, -225.987, 1083.23, 54.3374, 2.71726, 5, 0, 0, 9160, 68820, 0, 0, 0, 0, 0),
(@GUID+3, 18971, 530, 3483, 3539, 1, 65535, 0, 1, -228.478, 1074.47, 54.3336, 2.51033, 5, 0, 0, 9160, 68820, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `speed_walk` = 0.0001, `speed_run` = 0.0001, `unit_flags` = 33024, `AIName` = 'SmartAI' WHERE `entry` = 18971;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=18971 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18971, 0, 0, 1, 0, 0, 100, 1, 1, 1, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Undercity Mage - Disable Melee Attacks"),
(18971, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Undercity Mage - Disable Movements on Aggro"),
(18971, 0, 2, 0, 0, 0, 100, 0, 1000, 10000, 8000, 15000, 11, 33624, 68, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Undercity Mage - Cast Blizzard"),
(18971, 0, 3, 0, 0, 0, 100, 0, 1000, 2000, 2000, 10000, 11, 33463, 68, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Undercity Mage - Cast Icebolt"),
(18971, 0, 4, 0, 0, 0, 100, 0, 1000, 10000, 4000, 15000, 11, 22272, 68, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Undercity Mage - Cast Arcane Missiles");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Orgrimmar Grunt
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id`=18950;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+1, 18950, 530, 3483, 3539, 1, 65535, 0, 1, -237.952, 1093.38, 41.8481, 1.60698, 5, 0, 0, 12652, 0, 0, 0, 0, 0, 0),
(@GUID+2, 18950, 530, 3483, 3539, 1, 65535, 0, 1, -242.255, 1093.22, 41.9073, 1.60698, 5, 0, 0, 13084, 0, 0, 0, 0, 0, 0),
(@GUID+3, 18950, 530, 3483, 3539, 1, 65535, 0, 1, -242.426, 1097.94, 41.6667, 1.60698, 5, 0, 0, 13084, 0, 0, 0, 0, 0, 0),
(@GUID+4, 18950, 530, 3483, 3539, 1, 65535, 0, 1, -180.343, 1018.59, 54.2253, 2.42443, 5, 5, 0, 12652, 0, 1, 0, 0, 0, 0),
(@GUID+5, 18950, 530, 3483, 3539, 1, 65535, 0, 1, -233.721, 1097.87, 41.6667, 1.57556, 5, 0, 0, 12652, 0, 0, 0, 0, 0, 0),
(@GUID+6, 18950, 530, 3483, 3539, 1, 65535, 0, 1, -233.699, 1093.32, 41.9298, 1.57556, 5, 0, 0, 13084, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `unit_flags` = 33024, `AIName` = 'SmartAI' WHERE `entry` = 18950;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=18950 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18950, 0, 0, 0, 0, 0, 100, 0, 1000, 10000, 2000, 10000, 11, 33626, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Orgrimmar Grunt - Cast Strike");

DELETE FROM `creature_template_emote` WHERE `entry` = 18950;
INSERT INTO `creature_template_emote` VALUES 
(18950, 333);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Orgrimmar Shaman
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id`=18972;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+1, 18972, 530, 3483, 3539, 1, 65535, 0, 1, -230.401, 1093.51, 41.8369, 1.58341, 5, 0, 0, 7590, 29330, 0, 0, 0, 0, 0),
(@GUID+2, 18972, 530, 3483, 3539, 1, 65535, 0, 1, -230.453, 1097.72, 41.6669, 1.58341, 5, 0, 0, 7850, 29910, 0, 0, 0, 0, 0),
(@GUID+3, 18972, 530, 3483, 3539, 1, 65535, 0, 1, -246.851, 1093.23, 41.8576, 1.65802, 5, 0, 0, 7590, 29330, 0, 0, 0, 0, 0),
(@GUID+4, 18972, 530, 3483, 3539, 1, 65535, 0, 1, -246.934, 1098.33, 41.6667, 1.58734, 5, 0, 0, 7590, 29330, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `unit_flags` = 33024, `AIName` = 'SmartAI' WHERE `entry` = 18972;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=18972 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18972, 0, 0, 0, 0, 0, 100, 0, 1000, 10000, 3000, 10000, 11, 15616, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Orgrimmar Shaman - Cast Flame Shock");

DELETE FROM `creature_template_emote` WHERE `entry` = 18972;
INSERT INTO `creature_template_emote` VALUES 
(18972, 333);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Melgromm Highmountain
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id`=18969;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+1, 18969, 530, 3483, 3539, 1, 65535, 0, 1, -237.973, 1098.08, 41.6667, 1.60303, 5, 0, 0, 111780, 47325, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `unit_flags` = 33024, `AIName` = 'SmartAI' WHERE `entry` = 18969;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=18969 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18969, 0, 0, 0, 0, 0, 100, 0, 1000, 10000, 4000, 12000, 11, 22885, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Melgromm Highmountain - Cast Earth Shock"),
(18969, 0, 1, 0, 0, 0, 100, 0, 1000, 2000, 7000, 11000, 11, 33643, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Melgromm Highmountain - Cast Chain Lightning"),
(18969, 0, 2, 0, 14, 0, 100, 0, 1500, 40, 5000, 11000, 11, 33642, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Melgromm Highmountain - Cast Chain Heal"),
(18969, 0, 3, 0, 6, 0, 100, 0, 0, 0, 0, 0, 11, 32343, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Melgromm Highmountain - Cast Revive Self");

DELETE FROM `creature_template_emote` WHERE `entry` = 18969;
INSERT INTO `creature_template_emote` VALUES 
(18969, 333);
/*---------------------------------------------------------------------------------------------------------------*/


-- Demons

/*---------------------------------------------------------------------------------------------------------------*/
-- Infernal Target (Hyjal) & Infernal Relay (Hellfire)
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);

DELETE FROM `creature` WHERE `id` IN (19215,21075);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+1, 19215, 530, 0, 0, 1, 1, 0, 0, -246.93, 1171.71, 61.7604, 4.74637, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0),
(@GUID+2, 21075, 530, 0, 0, 1, 1, 0, 0, -249.968, 1083.82, 48.0721, 1.57809, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0),
(@GUID+3, 21075, 530, 0, 0, 1, 1, 0, 0, -249.968, 1083.82, 48.0721, 1.57809, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `modelid1` = 15880, `modelid2` = 0, `unit_flags` = 33719040, `AIName` = 'SmartAI', `InhabitType` = 4, `flags_extra` = 2 WHERE `entry` IN (19215,21075);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (19215,21075) AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(19215, 0, 0, 0, 60, 0, 100, 0, 120000, 120000, 120000, 120000, 11, 33814, 0, 0, 0, 0, 0, 19, 21075, 100, 0, 0, 0, 0, 0, "Infernal Relay (Hellfire) - Summon Infernals"),
(21075, 0, 0, 0, 8, 0, 100, 0, 33814, 0, 1000, 1000, 12, 18946, 1, 120000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Infernal Target (Hyjal) - Summon Infernal on Spell Hit");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Pit Commander
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id`=18945;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+1, 18945, 530, 3483, 3539, 1, 65535, 0, 1, -246.692, 1175.22, 41.75, 4.71011, 1, 0, 0, 236000, 330900, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `speed_walk` = 1, `speed_run` = 1.1, `DamageModifier` = 0.5, `flags_extra` = 64, `unit_flags` = 33280, `AIName` = 'SmartAI' WHERE `entry` = 18945;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=18945 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18945, 0, 0, 0, 0, 0, 100, 0, 7000, 9000, 9000, 11000, 11, 16044, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Pit Commander - Cast Cleave"),
(18945, 0, 1, 0, 0, 0, 100, 0, 12000, 15000, 15000, 20000, 11, 33627, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Pit Commander - Cast Rain of Fire");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Infernal Siegebreaker
DELETE FROM `creature` WHERE `id`=18946;

UPDATE `creature_template` SET `DamageModifier` = 0.5, `unit_flags` = 32768, `flags_extra` = 64, `AIName` = 'SmartAI' WHERE `entry` = 18946;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=18946 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18946, 0, 0, 0, 23, 0, 100, 0, 39007, 0, 1000, 1000, 11, 39007, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Infernal Siegebreaker - Cast Fel Immolation"),
(18946, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 41, 8000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Infernal Siegebreaker - Despawn");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Wrath Master & Fel Soldier
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `waypoint_data` WHERE `id` IN (SELECT guid FROM creature WHERE map = 530 AND id IN (18944,19005));
DELETE FROM `creature_path` WHERE `guid` IN (SELECT guid FROM creature WHERE map = 530 AND id IN (18944,19005));
DELETE FROM creature_formations WHERE memberGUID IN (SELECT guid FROM creature WHERE map = 530 AND id IN (18944,19005));
DELETE FROM `creature` WHERE `id` IN (18944,19005);

INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`VerifiedBuild`) VALUES
(@GUID+3,19005, 530, 0, 0, 1, 1, 0, 1, -237.898, 1243.62, 29.3705, 4.57588, 1, 0, 0, 143620, 0, 2, 0, 0, 0, 0), 
(@GUID+14,18944, 530, 0, 0, 1, 1, 0, 1, -244.368, 1251.31, 28.0031, 4.62956, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+15,18944, 530, 0, 0, 1, 1, 0, 1, -228.992, 1250.72, 28.6161, 4.64526, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+16,18944, 530, 0, 0, 1, 1, 0, 1, -222.695, 1257.11, 28.2112, 4.64526, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+17,18944, 530, 0, 0, 1, 1, 0, 1, -250.477, 1257.14, 26.9912, 4.72223, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+26,18944, 530, 0, 0, 1, 1, 0, 1, -223.814, 1277.49, 24.5026, 4.73558, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+27,18944, 530, 0, 0, 1, 1, 0, 1, -230.331, 1277.01, 24.0871, 4.73558, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+28,18944, 530, 0, 0, 1, 1, 0, 1, -239.658, 1276.78, 23.6666, 4.73558, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+29,18944, 530, 0, 0, 1, 1, 0, 1, -247.006, 1276.61, 23.5993, 4.73558, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 

(@GUID+2,19005, 530, 0, 0, 1, 1, 0, 1, -250.821, 1350.66, 11.8964, 4.74786, 1, 0, 0, 143620, 0, 2, 0, 0, 0, 0), 
(@GUID+25,18944, 530, 0, 0, 1, 1, 0, 1, -237.978, 1371.49, 10.7154, 4.82906, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+30,18944, 530, 0, 0, 1, 1, 0, 1, -236.901, 1358.86, 11.0217, 4.76308, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+31,18944, 530, 0, 0, 1, 1, 0, 1, -243.864, 1358.51, 11.1293, 4.76308, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+32,18944, 530, 0, 0, 1, 1, 0, 1, -250.869, 1358.15, 11.2639, 4.76308, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+33,18944, 530, 0, 0, 1, 1, 0, 1, -259.959, 1357.69, 11.2621, 4.76308, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+34,18944, 530, 0, 0, 1, 1, 0, 1, -261.616, 1368.72, 10.6774, 4.82906, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+35,18944, 530, 0, 0, 1, 1, 0, 1, -251.828, 1369.87, 10.7971, 4.82906, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+36,18944, 530, 0, 0, 1, 1, 0, 1, -244.903, 1370.68, 10.7537, 4.82906, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 

(@GUID+4,19005, 530, 0, 0, 1, 1, 0, 1, -241.361, 1451.67, 14.6025, 4.53217, 1, 0, 0, 143620, 0, 2, 0, 0, 0, 0), 
(@GUID+5,18944, 530, 0, 0, 1, 1, 0, 1, -246.845, 1480.61, 18.0868, 4.59579, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+18,18944, 530, 0, 0, 1, 1, 0, 1, -239.251, 1479.72, 17.6228, 4.59579, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+19,18944, 530, 0, 0, 1, 1, 0, 1, -232.284, 1478.91, 17.6277, 4.59579, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+20,18944, 530, 0, 0, 1, 1, 0, 1, -226.694, 1478.25, 17.8087, 4.59579, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+21,18944, 530, 0, 0, 1, 1, 0, 1, -228.678, 1463.34, 16.1645, 4.75366, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+22,18944, 530, 0, 0, 1, 1, 0, 1, -235.026, 1456.74, 15.1012, 4.62092, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+23,18944, 530, 0, 0, 1, 1, 0, 1, -251.098, 1465.45, 16.5841, 4.62092, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+24,18944, 530, 0, 0, 1, 1, 0, 1, -246.773, 1457.73, 15.3511, 4.60443, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 

(@GUID+1,19005, 530, 0, 0, 1, 1, 0, 1, -199.726, 1622.01, 36.8281, 4.41801, 1, 0, 0, 143620, 0, 2, 0, 0, 0, 0), 
(@GUID+6,18944, 530, 0, 0, 1, 1, 0, 1, -183.301, 1626.71, 38.0378, 4.52039, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+7,18944, 530, 0, 0, 1, 1, 0, 1, -191.601, 1628.41, 38.1328, 4.46699, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+8,18944, 530, 0, 0, 1, 1, 0, 1, -203.109, 1631.73, 38.5794, 4.67747, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+9,18944, 530, 0, 0, 1, 1, 0, 1, -213.563, 1632.66, 38.8977, 4.62406, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+10,18944, 530, 0, 0, 1, 1, 0, 1, -212.517, 1644.46, 41.1474, 4.62406, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+11,18944, 530, 0, 0, 1, 1, 0, 1, -201.389, 1643.48, 40.7903, 4.62406, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+12,18944, 530, 0, 0, 1, 1, 0, 1, -190.972, 1642.56, 40.4639, 4.62406, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0), 
(@GUID+13,18944, 530, 0, 0, 1, 1, 0, 1, -182.604, 1641.82, 40.2444, 4.62406, 1, 0, 0, 90818, 0, 0, 0, 0, 0, 0);

INSERT INTO creature_formations (leaderGUID, memberGUID, dist, angle, groupAI) VALUES
(@GUID+1, @GUID+6, 4, 60, 2),
(@GUID+1, @GUID+7, 8, 60, 2),
(@GUID+1, @GUID+8, 14, 60, 2),
(@GUID+1, @GUID+9, 18, 60, 2),
(@GUID+1, @GUID+10, 4, 300, 2),
(@GUID+1, @GUID+11, 8, 300, 2),
(@GUID+1, @GUID+12, 14, 300, 2),
(@GUID+1, @GUID+13, 18, 300, 2),
(@GUID+1, @GUID+1, 0, 0, 2),
(@GUID+2, @GUID+25, 4, 60, 2),
(@GUID+2, @GUID+30, 8, 60, 2),
(@GUID+2, @GUID+31, 14, 60, 2),
(@GUID+2, @GUID+32, 18, 60, 2),
(@GUID+2, @GUID+33, 4, 300, 2),
(@GUID+2, @GUID+34, 8, 300, 2),
(@GUID+2, @GUID+35, 14, 300, 2),
(@GUID+2, @GUID+36, 18, 300, 2),
(@GUID+2, @GUID+2, 0, 0, 2),
(@GUID+3, @GUID+14, 4, 60, 2),
(@GUID+3, @GUID+15, 8, 60, 2),
(@GUID+3, @GUID+16, 14, 60, 2),
(@GUID+3, @GUID+17, 18, 60, 2),
(@GUID+3, @GUID+26, 4, 300, 2),
(@GUID+3, @GUID+27, 8, 300, 2),
(@GUID+3, @GUID+28, 14, 300, 2),
(@GUID+3, @GUID+29, 18, 300, 2),
(@GUID+3, @GUID+3, 0, 0, 2),
(@GUID+4, @GUID+5, 4, 60, 2),
(@GUID+4, @GUID+18, 8, 60, 2),
(@GUID+4, @GUID+19, 14, 60, 2),
(@GUID+4, @GUID+20, 18, 60, 2),
(@GUID+4, @GUID+21, 4, 300, 2),
(@GUID+4, @GUID+22, 8, 300, 2),
(@GUID+4, @GUID+23, 14, 300, 2),
(@GUID+4, @GUID+24, 18, 300, 2),
(@GUID+4, @GUID+4, 0, 0, 2);

INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, move_type, delay) VALUES
(@GUID+1, 1, -199.21, 1622.02, 36.8379, 0, 0),
(@GUID+1, 2, -206.014, 1595.58, 31.8759, 0, 10),
(@GUID+1, 3, -216.155, 1563.57, 27.5425, 0, 0),
(@GUID+1, 4, -224.324, 1533.9, 24.4338, 0, 0),
(@GUID+1, 5, -234.648, 1494.67, 19.8286, 0, 0),
(@GUID+1, 6, -240.384, 1455.19, 14.8411, 0, 0),
(@GUID+1, 7, -248.448, 1432.31, 13.9919, 0, 0),
(@GUID+1, 8, -250.175, 1422.64, 13.3126, 0, 0),
(@GUID+1, 9, -251.894, 1413, 12.5577, 0, 0),
(@GUID+1, 10, -252.607, 1403.21, 11.9146, 0, 0),
(@GUID+1, 11, -252.023, 1392.03, 11.3683, 0, 0),
(@GUID+1, 12, -251.686, 1372.46, 10.7803, 0, 0),
(@GUID+1, 13, -251.032, 1362.7, 11.009, 0, 0),
(@GUID+1, 14, -250.378, 1352.93, 11.6787, 0, 0),
(@GUID+1, 15, -249.563, 1346.69, 12.3176, 0, 0),
(@GUID+1, 16, -248.205, 1336.27, 13.6759, 0, 0),
(@GUID+1, 17, -247.974, 1326.71, 15.0942, 0, 0),
(@GUID+1, 18, -246.121, 1310.05, 17.9137, 0, 0),
(@GUID+1, 19, -242.679, 1293.61, 20.5955, 0, 0),
(@GUID+1, 20, -240.517, 1281.23, 22.83, 0, 0),
(@GUID+1, 21, -238.932, 1273.74, 24.2414, 0, 0),
(@GUID+1, 22, -237.443, 1262.67, 26.2176, 0, 0),
(@GUID+1, 23, -237.34, 1246.6, 28.8843, 0, 0),
(@GUID+1, 24, -238.086, 1235.41, 30.7297, 0, 0),
(@GUID+1, 25, -241.002, 1225.83, 32.6718, 0, 0),
(@GUID+1, 26, -243.074, 1218.43, 34.4215, 0, 0),
(@GUID+1, 27, -245.29, 1210.33, 37.6014, 0, 0),
(@GUID+1, 28, -246.463, 1204.83, 40.1064, 0, 0),
(@GUID+1, 29, -246.5, 1199.96, 41.8876, 0, 0),
(@GUID+1, 30, -246.579, 1192.98, 42.9436, 0, 0),
(@GUID+1, 31, -246.66, 1186.01, 42.4723, 0, 0),
(@GUID+1, 32, -246.923, 1177.62, 41.6983, 0, 0),
(@GUID+1, 33, -246.952, 1166.95, 41.5334, 0, 0),
(@GUID+1, 34, -247.174, 1155.57, 41.6356, 0, 0),
(@GUID+1, 35, -249.414, 1145.5, 41.4741, 0, 0),
(@GUID+1, 36, -249.587, 1139.96, 41.4972, 0, 7000),
(@GUID+1, 37, -251.3, 1092.31, 42.4221, 1, 0),
(@GUID+2, 1, -250.389, 1350.91, 11.872, 0, 0), 
(@GUID+2, 2, -249.759, 1342.53, 12.8241, 0, 100), 
(@GUID+2, 3, -248.975, 1332.1, 14.2599, 0, 0), 
(@GUID+2, 4, -247.734, 1321.68, 15.922, 0, 0), 
(@GUID+2, 5, -246.746, 1314.05, 17.2461, 0, 0), 
(@GUID+2, 6, -244.329, 1301.01, 19.3683, 0, 0), 
(@GUID+2, 7, -242.445, 1291.36, 20.9733, 0, 0), 
(@GUID+2, 8, -239.945, 1278.28, 23.3869, 0, 0), 
(@GUID+2, 9, -238.876, 1273.53, 24.2815, 0, 0), 
(@GUID+2, 10, -237.749, 1263.14, 26.1294, 0, 0), 
(@GUID+2, 11, -237.643, 1249.18, 28.4438, 0, 0), 
(@GUID+2, 12, -239.24, 1232.5, 31.2551, 0, 0), 
(@GUID+2, 13, -240.576, 1224.94, 32.8467, 0, 0), 
(@GUID+2, 14, -241.526, 1218.14, 34.416, 0, 0), 
(@GUID+2, 15, -242.427, 1212.62, 36.2513, 0, 0), 
(@GUID+2, 16, -244.02, 1208.03, 38.6436, 0, 0), 
(@GUID+2, 17, -245.553, 1203.41, 40.733, 0, 0), 
(@GUID+2, 18, -246.171, 1199.25, 42.093, 0, 0), 
(@GUID+2, 19, -246.017, 1188.04, 42.7079, 0, 0), 
(@GUID+2, 20, -247.865, 1175.58, 41.6438, 0, 0), 
(@GUID+2, 21, -246.341, 1166.64, 41.5311, 0, 0), 
(@GUID+2, 22, -246.766, 1156.36, 41.63, 0, 0), 
(@GUID+2, 23, -246.993, 1142.36, 41.639, 0, 7000), 
(@GUID+2, 24, -249.512, 1092.77, 42.1372, 1, 0), 
(@GUID+3, 1, -237.921, 1243.51, 29.39, 0, 0), 
(@GUID+3, 2, -239.986, 1228.95, 31.9739, 0, 100), 
(@GUID+3, 3, -240.941, 1222, 33.4727, 0, 0), 
(@GUID+3, 4, -241.596, 1216.46, 34.8466, 0, 0), 
(@GUID+3, 5, -242.842, 1211.3, 36.9481, 0, 0), 
(@GUID+3, 6, -244.478, 1206.35, 39.4638, 0, 0), 
(@GUID+3, 7, -245.416, 1202.25, 41.1356, 0, 0), 
(@GUID+3, 8, -245.991, 1195.26, 42.8245, 0, 0), 
(@GUID+3, 9, -246.302, 1186.91, 42.5879, 0, 0), 
(@GUID+3, 10, -246.463, 1172.21, 41.5659, 0, 0), 
(@GUID+3, 11, -246.581, 1161.84, 41.5789, 0, 0), 
(@GUID+3, 12, -246.787, 1148.95, 41.6549, 0, 0), 
(@GUID+3, 13, -247.09, 1140.67, 41.5336, 0, 7000), 
(@GUID+3, 14, -249.189, 1097.32, 41.6669, 1, 0),
(@GUID+4, 1, -241.387, 1451.54, 14.5958, 0, 0),
(@GUID+4, 2, -244.463, 1445.2, 14.4197, 0, 100),
(@GUID+4, 3, -245.668, 1440.44, 14.2904, 0, 0),
(@GUID+4, 4, -248.168, 1431.72, 13.9337, 0, 0),
(@GUID+4, 5, -249.763, 1423.51, 13.3802, 0, 0),
(@GUID+4, 6, -250.53, 1417.98, 12.9619, 0, 0),
(@GUID+4, 7, -250.805, 1411.69, 12.5054, 0, 0),
(@GUID+4, 8, -251.138, 1403.29, 11.9721, 0, 0),
(@GUID+4, 9, -251.306, 1392.12, 11.3918, 0, 0),
(@GUID+4, 10, -251.434, 1381.62, 10.9514, 0, 0),
(@GUID+4, 11, -251.229, 1362.01, 11.0443, 0, 0),
(@GUID+4, 12, -249.878, 1350.16, 11.9412, 0, 0),
(@GUID+4, 13, -248.983, 1336.92, 13.5766, 0, 0),
(@GUID+4, 14, -248.682, 1326.44, 15.1124, 0, 0),
(@GUID+4, 15, -247.598, 1315.28, 17.0261, 0, 0),
(@GUID+4, 16, -246.051, 1307.02, 18.396, 0, 0),
(@GUID+4, 17, -244.254, 1298.81, 19.7158, 0, 0),
(@GUID+4, 18, -242.916, 1291.93, 20.8688, 0, 0),
(@GUID+4, 19, -241.154, 1280.85, 22.8785, 0, 0),
(@GUID+4, 20, -239.67, 1271.14, 24.693, 0, 0),
(@GUID+4, 21, -237.515, 1260.86, 26.5156, 0, 0),
(@GUID+4, 22, -237.93, 1249.68, 28.3547, 0, 0),
(@GUID+4, 23, -238.972, 1237.13, 30.4413, 0, 0),
(@GUID+4, 24, -240.354, 1225.32, 32.7604, 0, 0),
(@GUID+4, 25, -242.513, 1212.87, 36.1638, 0, 0),
(@GUID+4, 26, -243.466, 1208.09, 38.5598, 0, 0),
(@GUID+4, 27, -245.75, 1203.74, 40.6289, 0, 0),
(@GUID+4, 28, -247.022, 1198.99, 42.0683, 0, 0),
(@GUID+4, 29, -247.343, 1194.09, 42.8878, 0, 0),
(@GUID+4, 30, -246.719, 1184.33, 42.2604, 0, 0),
(@GUID+4, 31, -246.529, 1177.32, 41.6881, 0, 0),
(@GUID+4, 32, -246.396, 1171.61, 41.555, 0, 0),
(@GUID+4, 33, -246.299, 1166.24, 41.5339, 0, 0),
(@GUID+4, 34, -246.32, 1161.36, 41.5823, 0, 0),
(@GUID+4, 35, -246.943, 1147.86, 41.6571, 0, 0),
(@GUID+4, 36, -247.1, 1140, 41.5169, 0, 7000),
(@GUID+4, 37, -249.444, 1094.42, 41.6667, 1, 0);

INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3),
(@GUID + 4, @GUID + 4);

UPDATE `creature_template` SET `DamageModifier` = 0.5, `flags_extra` = 64, `AIName` = 'SmartAI' WHERE `entry` = 18944;
UPDATE `creature_template` SET `speed_walk` = 2, `speed_run` = 2.1, `unit_flags` = 32768, `flags_extra` = 64, `AIName` = 'SmartAI', `mechanic_immune_mask` = 617299039 WHERE `entry` = 19005;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (18944,19005) AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(18944, 0, 0, 0, 0, 0, 100, 0, 7000, 9000, 9000, 11000, 11, 15496, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Fel Soldier - Cast Cleave"),
(19005, 0, 0, 0, 0, 0, 100, 0, 15000, 40000, 40000, 60000, 11, 75413, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, "Wrath Master - Cast Flame Wave");
/*---------------------------------------------------------------------------------------------------------------*/

