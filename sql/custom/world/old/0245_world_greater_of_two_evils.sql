-- [SQL] [9160] Quests - The Greater of Two Evils fixed
UPDATE `creature_template` SET `exp` = 3, `mindmg` = 405, `maxdmg` = 609, `attackpower` = 152, `dmg_multiplier` = 37.6 WHERE `entry` = 39726;
DELETE FROM `creature` WHERE `id`=39726;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(6390438, 39726, 1, 1, 1, 0, 0, 4365.3, -3678.16, 1009.22, 4.17134, 90, 0, 0, 1115610, 40810, 0);