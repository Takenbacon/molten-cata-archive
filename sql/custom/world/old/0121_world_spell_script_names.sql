DELETE FROM `spell_script_names` WHERE `spell_id` IN (16858, 16859);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (16858, 'spell_dru_feral_aggression'),
  (16859, 'spell_dru_feral_aggression');

DELETE FROM `spell_linked_spell` WHERE `spell_trigger` IN (16857, -16857);
DELETE FROM `spell_script_names` WHERE `spell_id` = 16857;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (16857, 'spell_dru_faerie_fire_feral');
