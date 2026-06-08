-- [SQL] [Blue's report] [12947] Quests - The Bait for Lar'korwi fixed
-- [SQL] Quests - The Fare of Lar'korwi fixed
-- [SQL] Quests - The Scent of Lar'korwi fixed
DELETE FROM `creature` WHERE `id` = 9619;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(560063, 9619, 1, 1, 1, 8832, 1, -7855.46, -2102.51, -266.922, 1.69297, 120, 0, 0, 2384, 1864, 0, 0, 0, 0);