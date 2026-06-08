DELETE FROM `spell_script_names` WHERE `spell_id` IN (687, 28176);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (687, 'spell_warl_nether_ward_checker'),
  (28176, 'spell_warl_nether_ward_checker');

DELETE FROM `spell_bonus_data` WHERE `entry` = 91711;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `comments`)
VALUES
  (91711, 0.807, 'Nether Ward');