DELETE FROM `spell_script_names` WHERE `spell_id` = '-33881';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-33881', 'spell_dru_natures_ward');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-48492';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-48492', 'spell_dru_king_of_the_jungle');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-16513';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-16513', 'spell_rog_vile_poisons');
UPDATE `spell_proc_event` SET `CustomChance`='100' WHERE `entry`IN('16513', '16514');

DELETE FROM `spell_ranks` WHERE `first_spell_id` = '84652';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('84652', '84652', '1'),
('84652', '84653', '2'),
('84652', '84654', '3');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-84652';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-84652', 'spell_rog_bandits_guile');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-65661';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-65661', 'spell_dk_threat_of_thassarian');

DELETE FROM `spell_ranks` WHERE `first_spell_id` = '77655';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('77655', '77655', '1'),
('77655', '77656', '2'),
('77655', '77657', '3');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-77655';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-77655', 'spell_sha_searing_flames');

DELETE FROM `spell_script_names` WHERE `spell_id` = '33757';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('33757', 'spell_sha_windfury_weapon');
UPDATE `spell_proc_event` SET `Cooldown`='0' WHERE (`entry`='33757');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-16180';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-16180', 'spell_sha_resurgence');

DELETE FROM `spell_ranks` WHERE `first_spell_id` = '79133';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('79133', '79133', '1'),
('79133', '79134', '2');
DELETE FROM `spell_script_names` WHERE `spell_id` = '-79133';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-79133', 'spell_rog_venomous_wounds');
