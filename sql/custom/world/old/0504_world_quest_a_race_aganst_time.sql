-- [SQL] Quests - A Race Against Time scripted
SET @ENTRY_SALRAND := 25584;
SET @ENTRY_BERYL_INVISMAN := 25594;
SET @GO_BERYL_SHIELD := 187773;
SET @GO_BERYL_SHIELD_FOCUS := 300176;
SET @SPELL_BEAM := 45777;
SET @SPELL_THROW_DETONATOR := 45780;
SET @SPELL_SUMMON_DETONATOR := 45791;
SET @SPELL_EXPLOSION := 45796;
SET @SPELL_LOCKBOX := 45809;
SET @OGUID := 40013;
SET @QUEST := 11671;
UPDATE `gameobject_template` SET `data1` = 80 WHERE `entry` = @GO_BERYL_SHIELD_FOCUS; -- spell focus radius
UPDATE `gameobject_template` SET `flags` = 32 WHERE `entry` = @GO_BERYL_SHIELD; -- shield: no despawn flag
DELETE FROM `gameobject` WHERE `id` = @GO_BERYL_SHIELD_FOCUS;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(@OGUID+0, @GO_BERYL_SHIELD_FOCUS, 571, 1, 1, 3392.85, 6161.089, 79.8313, 0, 0, 0, 0, 0, 90, 0, 1);
UPDATE `creature_template` SET `InhabitType` = 4,`unit_flags` = 256,`AIName` = "SmartAI" WHERE `entry` = @ENTRY_SALRAND;
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @ENTRY_BERYL_INVISMAN;
DELETE FROM `creature_template_bytes` WHERE `entry` = @ENTRY_SALRAND;
INSERT INTO `creature_template_bytes` (`entry`,`index`,`bytes`) VALUES
(@ENTRY_SALRAND, 1, 1);
DELETE FROM `creature_template_aura` WHERE `entry` = @ENTRY_SALRAND;
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(@ENTRY_SALRAND, 45775);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @ENTRY_SALRAND;
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` IN (@ENTRY_SALRAND, @ENTRY_BERYL_INVISMAN)) OR (`source_type` = 9 AND `entryorguid` IN (@ENTRY_SALRAND*100, @ENTRY_BERYL_INVISMAN*100));
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY_SALRAND, 0, 0, 0, 38, 0, 100, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Inquisitor Salrand - On data 1 1 - Say"),
(@ENTRY_SALRAND, 0, 1, 2, 38, 0, 100, 1, 1, 2, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Inquisitor Salrand - On data 1 2 - Say"),
(@ENTRY_SALRAND, 0, 2, 0, 61, 0, 100, 1, 0, 0, 0, 0, 80, @ENTRY_SALRAND*100, 0, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Inquisitor Salrand - On data 1 2 - Run script"),
(@ENTRY_SALRAND, 0, 3, 4, 6, 0, 100, 1, 0, 0, 0, 0, 11, @SPELL_LOCKBOX, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Inquisitor Salrand - On death - Cast spell"),
(@ENTRY_SALRAND, 0, 4, 0, 61, 0, 100, 1, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Inquisitor Salrand - On death - Say"),
(@ENTRY_SALRAND, 0, 5, 0, 11, 0, 100, 1, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 15, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Inquisitor Salrand - On respawn - Evade"),
(@ENTRY_SALRAND*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 60, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Inquisitor Salrand - On script - set fly off"),
(@ENTRY_SALRAND*100, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 3392.852, 6161.092, 79.83095, 0, "Nepenthe-Inquisitor Salrand - On script - Move to pos"),
(@ENTRY_SALRAND*100, 9, 2, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 19, 256, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Inquisitor Salrand - On script - Set unit flags"),
(@ENTRY_BERYL_INVISMAN, 0, 0, 0, 8, 0, 100, 0, @SPELL_THROW_DETONATOR, 0, 0, 0, 80, @ENTRY_BERYL_INVISMAN*100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Beryl Point InvisMan - On spellhit - Run Script"),
(@ENTRY_BERYL_INVISMAN*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_SUMMON_DETONATOR, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Beryl Point InvisMan - On script - Cast Spell"),
(@ENTRY_BERYL_INVISMAN*100, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, @ENTRY_SALRAND, 100, 0, 0, 0, 0, 0, "Nepenthe-Beryl Point InvisMan - On script - Set Data"),
(@ENTRY_BERYL_INVISMAN*100, 9, 2, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 45, 1, 2, 0, 0, 0, 0, 19, @ENTRY_SALRAND, 100, 0, 0, 0, 0, 0, "Nepenthe-Beryl Point InvisMan - On script - Set Data"),
(@ENTRY_BERYL_INVISMAN*100, 9, 3, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 11, @SPELL_EXPLOSION, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Beryl Point InvisMan - On script - Cast Spell");
DELETE FROM `creature_text` WHERE `entry` = @ENTRY_SALRAND;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY_SALRAND, 0, 0, "What is the meaning of this disturbance?!", 14, 0, 100, 0, 0, 0, "Inquisitor Salrand to Beryl Point InvisMan"),
(@ENTRY_SALRAND, 1, 0, "Who dares interrupt my work!? Show yourself, coward!", 14, 0, 100, 0, 0, 0, "Inquisitor Salrand to Beryl Point InvisMan"),
(@ENTRY_SALRAND, 2, 0, "I've destroyed the key! Your cherished archmage belongs to Malygos!", 12, 0, 100, 0, 0, 0, "Inquisitor Salrand");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = @SPELL_THROW_DETONATOR;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, @SPELL_THROW_DETONATOR, 0, 0, 31, 0, 3, @ENTRY_BERYL_INVISMAN, 0, 0, 0, '', "Throw Beryl Shield Detonator target Beryl Point InvisMan");