DELETE FROM `spell_script_names` WHERE `spell_id` IN (85803, 85804);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (85803, 'spell_pal_safeless_healer'),
  (85804, 'spell_pal_safeless_healer');
