-- [SQL] [9653] Quests - Freezing the Pipes scripted
SET @NPC_FREEZING_PIPES_BUNNY_1 := 47423;
SET @NPC_FREEZING_PIPES_BUNNY_2 := 47424;
SET @NPC_FREEZING_PIPES_BUNNY_3 := 47425;
SET @NPC_FREEZING_PIPES_BUNNY_4 := 47426;
SET @GO_REFRIGERATION_PIPE_1 := 206638;
SET @GO_REFRIGERATION_PIPE_2 := 206639;
SET @GO_REFRIGERATION_PIPE_3 := 206640;
SET @GO_REFRIGERATION_PIPE_4 := 206641;
SET @SPELL_CRYOCANNON := 88452;
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` BETWEEN @NPC_FREEZING_PIPES_BUNNY_1 AND @NPC_FREEZING_PIPES_BUNNY_4;
DELETE FROM `smart_scripts` WHERE `entryorguid` BETWEEN @NPC_FREEZING_PIPES_BUNNY_1 AND @NPC_FREEZING_PIPES_BUNNY_4;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_FREEZING_PIPES_BUNNY_1, 0, 0, 0, 8, 0, 100, 0, @SPELL_CRYOCANNON, 0, 0, 0, 33, @NPC_FREEZING_PIPES_BUNNY_1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Freezing the Pipes Bunny 1 - On Spellhit - KC"),
(@NPC_FREEZING_PIPES_BUNNY_2, 0, 0, 0, 8, 0, 100, 0, @SPELL_CRYOCANNON, 0, 0, 0, 33, @NPC_FREEZING_PIPES_BUNNY_2, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Freezing the Pipes Bunny 2 - On Spellhit - KC"),
(@NPC_FREEZING_PIPES_BUNNY_3, 0, 0, 0, 8, 0, 100, 0, @SPELL_CRYOCANNON, 0, 0, 0, 33, @NPC_FREEZING_PIPES_BUNNY_3, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Freezing the Pipes Bunny 3 - On Spellhit - KC"),
(@NPC_FREEZING_PIPES_BUNNY_4, 0, 0, 0, 8, 0, 100, 0, @SPELL_CRYOCANNON, 0, 0, 0, 33, @NPC_FREEZING_PIPES_BUNNY_4, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Freezing the Pipes Bunny 4 - On Spellhit - KC");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = @SPELL_CRYOCANNON;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, @SPELL_CRYOCANNON, 0, 0, 29, 0, @NPC_FREEZING_PIPES_BUNNY_1, 5, 0, 0, 0, "", "I-Scream Cryocannon can be casted near Freezing the Pipes Bunny 1"),
(17, 0, @SPELL_CRYOCANNON, 0, 1, 29, 0, @NPC_FREEZING_PIPES_BUNNY_2, 5, 0, 0, 0, "", "I-Scream Cryocannon can be casted near Freezing the Pipes Bunny 2"),
(17, 0, @SPELL_CRYOCANNON, 0, 2, 29, 0, @NPC_FREEZING_PIPES_BUNNY_3, 5, 0, 0, 0, "", "I-Scream Cryocannon can be casted near Freezing the Pipes Bunny 3"),
(17, 0, @SPELL_CRYOCANNON, 0, 3, 29, 0, @NPC_FREEZING_PIPES_BUNNY_4, 5, 0, 0, 0, "", "I-Scream Cryocannon can be casted near Freezing the Pipes Bunny 4");
UPDATE `gameobject_template` SET `flags` = `flags`|4 WHERE `entry` BETWEEN @GO_REFRIGERATION_PIPE_1 AND @GO_REFRIGERATION_PIPE_4;
DELETE FROM `gameobject` WHERE `id` BETWEEN @GO_REFRIGERATION_PIPE_1 AND @GO_REFRIGERATION_PIPE_4;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(59894, @GO_REFRIGERATION_PIPE_1, 1, 1, 1, -6518.02, -3305.18, -91.5492, 2.75762, 0, 0, 0.981627, 0.190812, 120, 255, 1),
(59895, @GO_REFRIGERATION_PIPE_2, 1, 1, 1, -6444.39, -3292.77, -104.66, -3.14159, 0, 0, -1, 0, 120, 255, 1),
(59896, @GO_REFRIGERATION_PIPE_3, 1, 1, 1, -6502.88, -3336.42, -85.3293, 4.85202, 0, 0, -0.656058, 0.75471, 120, 255, 1),
(59897, @GO_REFRIGERATION_PIPE_4, 1, 1, 1, -6481.3, -3289.87, -102.505, -2.65289, 0, 0, -0.970295, 0.241925, 120, 255, 1);