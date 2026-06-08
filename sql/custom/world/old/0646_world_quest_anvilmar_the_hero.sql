-- [SQL] [Implex' report] [11716] Quests - Anvilmar the Hero fixed
UPDATE `creature_template` SET `faction_A` = 2271, `faction_H` = 2271, `mindmg` = 31, `maxdmg` = 47, `attackpower` = 12, `baseattacktime` = 2000, `WDBVerified` = 15595 WHERE `entry` = 42160;
DELETE FROM `creature` WHERE `id` = 42160;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(40785, 42160, 0, 1, 1, 32505, 1, -2622.28, -2434, 80.8388, 1.15192, 120, 0, 0, 1398, 0, 0, 0, 0, 0);