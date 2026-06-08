-- [SQL] [10965] Quests - The Black Knight of Westfall? fixed
UPDATE `gameobject_template` SET `flags` = 4, `questItem1` = 45058, `questItem2` = 0, `WDBVerified` = 15595 WHERE `entry` = 194340;
UPDATE `gameobject_template` SET `flags` = 4, `data0` = 1691, `data1` = 194341 WHERE `entry` = 194341;
DELETE FROM `gameobject_loot_template` WHERE `item` IN (45058, 45062);
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(194340, 45058, -100, 1, 0, 1, 1),
(194341, 45062, -100, 1, 0, 1, 1);
DELETE FROM `gameobject` WHERE `id` IN (194340, 194341);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(180944, 194340, 0, 1, 1, -11025.4, 1543.33, 44.2603, -0.558505, 0, 0, -0.275637, 0.961262, 10, 100, 1),
(183378, 194341, 0, 1, 1, 879.946, 1217.1, 47.8329, 1.55334, 0, 0, 0.700909, 0.713251, 10, 100, 1);