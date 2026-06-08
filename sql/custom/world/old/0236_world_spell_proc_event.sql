DELETE FROM `spell_proc_event` WHERE `entry` IN (80316, 80317);
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask2`)
VALUES
  (80316, 7, 0x80000000),
  (80317, 7, 0x80000000);
