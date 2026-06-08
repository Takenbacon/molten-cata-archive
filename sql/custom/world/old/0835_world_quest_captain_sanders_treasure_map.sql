-- [SQL] [Mino's report] [11391] Quests - Captain Sanders' Treasure Map (Part 1-4) fixed
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 50 WHERE `item` = 1357;
DELETE FROM `gameobject_questender` WHERE `quest` = 26353;
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(35, 26353);
UPDATE `quest_template` SET `WDBVerified` = 15595 WHERE `Id` IN (26353, 26354, 26355, 26356);
DELETE FROM `gameobject` WHERE `id`=33;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(50001, 33, 0, 1, 1, -9794.49, 2107.64, 12.304, -1.93086, -0.0939236, 0.0170956, -0.822295, 0.560996, 120, 255, 1);