DELETE FROM `spell_script_names` WHERE `spell_id` = '99202';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('99202', 'spell_sha_t12_elemental_2p_bonus');

DELETE FROM `spell_script_names` WHERE `spell_id` = '78674';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('78674', 'spell_dru_starsurge');

DELETE FROM `spell_script_names` WHERE `spell_id` = '96880';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('96880', 'spell_item_scales_of_life');

DELETE FROM `spell_script_names` WHERE `spell_id` = '67489';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('67489', 'spell_item_runic_healing_injector');

DELETE FROM `spell_script_names` WHERE `spell_id` = '45064';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('45064', 'spell_item_vessel_of_the_naaru');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-30293';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-30293', 'spell_warl_soul_leech');

DELETE FROM `spell_script_names` WHERE `spell_id` = '37381';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('37381', 'spell_warl_hun_t5_bonus');

DELETE FROM `spell_ranks` WHERE `first_spell_id` = '85106';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('85106', '85106', '1'),
('85106', '85107', '2'),
('85106', '85108', '3');
DELETE FROM `spell_script_names` WHERE `spell_id` = '-85106';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-85106', 'spell_warl_impending_doom');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-85112';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-85112', 'spell_warl_burning_embers');

DELETE FROM `spell_script_names` WHERE `spell_id` = '54815';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('54815', 'spell_dru_glyph_of_blodletting');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-30299';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-30299', 'spell_warl_nether_protection');

DELETE FROM `spell_ranks` WHERE `first_spell_id` = '79095';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('79095', '79095', '1'),
('79095', '79096', '2');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-79095';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-79095', 'spell_rog_restless_blades');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-14171';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-14171', 'spell_rog_serrated_blades');

DELETE FROM `spell_ranks` WHERE `first_spell_id` = '82898';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('82898', '82898', '1'),
('82898', '82899', '2');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-82898';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-82898', 'spell_hun_crouching_tiger_hidden_chimera');
