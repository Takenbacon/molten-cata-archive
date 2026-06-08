-- [SQL] [9612] Quests - Into the Dragon's Mouth fixed
-- [SQL] Quests - The Swift, the Fierce, and the Stout fixed
DELETE FROM `creature` WHERE `id` IN (46654, 46664);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(161536, 46654, 0, 1, 1, 0, 1, -6989.34, -3940.96, 263.972, 2.53073, 120, 0, 0, 77490, 0, 0, 0, 0, 0),
(400000, 46654, 0, 1, 1, 0, 1, -7036.01, -2552.21, 252.401, 5.58505, 120, 0, 0, 77490, 0, 0, 0, 0, 0),
(6448, 46664, 0, 1, 1, 0, 1, -6463.344, -2482.505, 305.872, 0.021, 300, 0, 0, 1848, 0, 0, 0, 0, 0),
(308098, 46664, 0, 1, 1, 35215, 2, -7006.38, -3344.42, 241.792, 0.78, 120, 0, 0, 1848, 0, 0, 0, 0, 0);