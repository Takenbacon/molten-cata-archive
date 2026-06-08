DELETE FROM `spell_script_names` WHERE `spell_id` IN (11119, -11119, 11120, 12846);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (11119, 'spell_mage_ignite'),
  (11120, 'spell_mage_ignite'),
  (12846, 'spell_mage_ignite');
