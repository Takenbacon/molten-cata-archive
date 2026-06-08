DELETE FROM `spell_script_names` WHERE `spell_id` IN (92295, 92297);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (92295, 'spell_pri_train_of_thought'),
  (92297, 'spell_pri_train_of_thought');
