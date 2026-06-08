-- [SQL] Quests - Dissension Amongst The Ranks scripted
SET @NPC_CRAZED_COLOSSUS := 19823;
SET @SPELL_ILLIDARI_AGENT_ILLUSION := 38224;
SET @SPELL_ILLIDARI_DISGUISE_M := 38225;
SET @SPELL_ILLIDARI_DISGUISE_F := 38227;
SET @KILL_CREDIT := 22051;
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = -@SPELL_ILLIDARI_AGENT_ILLUSION;
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = @SPELL_ILLIDARI_AGENT_ILLUSION;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(-@SPELL_ILLIDARI_AGENT_ILLUSION, -@SPELL_ILLIDARI_DISGUISE_M, 0, "Illidari Agent Illusion removed, removes male Disguise"),
(-@SPELL_ILLIDARI_AGENT_ILLUSION, -@SPELL_ILLIDARI_DISGUISE_F, 0, "Illidari Agent Illusion removed, removes male Disguise"),
(@SPELL_ILLIDARI_AGENT_ILLUSION, @SPELL_ILLIDARI_DISGUISE_M, 0, "Illidari Agent Illusion male Disguise"),
(@SPELL_ILLIDARI_AGENT_ILLUSION, @SPELL_ILLIDARI_DISGUISE_F, 0, "Illidari Agent Illusion female Disguise");
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0, `ScriptName` = "", `AIName` = "SmartAI" WHERE `entry` = @NPC_CRAZED_COLOSSUS;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_CRAZED_COLOSSUS;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_CRAZED_COLOSSUS;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_CRAZED_COLOSSUS, 0, 0, 0, 6, 0, 100, 0, 0, 0, 0, 0, 33, @KILL_CREDIT, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Crazed Colossus - On Death - KC");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (@SPELL_ILLIDARI_DISGUISE_M, @SPELL_ILLIDARI_DISGUISE_F);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = @NPC_CRAZED_COLOSSUS;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, @SPELL_ILLIDARI_DISGUISE_M, 0, 0, 20, 0, 0, 0, 0, 0, 0, "", "Spell Illidari Disguise targets male players"),
(17, 0, @SPELL_ILLIDARI_DISGUISE_F, 0, 1, 20, 0, 1, 0, 0, 0, 0, "", "Spell Illidari Disguise targets male players"),
(22, 1, @NPC_CRAZED_COLOSSUS, 0, 0, 1, 0, @SPELL_ILLIDARI_DISGUISE_M, 0, 0, 0, 0, "", "Execute smart ai event if target has Illidari male Disguise"),
(22, 1, @NPC_CRAZED_COLOSSUS, 0, 1, 1, 0, @SPELL_ILLIDARI_DISGUISE_F, 0, 0, 0, 0, "", "Execute smart ai event if target has Illidari female Disguise");