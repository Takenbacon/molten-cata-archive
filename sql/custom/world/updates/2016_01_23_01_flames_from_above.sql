-- CleanUp
SET @ENTRY_EMERALD_FLAMEWEAVER := 40856;
SET @GO_ENTRY := 203087;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @ENTRY_EMERALD_FLAMEWEAVER AND `source_type` = 0;
DELETE FROM `waypoints` WHERE `entry` = @ENTRY_EMERALD_FLAMEWEAVER;
DELETE FROM `spell_target_position` WHERE `id` = 76205;
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='76212');

-- Add data
DELETE FROM `gameobject_template` WHERE `entry` = 301051;
DELETE FROM `gameobject` WHERE `id` = @GO_ENTRY;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(NULL, @GO_ENTRY, 1, 1, 1, 5763.12, -3296.97, 1604.6, 6.14882, 0, 0, 0.0671326, -0.997744, 90, 0, 1);


UPDATE `creature_template` SET `minlevel` = 81, `maxlevel` = 81, `exp` = 3, `faction_A` = 7, `faction_H` = 7, `mindmg` = 1, `baseattacktime` = 2000, `WDBVerified` = 15595, `InhabitType` = 7, `ScriptName` = "npc_emerald_flameweaver" WHERE `entry` = @ENTRY_EMERALD_FLAMEWEAVER;


DELETE FROM `spell_target_position` WHERE `id` IN (76212, 76205);
INSERT INTO `spell_target_position` (`id`, `effIndex`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(76212, 0, 1, 5725.01, -3305.924, 1625.708, 6.016933),
(76205, 0, 1, 5760.542, -3285.057, 1604.673, 6.016933);


DELETE FROM waypoint_spline_data WHERE c_entry = @ENTRY_EMERALD_FLAMEWEAVER;
INSERT INTO waypoint_spline_data (c_entry, path_id, wp_id, position_x, position_y, position_z) VALUES
(@ENTRY_EMERALD_FLAMEWEAVER, 1, 0, 5761.196, -3287.415, 1611.663),
(@ENTRY_EMERALD_FLAMEWEAVER, 1, 1, 5766.298, -3290.731, 1616.272),
(@ENTRY_EMERALD_FLAMEWEAVER, 1, 2, 5768.874, -3298.884, 1620.067),
(@ENTRY_EMERALD_FLAMEWEAVER, 1, 3, 5772.097, -3310.894, 1623.150),
(@ENTRY_EMERALD_FLAMEWEAVER, 1, 4, 5758.483, -3328.623, 1639.484);

REPLACE INTO `gameobject_template` (`entry`, `type`, `name`, `faction`, `data0`, `data1`) VALUES ('203087', '8', 'Infiltrators\' Camp Focus', '35', '1658', '30');