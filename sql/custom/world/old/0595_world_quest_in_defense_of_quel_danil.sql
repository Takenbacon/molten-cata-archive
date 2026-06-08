-- [SQL] [Implex' report] [11517] Quests - In Defense of Quel'Danil scripted
SET @NPC_DEATHSTALKER_INVADER := 43541;
SET @CGUID := 43773;
UPDATE `creature_template` SET `faction_A` = 1801, `faction_H` = 1801, `mindmg` = 44, `maxdmg` = 65, `attackpower` = 16, `baseattacktime` = 2000, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_DEATHSTALKER_INVADER;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_DEATHSTALKER_INVADER AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_DEATHSTALKER_INVADER, 0, 0, 0, 0, 0, 100, 0, 15000, 17000, 15000, 17000, 11, 3583, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-DeathStalker Invader - IC - Cast Deadly Poison"),
(@NPC_DEATHSTALKER_INVADER, 0, 1, 0, 0, 0, 100, 0, 2000, 2200, 2000, 2200, 11, 14873, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-DeathStalker Invader - IC - Cast Sinister Strike"),
(@NPC_DEATHSTALKER_INVADER, 0, 2, 0, 2, 0, 100, 0, 10, 30, 200, 300, 25, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-DeathStalker Invader - On Low Health - Flee");
DELETE FROM `creature` WHERE `id` = @NPC_DEATHSTALKER_INVADER;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@CGUID+0, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 162.499, -2757.19, 111.932, 6.23533, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+1, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 163.334, -2742.53, 113.717, 6.25497, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+2, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 169.213, -2730.53, 114.628, 6.1136, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+3, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 174.18, -2708.7, 117.121, 5.83478, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+4, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 231.736, -2690.44, 117.12, 4.66061, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+5, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 247.262, -2686.44, 118.837, 5.92118, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+6, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 258.256, -2671.57, 118.65, 6.08219, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+7, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 308.604, -2660.25, 117.015, 5.47743, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+8, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 305.684, -2652.49, 117.106, 4.3818, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+9, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 149.872, -2787.15, 113.036, 5.43423, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+10, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 152.155, -2801.82, 109.226, 5.39574, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+11, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 158.205, -2857.64, 111.61, 0.903266, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+12, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 189.885, -2867.4, 102.958, 1.2779, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+13, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 200.801, -2863.52, 107.095, 1.12082, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+14, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 209.721, -2847.39, 109.582, 1.25434, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+15, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 241.659, -2839.66, 113.222, 1.23078, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+16, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 269.292, -2839.02, 112.853, 1.88658, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+17, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 285.299, -2830.31, 113.443, 1.87009, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+18, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 297.426, -2826.58, 114.588, 2.21959, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+19, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 312.436, -2831.77, 118.116, 1.40671, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+20, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 326.42, -2818.39, 119.826, 6.24083, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+21, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 337.214, -2808.54, 120.561, 5.93846, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+22, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 344.125, -2768.92, 115.774, 5.32585, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+23, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 346.35, -2740.53, 115.876, 5.59681, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+24, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 352.964, -2705.43, 114.413, 4.68182, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+25, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 389.217, -2839.22, 122.789, 2.45364, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+26, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 375.101, -2847.4, 119.492, 1.77034, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+27, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 353.611, -2856.03, 115.799, 1.98633, 180, 0, 0, 2326, 0, 0, 0, 0, 0),
(@CGUID+28, @NPC_DEATHSTALKER_INVADER, 0, 1, 1, 0, 0, 331.786, -2836.61, 117.793, 6.12145, 180, 0, 0, 2326, 0, 0, 0, 0, 0);