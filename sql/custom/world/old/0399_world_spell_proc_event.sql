DELETE FROM `spell_proc_event` WHERE `entry` = '99134';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`) VALUES ('99134', '6', '3072', '32');

UPDATE `spell_proc_event` SET `SpellFamilyMask0`='1048704' WHERE `entry` IN('81659', '81662');

UPDATE `spell_proc_event` SET `procFlags`='8388624' WHERE `entry` IN('35541', '35550', '35551');
