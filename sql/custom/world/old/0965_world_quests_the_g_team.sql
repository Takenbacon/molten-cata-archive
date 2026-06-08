-- [SQL] Quests - The G-Team (3 quests) fixed
UPDATE `creature_template` SET `minlevel` = 27, `maxlevel` = 27, `speed_run` = 1.42857, `mindmg` = 34, `maxdmg` = 51, `attackpower` = 13, `dmg_multiplier` = 35, `baseattacktime` = 2000, `unit_flags` = 768, `WDBVerified` = 15595 WHERE `entry` = 44560;
DELETE FROM `creature` WHERE `id` = 44560;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(327428, 44560, 90, 1, 1, 0, 1, -442.277, 190.285, -207.824, 4.64258, 180, 0, 0, 3600, 0, 0, 0, 0, 0);
DELETE FROM `creature_template_mount` WHERE `entry` = 44560;
INSERT INTO `creature_template_mount` (`entry`, `mount`) VALUES
(44560, 25870);
DELETE FROM `creature_template_emote` WHERE `entry` = 44560;
INSERT INTO `creature_template_emote` (`entry`, `emote`) VALUES
(44560, 433);