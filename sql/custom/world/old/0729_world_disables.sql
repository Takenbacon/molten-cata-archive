-- [SQL] [12178] Quests - Buzzbox 827, Buzzbox 411, Buzzbox 323 and Buzzbox 525 are no longer available
DELETE FROM `disables` WHERE `sourceType` = 1 AND `entry` IN (983, 1001, 1002, 1003);
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(1, 983, 0, "", "", "Deprecated quest: Buzzbox 827"),
(1, 1001, 0, "", "", "Deprecated quest: Buzzbox 411"),
(1, 1002, 0, "", "", "Deprecated quest: Buzzbox 323"),
(1, 1003, 0, "", "", "Deprecated quest: Buzzbox 525");