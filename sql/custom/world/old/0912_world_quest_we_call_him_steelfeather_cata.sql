-- [SQL] [11690] [6546] Quests - We Call Him Steelfeather scripted
SET @NPC_STEELFEATHER := 24514;
SET @KILL_CREDIT := 24515;
SET @SPELL_FEATHERED_CHARM := 43969;
SET @SPELL_EYE_PECK := 49865;
SET @SPELL_SWOOP := 18144;
UPDATE `creature_template` SET `AIName` = "SmartAI", `ScriptName` = "" WHERE `entry` = @NPC_STEELFEATHER;
UPDATE `creature_template` SET `InhabitType` = 5 WHERE `entry` = @KILL_CREDIT;
DELETE FROM `creature` WHERE `id` IN (@NPC_STEELFEATHER, @KILL_CREDIT);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`AreaID`) VALUES
(114238, 24514, 571, 1, 1, 22546, 1, 2483.94, -5239.71, 328.749, 5.371, 90, 0, 0, 9291, 3231, 2, 0, 0, 0, 0),
(114324, @KILL_CREDIT, 571, 1, 1, 22500, 1, 2573.37, -5224.87, 374.235, 1.344, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0),
(114325, @KILL_CREDIT, 571, 1, 1, 22500, 1, 2572.19, -5223.71, 373.86, 0.384, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_STEELFEATHER;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_STEELFEATHER;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_STEELFEATHER, 0, 0, 1, 8, 0, 100, 0, @SPELL_FEATHERED_CHARM, 0, 0, 0, 2, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, "Nepenthe-Steelfeather - On Spellhit - Set Faction friendly"),
(@NPC_STEELFEATHER, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, "Nepenthe-Steelfeather - Set React passive"),
(@NPC_STEELFEATHER, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, "Nepenthe-Steelfeather - Stop Autoattack"),
(@NPC_STEELFEATHER, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 2574.59, -5223.03, 380.069, 3.52568, "Nepenthe-Steelfeather - Move to pos"),
(@NPC_STEELFEATHER, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Steelfeather - Set phase 1"),
(@NPC_STEELFEATHER, 0, 5, 6, 1, 1, 100, 1, 8000, 8000, 0, 0, 33, @KILL_CREDIT, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, "Nepenthe-Steelfeather - On Phase 1 - KC"),
(@NPC_STEELFEATHER, 0, 6, 0, 61, 1, 100, 0, 0, 0, 0, 0, 41, 15000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Steelfeather - On Phase 1 - Delayed Despawn"),
(@NPC_STEELFEATHER, 0, 7, 0, 0, 0, 100, 0, 3400, 5000, 12400, 14500, 11, @SPELL_EYE_PECK,0,0,0,0,0,2,0,0,0,0,0,0,0, "Nepenthe-Steelfeather - IC - Cast Eye Peck"),
(@NPC_STEELFEATHER, 0, 8, 0, 0, 0, 100, 0, 2400, 4000, 8000, 11400, 11, @SPELL_SWOOP,0,0,0,0,0,2,0,0,0,0,0,0,0, "Nepenthe-Steelfeather - IC - Cast Swoop");