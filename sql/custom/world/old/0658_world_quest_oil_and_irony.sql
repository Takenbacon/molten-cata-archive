-- [SQL] [Implex' report] [11568] Quests - Oil and Irony fixed
DELETE FROM `gameobject` WHERE `id` = 207104;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(47653, 207104, 1, 1, 1, 6333.04, -1869.49, 433.133, 0.942477, 0, 0, 0.45399, 0.891007, 90, 255, 1);
DELETE FROM `gameobject_queststarter` WHERE `quest` = 28385;
DELETE FROM `creature_queststarter` WHERE `quest` = 28385;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(48493, 28385);
UPDATE `creature_template` SET `npcflag` = `npcflag`|2 WHERE `entry` = 48493;
DELETE FROM `creature_questender` WHERE `quest` = 28385;
DELETE FROM `gameobject_questender` WHERE `quest` = 28385;
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(207104, 28385);