-- [Bug 8838] Reins of the Kor'kron Annihilator added to guild vendors
DELETE FROM `npc_vendor` WHERE `item` = '67107';
INSERT INTO `npc_vendor` (`entry`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
('46572','67107','0','0','0'),
('51496','67107','0','0','0'),
('51512','67107','0','0','0'),
('52268','67107','0','0','0'),
('51502','67107','0','0','0'),
('51503','67107','0','0','0');