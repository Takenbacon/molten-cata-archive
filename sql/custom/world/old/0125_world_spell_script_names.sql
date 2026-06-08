DELETE FROM `spell_script_names` WHERE `spell_id` IN (80128, 80129);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (80128, 'spell_warr_impending_victory'),
  (80129, 'spell_warr_impending_victory');

DELETE FROM `spell_script_names` WHERE `spell_id` = 34428;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (34428, 'spell_warr_victory_rush');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (14747, 14770, 14771);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (14747, 'spell_pri_inner_sanctum'),
  (14770, 'spell_pri_inner_sanctum'),
  (14771, 'spell_pri_inner_sanctum');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (89488, 89489, 89490);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (89488, 'spell_pri_strength_of_soul'),
  (89489, 'spell_pri_strength_of_soul'),
  (89490, 'spell_pri_strength_of_soul_proc');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (596, 2060, 2061, 32546);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (596, 'spell_pri_inner_focus_remove'),
  (2060, 'spell_pri_inner_focus_remove'),
  (2061, 'spell_pri_inner_focus_remove'),
  (32546, 'spell_pri_inner_focus_remove');
