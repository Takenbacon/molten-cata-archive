-- [SQL] [Kysio's report] Quests - Enter the Dragon Queen fixed
UPDATE `creature_template` SET `faction_A` = '2328', `faction_H` = '2328', `mindmg` = '500', `maxdmg` = '750', `attackpower` = '187', `dmg_multiplier` = '35', `unit_flags` = '33536', `WDBVerified` = '15595' WHERE `entry` = '49417';
DELETE FROM `creature` WHERE `id` = '49417';
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`AreaID`) VALUES
('6398510', '49417', '0', '1', '1', '0', '1', '-2730.34', '-3220.94', '178.967', '0', '120', '0', '0', '774900', '0', '0', '0', '0', '0', '5699'),
('6398511', '49417', '0', '1', '2', '0', '1', '-4557.08', '-4180.91', '328.352', '1.656', '120', '0', '0', '774900', '0', '0', '0', '0', '0', '5473');