-- [SQL] [Kysio's report] Exploits - Rapier of the Gilnean Patriots will only work in Gilneas
DELETE FROM `spell_area` WHERE `spell` = '71388';
INSERT INTO `spell_area` (`spell`, `area`, `gender`) VALUES
('71388', '4714', '2');