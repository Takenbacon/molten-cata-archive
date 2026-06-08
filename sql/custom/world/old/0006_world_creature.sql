-- Npcs - Wintergrasp Quartermaster are now spawned by default until Wintergrasp is enabled
SET @CGUID := 5013966;
DELETE FROM `creature` WHERE `id` IN (39173, 32294, 39172);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@CGUID+0, 39173, 571, 1, 1, 31347, 0, 5372.67, 2786.74, 409.442, 2.80998, 90, 0, 0, 12600, 0, 0, 0, 0, 0),
(@CGUID+1, 32294, 571, 1, 1, 27894, 0, 5374.57, 2790.78, 409.323, 2.72271, 90, 0, 0, 12600, 0, 0, 0, 0, 0),
(@CGUID+2, 39172, 571, 1, 1, 31346, 0, 5372.67, 2786.74, 409.442, 2.80998, 90, 0, 0, 12600, 0, 0, 0, 0, 0);