-- [SQL] [9581] Quests - Ongo'longo's Revenge (both factions) scripted
SET @NPC_ONGOLONGO := 42815;
SET @NPC_ONGOLONGO_RIGHT_SHACKLE := 42816;
SET @NPC_ONGOLONGO_LEFT_SHACKLE := 42817;
SET @NPC_BEAM_BUNNY := 42935;
SET @SPELL_ONGOLONGO_RIGHT_CHAIN_VISUAL := 79806;
SET @SPELL_ONGOLONGO_LEFT_CHAIN_VISUAL := 79807;
SET @SPELL_RIDE_VEHICLE := 46598;
SET @SPELL_ENRAGE := 63227;
SET @SPELL_ONGOLONGO_SMASH := 79875;
SET @SPELL_SLAM := 90325;
SET @CGUID := 192303;
UPDATE `creature_template` SET `faction_A` = 14, `faction_H` = 14, `speed_walk` = 0.666668, `mindmg` = 42, `maxdmg` = 64, `attackpower` = 16, `baseattacktime` = 2000, `VehicleId` = 924, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_ONGOLONGO;
UPDATE `creature_template` SET `baseattacktime` = 0, `unit_flags` = 33555200, `InhabitType` = 7, `AIName` = "SmartAI", `flags_extra` = 0, `HoverHeight` = 2, `WDBVerified` = 15595 WHERE `entry` IN (@NPC_ONGOLONGO_RIGHT_SHACKLE, @NPC_ONGOLONGO_LEFT_SHACKLE);
UPDATE `creature_template` SET `baseattacktime` = 0, `unit_flags` = 33554688, `InhabitType` = 3, `AIName` = "SmartAI", `flags_extra` = 0, `HoverHeight` = 1, `WDBVerified` = 15595 WHERE `entry` IN (@NPC_BEAM_BUNNY);
DELETE FROM `creature` WHERE `id` IN (@NPC_ONGOLONGO, @NPC_ONGOLONGO_RIGHT_SHACKLE, @NPC_ONGOLONGO_LEFT_SHACKLE, @NPC_BEAM_BUNNY);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@CGUID+0, @NPC_ONGOLONGO, 0, 1, 1, 25769, 0, -466.023, -3968.89, 203.256, 4.03171, 90, 0, 0, 1665, 0, 0, 0, 0, 0),
(@CGUID+1, @NPC_ONGOLONGO_RIGHT_SHACKLE, 0, 1, 1, 11686, 0, -468.985, -3968.6, 205.546, 4.03171, 30, 0, 0, 42, 0, 0, 0, 0, 0),
(@CGUID+2, @NPC_ONGOLONGO_LEFT_SHACKLE, 0, 1, 1, 11686, 0, -465.127, -3971.72, 204.796, 4.03171, 30, 0, 0, 42, 0, 0, 0, 0, 0),
(871, @NPC_BEAM_BUNNY, 0, 1, 1, 11686, 0, -478.753204, -3959.073242, 206.87, 5.624, 30, 0, 0, 42, 0, 0, 0, 0, 0),
(875, @NPC_BEAM_BUNNY, 0, 1, 1, 11686, 0, -449.759644, -3979.802734, 206.668, 2.579, 30, 0, 0, 42, 0, 0, 0, 0, 0);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_ONGOLONGO, @NPC_ONGOLONGO_RIGHT_SHACKLE, @NPC_ONGOLONGO_LEFT_SHACKLE, @NPC_BEAM_BUNNY);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_ONGOLONGO, @NPC_ONGOLONGO_RIGHT_SHACKLE, @NPC_ONGOLONGO_LEFT_SHACKLE, @NPC_BEAM_BUNNY, -871, -875) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_ONGOLONGO, 0, 0, 1, 11, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - On Spawn - Set React State Passive"),
(@NPC_ONGOLONGO, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - On Spawn - Disable Autoattack"),
(@NPC_ONGOLONGO, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - On Spawn - Disable Combat Movement"),
(@NPC_ONGOLONGO, 0, 3, 4, 4, 0, 100, 0, 0, 0, 0, 0, 42, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - On Aggro - Set Invincibility HP 1 per cent"),
(@NPC_ONGOLONGO, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - On Aggro - Say Line 0"),
(@NPC_ONGOLONGO, 0, 5, 6, 2, 0, 100, 1, 0, 30, 0, 0, 11, @SPELL_ENRAGE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - at 30% HP - Cast Enrage"),
(@NPC_ONGOLONGO, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 11, @NPC_ONGOLONGO_RIGHT_SHACKLE, 50, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - at 30% HP - Set Data 1 1 Right Shackle"),
(@NPC_ONGOLONGO, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 11, @NPC_ONGOLONGO_LEFT_SHACKLE, 50, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - at 30% HP - Set Data 1 1 Left Shackle"),
(@NPC_ONGOLONGO, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - at 30% HP - Set React State Aggressive"),
(@NPC_ONGOLONGO, 0, 9, 10, 61, 0, 100, 0, 0, 0, 0, 0, 20, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - at 30% HP - Enable Autoattack"),
(@NPC_ONGOLONGO, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 21, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - at 30% HP - Enable Combat Movement"),
(@NPC_ONGOLONGO, 0, 11, 0, 0, 0, 100, 1, 3000, 3000, 0, 0, 11, @SPELL_SLAM, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - IC - Cast Slam"),
(@NPC_ONGOLONGO, 0, 12, 13, 2, 0, 100, 1, 0, 1, 0, 0, 33, @NPC_ONGOLONGO, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - at 1% HP - KC"),
(@NPC_ONGOLONGO, 0, 13, 14, 61, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_ONGOLONGO_SMASH, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - at 1% HP - Cast Ongolongo Smash"),
(@NPC_ONGOLONGO, 0, 14, 15, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 6000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - at 1% HP - Yell Line 1"),
(@NPC_ONGOLONGO, 0, 15, 16, 61, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - at 1% HP - Set React State Passive"),
(@NPC_ONGOLONGO, 0, 16, 17, 61, 0, 100, 0, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - at 1% HP - Disable Autoattack"),
(@NPC_ONGOLONGO, 0, 17, 18, 61, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - at 1% HP - Disable Combat Movement"),
(@NPC_ONGOLONGO, 0, 18, 0, 61, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, -488.771149, -3989.617432, 213.379303, 3.936405, "Nepenthe-Ongo'longo - at 1% HP - Move to Pos"),
(@NPC_ONGOLONGO, 0, 19, 20, 52, 0, 100, 1, 1, @NPC_ONGOLONGO, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - On Text Over - Yell Line 2"),
(@NPC_ONGOLONGO, 0, 20, 21, 61, 0, 100, 0, 0, 0, 0, 0, 46, 50, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - On Text Over - Move Forward 50 yards"),
(@NPC_ONGOLONGO, 0, 21, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 4000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo - On Text Over - Despawn"),
(-871, 0, 0, 0, 1, 0, 100, 0, 500, 500, 90000, 90000, 11, @SPELL_ONGOLONGO_RIGHT_CHAIN_VISUAL, 0, 0, 0, 0, 0, 11, @NPC_ONGOLONGO_RIGHT_SHACKLE, 20, 0, 0, 0, 0, 0, "Nepenthe-Beam Bunny - On Spawn - Cast Right Chain visual"),
(-875, 0, 0, 0, 1, 0, 100, 0, 500, 500, 90000, 90000, 11, @SPELL_ONGOLONGO_LEFT_CHAIN_VISUAL, 0, 0, 0, 0, 0, 11, @NPC_ONGOLONGO_LEFT_SHACKLE, 20, 0, 0, 0, 0, 0, "Nepenthe-Beam Bunny - On Spawn - Cast Left Chain visual"),
(@NPC_ONGOLONGO_RIGHT_SHACKLE, 0, 0, 0, 38, 0, 100, 0, 1, 1, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo's Right Shackle - On Data set 1 1 - Die"),
(@NPC_ONGOLONGO_LEFT_SHACKLE, 0, 0, 0, 38, 0, 100, 0, 1, 1, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ongo'longo's Left Shackle - On Data set 1 1 - Die");
DELETE FROM `creature_text` WHERE `entry` = @NPC_ONGOLONGO;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_ONGOLONGO, 0, 0, "Leave Ongo'longo ALONE!", 12, 0, 100, 0, 0, 0, "Ongo'longo"),
(@NPC_ONGOLONGO, 1, 0, "NO MORE! ONGOLONGO GO HOME!", 14, 0, 100, 0, 6000, 0, "Ongo'longo"),
(@NPC_ONGOLONGO, 2, 0, "PUNY TROLLS NOT STOP ONGOLONGO!", 14, 0, 100, 0, 0, 0, "Ongo'longo");
DELETE FROM `creature_template_aura` WHERE `entry` IN (@NPC_ONGOLONGO, @NPC_ONGOLONGO_RIGHT_SHACKLE, @NPC_ONGOLONGO_LEFT_SHACKLE);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_ONGOLONGO_RIGHT_SHACKLE, @SPELL_RIDE_VEHICLE),
(@NPC_ONGOLONGO_LEFT_SHACKLE, @SPELL_RIDE_VEHICLE);