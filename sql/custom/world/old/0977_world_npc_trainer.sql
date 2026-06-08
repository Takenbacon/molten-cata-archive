-- [SQL] [Blue's report] [13967] Inscription - Jo'mah and Catarina Stanford will now teach Vicious Charm of Triumph, Vicious Eyeball of Dominance and Vicious Jawbone of Conquest
DELETE FROM `npc_trainer` WHERE `spell` IN (99547, 99548, 99549);
INSERT INTO `npc_trainer` (`entry`, `spell`, `spellcost`, `reqskill`, `reqskillvalue`, `reqlevel`) VALUES
(25263, 99547, 120000, 773, 510, 0),
(25263, 99548, 120000, 773, 510, 0),
(25263, 99549, 120000, 773, 510, 0);