-- [SQL] [11090] [Kysio's report] Exploits - Zul'Aman Charms will only work inside the instance
DELETE FROM `spell_area` WHERE `spell` IN (43816, 43818, 43820, 43822);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`) VALUES
(43816, 3805, 0, 0, 0, 0, 2, 0),
(43818, 3805, 0, 0, 0, 0, 2, 0),
(43820, 3805, 0, 0, 0, 0, 2, 0),
(43822, 3805, 0, 0, 0, 0, 2, 0);