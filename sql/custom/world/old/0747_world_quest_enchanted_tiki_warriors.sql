-- [SQL] [7336] Quests - Enchanted Tiki Warriors fixed
SET @NPC_ENCHANTED_TIKI_WARRIOR := 28882;
UPDATE `creature_template` SET `faction_A` = 2069, `faction_H` = 2069, `dynamicflags` = 0, `AIName` = "SmartAI", `flags_extra` = 0 WHERE `entry` = @NPC_ENCHANTED_TIKI_WARRIOR;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_ENCHANTED_TIKI_WARRIOR;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_ENCHANTED_TIKI_WARRIOR AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_ENCHANTED_TIKI_WARRIOR, 0, 0, 0, 0, 0, 100, 1, 1000, 1000, 0, 0, 11, 54647, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Enchanted Tiki Warrior - IC - Cast Spirit Burn"),
(@NPC_ENCHANTED_TIKI_WARRIOR, 0, 1, 0, 0, 0, 100, 0, 9000, 21000, 12000, 24000, 11, 54657, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Enchanted Tiki Warrior - IC - Cast Incorporeal");
DELETE FROM `creature_template_aura` WHERE `entry` = @NPC_ENCHANTED_TIKI_WARRIOR;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_ENCHANTED_TIKI_WARRIOR, 52619);