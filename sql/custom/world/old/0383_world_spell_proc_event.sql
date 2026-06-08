UPDATE `spell_proc_event` SET `procEx`='1024' WHERE `entry` IN('30299', '30301');

DELETE FROM `spell_proc_event` WHERE `entry` IN('53256', '53269', '53260');
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`) VALUES
('53256', '9', '2048'),
('53259', '9', '2048'),
('53260', '9', '2048');
