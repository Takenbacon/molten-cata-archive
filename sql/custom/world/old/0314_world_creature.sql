-- [SQL] [Internal] fixed a typo with old missing comma related to sql 0030
DELETE FROM `creature` WHERE `id` IN (47294, 48557);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(295140, 48557, 0, 1, 1, 0, 2, -110.026, 2158.99, 155.762, 6.17846, 300, 0, 0, 19372, 0, 0, 0, 0, 0);