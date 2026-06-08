-- [SQL] [Blue's report] Professions - Vicious Hide Cloak and Vicious Fur Cloak added to Leatherworking trainers
DELETE FROM `npc_trainer` WHERE `entry` = 5040 AND `spell` IN (99535, 99536);
INSERT INTO `npc_trainer` (`entry`, `spell`, `spellcost`, `reqskill`, `reqskillvalue`, `reqlevel`) VALUES
(5040, 99535, 100000, 165, 500, 0),
(5040, 99536, 100000, 165, 500, 0);