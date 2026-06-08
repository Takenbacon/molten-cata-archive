-- [SQL] [12183] Quests - Recover the Fallen scripted
SET @NPC_LAUGHING_SISTER_CORPSE := 34426;
SET @SPELL_FEIGN_DEATH := 29266;
SET @SPELL_LOOT_FX := 82781;
SET @SPELL_DUMMY_TRIGGER := 13567;
SET @SPELL_SUMMON_CORPSE := 82824;
SET @ITEM_LAUGHING_SISTER_CORPSE := 46543;
SET @QUEST := 13928;
UPDATE `creature_template` SET `npcflag` = 16777216, `dynamicflags` = 0, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_LAUGHING_SISTER_CORPSE;
DELETE FROM `creature_template_aura` WHERE `entry` = @NPC_LAUGHING_SISTER_CORPSE;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_LAUGHING_SISTER_CORPSE, @SPELL_FEIGN_DEATH),
(@NPC_LAUGHING_SISTER_CORPSE, @SPELL_LOOT_FX);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = @NPC_LAUGHING_SISTER_CORPSE;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(@NPC_LAUGHING_SISTER_CORPSE, @SPELL_DUMMY_TRIGGER, 1, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = @NPC_LAUGHING_SISTER_CORPSE;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, @NPC_LAUGHING_SISTER_CORPSE, @SPELL_DUMMY_TRIGGER, 0, 0, 8, 0, @QUEST, 0, 0, 1, 0, 0, "", "Forbidden rewarded quest for spellclick"),
(18, @NPC_LAUGHING_SISTER_CORPSE, @SPELL_DUMMY_TRIGGER, 0, 0, 9, 0, @QUEST, 0, 0, 0, 0, 0, "", "Required quest active for spellclick");
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_LAUGHING_SISTER_CORPSE AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_LAUGHING_SISTER_CORPSE, 0, 0, 1, 8, 0, 100, 0, @SPELL_DUMMY_TRIGGER, 0, 60000, 60000, 56, @ITEM_LAUGHING_SISTER_CORPSE, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Laughing Sister's Corpse - On Spellclick - Create Laughing Sister's Corpse"),
(@NPC_LAUGHING_SISTER_CORPSE, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Laughing Sister's Corpse - On Spellclick - Delayed Despawn");
UPDATE `creature` SET `modelid` = 2723, `spawntimesecs` = 120 WHERE `id` = @NPC_LAUGHING_SISTER_CORPSE;