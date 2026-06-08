-- [SQL] [Blue's report] Professions - Enchant Boots - Lesser Accuracy added to trainers
DELETE FROM `npc_trainer` WHERE `spell` = 63746;
INSERT INTO `npc_trainer` (`entry`, `spell`, `spellcost`, `reqskill`, `reqskillvalue`, `reqlevel`) VALUES
(5038, 63746, 5000, 333, 225, 0);