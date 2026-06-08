DELETE FROM `spell_script_names` WHERE `spell_id` IN (83049, 83050);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (83049, 'spell_mage_early_frost'),
  (83050, 'spell_mage_early_frost');

DELETE FROM `spell_proc_event` WHERE `entry` IN (83049, 83050);
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `procFlags`, `CustomChance`)
VALUES
  (83049, 3, 0x20, 0x11000, 100),
  (83050, 3, 0x20, 0x11000, 100);
