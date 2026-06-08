-- [SQL] [Implex' report] [10009] Generic - Mailboxes added to Stormwind's Dwarven District
DELETE FROM `gameobject` WHERE `id` = '197186' AND `guid` IN ('137', '138');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
('137','197186','0','1','1','-8357.407','616.678','95.459','2.347','0','0','0.922117','0.386911','120','0','1','0'),
('138','197186','0','1','1','-8353.308','645.379','95.408','5.003','0','0','0.597303','-0.802016','120','0','1','0');