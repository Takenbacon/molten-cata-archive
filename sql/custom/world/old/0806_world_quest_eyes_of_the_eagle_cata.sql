-- [SQL] Quests - Eyes of the Eagle (both factions) script improved
SET @NPC_TALONSHRIKE := 24518;
SET @GO_TALONSHRIKE_EGG_01 := 186814;
SET @GO_TALONSHRIKE_EGG_02 := 190283;
SET @GO_TALONSHRIKE_EGG_HOSTILE := 190284;
SET @GO_EAGLE_NEST := 186813;
SET @EVENT_SCRIPTS_ID := 16142;
SET @CGUID := 114713;
SET @OGUID := 6024;
DELETE FROM `creature` WHERE `id` = @NPC_TALONSHRIKE;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+0, @NPC_TALONSHRIKE, 571, 1, 1, 0, 1, 1655.63, -3908.88, 188.081, 4.112, 90, 0, 0, 9291, 0, 2, 0, 0, 0);
DELETE FROM `waypoint_data` WHERE `id` = @CGUID+0;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_flag`, `action`, `action_chance`, `wpguid`) VALUES
(@CGUID+0, 1, 1626.55, -3918.44, 188.081, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 2, 1585.05, -3919.25, 188.081, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 3, 1556.43, -3898.1, 188.081, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 4, 1560.99, -3856.69, 188.081, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 5, 1581.64, -3826.71, 188.081, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 6, 1611.48, -3808.57, 188.081, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 7, 1647.58, -3817.99, 188.081, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 8, 1678.26, -3841, 188.081, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 9, 1676.16, -3882.28, 188.081, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 10, 1655.63, -3908.88, 188.081, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_path` WHERE `guid` = @CGUID+0;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@CGUID+0, @CGUID+0);
DELETE FROM `gameobject` WHERE `id` IN (@GO_TALONSHRIKE_EGG_HOSTILE, @GO_TALONSHRIKE_EGG_02, @GO_TALONSHRIKE_EGG_01, @GO_EAGLE_NEST);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@OGUID+0, @GO_TALONSHRIKE_EGG_HOSTILE, 571, 1, 1, 1595.69, -3905.33, 79.7439, 0.610864, 0, 0, 0, 0, 5, 0, 1),
(@OGUID+1, @GO_TALONSHRIKE_EGG_02, 571, 1, 1, 1597.4, -3903.79, 79.702, 0, 0, 0, 0, 0, 60, 100, 1),
(@OGUID+2, @GO_TALONSHRIKE_EGG_01, 571, 1, 1, 1597.4, -3903.79, 79.702, 0, 0, 0, 0, 0, 60, 100, 1),
(@OGUID+3, @GO_EAGLE_NEST, 571, 1, 1, 1596.3, -3904.79, 79.5351, -2.67035, 0, 0, 0, 0, 5, 0, 1);
UPDATE `creature_template` SET `minlevel` = 71, `unit_flags` = 256, `AIName` = "SmartAI", `ScriptName` = "" WHERE `entry` = @NPC_TALONSHRIKE;
UPDATE `gameobject_template` SET `flags` = 4, `AIName` = "SmartGameObjectAI", `ScriptName` = "" WHERE `entry` IN (@GO_TALONSHRIKE_EGG_01, @GO_TALONSHRIKE_EGG_02);
UPDATE `gameobject_template` SET `faction` = 114 WHERE `entry` = @GO_TALONSHRIKE_EGG_HOSTILE;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_TALONSHRIKE;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_TALONSHRIKE AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_TALONSHRIKE*100 AND `source_type` = 9;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@GO_TALONSHRIKE_EGG_01, @GO_TALONSHRIKE_EGG_02) AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_TALONSHRIKE, 0, 0, 1, 38, 0, 100, 0, 0, 1, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, "Nepenthe-Talonshrike - On Data set 0 1 - Set Run"),
(@NPC_TALONSHRIKE, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 1597.4, -3903.79, 79.702, 0.0, "Nepenthe-Talonshrike - On Data set 0 1 - Fly to nest"),
(@NPC_TALONSHRIKE, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 19, 256, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, "Nepenthe-Talonshrike - On Data set 0 1 - Remove UNIT_FLAG_IMMUNE_TO_PC"),
(@NPC_TALONSHRIKE, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_TALONSHRIKE*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, "Nepenthe-Talonshrike - On Data set 0 1 - Start Script"),
(@NPC_TALONSHRIKE*100, 9, 0, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 100, 0, 0, 0.0, 0.0, 0.0, 0.0, "Nepenthe-Talonshrike - On Script - Attack Start"),
(@NPC_TALONSHRIKE, 0, 4, 0, 0, 0, 100, 0, 5000, 5000, 10000, 12000, 11, 49865, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, "Nepenthe-Talonshrike - IC - Cast Eye Peck"),
(@NPC_TALONSHRIKE, 0, 5, 0, 0, 0, 100, 0, 3000, 3000, 5000, 7000, 11, 32909, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, "Nepenthe-Talonshrike - IC - Cast Talon Strike"),
(@GO_TALONSHRIKE_EGG_01, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 45, 0, 1, 0, 0, 0, 0, 11, @NPC_TALONSHRIKE, 200, 0, 0.0, 0.0, 0.0, 0.0, "Nepenthe-Talonshrike's Egg - On use - Set Data 0 1 Talonshrike"),
(@GO_TALONSHRIKE_EGG_02, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 45, 0, 1, 0, 0, 0, 0, 11, @NPC_TALONSHRIKE, 200, 0, 0.0, 0.0, 0.0, 0.0, "Nepenthe-Talonshrike's Egg - On use - Set Data 0 1 Talonshrike");
DELETE FROM `event_scripts` WHERE `id` = @EVENT_SCRIPTS_ID;