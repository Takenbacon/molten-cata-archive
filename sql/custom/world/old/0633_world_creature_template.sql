-- [SQL] [Implex' report] [11012] Npcs - Brassbolt Mechawrench will now act as an auctioneer for everyone
-- [SQL] Npcs - Reginald Arcfire added and will now act as an auctioneer for everyone
UPDATE `creature_template` SET `faction_A` = 35, `faction_H` = 35, `npcflag` = 2097153, `mechanic_immune_mask` = 16384 WHERE `entry` = 35594;
UPDATE `creature_template` SET `faction_A` = 35, `faction_H` = 35, `npcflag` = 2097153, `speed_run` = 0.992063, `InhabitType` = 1, `mechanic_immune_mask` = 16384, `flags_extra` = 0 WHERE `entry` = 35607;
DELETE FROM `creature` WHERE `id` = 35607;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(42006, 35607, 571, 1, 1, 0, 0, 5927.63, 731.576, 643.253, 4.69494, 120, 0, 0, 9215, 0, 0, 0, 0, 0),
(42007, 35607, 571, 1, 1, 0, 0, 5936.88, 508.748, 650.263, 2.30383, 120, 0, 0, 9215, 0, 0, 0, 0, 0);