-- [SQL] [Implex' report] [10512] Npcs - Michelle De Rum added
UPDATE `creature_template` SET `minlevel` = '60', `maxlevel` = '60', `exp` = '1', `npcflag` = '4224', `mindmg` = '128', `maxdmg` = '192', `attackpower` = '48', `baseattacktime` = '2000', `WDBVerified` = '15595' WHERE `entry` = '52830';
DELETE FROM `creature` WHERE `id` = '52830';
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
('40652', '52830', '1', '1', '1', '38055', '1', '6678.74', '-4676.56', '721.797', '0.628318', '120', '0', '0', '6104', '0', '0', '0', '0', '0');
DELETE FROM `npc_vendor` WHERE `entry` = '52830';
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `type`) VALUES
('52830','0','69239','0','0','0','1');