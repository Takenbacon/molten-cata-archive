DELETE FROM `spell_script_names` WHERE `spell_id` = 54158;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (54158, 'spell_pal_judgement_damage');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (31930, 89906);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (31930, 'spell_pal_judgement_energize'),
  (89906, 'spell_pal_judgement_energize');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (31878, 89901);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (31878, 'spell_pal_judgements_of_the_wise'),
  (89901, 'spell_pal_judgements_of_the_bold');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (31876, 53695, 53696);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (31876, 'spell_pal_communion'),
  (53695, 'spell_pal_judgements_of_the_just'),
  (53696, 'spell_pal_judgements_of_the_just');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (20154, 20164, 20165, 31801);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (20154, 'spell_pal_seal_of_righteousness'),
  (20164, 'spell_pal_seal_of_justice'),
  (20165, 'spell_pal_seal_of_insight'),
  (31801, 'spell_pal_seal_of_truth');
