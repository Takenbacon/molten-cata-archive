-- [SQL] [Implex' report] [10565] Quests - The Abandoned Crypt fixed
UPDATE `gameobject_template` SET `WDBVerified` = 15595 WHERE `entry` = 205258;
DELETE FROM `gameobject` WHERE `id` = 205258;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(47655, 205258, 0, 1, 1, 1060.9, -1894.8, 31.7765, -1.27409, 0, 0, -0.594823, 0.803857, 90, 255, 1);
DELETE FROM `gameobject_questender` WHERE `quest` = 27170;
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(205258, 27170);