DELETE FROM `spell_proc_event` WHERE `entry` IN (87163, 87164);
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask2`, `procFlags`, `CustomChance`)
VALUES
  (87163, 10, 0x4000, 0x4400, 15),
  (87164, 10, 0x4000, 0x4400, 30);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (87163, 87164);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (87163, 'spell_pal_eternal_glory'),
  (87164, 'spell_pal_eternal_glory');
