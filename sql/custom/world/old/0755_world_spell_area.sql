-- [SQL] [Kysio's report] Items - Frenzyheart Fury and Oracle Ownage have been limited to Sholazar Basin
DELETE FROM `spell_area` WHERE `spell` IN (59776, 59755);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`) VALUES
(59776, 3711, 0, 0, 0, 0, 2, 0),
(59755, 3711, 0, 0, 0, 0, 2, 0);