-- [SQL] [Implex' report] [10671] Quests - I Work... For the Horde! fixed
-- [SQL] [10852] Quests - Waste Not, Want Not corrected
UPDATE `gameobject_template` SET `flags` = 4, `data0` = 1690, `data1` = `entry` WHERE `entry` IN (182936, 182937, 182938, 182797, 182798, 182799);
DELETE FROM `gameobject_loot_template` WHERE `entry` IN (182936, 182937, 182938, 182797, 182798, 182799) OR `item` IN (25911, 25912, 67419, 67420);
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(182936, 67420, -100, 1, 0, 1, 1),
(182937, 67419, -100, 1, 0, 1, 1),
(182938, 67419, -100, 1, 0, 1, 1),
(182797, 25912, -100, 1, 0, 1, 1),
(182798, 25912, -100, 1, 0, 1, 1),
(182799, 25911, -100, 1, 0, 1, 1);