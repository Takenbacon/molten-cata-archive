-- [SQL] [Implex' report] [11960] Quests - Murdaloc is no longer available
DELETE FROM `disables` WHERE `sourceType` = 1 AND `entry` = 739;
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(1, 739, 0, "", "", "Deprecated quest: Murdaloc");