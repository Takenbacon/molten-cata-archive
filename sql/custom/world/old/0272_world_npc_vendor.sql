-- [SQL] [Kaer's report] Npcs - Private Jackson will now provide a vast choice of blades
DELETE FROM `npc_vendor` WHERE `entry` = '43948';
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
('43948','0','851','0','0','0'),
('43948','0','922','0','0','0'),
('43948','0','923','0','0','0'),
('43948','0','1198','0','0','0'),
('43948','0','2024','0','0','0'),
('43948','0','2027','0','0','0'),
('43948','0','2207','0','0','0'),
('43948','0','2208','0','0','0'),
('43948','0','2209','0','0','0');