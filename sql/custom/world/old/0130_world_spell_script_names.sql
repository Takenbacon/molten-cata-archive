UPDATE `spell_script_names` SET `ScriptName` = 'spell_pri_shadow_word_death' WHERE `spell_id` = 32379;

DELETE FROM `spell_script_names` WHERE `spell_id` IN (88994, 88995);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (88994, 'spell_pri_masochism'),
  (88995, 'spell_pri_masochism');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (63730, 63733);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (63730, 'spell_pri_serendipity'),
  (63733, 'spell_pri_serendipity');

DELETE FROM `spell_script_names` WHERE `spell_id` = 81585;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (81585, 'spell_pri_chakra_serenity');

DELETE FROM `spell_script_names` WHERE `spell_id` = 34914;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (34914, 'spell_pri_vampiric_touch');
