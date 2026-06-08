-- [SQL] [Implex' report] [10718] Quests - Need to Know fixed
DELETE FROM `gameobject` WHERE `id` = 188677;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(40000, 188677, 571, 1, 1, 2567.54, -388.427, 3.59409, 1.38842, 0, 0, 0.639778, 0.76856, 10, 100, 1);
UPDATE `gameobject_template` SET `flags` = 4 WHERE `entry` = 188677;