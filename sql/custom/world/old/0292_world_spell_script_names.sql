DELETE FROM `spell_linked_spell` WHERE `spell_effect` = 49560;

DELETE FROM `spell_script_names` WHERE `spell_id` IN (49576, 49560);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (49576, 'spell_dk_death_grip'),
  (49560, 'spell_dk_death_grip_proc');
