UPDATE `spell_proc_event` SET `procEx`='0' WHERE `entry` IN('16176', '16235');

UPDATE `spell_proc_event` SET `procEx`='1027' WHERE `entry` IN('51528', '51529', '51530');

DELETE FROM `spell_proc_event` WHERE `entry` IN('17104', '24943');
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `procFlags`) VALUES
('17104', '7', '1', '65536'),
('24943', '7', '1', '65536');
