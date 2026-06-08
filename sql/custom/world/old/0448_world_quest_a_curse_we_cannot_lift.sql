-- [SQL] [Kysio's report] Quests - A Curse We Cannot Lift scripted
SET @ENTRY_LURKING_WORGEN := 43814;
SET @KILL_CREDIT := 43860;
SET @SPELL_HARRIS_AMPULE := 82058;
SET @SPELL_STUNNING_POUNCE := 81957;
SET @QUEST := 26720;
UPDATE `creature_template` SET `AIName` = 'SmartAI', `unit_flags` = '0' WHERE `entry` = @ENTRY_LURKING_WORGEN;
UPDATE `creature` SET `spawntimesecs` = '30' WHERE `id` = @ENTRY_LURKING_WORGEN;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @ENTRY_LURKING_WORGEN AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_LURKING_WORGEN, '0', '0', '0', '1', '0', '100', '0', '2000', '2000', '15000', '15000', '48', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Lurking Worgen - OOC - Set Active"),
(@ENTRY_LURKING_WORGEN, '0', '1', '0', '4', '0', '100', '0', '0', '0', '0', '0', '11', @SPELL_STUNNING_POUNCE, '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Lurking Worgen - On Aggro - Cast Stunning Pounce"),
(@ENTRY_LURKING_WORGEN, '0', '2', '4', '2', '0', '100', '1', '1', '20', '60000', '60000', '1', '0', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Lurking Worgen - On Low Health - Boss Emote 0"),
(@ENTRY_LURKING_WORGEN, '0', '4', '5', '61', '0', '100', '0', '0', '0', '0', '0', '20', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Lurking Worgen - On Low Health - Stop Autoattack"),
(@ENTRY_LURKING_WORGEN, '0', '5', '0', '61', '0', '100', '0', '0', '0', '0', '0', '21', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Lurking Worgen - On Low Health - Stop Combat Movement"),
(@ENTRY_LURKING_WORGEN, '0', '6', '7', '8', '0', '100', '0', @SPELL_HARRIS_AMPULE, '0', '60000', '60000', '33', @KILL_CREDIT, '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Lurking Worgen - On Spellhit - KC"),
(@ENTRY_LURKING_WORGEN, '0', '7', '0', '61', '0', '100', '0', '0', '0', '0', '0', '41', '2000', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Lurking Worgen - On Spellhit - Delayed Despawn");
DELETE FROM `creature_text` WHERE `entry` = @ENTRY_LURKING_WORGEN;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY_LURKING_WORGEN,'0','0',"The worgen stares and hesitates!",'41','0','100','0','0','0',"Lurking Worgen");
DELETE FROM `conditions` WHERE `SourceEntry` = @SPELL_HARRIS_AMPULE AND `SourceTypeOrReferenceId` = '13';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('13', '1', @SPELL_HARRIS_AMPULE, '0', '0', '31', '0', '3', @ENTRY_LURKING_WORGEN, '0', '0', '0', '', "Harris's Ampule targets Lurking Worgen");