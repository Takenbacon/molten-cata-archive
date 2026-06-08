-- [SQL] [11778] Enchanting - Maelstrom Shatter added to trainers
DELETE FROM `npc_trainer` WHERE `spell` = 104698;
INSERT INTO `npc_trainer` (`entry`, `spell`, `spellcost`, `reqskill`, `reqskillvalue`, `reqlevel`) VALUES
(5038, 104698, 30000, 333, 515, 0);