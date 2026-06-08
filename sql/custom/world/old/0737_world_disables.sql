-- [SQL] [11759] Quests - Looking Further is no longer available
DELETE FROM `disables` WHERE `sourceType` = 1 AND `entry` = 248;
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(1, 248, 0, "", "", "Deprecated quest: Looking Further");