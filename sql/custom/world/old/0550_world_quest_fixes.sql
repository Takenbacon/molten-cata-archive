-- (10691) Ice and Fire
DELETE FROM `creature` WHERE `id` IN('808', '37112');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('252', '808', '0', '1', '1', '0', '0', '-6502.4', '304.679', '370.251', '1.18682', '120', '0', '0', '1', '0', '0', '0', '0', '0');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('253', '37112', '0', '1', '1', '0', '0', '-6492.64', '323.155', '368.872', '4.18006', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- (10620) Doin' De E'ko Magic
DELETE FROM `creature` WHERE `id` = '48765';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('254', '48765', '1', '1', '1', '0', '0', '6391.32', '-2770.8', '587.536', '0.383972', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- (10778) Archmage Galus respawn time reduced
UPDATE `creature` SET `spawntimesecs`='360' WHERE (`id`='47537');

-- (10831) Tua'kea's Crab Traps respawn time reduced
UPDATE `gameobject` SET `spawntimesecs`='240' WHERE (`id`='188359');
