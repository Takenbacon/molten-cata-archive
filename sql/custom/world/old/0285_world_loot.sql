-- Fixed Drop Rate of "Mirefin Head" from Murlocs (Quest Hungry as an Ogre)
DELETE FROM `creature_loot_template` WHERE `item`=5847;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
('14230','5847','-24','1','0','1','1'),
('23841','5847','-22','1','0','1','1'),
('4359','5847','-63','1','0','1','1'),
('4361','5847','-20','1','0','1','1'),
('4362','5847','-64','1','0','1','1'),
('4363','5847','-14','1','0','1','1'),
('4358','5847','-17','1','0','1','1'),
('4360','5847','-33','1','0','1','1');
