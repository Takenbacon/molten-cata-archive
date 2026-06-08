-- [SQL] [11580] Quests - The Bear's Paw fixed
UPDATE `gameobject_template` SET `data0` = 1702, `data3` = 1, `data6` = 0, `WDBVerified` = 15595 WHERE `entry` = 194100;
DELETE FROM `gameobject_loot_template` WHERE `item` = 44850;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(194100, 44850, -100, 1, 0, 1, 1);