-- [SQL] [11284] Quests - Bring Down Those Shields scripted
SET @NPC_SCOURGING_CRYSTAL := 24464;
SET @SPELL_FORCE_ARCANE_SHIELD_PURPLE_X3 = 43874;
SET @SPELL_SCOURGING_CRYSTAL_CONTROLLER_MAIN := 50133;
SET @SPELL_SCOURGING_CRYSTAL_CONTROLLER_PERIODIC := 43878;
SET @SPELL_SCOURGING_CRYSTAL_CONTROLLER_DUMMY := 43882;
SET @SPELL_SCOURGING_BEAM := 43872;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (@SPELL_SCOURGING_CRYSTAL_CONTROLLER_PERIODIC, @SPELL_SCOURGING_CRYSTAL_CONTROLLER_DUMMY);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, @SPELL_SCOURGING_CRYSTAL_CONTROLLER_PERIODIC, 0, 0, 31, 0, 3, @NPC_SCOURGING_CRYSTAL, 0, 0, 0, 0, "", "Scourging Crystal Controller Periodic targets Scourging Crystal"),
(13, 1, @SPELL_SCOURGING_CRYSTAL_CONTROLLER_DUMMY, 0, 0, 31, 0, 3, @NPC_SCOURGING_CRYSTAL, 0, 0, 0, 0, "", "Scourging Crystal Controller Dummy targets Scourging Crystal");
DELETE FROM `creature_template_aura` WHERE `entry` = @NPC_SCOURGING_CRYSTAL;
UPDATE `creature_template` SET `unit_flags` = 768, `AIName` = "SmartAI", `ScriptName` = "" WHERE `entry` = @NPC_SCOURGING_CRYSTAL;
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` = @NPC_SCOURGING_CRYSTAL;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_SCOURGING_CRYSTAL;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_SCOURGING_CRYSTAL AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_SCOURGING_CRYSTAL, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_FORCE_ARCANE_SHIELD_PURPLE_X3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Scourging Crystal - On spawn - Cast Scourge Mur'gul Camp: Force Shield Arcane Purple x3 on self"),
(@NPC_SCOURGING_CRYSTAL, 0, 1, 0, 8, 0, 100, 0, @SPELL_SCOURGING_CRYSTAL_CONTROLLER_MAIN, 0, 0, 0, 28, @SPELL_FORCE_ARCANE_SHIELD_PURPLE_X3, 3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Scourging Crystal - On Spellhit Scourging Crystal Controller - Remove Scourge Mur'gul Camp: Force Shield Arcane Purple x3 on self");
DELETE FROM `spell_script_names` WHERE `spell_id` = @SPELL_FORCE_ARCANE_SHIELD_PURPLE_X3 AND `ScriptName` = "spell_q11396_11399_force_shield_arcane_purple_x3";
DELETE FROM `spell_script_names` WHERE `spell_id` = @SPELL_SCOURGING_CRYSTAL_CONTROLLER_MAIN AND `ScriptName` = "spell_q11396_11399_scourging_crystal_controller";
DELETE FROM `spell_script_names` WHERE `spell_id` = @SPELL_SCOURGING_CRYSTAL_CONTROLLER_DUMMY AND `ScriptName` = "spell_q11396_11399_scourging_crystal_controller_dummy";
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(@SPELL_FORCE_ARCANE_SHIELD_PURPLE_X3, "spell_q11396_11399_force_shield_arcane_purple_x3"),
(@SPELL_SCOURGING_CRYSTAL_CONTROLLER_MAIN, "spell_q11396_11399_scourging_crystal_controller"),
(@SPELL_SCOURGING_CRYSTAL_CONTROLLER_DUMMY, "spell_q11396_11399_scourging_crystal_controller_dummy");