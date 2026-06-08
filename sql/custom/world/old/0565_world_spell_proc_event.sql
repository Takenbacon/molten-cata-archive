DELETE FROM `spell_proc_event` WHERE `entry` IN (48532, 80552, 80553);
INSERT INTO `spell_proc_event` (`entry`, `Cooldown`)
VALUES
  (48532, 3),
  (80552, 3),
  (80553, 3);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (48532, 80552, 80553);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (48532, 'spell_dru_fury_swipes'),
  (80552, 'spell_dru_fury_swipes'),
  (80553, 'spell_dru_fury_swipes');
