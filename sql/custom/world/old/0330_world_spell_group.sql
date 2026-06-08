-- [SQL] [Kysio's report] Alchemy - Flask of the North now counts as both a Battle and Guardian elixir
DELETE FROM `spell_group` WHERE `spell_id` IN ('79637', '79638', '79639', '79640', '67016', '67017', '67018');
INSERT INTO `spell_group` (`id`, `spell_id`, comment) VALUES
('1','79638','Flask of Enhancement'),
('2','79638','Flask of Enhancement'),
('1','79639','Flask of Enhancement'),
('2','79639','Flask of Enhancement'),
('1','79640','Flask of Enhancement'),
('2','79640','Flask of Enhancement'),
('1','67016','Flask of the North'),
('2','67016','Flask of the North'),
('1','67017','Flask of the North'),
('2','67017','Flask of the North'),
('1','67018','Flask of the North'),
('2','67018','Flask of the North');