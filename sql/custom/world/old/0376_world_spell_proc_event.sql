UPDATE `spell_proc_event` SET `CustomChance`='100' WHERE (`entry`='30299');

DELETE FROM `spell_proc_event` WHERE `entry` = '30301';
INSERT INTO `spell_proc_event` (`entry`, `SchoolMask`, `procFlags`, `CustomChance`) VALUES ('30301', '126', '664232', '100');

UPDATE `spell_proc_event` SET `SpellFamilyMask1`='192', `CustomChance`='5' WHERE (`entry`='85106');
UPDATE `spell_proc_event` SET `SpellFamilyMask1`='192', `CustomChance`='10' WHERE (`entry`='85107');
UPDATE `spell_proc_event` SET `SpellFamilyMask1`='192', `CustomChance`='15' WHERE (`entry`='85108');

UPDATE `spell_proc_event` SET `SpellFamilyMask0`='4194321' WHERE `entry` IN('65661', '66191', '66192');

DELETE FROM `spell_proc_event` WHERE `entry` IN('84628', '84629');
INSERT INTO `spell_proc_event` (`entry`, `procEx`) VALUES
('84628', '112'),
('84629', '112');
