-- [SQL] [Implex' report] [10766] Winstone Wolfe and Fahrad spawned
-- [SQL] [Implex' report] Quests - Junkboxes Needed fixed
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `npcflag` = `npcflag`|2, `speed_walk` = 1, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `InhabitType` = 3 WHERE `entry` = 7323;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `npcflag` = `npcflag`|2, `speed_walk` = 1, `mindmg` = 550, `maxdmg` = 950, `dmg_multiplier` = 7 WHERE `entry` = 6707;
DELETE FROM `creature` WHERE `id` IN (7323, 6707);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(40599, 7323, 0, 1, 1, 7011, 1, 23.7691, -1622.14, 197.632, 4.67748, 90, 0, 0, 13771, 0, 0, 0, 0, 0),
(40600, 6707, 0, 1, 1, 5528, 1, 0.704047, -1581.18, 203.877, 1.5708, 90, 0, 0, 14301, 0, 0, 0, 0, 0);
DELETE FROM `creature_questrelation` WHERE `quest` = 8249;
INSERT INTO `creature_questrelation` (`id`, `quest`) VALUES
(7323, 8249);
DELETE FROM `creature_involvedrelation` WHERE `quest` = 8249;
INSERT INTO `creature_involvedrelation` (`id`, `quest`) VALUES
(6707, 8249),
(7323, 8249);

-- [SQL] [Implex' report] [11132] Quests - Junkboxes Needed class restrictions removed
UPDATE `quest_template` SET `RequiredClasses` = 0 WHERE `Id` = 8249;