DELETE FROM `spell_proc_event` WHERE `entry` = '99015';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask1`) VALUES ('99015', '7', '2');


DELETE FROM `spell_proc_event` WHERE `entry` = '99070';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask2`) VALUES ('99070', '10', '3221225472', '1024');


DELETE FROM `spell_proc_event` WHERE `entry` = '61257';
INSERT INTO `spell_proc_event` (`entry`, `procEx`) VALUES ('61257', '65536');


DELETE FROM `spell_proc_event` WHERE `entry` IN('96910', '97126');
INSERT INTO `spell_proc_event` (`entry`, `Cooldown`) VALUES
('96910', '60'),
('97126', '60');
