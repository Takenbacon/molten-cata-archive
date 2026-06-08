DELETE FROM `spell_proc_event` WHERE `entry` = '105788';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`) VALUES ('105788', '3', '541065249', '4096', '4104');

DELETE FROM `spell_proc_event` WHERE `entry` = '105725';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask1`, `procFlags`, `procEx`, `CustomChance`) VALUES ('105725', '7', '64', '16', '2', '100');

DELETE FROM `spell_proc_event` WHERE `entry` = '105787';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask2`, `procFlags`, `CustomChance`) VALUES ('105787', '5', '33554432', '1024', '100');
