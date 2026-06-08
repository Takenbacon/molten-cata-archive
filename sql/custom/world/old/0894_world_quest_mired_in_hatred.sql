-- [SQL] [Blue's report] [11466] Quests - Mired in Hatred scripted
SET @NPC_MOULDERING_MIREBEAST := 41424;
SET @NPC_UNSTABLE_MUSHROOM := 42835;
SET @SPELL_SUMMON_UNSTABLE_MUSHROOM := 79825;
SET @SPELL_UNSTABLE_CLOUD := 79826;
UPDATE `creature_template` SET `minlevel` = 24, `maxlevel` = 25, `faction_A` = 14, `faction_H` = 14, `speed_walk` = 0.8, `mindmg` = 31, `maxdmg` = 47, `attackpower` = 12, `baseattacktime` = 2000, `unit_flags` = 67141648, `WDBVerified` = 15595, `AIName` = 'SmartAI' WHERE `entry` = @NPC_MOULDERING_MIREBEAST;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = @NPC_UNSTABLE_MUSHROOM;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_MOULDERING_MIREBEAST, @NPC_UNSTABLE_MUSHROOM);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_MOULDERING_MIREBEAST, @NPC_UNSTABLE_MUSHROOM);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_MOULDERING_MIREBEAST, 0, 0, 0, 0, 0, 100, 0, 3000, 3000, 45000, 45000, 11, @SPELL_SUMMON_UNSTABLE_MUSHROOM, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Mouldering Mirebeast - IC - Cast Summon Unstable Mushroom"),
(@NPC_UNSTABLE_MUSHROOM, 0, 0, 0, 0, 0, 100, 0, 1000, 1000, 45000, 45000, 11, @SPELL_UNSTABLE_CLOUD, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Unstable Mushroom - IC - Cast Unstable Cloud"),
(@NPC_UNSTABLE_MUSHROOM, 0, 1, 0, 1, 0, 100, 1, 16000, 16000, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Unstable Mushroom - OOC - Despawn");
DELETE FROM `creature` WHERE `id` IN (@NPC_MOULDERING_MIREBEAST, @NPC_UNSTABLE_MUSHROOM);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(186005, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3050.09, -2554.5, 9.1671, 0.838187, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(186004, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -2958.84, -2546.94, 27.0619, 0.160971, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185990, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3010.61, -2509.28, 11.0591, 3.91541, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185967, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3117.21, -2548.55, 10.2005, 2.49668, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185966, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3171.39, -2561.98, 10.5318, 4.74366, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185897, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3140.11, -2647.55, 9.21542, 4.06967, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185896, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -2956.33, -2484.79, 22.4519, 4.68896, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185895, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -2911.38, -2515.62, 33.5936, 0.788591, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185886, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3013.76, -2528.5, 11.9535, 4.54012, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185884, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -2987.25, -2539.32, 18.7939, 3.07703, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185812, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3184.24, -2554.09, 11.1032, 4.08488, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185811, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3051.56, -2555.11, 9.38854, 3.56052, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185810, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3146.11, -2592.92, 4.17756, 2.18805, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185809, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3105.81, -2610.2, 11.7195, 3.08155, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185808, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3111.98, -2552.47, 10.3282, 5.12504, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185804, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3049.25, -2615.79, 12.4213, 4.6753, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185803, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -2991.67, -2624.73, 11.8842, 4.57044, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185800, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -2872.53, -2591.84, 43.4706, 4.10054, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185799, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -2912.58, -2558.01, 34.7695, 4.43166, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185794, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -2798.71, -2560.42, 61.7949, 4.90902, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185771, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3139.58, -2645.07, 9.30795, 2.04627, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185766, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -2953.57, -2665.24, 13.607, 5.96461, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185765, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -2795.86, -2656.69, 59.4859, 2.78648, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185764, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -2886.05, -2635.11, 33.9957, 5.36487, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185762, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -2849.82, -2681.93, 43.4567, 3.03978, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185760, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3040.55, -2679.2, 13.5591, 3.72689, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185759, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3088.33, -2668.82, 18.4499, 3.39413, 120, 0, 0, 1398, 0, 0, 0, 0, 0),
(185695, @NPC_MOULDERING_MIREBEAST, 0, 1, 1, 0, 0, -3134.59, -2706.34, 10.9419, 2.27307, 120, 0, 0, 1398, 0, 0, 0, 0, 0);