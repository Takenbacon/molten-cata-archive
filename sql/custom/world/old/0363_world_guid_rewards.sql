-- [SQL] [9445] Guild - Reins of the Golden King is now sold by Guild Vendors
DELETE FROM `guild_rewards` WHERE `entry` = '62298';
INSERT INTO `guild_rewards` (`entry`, `price`, `achievement`, `standing`, `raceMask`, `order`) VALUES
('62298', '15000000', '4912', '7', '2098253', '39');
DELETE FROM `npc_vendor` WHERE `item` = '62298';
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `type`) VALUES
('46602','0','62298','0','0','0','1'),
('51512','0','62298','0','0','0','1'),
('52268','0','62298','0','0','0','1'),
('51495','0','62298','0','0','0','1'),
('51504','0','62298','0','0','0','1'),
('51501','0','62298','0','0','0','1');