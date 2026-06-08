-- [SQL] [Blue's report] [14437] Professions - Vicious Embersilk Cape will now be available at Tailoring trainers
DELETE FROM `npc_trainer` WHERE `spell` = 99537;
INSERT INTO `npc_trainer` (`entry`, `spell`, `spellcost`, `reqskill`, `reqskillvalue`, `reqlevel`) VALUES
(5041, 99537, 150000, 197, 490, 0);