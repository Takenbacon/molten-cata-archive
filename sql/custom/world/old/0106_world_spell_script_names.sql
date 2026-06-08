UPDATE `spell_bonus_data` SET `ap_bonus` = 0.23 WHERE `entry` IN (47632, 47633);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (-62900, 47633);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (47633, 'spell_dk_death_coil_heal');
