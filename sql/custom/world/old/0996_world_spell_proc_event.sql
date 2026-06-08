-- Intervene (Pet Tenacity) will be removed after absorbed attack
DELETE FROM `spell_proc_event` WHERE `entry` = '53476';
INSERT INTO `spell_proc_event` (`entry`, `procFlags`, `procEx`) VALUES ('53476', '139944', '3');
