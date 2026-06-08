-- [SQL] [11532] Quests - Wanted: Lieutenant Fangore is now unavailable as intented
DELETE FROM `disables` WHERE `sourceType` = 1 AND `entry` = 180;
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(1, 180, 0, "", "", "Deprecated quest");