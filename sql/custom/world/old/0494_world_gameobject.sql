-- [SQL] [10972] Quests - Cheese for Glowergold: respawn of Aged Dalaran Limburger corrected
DELETE FROM `gameobject` WHERE `id` = 192825;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(57248, 192825, 571, 1, 1, 5875.03, 611.911, 651.151, -0.994837, 0, 0, 0, 0, 90, 100, 1),
(57249, 192825, 571, 1, 1, 5893.05, 600.164, 651.169, 0.314158, 0, 0, 0, 0, 90, 100, 1),
(50007, 192825, 571, 1, 1, 5889.29, 608.323, 662.808, 2.56563, 0, 0, 0, 0, 90, 100, 1);