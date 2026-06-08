DELETE FROM `spell_ranks` WHERE `first_spell_id` = '85099';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('85099', '85099', '1'),
('85099', '85100', '2');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-85099';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-85099', 'spell_warl_pandemic');


DELETE FROM `spell_ranks` WHERE `first_spell_id` = '52284';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('52284', '52284', '1'),
('52284', '81163', '2'),
('52284', '81164', '3');

UPDATE `spell_script_names` SET `spell_id`='139' WHERE (`spell_id`='-139') AND (`ScriptName`='spell_priest_renew');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-64127';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-64127', 'spell_pri_body_and_soul');

DELETE FROM `spell_script_names` WHERE `spell_id` = '55680';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('55680', 'spell_pri_glyph_of_prayer_of_healing');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-47569';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-47569', 'spell_pri_phantasm');


DELETE FROM `spell_script_names` WHERE `spell_id` IN('15286', '15290');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('15286', 'spell_pri_vampiric_embrace');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('15290', 'spell_pri_vampiric_embrace_target');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-31571';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-31571', 'spell_mage_arcane_potency');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-11175';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-11175', 'spell_mage_permafrost');

DELETE FROM `spell_script_names` WHERE `spell_id` = '20230';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('20230', 'spell_warr_retaliation');

DELETE FROM `spell_script_names` WHERE `spell_id` IN('56372', '56374', '56375');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
('56372', 'spell_mage_glyph_of_ice_block'),
('56374', 'spell_mage_glyph_of_icy_veins'),
('56375', 'spell_mage_glyph_of_polymorph');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-18119';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-18119', 'spell_warl_improved_soul_fire');

DELETE FROM `spell_script_names` WHERE (`ScriptName`='spell_warl_shadow_trance_proc');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
('-18094', 'spell_warl_shadow_trance_proc'),
('56218', 'spell_warl_shadow_trance_proc');

DELETE FROM `spell_script_names` WHERE `spell_id` = '63310';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('63310', 'spell_warl_glyph_of_shadowflame');

DELETE FROM `spell_script_names` WHERE `spell_id` IN('54832', '54845', '54846');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
('54832', 'spell_dru_glyph_of_innervate'),
('54845', 'spell_dru_glyph_of_starfire_proc'),
('54846', 'spell_dru_glyph_of_starfire');

DELETE FROM `spell_script_names` WHERE (`ScriptName`='spell_pri_vampiric_touch');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('34914', 'spell_pri_vampiric_touch');

UPDATE `spell_script_names` SET `ScriptName`='spell_pri_holy_world_sanctuary' WHERE (`spell_id`='88685') AND (`ScriptName`='spell_priest_holy_world_sanctuary');

DELETE FROM `spell_script_names` WHERE (`ScriptName`='spell_pri_inner_sanctum');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-14747', 'spell_pri_inner_sanctum');

DELETE FROM `spell_script_names` WHERE (`ScriptName`='spell_pri_serendipity');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-63730', 'spell_pri_serendipity');

DELETE FROM `spell_ranks` WHERE `first_spell_id` = '77755';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('77755', '77755', '1'),
('77755', '77756', '2');

DELETE FROM `spell_script_names` WHERE `spell_id` IN('-77755', '77762');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
('-77755', 'spell_sha_lava_surge'),
('77762', 'spell_sha_lava_surge_proc');

UPDATE `spell_script_names` SET `ScriptName`='spell_rog_burning_wounds' WHERE (`spell_id`='99174') AND (`ScriptName`='spell_rogue_burning_wounds');

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_rog_honor_among_thieves';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-51698', 'spell_rog_honor_among_thieves');

DELETE FROM `spell_script_names` WHERE (`ScriptName`='spell_dk_shadow_infusion');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-48965', 'spell_dk_shadow_infusion');
