-- [SQL] Quests - Fire in the Hole! fixed
UPDATE `creature_template` SET `faction_A` = 14, `faction_H` = 14, `mindmg` = 77, `maxdmg` = 116, `attackpower` = 29, `baseattacktime` = 2000, `WDBVerified` = 15595 WHERE `entry` = 48352;
DELETE FROM `creature` WHERE `id` = 48352;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(40800, 48352, 1, 1, 1, 36156, 0, 6335.31, -1578.19, 445.162, 1.16937, 90, 8, 0, 4276, 0, 1, 0, 0, 0);
DELETE FROM `creature_queststarter` WHERE `quest` = 28368;
DELETE FROM `gameobject_queststarter` WHERE `quest` = 28368;
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(207104, 28368);
DELETE FROM `gameobject_questender` WHERE `quest` = 28368;
DELETE FROM `creature_questender` WHERE `quest` = 28368;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(48127, 28368);
UPDATE `creature_template` SET `npcflag` = `npcflag`|2 WHERE `entry` = 48127;