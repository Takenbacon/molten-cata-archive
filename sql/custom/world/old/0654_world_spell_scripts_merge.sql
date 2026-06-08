DELETE FROM `spell_ranks` WHERE `first_spell_id` = '82984';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('82984', '82984', '1'),
('82984', '82988', '2');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-82984';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-82984', 'spell_sha_telluric_currents');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-51562';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-51562', 'spell_sha_tidal_waves');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-88756';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-88756', 'spell_sha_rolling_thunder');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-30881';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-30881', 'spell_sha_nature_guardian');

DELETE FROM `spell_script_names` WHERE `spell_id` = '55440';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('55440', 'spell_sha_glyph_of_healing_wave');

DELETE FROM `spell_ranks` WHERE `first_spell_id` = '77794';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('77794', '77794', '1'),
('77794', '77795', '2'),
('77794', '77796', '3');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-77794';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-77794', 'spell_sha_focused_insight');


DELETE FROM `spell_ranks` WHERE `first_spell_id` = '86183';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('86183', '86183', '1'),
('86183', '86184', '2'),
('86183', '86185', '3');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-86183';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-86183', 'spell_sha_feedback');

DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_item_scroll_of_recall';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
('48129', 'spell_item_scroll_of_recall'),
('60320', 'spell_item_scroll_of_recall'),
('60321', 'spell_item_scroll_of_recall');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-34497';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-34497', 'spell_hun_thrill_of_the_hunt');

DELETE FROM `spell_script_names` WHERE `spell_id` = '49821';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('49821', 'spell_pri_mind_sear');

DELETE FROM `spell_script_names` WHERE `spell_id` = '28305';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('28305', 'spell_pri_mana_leech');

DELETE FROM `spell_script_names` WHERE `spell_id` = '53434';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('53434', 'spell_hun_target_only_pet_and_owner');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-19572';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-19572', 'spell_hun_improved_mend_pet');

DELETE FROM `spell_script_names` WHERE `spell_id` = '58387';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('58387', 'spell_warr_glyph_of_sunder_armor');

DELETE FROM `spell_script_names` WHERE (`ScriptName`='spell_warr_sword_and_board');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-46951', 'spell_warr_sword_and_board');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-84583';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-84583', 'spell_warr_lambs_to_the_slaughter');

DELETE FROM `spell_ranks` WHERE `first_spell_id` = '86181';
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`) VALUES
('86181', '86181', '1'),
('86181', '86209', '2');

DELETE FROM `spell_script_names` WHERE `spell_id` = '-86181';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-86181', 'spell_mage_nether_vortex');
