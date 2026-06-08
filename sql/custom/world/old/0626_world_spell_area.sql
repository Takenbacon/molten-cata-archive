-- [SQL] [Kysio's report] Instances - Ahn'Qiraj: C'thun's Digestive Acid is now removed when zoning out of Ahn'Qiraj
DELETE FROM `spell_area` WHERE `spell` = 26476;
INSERT INTO `spell_area` (`spell`, `area`, `gender`, `autocast`) VALUES
(26476, 3428, 2, 0);