UPDATE `spell_proc_event` SET `SpellFamilyMask1`='0' WHERE `entry` IN('64127', '64129');

DELETE FROM `spell_proc_event` WHERE `entry` IN('47509', '47511', '47515');
INSERT INTO `spell_proc_event` (`entry`, `procEx`) VALUES
('47509', '65536'),
('47511', '65536'),
('47515', '65536');
