DELETE FROM `spell_script_names` WHERE `spell_id` IN (30455, 44572, 44614);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (30455, 'spell_mage_ice_lance'),
  (44572, 'spell_mage_deep_freeze'),
  (44614, 'spell_mage_frostfire_bolt');
