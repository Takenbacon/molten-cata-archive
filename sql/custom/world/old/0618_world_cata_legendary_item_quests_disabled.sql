-- [SQL] [Internal] Quests - Cata Legendary item quests are now unavailable to avoid exploiting
DELETE FROM `disables` WHERE `sourceType` = 1 AND `entry` IN (29452, 29453, 29129, 29132, 29134, 29135, 29193, 29194, 29225, 29234, 29239, 29240, 29269, 29270, 29285, 29307, 29312, 29309);
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(1, 29452, 0, "", "", "Cata Legendary item quest"),
(1, 29453, 0, "", "", "Cata Legendary item quest"),
(1, 29129, 0, "", "", "Cata Legendary item quest"),
(1, 29132, 0, "", "", "Cata Legendary item quest"),
(1, 29134, 0, "", "", "Cata Legendary item quest"),
(1, 29135, 0, "", "", "Cata Legendary item quest"),
(1, 29193, 0, "", "", "Cata Legendary item quest"),
(1, 29194, 0, "", "", "Cata Legendary item quest"),
(1, 29225, 0, "", "", "Cata Legendary item quest"),
(1, 29234, 0, "", "", "Cata Legendary item quest"),
(1, 29239, 0, "", "", "Cata Legendary item quest"),
(1, 29240, 0, "", "", "Cata Legendary item quest"),
(1, 29269, 0, "", "", "Cata Legendary item quest"),
(1, 29270, 0, "", "", "Cata Legendary item quest"),
(1, 29285, 0, "", "", "Cata Legendary item quest"),
(1, 29307, 0, "", "", "Cata Legendary item quest"),
(1, 29312, 0, "", "", "Cata Legendary item quest"),
(1, 29309, 0, "", "", "Cata Legendary item quest");