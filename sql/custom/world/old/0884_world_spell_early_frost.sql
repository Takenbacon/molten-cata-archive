DELETE FROM `spell_ranks` WHERE `first_spell_id` = '83049';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('83049', '83049', '1'),
('83049', '83050', '2');

DELETE FROM `spell_script_names` WHERE `spell_id` IN ('83049', '83050');
