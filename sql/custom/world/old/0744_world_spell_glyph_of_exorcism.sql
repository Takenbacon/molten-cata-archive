DELETE FROM `spell_script_names` WHERE `spell_id` = '54934';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('54934', 'spell_pal_glyph_of_exorcism');

DELETE FROM `spell_proc_event` WHERE `entry` = '54934';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask1`, `procFlags`, `CustomChance`) VALUES ('54934', '10', '2', '65536', '100');
