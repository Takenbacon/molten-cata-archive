DELETE FROM `spell_script_names` WHERE `spell_id` IN (14523, 81749, 94472);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (14523, 'spell_pri_atonement'),
  (81749, 'spell_pri_atonement'),
  (94472, 'spell_pri_atonement_proc');
