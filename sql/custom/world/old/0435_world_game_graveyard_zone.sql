-- [c++ & SQL] [9906] General - Northern Stranglethorn and Cape of Stranglethorn graveyards have been fixed
DELETE FROM `game_graveyard_zone` WHERE `id` IN ('109', '389');
INSERT INTO `game_graveyard_zone` (`id`, `ghost_zone`, `faction`) VALUES
('109', '214', '0'),
('109', '5287', '0'),
('109', '5339', '0'),
('389', '33', '0'),
('389', '214', '0'),
('389', '5339', '0');