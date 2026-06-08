-- [SQL] Quests - Darkmoon Monthly: Test Your Strength scripted
DELETE FROM `spell_proc_event` WHERE `entry` = 100775;
INSERT INTO `spell_proc_event` (`entry`, `procFlags`) VALUES
(100775, 2);