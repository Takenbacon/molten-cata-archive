DELETE FROM `spell_proc_event` WHERE `entry` = '105820';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask2`) VALUES ('105820', '10', '2097152');

DELETE FROM `spell_proc_event` WHERE `entry` = '105797';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask2`) VALUES ('105797', '4', '536870912');

DELETE FROM `spell_proc_event` WHERE `entry` = '105907';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `CustomChance`) VALUES ('105907', '4', '33554432', '1024', '100');

DELETE FROM `spell_proc_event` WHERE `entry` = '105765';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`) VALUES ('105765', '10', '8388608');

DELETE FROM `spell_proc_event` WHERE (`entry`='105908');
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`) VALUES ('105908', '4', '1024');
