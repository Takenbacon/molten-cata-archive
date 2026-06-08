DELETE FROM `spell_script_names` WHERE `spell_id` IN (17, 47753);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (17, 'spell_pri_shield_discipline'),
  (17, 'spell_pri_power_word_shield'),
  (47753, 'spell_pri_shield_discipline');
