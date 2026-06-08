-- [SQL] [Implex' report] [11567] Quests - Bloody Wages fixed
-- [SQL] Quests - Slap and Cap scripted
SET @NPC_PANICKING_WORKER := 48331;
SET @NPC_ALTON_REDDING := 48493;
SET @SPELL_SLAP_PANICKING_WORKER := 89830;
SET @SPELL_FEAR := 30615;
SET @SPELL_THROW_HAMMER := 36099;
SET @QUEST_BLOODY_WAGES := 28388;
SET @QUEST_SLAP_AND_CAP := 28336;
SET @CGUID := 41921;
UPDATE `creature_template` SET `faction_A` = 2163, `faction_H` = 2163, `mindmg` = 80, `maxdmg` = 120, `attackpower` = 30, `baseattacktime` = 2000, `unit_flags` = 32768, `WDBVerified` = 15595 WHERE `entry` = @NPC_ALTON_REDDING;
UPDATE `creature_template` SET `IconName` = "openhandglow", `faction_A` = 2159, `faction_H` = 2159, `npcflag` = 16777216, `mindmg` = 77, `maxdmg` = 116, `attackpower` = 29, `baseattacktime` = 2000, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_PANICKING_WORKER;
DELETE FROM `creature` WHERE `id` IN (@NPC_PANICKING_WORKER, @NPC_ALTON_REDDING);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@CGUID+0, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6611, -1513.37, 476.125, 4.75396, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+1, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6579.79, -1589.01, 489.685, 1.8704, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+2, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6672.52, -1614.24, 476.146, 5.73468, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+3, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6745.77, -1561.98, 478.698, 3.18765, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+4, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6654.8, -1562.21, 475.916, 5.74391, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+5, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6681.1, -1551.66, 473.743, 3.3523, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+6, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6703.85, -1578.4, 474.716, 0.154102, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+7, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6707.83, -1475.25, 476.984, 1.81201, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+8, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6653.37, -1409.35, 468.241, 3.24742, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+9, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6664.63, -1445.89, 471.683, 0.387015, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+10, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6508.92, -1439.26, 437.554, 5.02776, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+11, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6516.9, -1521.11, 433.939, 0.0691343, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+12, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6509.38, -1486.28, 439.659, 6.02884, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(@CGUID+13, @NPC_PANICKING_WORKER, 1, 1, 1, 0, 1, 6574.22, -1449.21, 448.527, 0.755021, 120, 0, 0, 2062, 0, 0, 0, 0, 0),
(42727, @NPC_ALTON_REDDING, 1, 1, 1, 0, 0, 6489.68, -1643.3, 501.539, 1.15192, 90, 0, 0, 6645, 0, 0, 0, 0, 0);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_PANICKING_WORKER;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_PANICKING_WORKER AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_PANICKING_WORKER, 0, 0, 1, 73, 0, 100, 0, 1, 0, 0, 0, 33, @NPC_PANICKING_WORKER, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Panicking Worker - On Spellclick - KC"),
(@NPC_PANICKING_WORKER, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Panicking Worker - On Spellclick - Say Random Line 1"),
(@NPC_PANICKING_WORKER, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 83, 16777216, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Panicking Worker - On Spellclick - Remove Spellclick NpcFlag"),
(@NPC_PANICKING_WORKER, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 46, 15, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Panicking Worker - On Spellclick - Move Forward"),
(@NPC_PANICKING_WORKER, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 5000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Panicking Worker - On Spellclick - Delayed Despawn"),
(@NPC_PANICKING_WORKER, 0, 5, 0, 1, 0, 100, 0, 10000, 20000, 35000, 40000, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Panicking Worker - OOC - Say Random Line 0"),
(@NPC_PANICKING_WORKER, 0, 6, 0, 4, 0, 100, 1, 0, 0, 0, 0, 11, @SPELL_THROW_HAMMER, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Panicking Worker - On Aggro - Cast Throw Hammer"),
(@NPC_PANICKING_WORKER, 0, 7, 0, 0, 0, 100, 0, 6000, 9000, 12000, 14000, 11, @SPELL_THROW_HAMMER, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Panicking Worker - IC - Cast Throw Hammer"),
(@NPC_PANICKING_WORKER, 0, 8, 0, 0, 0, 100, 0, 8000, 15000, 17000, 18000, 11, @SPELL_FEAR, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Panicking Worker - IC - Cast Fear");
DELETE FROM `creature_text` WHERE `entry` = @NPC_PANICKING_WORKER;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_PANICKING_WORKER, 0, 0, "Deep breaths... deep breaths!", 12, 0, 100, 1, 0, 0, "Panicking Worker"),
(@NPC_PANICKING_WORKER, 0, 1, "Pull it together!", 12, 0, 100, 1, 0, 0, "Panicking Worker"),
(@NPC_PANICKING_WORKER, 1, 0, "I got it! I got it!", 12, 0, 100, 1, 0, 0, "Panicking Worker"),
(@NPC_PANICKING_WORKER, 1, 1, "I'm okay!", 12, 0, 100, 1, 0, 0, "Panicking Worker"),
(@NPC_PANICKING_WORKER, 1, 2, "That felt kinda good!", 12, 0, 100, 1, 0, 0, "Panicking Worker"),
(@NPC_PANICKING_WORKER, 1, 3, "That's enough! Time to act like a goblin!", 12, 0, 100, 1, 0, 0, "Panicking Worker"),
(@NPC_PANICKING_WORKER, 1, 4, "Wow! Where am I?!", 12, 0, 100, 1, 0, 0, "Panicking Worker"),
(@NPC_PANICKING_WORKER, 1, 5, "You don't have to tell me that twice!", 12, 0, 100, 1, 0, 0, "Panicking Worker");
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = @NPC_PANICKING_WORKER;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(@NPC_PANICKING_WORKER, @SPELL_SLAP_PANICKING_WORKER, 1, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = @NPC_PANICKING_WORKER;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, @NPC_PANICKING_WORKER, @SPELL_SLAP_PANICKING_WORKER, 0, 0, 8, 0, @QUEST_SLAP_AND_CAP, 0, 0, 1, 0, "", "Show Spellclick if player has quest"),
(18, @NPC_PANICKING_WORKER, @SPELL_SLAP_PANICKING_WORKER, 0, 0, 9, 0, @QUEST_SLAP_AND_CAP, 0, 0, 0, 0, "", "Forbidden rewarded quest for spellclick");