-- [SQL] [12812] Npcs - Sven Yorgen spawned
UPDATE `creature_template` SET `faction_A` = 1078, `faction_H` = 1078, `mindmg` = 31, `maxdmg` = 47, `attackpower` = 12, `baseattacktime` = 2000, `unit_flags` = 32768, `WDBVerified` = 15595 WHERE `entry` = 43861;
DELETE FROM `creature` WHERE `id` = 43861;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(316901, 43861, 0, 1, 1, 0, 1, -10761.7, 337.977, 37.8645, 5.2709, 120, 0, 0, 699, 0, 0, 0, 0, 0);