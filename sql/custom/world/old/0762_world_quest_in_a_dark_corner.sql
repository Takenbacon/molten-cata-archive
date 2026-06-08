-- [SQL] [Blue's report] [10668] Quests - In A Dark Corner fixed
-- [SQL] Quests - Roland's Doom fixed
-- [SQL] Quests - The Fate of Stalvan Mistmantle fixed
-- [SQL] Quests - Clawing at the Truth fixed
DELETE FROM `gameobject_loot_template` WHERE `item`=59361;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(204464, 59361, -100, 1, 0, 1, 1);
UPDATE `gameobject_template` SET `flags` = 4, `WDBVerified` = 15595 WHERE `entry` IN (204464, 204591);
UPDATE `gameobject_template` SET `questItem1` = 59357, `questItem2` = 0, `WDBVerified` = 15595 WHERE `entry` = 204462;