DELETE FROM `spell_script_names` WHERE `spell_id` IN (86303, 86304);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (86303, 'spell_mage_reactive_barrier'),
  (86304, 'spell_mage_reactive_barrier');
