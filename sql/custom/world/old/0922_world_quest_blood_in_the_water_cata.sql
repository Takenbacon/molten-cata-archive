-- [SQL] [1494] Quests - Blood in the Water scripted
SET @NPC_RAVENOUS_JAWS := 29392;
SET @SPELL_GORE_BLADDER := 6509;
SET @SPELL_UNDERWATER_BLOOD := 47172;
SET @SPELL_THRASH := 3391;
SET @KILL_CREDIT := 29391;
DELETE FROM `spell_scripts` WHERE `id` = @SPELL_GORE_BLADDER;
UPDATE `creature_template` SET `KillCredit2` = 0, `ScriptName` = "", `AIName` = "SmartAI" WHERE `entry` = @NPC_RAVENOUS_JAWS;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_RAVENOUS_JAWS;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_RAVENOUS_JAWS;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_RAVENOUS_JAWS, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 11300, 13400, 11, @SPELL_THRASH, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ravenous Jaws - IC - Cast Thrash"),
(@NPC_RAVENOUS_JAWS, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_UNDERWATER_BLOOD, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ravenous Jaws - On Death - Cast Underwater Blood"),
(@NPC_RAVENOUS_JAWS, 0, 2, 3, 8, 0, 100, 0, @SPELL_GORE_BLADDER, 0, 0, 0, 33, @KILL_CREDIT, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ravenous Jaws - On Spellhit - KC"),
(@NPC_RAVENOUS_JAWS, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ravenous Jaws - On Spellhit - Despawn");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = @SPELL_GORE_BLADDER; 
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(17, 0, @SPELL_GORE_BLADDER, 0, 1, 1, @SPELL_UNDERWATER_BLOOD, 0, 0, 0, "", "Cast Gore Bladder only if Cosmetic - Underwater Blood (no sound) aura is active");