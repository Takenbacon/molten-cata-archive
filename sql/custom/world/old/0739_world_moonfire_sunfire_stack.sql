DELETE FROM `spell_group` WHERE `id` = '2100';
INSERT INTO `spell_group` (`id`, `spell_id`, `comment`) VALUES ('2100', '8921', 'Moonfire and Sunfire');
INSERT INTO `spell_group` (`id`, `spell_id`, `comment`) VALUES ('2100', '93402', 'Sunfire and Moonfire');

DELETE FROM `spell_group_stack_rules` WHERE `group_id` = '2100';
INSERT INTO `spell_group_stack_rules` (`group_id`, `stack_rule`) VALUES ('2100', '2');
