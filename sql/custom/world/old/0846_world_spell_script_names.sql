-- [c++ and SQL] [406 port] [Blue's report] [9876] Alchemy - Transmute: Living Elements scripted
DELETE FROM `spell_script_names` WHERE `spell_id` = 78866;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(78866, "spell_gen_transmute_living_elements");
DELETE FROM `spell_loot_template` WHERE `entry` = 78866;