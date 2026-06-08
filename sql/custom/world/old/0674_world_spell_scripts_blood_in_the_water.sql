DELETE FROM `spell_ranks` WHERE `first_spell_id` = '80318';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('80318', '80318', '1'),
('80318', '80319', '2');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-80318';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-80318', 'spell_dru_blood_in_the_water');
