-- [SQL] [12296] Npcs - Olaf spawned
UPDATE `creature_template` SET `faction_A` = 122, `faction_H` = 122, `baseattacktime` = 2000, `unit_flags` = 256, `WDBVerified` = 15595 WHERE `entry` = 46854;
DELETE FROM `creature` WHERE `id` = 46854;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(190918, 46854, 0, 1, 1, 0, 1, -7006, -2534.12, 241.796, 0.349066, 120, 0, 0, 7960, 0, 0, 0, 0, 0);