-- [SQL] [Bug 9037] Npcs - Donni Anthania is now in Elwynn Forest and her cats allow to complete a pet Achievement
DELETE FROM `creature` WHERE `id`='6367';
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
('500011', '6367', '0', '1', '1', '5086', '0', '-9176.5', '0.704102', '80.4761', '5.79449', '90', '0', '0', '102', '0', '0');