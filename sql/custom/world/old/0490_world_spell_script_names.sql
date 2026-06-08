DELETE FROM `spell_script_names` WHERE `spell_id` = 11366 AND `ScriptName` = 'spell_mage_pyromaniac_pyroblast';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (11366, 'spell_mage_pyromaniac_pyroblast');

DELETE FROM `spell_script_names` WHERE `spell_id` = 12654 AND `ScriptName` = 'spell_mage_pyromaniac_ignite';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (12654, 'spell_mage_pyromaniac_ignite');

DELETE FROM `spell_script_names` WHERE `spell_id` = 44614 AND `ScriptName` = 'spell_mage_pyromaniac_frostfire_bolt';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (44614, 'spell_mage_pyromaniac_frostfire_bolt');

DELETE FROM `spell_ranks` WHERE `first_spell_id` = 34293;
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`)
VALUES
  (34293, 34293, 1),
  (34293, 34295, 2);
