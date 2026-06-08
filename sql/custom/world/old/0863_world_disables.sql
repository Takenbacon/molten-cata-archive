-- [SQL] [11919] [Blue's report] Quests - A Few Good Gnomes is now deprecated
DELETE FROM `disables` WHERE `sourceType` = 1 AND `entry` = 25229;
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(1, 25229, 0, "", "", "Deprecated quest: A Few Good Gnomes");