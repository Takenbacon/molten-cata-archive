DELETE FROM `spell_proc_event` WHERE `entry` IN ('16513', '16514', '16515');
INSERT INTO `spell_proc_event` (`entry`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `procFlags`, `procEx`, `ppmRate`, `CustomChance`, `Cooldown`) VALUES
('16513', '0', '8', '0', '262144', '0', '256', '0', '0', '33', '0'),
('16514', '0', '8', '0', '262144', '0', '256', '0', '0', '67', '0'),
('16515', '0', '8', '0', '262144', '0', '256', '0', '0', '100', '0');