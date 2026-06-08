-- [SQL] [Implex' report] [11270] Npcs - Cliff Thundermar faction fixed
UPDATE `creature_template` SET `faction_A` = 2336, `faction_H` = 2336, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `unit_flags` = 32768, `WDBVerified` = 15595 WHERE `entry` = 46377;
-- [SQL] [Implex' report] [11269] Npcs - Gunwald Greybeard faction fixed
UPDATE `creature_template` SET `faction_A` = 2336, `faction_H` = 2336, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `unit_flags` = 32768, `WDBVerified` = 15595 WHERE `entry` = 46376;
DELETE FROM `creature` WHERE `id`=46376;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(6628605, 46376, 0, 1, 1, 0, 1, -3672.67, -4819.94, 81.0161, 4.72749, 120, 15, 0, 85239, 0, 1, 0, 0, 0);