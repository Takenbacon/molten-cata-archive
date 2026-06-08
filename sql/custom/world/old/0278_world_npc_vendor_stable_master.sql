-- Vanity Pets - Rope Pet Leash added to 208 Stable Masters
REPLACE INTO `npc_vendor` SELECT `entry`, '0', '37460', '0', '0', '0', '1' FROM `creature_template` WHERE `subname` LIKE '%Stable Master%';
UPDATE `creature_template` SET `npcflag` = `npcflag`|'128' WHERE `subname` LIKE '%Stable Master%';
-- Npcs - Shecky Shrimpshoot will now sell food
REPLACE INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `type`) VALUES
('47337','0','159','0','0','0','1'),
('47337','0','1205','0','0','0','1'),
('47337','0','1645','0','0','0','1'),
('47337','0','1708','0','0','0','1'),
('47337','0','4470','0','0','0','1'),
('47337','0','4497','0','0','0','1'),
('47337','0','4499','0','0','0','1'),
('47337','0','4542','0','0','0','1'),
('47337','0','4601','0','0','0','1'),
('47337','0','37460','0','0','0','1');