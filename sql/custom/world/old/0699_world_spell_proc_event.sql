UPDATE `spell_proc_event` SET `procEx`='66560' WHERE `entry` IN('30299', '30301');

UPDATE `spell_proc_event` SET `procFlags`='262144' WHERE `entry` IN('19572', '19573');

DELETE FROM `spell_proc_event` WHERE `entry` = '105552';
INSERT INTO `spell_proc_event` (`entry`, `Cooldown`) VALUES ('105552', '45');

DELETE FROM `spell_proc_event` WHERE `entry` = '105715';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask1`) VALUES ('105715', '7', '4096');

DELETE FROM `spell_proc_event` WHERE `entry` = '105743';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask1`) VALUES ('105743', '10', '256');

DELETE FROM `spell_proc_event` WHERE `entry` = '105764';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`) VALUES ('105764', '11', '536870912');

DELETE FROM `spell_proc_event` WHERE `entry` = '105921';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `Cooldown`) VALUES ('105921', '9', '2048', '105');

DELETE FROM `spell_proc_event` WHERE `entry` = '105827';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask1`) VALUES ('105827', '6', '541065216');

DELETE FROM `spell_proc_event` WHERE `entry` = '105780';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask1`) VALUES ('105780', '11', '16384');
