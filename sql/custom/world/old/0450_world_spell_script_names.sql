DELETE FROM `spell_script_names` WHERE `spell_id` = '99174';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('99174', 'spell_rogue_burning_wounds');

DELETE FROM `spell_proc_event` WHERE `entry` = '99174';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `procFlags`, `procEx`, `CustomChance`) VALUES ('99174', '9', '20', '2', '100');
