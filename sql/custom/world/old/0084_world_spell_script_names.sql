DELETE FROM `spell_script_names` WHERE `spell_id` = 76669;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (76669, 'spell_pal_illuminated_healing');

DELETE FROM `spell_proc_event` WHERE `entry` = 76669;
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`)
VALUES
  (76669, 10, 0xC0008000, 0x10000, 0x44600);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (20473, -20473);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (20473, 'spell_pal_holy_shock');
