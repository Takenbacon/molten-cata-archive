-- [SQL] [Kysio's report] [9874] Quests - Black Heart of Flame scripted
SET @ENTRY_THOLEMBAAR := 40107;
SET @ENTRY_SUMMON_BUNNY := 40121;
SET @SPELL_FLAME_STOMP := 80600;
SET @SPELL_RING_OF_FIRE := 74788;
SET @SPELL_GROUND_BURST := 74787;
SET @SOUND_ENTRY := 20773;
SET @QUEST_BLACK_HEART_OF_FLAME := 25428;
UPDATE `creature_template` SET `exp` = 3, `faction_A` = 2146, `faction_H` = 2146, `speed_walk` = 0.777776, `unit_flags` = 33280, `InhabitType` = 3, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @ENTRY_THOLEMBAAR;
UPDATE `creature_template` SET `baseattacktime` = 2000, `unit_flags` = 33587200, `VehicleId` = 721, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @ENTRY_SUMMON_BUNNY;
DELETE FROM `creature` WHERE `id` IN (@ENTRY_THOLEMBAAR, @ENTRY_SUMMON_BUNNY);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`AreaID`) VALUES
(6406476, 40107, 1, 1, 1, 0, 1, 5157.08, -1483.67, 1346.76, 1.961, 90, 0, 0, 74374, 0, 0, 0, 0, 0, 0); -- workaround, needs terrainswap to summon mob
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY_THOLEMBAAR, @ENTRY_SUMMON_BUNNY) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_SUMMON_BUNNY, 0, 0, 1, 54, 0, 100, 1, 0, 0, 0, 0, 11, @SPELL_GROUND_BURST, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thol'embaar Summon Bunny - Just Summoned - Cast Ground Burst and Lava"),
(@ENTRY_SUMMON_BUNNY, 0, 1, 0, 61, 0, 100, 1, 0, 0, 0, 0, 12, @ENTRY_THOLEMBAAR, 4, 120000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thol'embaar Summon Bunny - Just Summoned - Summon Thol'embaar"),
(@ENTRY_SUMMON_BUNNY, 0, 2, 0, 1, 0, 100, 0, 125000, 125000, 125000, 125000, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thol'embaar Summon Bunny - OOC Timer - Despawn"),
(@ENTRY_THOLEMBAAR, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thol'embaar - On Aggro - Say Line 0"),
(@ENTRY_THOLEMBAAR, 0, 1, 0, 9, 0, 100, 0, 0, 8, 15800, 18300, 11, @SPELL_FLAME_STOMP, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thol'embaar - On Range - Cast Flame Stomp"),
(@ENTRY_THOLEMBAAR, 0, 2, 0, 9, 0, 100, 0, 0, 8, 10000, 30000, 11, @SPELL_RING_OF_FIRE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thol'embaar - On Range - Cast Ring of Fire"),
(@ENTRY_THOLEMBAAR, 0, 3, 0, 6, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thol'embaar - On Death - Say Line 1");
DELETE FROM `creature_text` WHERE `entry` = @ENTRY_THOLEMBAAR;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@ENTRY_THOLEMBAAR, 0, 0, "Fool of a mortal. Flesh burns.", 12, 0, 100, 0, 0, 0, "Thol'embaar"),
(@ENTRY_THOLEMBAAR, 1, 0, "Others will come... the age of mortals... has passed.", 12, 0, 100, 0, 0, 0, "Thol'embaar");