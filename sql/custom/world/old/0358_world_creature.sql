-- [SQL] [Kysio's report] Quests - Uther's Blessing fixed
DELETE FROM `creature` WHERE `id`='1854';
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
('10005', '1854', '0', '1', '1', '11395', '1', '990.127', '-1820.29', '80.4872', '3.79717', '90', '0', '0', '3101', '4578', '0', '0', '0', '0');