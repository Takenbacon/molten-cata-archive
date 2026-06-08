-- [SQL] [Implex' report] [11946] - Quests - The Dread Relic fixed
UPDATE `gameobject_template` SET `data0` = 1726, `data1` = 185220 WHERE `entry` = 185220;
DELETE FROM `gameobject_loot_template` WHERE `entry` = 185220;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(185220, 31697, -100, 1, 0, 1, 1);