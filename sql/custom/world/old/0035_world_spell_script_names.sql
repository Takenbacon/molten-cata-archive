DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 48517;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`)
VALUES
  (48517, 94338, 2, 'Eclipse (Solar) - Sunfire');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (48517, 94338);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (94338, 'spell_dru_sunfire');
