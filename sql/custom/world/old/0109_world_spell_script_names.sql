DELETE FROM `spell_script_names` WHERE `spell_id` IN (83154, 83156, 83157);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (83154, 'spell_mage_piercing_chill_proc'),
  (83156, 'spell_mage_piercing_chill'),
  (83157, 'spell_mage_piercing_chill');
