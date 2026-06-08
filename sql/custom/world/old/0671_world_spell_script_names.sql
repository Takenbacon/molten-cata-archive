DELETE FROM `spell_script_names` WHERE `spell_id` = '-53221';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-53221', 'spell_hun_improved_steady_shot');


DELETE FROM `spell_script_names` WHERE `spell_id` = '82661';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('82661', 'spell_hun_aspect_of_the_fox');

DELETE FROM `spell_ranks` WHERE `first_spell_id` = '87168';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('87168', '87168', '1'),
('87168', '87172', '2');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-87168';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-87168', 'spell_pal_long_arm_of_the_law');
