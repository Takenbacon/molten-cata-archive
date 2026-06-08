-- [SQL] [Implex' report] [11561] Npcs - Arcanist Uovril spawned
UPDATE `creature_template` SET `npcflag` = 384, `flags_extra` = 2 WHERE `entry` = 37942;
DELETE FROM `creature` WHERE `id` = 37942;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(4761, 37942, 571, 1, 1, 0, 0, 5765.45, 734.38, 653.748, 2.7227, 300, 0, 0, 10080, 17628, 0, 0, 0, 0);