DELETE FROM `spell_proc_event` WHERE `entry` IN('56805', '54815');
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `procEx`) VALUES ('56805', '8', '4096');
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask1`, `SpellFamilyMask2`, `procFlags`, `CustomChance`) VALUES ('54815', '7', '1024', '32768', '16', '100');
