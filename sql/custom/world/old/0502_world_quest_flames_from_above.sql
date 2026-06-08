-- [Kysio's report] [9498] Quests - Flames from Above scripted
SET @ENTRY_EMERALD_FLAMEWEAVER := 40856;
SET @GO_ENTRY := 301051;
SET @SPELL_DRAKE_BREATH := 76205; 
SET @QUEST := 25574;
SET @OGUID := 40012;
DELETE FROM `gameobject` WHERE `id` = @GO_ENTRY;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@OGUID+0, @GO_ENTRY, 1, 1, 1, 5763.12, -3296.97, 1604.6, 6.14882, 0, 0, 0.0671326, -0.997744, 90, 255, 1);
DELETE FROM `creature` WHERE `id` = @ENTRY_EMERALD_FLAMEWEAVER;
UPDATE `creature_template` SET `minlevel` = 81, `maxlevel` = 81, `exp` = 3, `faction_A` = 7, `faction_H` = 7, `mindmg` = 1, `baseattacktime` = 2000, `WDBVerified` = 15595, `InhabitType` = 7, `AIName` = "SmartAI" WHERE `entry` = @ENTRY_EMERALD_FLAMEWEAVER;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @ENTRY_EMERALD_FLAMEWEAVER AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY_EMERALD_FLAMEWEAVER, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 33, @ENTRY_EMERALD_FLAMEWEAVER, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Emerald Flameweaver - Just Summoned - KC"),
(@ENTRY_EMERALD_FLAMEWEAVER, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 53, 1, @ENTRY_EMERALD_FLAMEWEAVER, 0, @QUEST, 120000, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Emerald Flameweaver - On Just Summoned - Start WP"),
(@ENTRY_EMERALD_FLAMEWEAVER, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_DRAKE_BREATH, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Emerald Flameweaver - On Just Summoned - Cast Emerald Flameweaver Drake Breath"),
(@ENTRY_EMERALD_FLAMEWEAVER, 0, 3, 4, 40, 0, 100, 0, 6, 0, 0, 0, 11, @SPELL_DRAKE_BREATH, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Emerald Flameweaver - On WP 6 Reached - Cast Emerald Flameweaver Drake Breath"),
(@ENTRY_EMERALD_FLAMEWEAVER, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 3000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Emerald Flameweaver - On WP 6 Reached - Delayed Despawn");
DELETE FROM `waypoints` WHERE `entry` = @ENTRY_EMERALD_FLAMEWEAVER;
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(@ENTRY_EMERALD_FLAMEWEAVER, 1, 5755.74, -3301.07, 1604.59, "Emerald Flameweaver WP 1"),
(@ENTRY_EMERALD_FLAMEWEAVER, 2, 5761.17, -3310.05, 1611.23, "Emerald Flameweaver WP 2"),
(@ENTRY_EMERALD_FLAMEWEAVER, 3, 5774.52, -3306.65, 1611.97, "Emerald Flameweaver WP 3"),
(@ENTRY_EMERALD_FLAMEWEAVER, 4, 5771.87, -3295.59, 1616.14, "Emerald Flameweaver WP 4"),
(@ENTRY_EMERALD_FLAMEWEAVER, 5, 5761.70, -3286.94, 1609.96, "Emerald Flameweaver WP 5"),
(@ENTRY_EMERALD_FLAMEWEAVER, 6, 5760.41, -3299.26, 1604.59, "Emerald Flameweaver WP 6");
DELETE FROM `spell_target_position` WHERE `id` = @SPELL_DRAKE_BREATH;
INSERT INTO `spell_target_position` (`id`, `effIndex`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(@SPELL_DRAKE_BREATH, 0, 1, 5762.917969, -3286.747314, 1604.600830, 2.187412);