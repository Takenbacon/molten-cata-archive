-- [SQL] [13864] Npcs - Baelog spawned
UPDATE `creature_template` SET `faction_A` = 122, `faction_H` = 122, `mindmg` = 72, `maxdmg` = 107, `attackpower` = 27, `baseattacktime` = 2000, `unit_flags` = 256, `WDBVerified` = 15595 WHERE `entry` = 46853;
DELETE FROM `creature` WHERE `id` = 46853;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(190917, 46853, 0, 1, 1, 0, 1, -7003.83, -2535.6, 241.796, 1.58825, 120, 0, 0, 1194, 0, 0, 0, 0, 0);