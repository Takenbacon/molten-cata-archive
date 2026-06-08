-- [SQL] [Kysio's report] [10208] Quests - Good Help is Hard to Find scripted
SET @ENTRY_DEFIANT_TROLL := 34830;
SET @SPELL_DUMMY_TRIGGER := 13567;
SET @SPELL_BELT_SHOCKER := 66306;
SET @SPELL_ENRAGED := 45111;
SET @SPELL_SLEEPING := 62248;
SET @QUEST := 14069;
UPDATE `creature_template` SET `npcflag` = '16777218', `mindmg` = '1', `InhabitType` = '3', `ScriptName` = '', `AIName` = 'SmartAI', `WDBVerified` = '15595' WHERE `entry` = @ENTRY_DEFIANT_TROLL;
UPDATE `creature` SET `spawntimesecs` = '120' WHERE `id` = @ENTRY_DEFIANT_TROLL;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = @ENTRY_DEFIANT_TROLL;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(@ENTRY_DEFIANT_TROLL, @SPELL_DUMMY_TRIGGER, '1', '0'),
(@ENTRY_DEFIANT_TROLL, @SPELL_BELT_SHOCKER, '1', '0');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '18' AND `SourceGroup` = @ENTRY_DEFIANT_TROLL;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('18', @ENTRY_DEFIANT_TROLL, @SPELL_DUMMY_TRIGGER, '0', '0', '8', '0', @QUEST, '0', '0', '1', '0', '0', '', "Forbidden rewarded quest for spellclick"),
('18', @ENTRY_DEFIANT_TROLL, @SPELL_DUMMY_TRIGGER, '0', '0', '9', '0', @QUEST, '0', '0', '0', '0', '0', '', "Required quest active for spellclick");
DELETE FROM `smart_scripts` WHERE `entryorguid` = @ENTRY_DEFIANT_TROLL AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY_DEFIANT_TROLL, '0', '0', '1', '8', '0', '100', '0', @SPELL_DUMMY_TRIGGER, '0', '60000', '60000', '33', @ENTRY_DEFIANT_TROLL, '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Defiant Troll - On Spellclick - KC"),
(@ENTRY_DEFIANT_TROLL, '0', '1', '2', '61', '0', '100', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Defiant Troll - On Spellclick - Random Say"),
(@ENTRY_DEFIANT_TROLL, '0', '2', '3', '61', '0', '100', '0', '0', '0', '0', '0', '28', @SPELL_ENRAGED, '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Defiant Troll - On Spellclick - Remove Aura"),
(@ENTRY_DEFIANT_TROLL, '0', '3', '4', '61', '0', '100', '0', '0', '0', '0', '0', '28', @SPELL_SLEEPING, '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Defiant Troll - On Spellclick - Remove Aura"),
(@ENTRY_DEFIANT_TROLL, '0', '4', '5', '61', '0', '100', '0', '0', '0', '0', '0', '46', '20', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Defiant Troll - On Spellclick - Move Forward"),
(@ENTRY_DEFIANT_TROLL, '0', '5', '0', '61', '0', '100', '0', '0', '0', '0', '0', '41', '6000', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Defiant Troll - On Spellclick - Delayed Despawn");
DELETE FROM `creature_text` WHERE `entry`=@ENTRY_DEFIANT_TROLL;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY_DEFIANT_TROLL,'0','0',"Don't tase me, mon!",'12','0','100','0','0','0',"Defiant Troll"),
(@ENTRY_DEFIANT_TROLL,'0','1',"I report you to HR!",'12','0','100','0','0','0',"Defiant Troll"),
(@ENTRY_DEFIANT_TROLL,'0','2',"I'm going. I'm going!",'12','0','100','0','0','0',"Defiant Troll"),
(@ENTRY_DEFIANT_TROLL,'0','3',"Oops, break's over.",'12','0','100','0','0','0',"Defiant Troll"),
(@ENTRY_DEFIANT_TROLL,'0','4',"Ouch! Dat hurt!",'12','0','100','0','0','0',"Defiant Troll"),
(@ENTRY_DEFIANT_TROLL,'0','5',"Sorry, mon. It won't happen again.",'12','0','100','0','0','0',"Defiant Troll"),
(@ENTRY_DEFIANT_TROLL,'0','6',"What I doin' wrong? Don't I get a lunch and two breaks a day, mon?",'12','0','100','0','0','0',"Defiant Troll"),
(@ENTRY_DEFIANT_TROLL,'0','7',"Work was bettah in da Undermine!",'12','0','100','0','0','0',"Defiant Troll");
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_goblin_all_in_1_der_belt_shocker';