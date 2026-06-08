DELETE FROM spell_script_names WHERE spell_id = '-47509';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('-47509', 'spell_pri_divine_aegis');

DELETE FROM `spell_proc_event` WHERE `entry` IN('47509', '47511', '47515');
INSERT INTO `spell_proc_event` (`entry`, `procEx`) VALUES ('47509', '2'),
('47511', '2'),
('47515', '2');
