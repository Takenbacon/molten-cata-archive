-- [SQL] [Implex' report] [9935] Quests - Waterlogged Recipe fixed
DELETE FROM `creature_involvedrelation` WHERE `quest` = '24431';
INSERT INTO `creature_involvedrelation` (`id`, `quest`) VALUES
('32337', '24431');
UPDATE `quest_template` SET `EndText` = '', `CompletedText` = 'Return to Christi Stockton at One More Glass in Dalaran.' WHERE `Id` = '24431';