DELETE FROM `spell_proc_event` WHERE `entry` IN (107810,109839,109841);
INSERT INTO `spell_proc_event` (`entry`, `procFlags`,`SchoolMask`,`CustomChance`) VALUES
(107810, 0x00000014, 1, 2),
(109839, 0x00000014, 1, 2),
(109841, 0x00000014, 1, 2);
