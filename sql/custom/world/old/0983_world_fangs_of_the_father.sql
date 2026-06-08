DELETE FROM `spell_proc_event` WHERE `entry` = '109949';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `procFlags`) VALUES ('109949', '8', '4063232', '134217737', '87376');

DELETE FROM `spell_script_names` WHERE `spell_id` = '109939';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('109939', 'spell_itemset_fangs_of_the_father');
