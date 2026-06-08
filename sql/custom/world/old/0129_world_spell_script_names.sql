DELETE FROM `spell_script_names` WHERE `spell_id` IN (81659, 81662);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (81659, 'spell_pri_evangelism'),
  (81662, 'spell_pri_evangelism');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (-87117, -81660);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (-87117, 'spell_pri_dark_evangelism_proc'),
  (-81660, 'spell_pri_evangelism_proc');

DELETE FROM `spell_script_names` WHERE `spell_id` = 87151;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (87151, 'spell_pri_archangel');
