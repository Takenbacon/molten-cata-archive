-- [SQL] [Implex' report] [11531] Quests - Yowler Must Die! fixed
DELETE FROM `creature_loot_template` WHERE `item` = 58937;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(518, 58937, -100, 1, 0, 1, 1);