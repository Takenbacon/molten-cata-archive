-- [SQL] [11534] Quests - Water of Life (both factions) scripted
-- to do, add the air bubble in front of forgemaster finlay so player can have water breathing
SET @NPC_CORPSE_OF_FORGEMASTER_FINLAY := 46819;
SET @NPC_SPEECH_BUNNY := 46848;
SET @NPC_DROWNED_DARK_IRON_SMITH := 46837;
SET @GO_CORPSE_SPELLFOCUS := 301089;
SET @SPELL_LOOTFX_GHOSTSTATE := 87256;
SET @SPELL_PERMANENT_FEIGN_DEATH_DROWNED := 87259;
SET @SPELL_RIBBON_OF_SOUL := 87254;
SET @OGUID := 47654;
SET @CGUID := 40246;
UPDATE `creature_template` SET `unit_flags` = 32768, `dynamicflags` = 0, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_CORPSE_OF_FORGEMASTER_FINLAY;
UPDATE `creature_template` SET `unit_flags` = 33554688, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_SPEECH_BUNNY;
UPDATE `creature_template` SET `minlevel` = 84, `maxlevel` = 85, `exp` = 3, `unit_flags` = 32768, `WDBVerified` = 15595 WHERE `entry` = @NPC_DROWNED_DARK_IRON_SMITH;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_SPEECH_BUNNY, @NPC_CORPSE_OF_FORGEMASTER_FINLAY) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_CORPSE_OF_FORGEMASTER_FINLAY*100 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_SPEECH_BUNNY, 0, 0, 0, 1, 0, 100, 1, 1000, 1000, 1000, 1000, 33, @NPC_CORPSE_OF_FORGEMASTER_FINLAY, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, '"Water of Life" Speech Controller Bunny - OOC - KC'),
(@NPC_SPEECH_BUNNY, 0, 1, 0, 1, 0, 100, 1, 1000, 1000, 1500, 1500, 45, 1, 1, 0, 0, 0, 0, 11, @NPC_CORPSE_OF_FORGEMASTER_FINLAY, 30, 0, 0, 0, 0, 0, '"Water of Life" Speech Controller Bunny - OOC - Set Data 1 Corpse of Forgemaster Finlay'),
(@NPC_SPEECH_BUNNY, 0, 2, 0, 1, 0, 100, 1, 2000, 2000, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, '"Water of Life" Speech Controller Bunny - OOC - Despawn'),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, 0, 0, 1, 38, 0, 100, 0, 1, 1, 0, 0, 80, @NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 0, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Data Set - Start Script"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, 0, 1, 0, 61, 0, 100, 0, 1, 0, 0, 0, 11, @SPELL_RIBBON_OF_SOUL, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Data Set - Cast Ribbon of Souls"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 0, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 28, @SPELL_PERMANENT_FEIGN_DEATH_DROWNED, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Remove Feign Death"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 1, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 28, @SPELL_LOOTFX_GHOSTSTATE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Remove Loot FX Ghost State"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 2, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Say Line 0"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 3, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Say Line 1"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 4, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Say Line 2"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 5, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Say Line 3"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 6, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Say Line 4"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 7, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Say Line 5"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 8, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 1, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Say Line 6"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 9, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Say Line 7"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 10, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Say Line 8"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 11, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 1, 9, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Say Line 9"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 12, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 11, @SPELL_PERMANENT_FEIGN_DEATH_DROWNED, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Cast Feign Death"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY*100, 9, 13, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_LOOTFX_GHOSTSTATE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Corpse of Forgemaster Finlay - On Script - Cast Loot FX Ghost State");
DELETE FROM `creature_text` WHERE `entry` = @NPC_CORPSE_OF_FORGEMASTER_FINLAY;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, 0, 0, "Wh... what is this?", 12, 0, 100, 0, 0, 0, "Corpse of Forgemaster Finlay"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, 1, 0, "I'm dead! Murdered by the Twilight's Hammer.", 12, 0, 100, 0, 0, 0, "Corpse of Forgemaster Finlay"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, 2, 0, "The Spirit of the Loch sent you here. You seek information.", 12, 0, 100, 0, 0, 0, "Corpse of Forgemaster Finlay"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, 3, 0, "They captured and enslaved us. Put us to work on a weapon.", 12, 0, 100, 0, 0, 0, "Corpse of Forgemaster Finlay"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, 4, 0, "A special project... an artifact for Cho'gall.", 12, 0, 100, 0, 0, 0, "Corpse of Forgemaster Finlay"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, 5, 0, "We were to be rewarded for the best work we'd ever done, and we were... with this.", 12, 0, 100, 0, 0, 0, "Corpse of Forgemaster Finlay"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, 6, 0, "They imbued it with the power of an Old God.", 12, 0, 100, 0, 0, 0, "Corpse of Forgemaster Finlay"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, 7, 0, "Run little twilight cultists, your doom draws near!", 12, 0, 100, 0, 0, 0, "Corpse of Forgemaster Finlay"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, 8, 0, "The weapon which you seek is called the Hammer of Twilight.", 12, 0, 100, 0, 0, 0, "Corpse of Forgemaster Finlay"),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, 9, 0, "Now leave me be. I see the Light....", 12, 0, 100, 0, 0, 0, "Corpse of Forgemaster Finlay");
DELETE FROM `creature` WHERE `id` IN (@NPC_CORPSE_OF_FORGEMASTER_FINLAY, @NPC_DROWNED_DARK_IRON_SMITH);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(@CGUID+0, @NPC_CORPSE_OF_FORGEMASTER_FINLAY, 0, 1, 1, 0, 0, -4303.52, -4286.91, 288.346, 0.506145, 90, 0, 0, 6755, 0, 0, 0, 0, 0, 5563),
(@CGUID+1, @NPC_DROWNED_DARK_IRON_SMITH, 0, 1, 1, 0, 0, -4310.25, -4280.33, 287.8, 1.36136, 90, 0, 0, 6755, 0, 0, 0, 0, 0, 5563),
(@CGUID+2, @NPC_DROWNED_DARK_IRON_SMITH, 0, 1, 1, 0, 0, -4307.33, -4284.47, 279.51, 3.85718, 90, 0, 0, 6755, 0, 0, 0, 0, 0, 5563),
(@CGUID+3, @NPC_DROWNED_DARK_IRON_SMITH, 0, 1, 1, 0, 0, -4300.23, -4295.48, 289.084, 0, 90, 0, 0, 6755, 0, 0, 0, 0, 0, 5563),
(@CGUID+4, @NPC_DROWNED_DARK_IRON_SMITH, 0, 1, 1, 0, 0, -4310.97, -4288.78, 288.072, 4.38078, 90, 0, 0, 6755, 0, 0, 0, 0, 0, 5563);
DELETE FROM `gameobject` WHERE `id` = @GO_CORPSE_SPELLFOCUS;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@OGUID+0, @GO_CORPSE_SPELLFOCUS, 0, 1, 1, -4303.52, -4286.91, 288.346, 0.506145, 0, 0, 0, 0, 90, 100, 1);
DELETE FROM `creature_template_aura` WHERE `entry` IN (@NPC_CORPSE_OF_FORGEMASTER_FINLAY, @NPC_DROWNED_DARK_IRON_SMITH);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, @SPELL_PERMANENT_FEIGN_DEATH_DROWNED),
(@NPC_CORPSE_OF_FORGEMASTER_FINLAY, @SPELL_LOOTFX_GHOSTSTATE),
(@NPC_DROWNED_DARK_IRON_SMITH, @SPELL_PERMANENT_FEIGN_DEATH_DROWNED);
UPDATE `gameobject_template` SET `faction` = 114, `flags` = 32, `WDBVerified` = 14007 WHERE `entry` = 206383;
UPDATE `gameobject_template` SET `faction` = 114, `flags` = 32, `WDBVerified` = 15595 WHERE `entry` = 209263;
DELETE FROM `gameobject` WHERE `id` IN (206383, 209263, 206384);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(163748, 206383, 0, 1, 1, -4300.39, -4295.40, 279.004, 0.12217, 0, 0, 0.061048, 0.998135, 300, 255, 1),
(163749, 206383, 0, 1, 1, -4311.26, -4289.04, 277.801, 1.16937, 0, 0, 0.551936, 0.833886, 300, 255, 1),
(163750, 206383, 0, 1, 1, -4310.43, -4280.54, 277.698, 1.41371, 0, 0, 0.649447, 0.760406, 300, 255, 1),
(163751, 206383, 0, 1, 1, -4303.67, -4286.87, 278.212, 0.78539, 0, 0, 0.382683, 0.923880, 300, 255, 1),
(163752, 209263, 0, 1, 1, -4311.26, -4289.04, 277.801, 1.16937, 0, 0, 0.551936, 0.833886, 300, 255, 1),
(163753, 209263, 0, 1, 1, -4300.39, -4295.40, 279.004, 0.12217, 0, 0, 0.061048, 0.998135, 300, 255, 1),
(163754, 209263, 0, 1, 1, -4303.67, -4286.87, 278.212, 0.78539, 0, 0, 0.382683, 0.923880, 300, 255, 1),
(163756, 209263, 0, 1, 1, -4310.43, -4280.54, 277.698, 1.41372, 0, 0, 0.649447, 0.760406, 300, 255, 1),
(163757, 206384, 0, 1, 1, -4307.47, -4284.56, 278.221, 0.20943, 0, 0, 0.104528, 0.994522, 300, 255, 1);