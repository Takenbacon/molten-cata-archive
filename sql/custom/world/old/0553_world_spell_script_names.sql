DELETE FROM `spell_script_names` WHERE (`spell_id`='54646');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('54646', 'spell_mage_focus_magic');

DELETE FROM `spell_script_names` WHERE `spell_id` IN(13877, 33735, 51211, 65956);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
('13877', 'spell_rog_blade_flurry'),
('33735', 'spell_rog_blade_flurry'),
('51211', 'spell_rog_blade_flurry'),
('65956', 'spell_rog_blade_flurry');
