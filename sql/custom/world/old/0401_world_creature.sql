-- [SQL] [Implex' report] [10466] Cooking - Mrs. Gant <Cooking Trainer & Supplies> spawned
UPDATE `creature_template` SET `minlevel` = '45', `maxlevel` = '45', `faction_A` = '120', `faction_H` = '120', `npcflag` = '209', `mindmg` = '66', `maxdmg` = '99', `attackpower` = '25', `baseattacktime` = '2000', `unit_flags` = '512', `WDBVerified` = '15595' WHERE `entry` = '54232';
DELETE FROM `creature` WHERE `id`='54232';
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
('7260997', '54232', '0', '1', '1', '38697', '1', '-14429.8', '423.762', '4.24357', '2.63545', '90', '0', '0', '3696', '0', '0', '0', '0', '0');
DELETE FROM `npc_vendor` WHERE `entry` = '54232';
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `type`) VALUES
('54232','0','159','0','0','0','1'),
('54232','0','2678','0','0','0','1'),
('54232','0','16767','1','3600','0','1'),
('54232','0','21099','0','0','0','1'),
('54232','0','21219','0','0','0','1'),
('54232','0','30817','0','0','0','1');
DELETE FROM `npc_trainer` WHERE `entry` = '54232';
INSERT INTO `npc_trainer` (`entry`, `spell`) VALUES
('54232', '-5036');