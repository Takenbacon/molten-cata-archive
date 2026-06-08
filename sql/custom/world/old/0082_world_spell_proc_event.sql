DELETE FROM `spell_proc_event` WHERE `entry` IN (85117, 86172);
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `procFlags`, `CustomChance`)
VALUES
  (85117, 10, 8388608, 2228354, 40960, 67600, 7),
  (86172, 10, 8388608, 2228354, 40960, 67600, 15);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (85117, 86172);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (85117, 'spell_pal_divine_purpose'),
  (86172, 'spell_pal_divine_purpose');

DELETE FROM `spell_proc` WHERE `spellId` = 90174;
INSERT INTO `spell_proc` (`spellId`, `charges`)
VALUES
  (90174, 1);
