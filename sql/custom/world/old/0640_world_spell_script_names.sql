DELETE FROM `spell_script_names` WHERE `spell_id` IN ('96934', '97127');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
('96934', 'spell_item_apparatus_of_khazgoroth'),
('97127', 'spell_item_apparatus_of_khazgoroth');

DELETE FROM `spell_proc_event` WHERE `entry` = '96924';
INSERT INTO `spell_proc_event` (`entry`, `procEx`) VALUES ('96924', '2');
