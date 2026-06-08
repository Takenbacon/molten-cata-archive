-- [SQL] [11825] Quests - Home Sweet Gnome fixed
-- [SQL] Quests - Exploring Gnomeregan fixed
UPDATE `creature_template` SET `minlevel` = 26, `maxlevel` = 26, `speed_run` = 1.38571, `mindmg` = 33, `maxdmg` = 48, `attackpower` = 12, `dmg_multiplier` = 35, `baseattacktime` = 2000, `unit_flags` = 768, `WDBVerified` = 15595 WHERE `entry` = 44556;
DELETE FROM `creature` WHERE `id` = 44556;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(327222, 44556, 90, 1, 1, 0, 1, -351.751, 6.53284, -152.766, 5.88176, 180, 0, 0, 3188, 0, 0, 0, 0, 0);
DELETE FROM `creature_template_mount` WHERE `entry` = 44556;
INSERT INTO `creature_template_mount` (`entry`, `mount`) VALUES
(44556, 14374);