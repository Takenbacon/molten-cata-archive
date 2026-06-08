DELETE FROM `spell_script_names` WHERE `spell_id` IN (49194, 50536);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (49194, 'spell_dk_unholy_blight'),
  (50536, 'spell_dk_unholy_blight_proc');
