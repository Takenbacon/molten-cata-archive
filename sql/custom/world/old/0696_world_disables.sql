-- [SQL] [Implex' report] [11754] Quests - Sara Balloo's Plea is no longer available
DELETE FROM `disables` WHERE `sourceType` = 1 AND `entry` = 683;
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(1, 683, 0, "", "", "Deprecated quest: Sara Balloo's Plea");