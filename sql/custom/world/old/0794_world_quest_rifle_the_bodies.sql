-- [SQL] [Kysio's report] Exploits - Dead Mage Hunter will now despawn when looted
SET @NPC_DEAD_MAGE_HUNTER := 26477;
UPDATE `creature_template` SET `npcflag` = 0, `speed_walk` = 0.888888, `dynamicflags` = 32, `AIName` = "SmartAI" WHERE `entry` = @NPC_DEAD_MAGE_HUNTER;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_DEAD_MAGE_HUNTER;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_DEAD_MAGE_HUNTER AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_DEAD_MAGE_HUNTER, 0, 0, 0, 73, 0, 100, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Dead Mage Hunter - On Spellclick - Despawn");
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = @NPC_DEAD_MAGE_HUNTER;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(@NPC_DEAD_MAGE_HUNTER, 47096, 2, 0),
(@NPC_DEAD_MAGE_HUNTER, 61832, 2, 0);
DELETE FROM `conditions` WHERE `SourceGroup` = @NPC_DEAD_MAGE_HUNTER AND `SourceTypeOrReferenceId` = 18;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, @NPC_DEAD_MAGE_HUNTER, 47096, 0, 0, 8, 0, 11999, 0, 0, 1, 0, 0, "", "Forbidden rewarded quest for spellclick"),
(18, @NPC_DEAD_MAGE_HUNTER, 47096, 0, 0, 8, 0, 12000, 0, 0, 1, 0, 0, "", "Forbidden rewarded quest for spellclick"),
(18, @NPC_DEAD_MAGE_HUNTER, 47096, 0, 0, 9, 0, 11999, 0, 0, 0, 0, 0, "", "Required quest active for spellclick"),
(18, @NPC_DEAD_MAGE_HUNTER, 47096, 0, 1, 9, 0, 12000, 0, 0, 0, 0, 0, "", "Required quest active for spellclick"),
(18, @NPC_DEAD_MAGE_HUNTER, 61832, 0, 0, 8, 0, 11999, 0, 0, 1, 0, 0, "", "Forbidden rewarded quest for spellclick"),
(18, @NPC_DEAD_MAGE_HUNTER, 61832, 0, 0, 8, 0, 12000, 0, 0, 1, 0, 0, "", "Forbidden rewarded quest for spellclick"),
(18, @NPC_DEAD_MAGE_HUNTER, 61832, 0, 0, 9, 0, 11999, 0, 0, 0, 0, 0, "", "Required quest active for spellclick"),
(18, @NPC_DEAD_MAGE_HUNTER, 61832, 0, 1, 9, 0, 12000, 0, 0, 0, 0, 0, "", "Required quest active for spellclick");
DELETE FROM `creature_template_aura` WHERE `entry` = @NPC_DEAD_MAGE_HUNTER;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_DEAD_MAGE_HUNTER, 29266);