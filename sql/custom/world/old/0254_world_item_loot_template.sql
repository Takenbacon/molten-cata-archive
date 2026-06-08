-- Items - Hidden Stash will now contain Mr. Grubbs
DELETE FROM `item_loot_template` WHERE `entry` = '61387';
INSERT INTO `item_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
('61387','66076','100','1','0','1','1');