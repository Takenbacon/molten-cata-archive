-- [SQL] [10438] Npcs - Tsul'Kalu spawned
UPDATE `creature_template` SET `minlevel` = 28, `maxlevel` = 28, `faction_A` = 189, `faction_H` = 189, `rank` = 4, `mindmg` = 30, `maxdmg` = 45, `attackpower` = 11, `dmg_multiplier` = 41.1, `baseattacktime` = 2000, `unit_flags` = 72, `family` = 9, `type` = 1, `WDBVerified` = 15595 WHERE `entry` = 51661;
DELETE FROM `creature` WHERE `id` = 51661;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(316902, 51661, 0, 1, 1, 0, 1, -11887, -185.924, 17.8688, 3.80383, 28800, 8, 0, 1464, 1512, 1, 0, 0, 0);