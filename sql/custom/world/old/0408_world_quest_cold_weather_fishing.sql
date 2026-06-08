-- [SQL] [10130] Daily Quests - Cold Water Fishing fixed
DELETE FROM `fishing_loot_template` WHERE `item` = '69931';
INSERT INTO `fishing_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
('212','69931','-50','1','0','1','1');