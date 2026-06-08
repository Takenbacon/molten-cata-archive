-- [SQL] Warlock - Old version of Hellfire (Demonology) removed (Feedback #5925)
DELETE FROM `npc_trainer` WHERE `spell` IN (1949, 85403);
INSERT INTO `npc_trainer` (`entry`, `spell`, `spellcost`, `reqskill`, `reqskillvalue`, `reqlevel`) VALUES
(6251, 1949, 7500, 0, 0, 30),
(200010, 1949, 7500, 0, 0, 30);