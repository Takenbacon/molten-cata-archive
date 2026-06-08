-- [SQL] [Blue's report] Quests - Minor Distractions corrected
SET @NPC_OKRIL_LON_SCOUT := 42228;
UPDATE `creature_template` SET `minlevel` = 55, `speed_run` = 1.14286, `unit_flags` = 32784, `dynamicflags` = 0, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_OKRIL_LON_SCOUT;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_OKRIL_LON_SCOUT;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_OKRIL_LON_SCOUT AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_OKRIL_LON_SCOUT, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 11, 80149, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Okril'lon Scout - On Aggro - Cast Throw Axe"),
(@NPC_OKRIL_LON_SCOUT, 0, 1, 0, 11, 0, 100, 1, 0, 0, 0, 0, 11, 77806, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Okril'lon Scout - On Spawn - Cast Stealth"),
(@NPC_OKRIL_LON_SCOUT, 0, 2, 0, 7, 0, 100, 1, 0, 0, 0, 0, 11, 77806, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Okril'lon Scout - On Evade - Cast Stealth"),
(@NPC_OKRIL_LON_SCOUT, 0, 3, 0, 2, 0, 100, 0, 0, 40, 14000, 14500, 11, 80576, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Okril'lon Scout - On 40% HP - Cast Shadowstep");
DELETE FROM `creature` WHERE `id` = @NPC_OKRIL_LON_SCOUT;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(163176, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -10910.5, -3310.31, 62.4706, 2.32129, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(163441, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -10892.5, -3439.08, 72.3877, 3.68265, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(163442, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -10881.5, -3466.34, 73.7245, 3.38594, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(163444, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -10926.7, -3285.37, 54.9434, 3.92699, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(163484, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -10954.1, -3315.91, 67.1762, 3.83972, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(163487, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -11058.6, -3291.07, 51.7319, 4.79965, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(163738, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -11153.5, -3468.27, 65.3899, 2.0231, 120, 8, 0, 2699, 0, 1, 0, 0, 0),
(163896, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -10963.3, -3358.43, 68.4534, 4.06662, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(163899, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -11085.2, -3302.6, 48.7728, 5.41052, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(164000, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -10954.7, -3279.98, 54.9143, 4.88692, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(164076, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -11265.7, -3522.12, 25.434, 0.289026, 120, 8, 0, 2699, 0, 1, 0, 0, 0),
(164155, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -11128.9, -3523.13, 65.3234, 2.14675, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(164174, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -11219, -3537.27, 30.5456, 2.13796, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(164175, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -10993.6, -3319.29, 67.3385, -2.08987, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(164187, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -11019.6, -3274.43, 55.0998, 4.60767, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(164197, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -11002.7, -3278.98, 54.921, -0.80732, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(164204, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -10994.9, -3321.55, 65.998, 4.20415, 120, 8, 0, 2699, 0, 1, 0, 0, 0),
(164264, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -10996.9, -3325.12, 65.3025, 1.0524, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(164270, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -11032.4, -3322.66, 64.3564, 5.63741, 120, 0, 0, 2699, 0, 0, 0, 0, 0),
(164295, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -11288.5, -3517.56, 25.9843, 0.0214811, 120, 8, 0, 2699, 0, 1, 0, 0, 0),
(164428, @NPC_OKRIL_LON_SCOUT, 0, 1, 1, 0, 1, -11152.7, -3470.01, 65.2794, 5.74213, 120, 0, 0, 2699, 0, 0, 0, 0, 0);