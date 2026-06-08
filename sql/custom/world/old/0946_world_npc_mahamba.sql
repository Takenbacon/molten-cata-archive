-- [SQL] [10437] Npcs - Mahamba spawned
UPDATE `creature_template` SET `minlevel` = 28, `maxlevel` = 28, `faction_A` = 189, `faction_H` = 189, `speed_run` = 0.992063, `mindmg` = 33, `maxdmg` = 49, `attackpower` = 12, `dmg_multiplier` = 37.6, `baseattacktime` = 2000, `WDBVerified` = 15595 WHERE `entry` = 51662;
DELETE FROM `creature` WHERE `id` = 51662;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(316903, 51662, 0, 1, 1, 0, 1, -11858.7, -470.909, 12.8289, 0.267904, 28800, 8, 0, 1464, 1512, 1, 0, 0, 0);