-- Generic - Constriction Totem Aura will no longer be stuck on players
DELETE FROM `spell_area` WHERE `spell` = '77311';
INSERT INTO `spell_area` (`spell`, `area`, `gender`) VALUES
('77311', '5097', '2');