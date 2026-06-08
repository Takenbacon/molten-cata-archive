DELETE FROM `spell_proc_event` WHERE `entry` = '99009';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `procFlags`, `CustomChance`) VALUES ('99009', '7', '8388608', '268435584', '16', '100');

UPDATE `spell_proc_event` SET `CustomChance`='50' WHERE (`entry`='62600');
