-- [c++ and SQL] [8938] Priest - Ligthwell clickable range and model fixed
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `modelid1` = 27769, `modelid2` = 0, `modelid3` = 0, `modelid4` = 0, `speed_run` = 0.992063, `unit_flags2` = 32, `unit_flags` = 520, `ScriptName` = 'npc_lightwell' WHERE `entry` IN (31897, 31893, 31894, 31895, 31897, 31898);
DELETE FROM `creature_model_info` WHERE `modelid` = 27769;
INSERT INTO `creature_model_info` (`modelid`, `bounding_radius`, `combat_reach`, `gender`, `modelid_other_gender`) VALUES
(27769, 1, 15, 2, 0);