-- [SQL] [Kysio's report] [9842] Quests - Can't Take It With Them scripted
SET @ENTRY_DECEASED_PRIVATEER := 46014;
SET @SPELL_DUMMY_TRIGGER := 13567;
SET @ITEM_DITTY_BAG := 61923;
SET @QUEST := 27599;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = @ENTRY_DECEASED_PRIVATEER;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(@ENTRY_DECEASED_PRIVATEER, @SPELL_DUMMY_TRIGGER, '1', '0');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '18' AND `SourceGroup` = @ENTRY_DECEASED_PRIVATEER;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('18', @ENTRY_DECEASED_PRIVATEER, @SPELL_DUMMY_TRIGGER, '0', '0', '8', '0', @QUEST, '0', '0', '1', '0', '0', '', "Forbidden rewarded quest for spellclick"),
('18', @ENTRY_DECEASED_PRIVATEER, @SPELL_DUMMY_TRIGGER, '0', '0', '9', '0', @QUEST, '0', '0', '0', '0', '0', '', "Required quest active for spellclick");
UPDATE `creature_template` SET `npcflag` = '16777216', `AIName` = 'SmartAI' WHERE `entry` = @ENTRY_DECEASED_PRIVATEER;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @ENTRY_DECEASED_PRIVATEER AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY_DECEASED_PRIVATEER, '0', '0', '1', '8', '0', '100', '0', @SPELL_DUMMY_TRIGGER, '0', '60000', '60000', '56', @ITEM_DITTY_BAG, '1', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Deceased Bogpaddle Privateer - On Spellclick - Create Steamwheedle Ditty Bag"),
(@ENTRY_DECEASED_PRIVATEER, '0', '1', '0', '61', '0', '100', '0', '0', '0', '0', '0', '41', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Deceased Bogpaddle Privateer - On Spellclick - Delayed Despawn");