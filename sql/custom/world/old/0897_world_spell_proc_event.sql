DELETE FROM `spell_proc_event` WHERE `entry` IN('12322', '85741', '85742');
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`) VALUES
('12322', '4', '33554432', '1536'),
('85741', '4', '33554432', '1536'),
('85742', '4', '33554432', '1536');
