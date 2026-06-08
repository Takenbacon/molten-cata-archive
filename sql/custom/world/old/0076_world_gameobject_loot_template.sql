-- http://www.wowhead.com/quest=25358
DELETE FROM `gameobject_loot_template` WHERE `item` = '52973';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('202745', '52973', '-100');

-- http://www.wowhead.com/quest=25539
DELETE FROM `gameobject_loot_template` WHERE `item` = '54861';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('203032', '54861', '-100');

-- http://www.wowhead.com/quest=25390
DELETE FROM `gameobject_loot_template` WHERE `item` = '53074';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('202775', '53074', '-100');

-- http://www.wowhead.com/quest=14370
UPDATE `gameobject` SET `id`='152620' WHERE (`id`='152631');
DELETE FROM `gameobject_loot_template` WHERE `item` = '49207';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('152620', '49207', '-100');

-- http://www.wowhead.com/quest=25895
DELETE FROM `gameobject_loot_template` WHERE `item` = '56181';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('203311', '56181', '-100');

-- http://www.wowhead.com/quest=26817
DELETE FROM `gameobject_loot_template` WHERE `entry` = '759';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('759', '60386', '-100');

-- http://www.wowhead.com/quest=25992
DELETE FROM `gameobject_loot_template` WHERE `item` = '56185';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('203373', '56185', '-100');

-- http://www.wowhead.com/quest=25947
-- http://www.wowhead.com/quest=25564
DELETE FROM `gameobject_loot_template` WHERE `item` = '54957';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('203061', '54957', '-100');

-- http://www.wowhead.com/quest=26744
DELETE FROM `gameobject_loot_template` WHERE (`entry`='57');
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('57', '60295', '-100');
