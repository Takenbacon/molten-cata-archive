-- Loot for 4.3.4 gameobjects added
DELETE FROM `spell_loot_template` WHERE `entry`=102626; -- Portal Energy Focus, this spell needs server-side dbc data
INSERT INTO `spell_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(102626, 53010, 88, 1, 0, 2, 6),
(102626, 68198, 0, 1, 1, 1, 2),
(102626, 58264, 0, 1, 1, 1, 3),
(102626, 58256, 0, 1, 1, 1, 1),
(102626, 68197, 0, 1, 1, 1, 2);
DELETE FROM `gameobject_loot_template` WHERE `entry`=208540; -- Magmolia
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(208540, 69725, 100, 1, 0, 1, 1);
UPDATE `gameobject_template` SET `data1` = 208540 WHERE `entry` = 208544;
DELETE FROM `gameobject_loot_template` WHERE `entry`=208576; -- Obsidium Meteorite
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(208576, 69807, 100, 1, 0, 1, 3);
DELETE FROM `gameobject_loot_template` WHERE `entry` IN (39842, 39843, 39844);
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(39842, 70997, -100, 1, 0, 1, 1),
(39843, 71000, -100, 1, 0, 1, 1),
(39844, 70994, -100, 1, 0, 1, 1);