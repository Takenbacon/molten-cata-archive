DELETE FROM `spell_script_names` WHERE `spell_id` IN (51099, 51160);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (51099, 'spell_dk_ebon_plaguebringer'),
  (51160, 'spell_dk_ebon_plaguebringer');
