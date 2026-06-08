DELETE FROM `spell_ranks` WHERE `first_spell_id` = '82748';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('82748', '82748', '1'),
('82748', '82749', '2');

DELETE FROM `spell_script_names` WHERE `spell_id` = '83381';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('83381', 'spell_hun_killing_streak');
