DELETE FROM `spell_ranks` WHERE `spell_id` IN('74553', '74554', '74555');
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('746', '74553', '17'),
('746', '74554', '18'),
('746', '74555', '19');
