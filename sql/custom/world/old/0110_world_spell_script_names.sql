DELETE FROM `spell_script_names` WHERE `ScriptName` IN (
  'spell_mage_frost_warding_trigger',
  'spell_mage_incanters_absorbtion_absorb',
  'spell_mage_incanters_absorbtion_manashield'
);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (543, -543, 1463, -1463);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (543, 'spell_mage_mage_ward'),
  (1463, 'spell_mage_mana_shield');
