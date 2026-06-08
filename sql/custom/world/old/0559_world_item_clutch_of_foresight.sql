-- [SQL] Item - Clutch of Foresight will now generate a high amount of threat as intented
DELETE FROM `spell_threat` WHERE `entry` = 29443;
INSERT INTO `spell_threat` (`entry`, `flatMod`, `pctMod`, `apPctMod`) VALUES
(29443, 300, 0, 0);