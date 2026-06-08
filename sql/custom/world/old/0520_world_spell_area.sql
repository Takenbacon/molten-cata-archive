-- [SQL] [Implex' report] [11090] Exploits - Charm of the Bloodletter will only work in Zul'Aman
DELETE FROM `spell_area` WHERE `spell` = 43816;
INSERT INTO `spell_area` (`spell`, `area`, `gender`) VALUES
(43816, 3805, 2);