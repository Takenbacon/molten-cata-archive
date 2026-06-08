-- [SQL] [Kysio's report] Npcs - Azralon the Gatekeeper spawn point corrected
UPDATE `creature_template` SET `minlevel` = 82, `maxlevel` = 82, `faction_A` = 2146, `faction_H` = 2146, `InhabitType` = 3, `WDBVerified` = 15595 WHERE `entry` = 40814;
DELETE FROM `creature` WHERE `id` = 40814;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(6389399, 40814, 1, 1, 1, 0, 1, 4273.58, -3363.61, 1017.97, 3.735, 90, 0, 0, 357432, 0, 0, 0, 0, 0);