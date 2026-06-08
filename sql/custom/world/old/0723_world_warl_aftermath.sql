DELETE FROM `spell_script_names` WHERE `spell_id` = '-85113';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-85113', 'spell_warl_aftermath');

DELETE FROM `spell_ranks` WHERE `first_spell_id` = '85113';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('85113', '85113', '1'),
('85113', '85114', '2');
