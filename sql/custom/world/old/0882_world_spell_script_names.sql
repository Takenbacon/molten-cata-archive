UPDATE spell_script_names set ScriptName = 'spell_warl_seed_of_corruption_proc' WHERE spell_id = 27285;
DELETE FROM spell_script_names WHERE spell_id = -27243;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES(-27243, 'spell_warl_seed_of_corruption');

DELETE FROM `spell_script_names` WHERE `spell_id` IN('96887', '97119');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
('96887', 'spell_item_variable_pulse_lightning_capacitor'),
('97119', 'spell_item_variable_pulse_lightning_capacitor');
