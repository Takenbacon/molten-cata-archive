-- [SQL] General - A duplicate Stormwind Portal in Hellfire Peninsula removed (Feedback #4778)
DELETE FROM `gameobject` WHERE guid IN (170, 164, 68912);
DELETE FROM `gameobject` WHERE `id` = 209081;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(68912, 209081, 530, 1, 1, -161.326, 963.606, 54.295, 1.571, 0, 0, 0.707102, 0.707111, 300, 0, 1);