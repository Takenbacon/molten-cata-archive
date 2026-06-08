DELETE FROM `spell_group_stack_rules` WHERE `group_id` = '2102';
INSERT INTO `spell_group_stack_rules` (`group_id`, `stack_rule`) VALUES ('2102', '2');

DELETE FROM `spell_group` WHERE `id` = '2102';
INSERT INTO `spell_group` (`id`, `spell_id`, `comment`) VALUES ('2102', '11366', 'Pyroblast and Pyroblast!'),
('2102', '92315', 'Pyroblast! and Pyroblast');
