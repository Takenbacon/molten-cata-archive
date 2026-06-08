-- [SQL] [11128] Quests - Mistmantle's Revenge scripted
SET @NPC_STALVAN_MISTMANTLE := 315;
SET @NPC_TOBIAS_MISTMANTLE := 43453;
SET @NPC_TOBIAS_MISTMANTLE_WORGEN := 43797;
SET @GO_SPELLFOCUS_MISTMANTLE_MANOR := 301070;
SET @SPELL_WORGEN_TRANSFORM_FX := 81768;
SET @SPELL_CURSE_OF_STALVAN := 3105;
SET @SPELL_FETID_BREATH := 85234;
SET @SPELL_AOE_PING := 40153;
SET @EVENT_SCRIPT_ID := 25759;
SET @QUEST := 26674;
SET @OGUID := 43;
DELETE FROM `gameobject` WHERE `id` = @GO_SPELLFOCUS_MISTMANTLE_MANOR;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(@OGUID+0, @GO_SPELLFOCUS_MISTMANTLE_MANOR, 0, 1, 1, -10364.472, -1250.665, 35.913, 3.963, 0, 0, 0.916875, -0.399174, 60, 0, 1, 0);
DELETE FROM `creature` WHERE `id` = @NPC_STALVAN_MISTMANTLE;
DELETE FROM `event_scripts` WHERE `id` = @EVENT_SCRIPT_ID;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(@EVENT_SCRIPT_ID, 0, 10, @NPC_STALVAN_MISTMANTLE, 300000, 0, -10372.667969, -1251.500122, 35.911308, 5.745674),
(@EVENT_SCRIPT_ID, 0, 10, @NPC_TOBIAS_MISTMANTLE, 300000, 0, -10358.965820, -1257.002075, 35.300312, 3.087098);
UPDATE `creature_template` SET `mingold` = 58, `maxgold` = 58, `exp` = 2, `unit_flags` = 32832, `AIName` = "SmartAI" WHERE `entry` = @NPC_STALVAN_MISTMANTLE;
UPDATE `creature_template` SET `exp` = 2, `spell1` = 81908, `WDBVerified` = 15595, `AIName` = "SmartAI" WHERE `entry` = @NPC_TOBIAS_MISTMANTLE;
UPDATE `creature_template` SET `minlevel` = 30, `maxlevel` = 30, `faction_A` = 2207, `faction_H` = 2207, `mindmg` = 38, `maxdmg` = 57, `attackpower` = 14, `baseattacktime` = 2000, `unit_flags` = 32784, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_TOBIAS_MISTMANTLE_WORGEN;
UPDATE `creature_equip_template` SET `itemEntry1` = 934 WHERE `entry` = @NPC_STALVAN_MISTMANTLE;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_STALVAN_MISTMANTLE, @NPC_TOBIAS_MISTMANTLE, @NPC_TOBIAS_MISTMANTLE_WORGEN);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_STALVAN_MISTMANTLE, @NPC_TOBIAS_MISTMANTLE, @NPC_TOBIAS_MISTMANTLE_WORGEN) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_STALVAN_MISTMANTLE*100, @NPC_TOBIAS_MISTMANTLE*100, @NPC_TOBIAS_MISTMANTLE*100+1) AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_STALVAN_MISTMANTLE, 0, 0, 1, 1, 0, 100, 1, 1000, 1000, 0, 0, 45, 1, 1, 0, 0, 0, 0, 11, @NPC_TOBIAS_MISTMANTLE, 50, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Spawn - Set Data 1 1 Tobias"),
(@NPC_STALVAN_MISTMANTLE, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_STALVAN_MISTMANTLE*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Spawn - Run Script"),
(@NPC_STALVAN_MISTMANTLE, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 18, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Spawn - Set Unattackable"),
(@NPC_STALVAN_MISTMANTLE, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Spawn - Set React State Defensive"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, -10370.274414, -1253.520508, 35.908875, 5.260530, "Nepenthe-Stalvan Mistmantle - On Script - Move to pos"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 1, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Script - Say Line 0"),
(@NPC_TOBIAS_MISTMANTLE, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Spawn - Set React State Defensive"),
(@NPC_TOBIAS_MISTMANTLE, 0, 1, 2, 38, 0, 100, 0, 1, 1, 0, 0, 53, 0, @NPC_TOBIAS_MISTMANTLE, 0, @QUEST, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Data set 1 1 - Waypoint 1 start"),
(@NPC_TOBIAS_MISTMANTLE, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 83, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Data set 1 1 - Remove questgiver flag"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 2, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 11, @NPC_TOBIAS_MISTMANTLE, 50, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Script - Tobias Say Line 0"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 3, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 66, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 5.824173, "Nepenthe-Stalvan Mistmantle - On Script - Face Tobias"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 4, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Script - Stalvan Say Line 1"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 5, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 11, @NPC_TOBIAS_MISTMANTLE, 50, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Script - Tobias Say Line 1"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 6, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Script - Stalvan Say Line 2"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 7, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 11, @NPC_TOBIAS_MISTMANTLE, 50, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Script - Tobias Say Line 2"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 8, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Script - Stalvan Say Line 3"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 9, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Script - Stalvan Say Line 4"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 10, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 5, 4000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Script - Stalvan Say Line 5"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 11, 0, 0, 0, 100, 0, 0, 0, 0, 0, 19, 32834, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Script - Set Attackable"),
(@NPC_STALVAN_MISTMANTLE*100, 9, 12, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 45, 1, 2, 0, 0, 0, 0, 11, @NPC_TOBIAS_MISTMANTLE, 50, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Script - Set Data 1 2 Tobias"),
(@NPC_TOBIAS_MISTMANTLE, 0, 3, 0, 38, 0, 100, 0, 1, 2, 0, 0, 80, @NPC_TOBIAS_MISTMANTLE*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Data 1 2 - Run Script"),
(@NPC_TOBIAS_MISTMANTLE*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Script - Say Line 3"),
(@NPC_TOBIAS_MISTMANTLE*100, 9, 1, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 11, @SPELL_WORGEN_TRANSFORM_FX, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Script - Transform to Worgen"),
(@NPC_TOBIAS_MISTMANTLE*100, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 36, @NPC_TOBIAS_MISTMANTLE_WORGEN, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Script - Transform to Worgen"),
(@NPC_TOBIAS_MISTMANTLE*100, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 19, 32834, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Script - Set Attackable"),
(@NPC_TOBIAS_MISTMANTLE*100, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Script - Set React State Aggressive"),
(@NPC_TOBIAS_MISTMANTLE*100, 9, 5, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 49, 0, 0, 0, 0, 0, 0, 11, @NPC_STALVAN_MISTMANTLE, 50, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Script - Attack Start"),
(@NPC_TOBIAS_MISTMANTLE, 0, 4, 0, 0, 0, 100, 0, 6000, 6000, 6000, 6000, 101, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - IC - Set Home Pos"),
(@NPC_STALVAN_MISTMANTLE, 0, 4, 0, 0, 0, 100, 0, 7800, 9000, 8000, 16000, 11, @SPELL_CURSE_OF_STALVAN, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - IC - Cast Curse of Stalvan"),
(@NPC_STALVAN_MISTMANTLE, 0, 5, 0, 0, 0, 100, 0, 10000, 10000, 18000, 19000, 11, @SPELL_FETID_BREATH, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - IC - Cast Fetid Breath"),
(@NPC_STALVAN_MISTMANTLE, 0, 6, 7, 6, 0, 100, 0, 0, 0, 0, 0, 45, 2, 2, 0, 0, 0, 0, 11, @NPC_TOBIAS_MISTMANTLE_WORGEN, 50, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Death - Set Data 2 2 Tobias"),
(@NPC_STALVAN_MISTMANTLE, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 6, 5000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stalvan Mistmantle - On Death - Say Line 6"),
(@NPC_TOBIAS_MISTMANTLE, 0, 5, 0, 38, 0, 100, 0, 2, 2, 0, 0, 80, @NPC_TOBIAS_MISTMANTLE*100+1, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Data 2 2 - Run Script"),
(@NPC_TOBIAS_MISTMANTLE*100+1, 9, 0, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Script - Say Line 4"),
(@NPC_TOBIAS_MISTMANTLE*100+1, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 18, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Script - Set Unattackable"),
(@NPC_TOBIAS_MISTMANTLE*100+1, 9, 2, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 53, 1, @NPC_TOBIAS_MISTMANTLE_WORGEN, 0, @QUEST, 3000, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - On Script - Waypoint 2 start"),
(@NPC_TOBIAS_MISTMANTLE_WORGEN, 0, 0, 0, 0, 0, 100, 0, 120000, 120000, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Tobias Mistmantle - OOC - Despawn");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_STALVAN_MISTMANTLE, @NPC_TOBIAS_MISTMANTLE);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_STALVAN_MISTMANTLE, 0, 0, "My ring... Who holds my family ring... Tilloa, is that you?", 12, 0, 100, 0, 0, 0, "Stalvan Mistmantle"),
(@NPC_TOBIAS_MISTMANTLE, 0, 0, "Brother!", 12, 0, 100, 0, 0, 0, "Tobias Mistmantle"),
(@NPC_STALVAN_MISTMANTLE, 1, 0, "Tobias...", 12, 0, 100, 0, 0, 0, "Stalvan Mistmantle"),
(@NPC_TOBIAS_MISTMANTLE, 1, 0, "Tell me it's not true, brother. Tell me you didn't die a murderer!", 12, 0, 100, 25, 0, 0, "Tobias Mistmantle"),
(@NPC_STALVAN_MISTMANTLE, 2, 0, "It's all true, brother. Every word. You doubted it?", 12, 0, 100, 11, 0, 0, "Stalvan Mistmantle"),
(@NPC_TOBIAS_MISTMANTLE, 2, 0, "But why?! How could you?", 12, 0, 100, 5, 0, 0, "Tobias Mistmantle"),
(@NPC_STALVAN_MISTMANTLE, 3, 0, "You know why!", 12, 0, 100, 25, 0, 0, "Stalvan Mistmantle"),
(@NPC_STALVAN_MISTMANTLE, 4, 0, "Surely you've felt anger. Anger so foul and vicious that it makes you want to tear someone to shreds...", 12, 0, 100, 1, 0, 0, "Stalvan Mistmantle"),
(@NPC_STALVAN_MISTMANTLE, 5, 0, "Aren't you feeling it right now?", 12, 0, 100, 6, 0, 0, "Stalvan Mistmantle"),
(@NPC_TOBIAS_MISTMANTLE, 3, 0, "No... NO! STOP IT!", 14, 0, 100, 0, 0, 0, "Tobias Mistmantle"),
(@NPC_STALVAN_MISTMANTLE, 6, 0, "You see, brother... we're not so different...", 12, 0, 100, 0, 0, 0, "Stalvan Mistmantle"),
(@NPC_TOBIAS_MISTMANTLE, 4, 0, "No...", 12, 0, 100, 0, 0, 0, "Tobias Mistmantle Worgen");
DELETE FROM `waypoints` WHERE `entry` IN (@NPC_TOBIAS_MISTMANTLE, @NPC_TOBIAS_MISTMANTLE_WORGEN);
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(@NPC_TOBIAS_MISTMANTLE, 1, -10364.089844, -1256.556274, 35.909706, "Tobias Mistmantle"),
(@NPC_TOBIAS_MISTMANTLE, 2, -10365.721680, -1255.650146, 35.909740, "Tobias Mistmantle"),
(@NPC_TOBIAS_MISTMANTLE_WORGEN, 1, -10365.721680, -1255.650146, 35.909740, "Tobias Mistmantle Worgen"),
(@NPC_TOBIAS_MISTMANTLE_WORGEN, 2, -10358.823242, -1256.701904, 35.301037, "Tobias Mistmantle Worgen"),
(@NPC_TOBIAS_MISTMANTLE_WORGEN, 3, -10361.201172, -1230.142822, 37.487331, "Tobias Mistmantle Worgen");