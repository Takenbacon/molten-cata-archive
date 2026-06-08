DELETE FROM `spell_script_names` WHERE `spell_id` = '86346';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('86346', 'spell_warr_colossus_smash');

DELETE FROM `spell_proc_event` WHERE `entry` = '89003';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask1`, `procFlags`, `CustomChance`) VALUES ('89003', '4', '1073741824', '16', '100');
