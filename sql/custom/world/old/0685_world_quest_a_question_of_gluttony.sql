-- [SQL] [Implex' report] [12000] Quests - A Question of Gluttony fixed
UPDATE `gameobject` SET `spawntimesecs` = 120 WHERE `id` IN (182031, 182256);
UPDATE `gameobject_template` SET `data0` = 1690, `data1` = `entry`, `data2` = 0 WHERE `entry` IN (182031, 182256);
DELETE FROM `gameobject_loot_template` WHERE `item` = 24233;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(182031, 24233, -100, 1, 0, 1, 1),
(182256, 24233, -100, 1, 0, 1, 1);