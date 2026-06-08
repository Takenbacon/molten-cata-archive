UPDATE `spell_proc_event` SET `SpellFamilyMask0`='32768' WHERE (`entry`='54815');

UPDATE `spell_proc_event` SET `SpellFamilyMask0`='8' WHERE (`entry`='12311');
UPDATE `spell_proc_event` SET `SpellFamilyMask0`='8' WHERE (`entry`='12958');

DELETE FROM `spell_proc_event` WHERE `entry` IN('29598', '84607', '84608');
INSERT INTO `spell_proc_event` (`entry`, `procFlags`) VALUES
('29598', '16384'),
('84607', '16384'),
('84608', '16384');
