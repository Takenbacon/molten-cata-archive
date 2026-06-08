DELETE FROM `spell_proc_event` WHERE `entry` = 74434;
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask2`, `procFlags`, `CustomChance`)
VALUES
  (74434, 5, 0x10100, 0x8000, 0x14400, 100);

DELETE FROM `spell_proc` WHERE `spellId` = 74434;
INSERT INTO `spell_proc` (`spellId`, `charges`)
VALUES
  (74434, 1);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (6201, 74434);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (74434, 'spell_warl_soulburn');
