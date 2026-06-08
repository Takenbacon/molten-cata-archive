UPDATE `spell_proc_event` SET `SpellFamilyMask0` = 0x80000000, `SpellFamilyMask1` = 0, `SpellFamilyMask2` = 0x1 WHERE `entry` IN (48965, 49571, 49572);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (48965, 49571, 49572, 91342);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (48965, 'spell_dk_shadow_infusion'),
  (49571, 'spell_dk_shadow_infusion'),
  (49572, 'spell_dk_shadow_infusion'),
  (91342, 'spell_dk_shadow_infusion_proc');
