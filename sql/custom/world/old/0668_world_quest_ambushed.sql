-- [SQL] Quests - Ambushed! fixed
DELETE FROM `gameobject_queststarter` WHERE `quest` = 27171;
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(205258, 27171);
DELETE FROM `creature_loot_template` WHERE `item` IN (60863, 60864);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(1784, 60863, -40, 1, 0, 1, 1),
(1783, 60863, -40, 1, 0, 1, 1),
(1784, 60864, -40, 1, 0, 1, 1),
(1783, 60864, -40, 1, 0, 1, 1);