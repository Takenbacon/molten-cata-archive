-- [SQL] Quests - Seeds of Their Demise scripted
SET @ENTRY_WAILING_WEED := 40066;
UPDATE `creature_template` SET `exp` = 3, `faction_A` = 2000, `faction_H` = 2000, `unit_class` = 8, `unit_flags` = 32768, `AIName` = 'SmartAI', `flags_extra` = 64, `WDBVerified` = 15595 WHERE `entry` = @ENTRY_WAILING_WEED;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @ENTRY_WAILING_WEED AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_WAILING_WEED, 0, 2, 0, 1, 0, 100, 0, 500, 1000, 25000, 25000, 11, 74737, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Wailing Weed - OOC - Cast Leafy Wail"),
(@ENTRY_WAILING_WEED, 0, 3, 0, 0, 0, 100, 0, 500, 1000, 12000, 12000, 11, 80546, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Wailing Weed - IC - Cast Bile Blast"),
(@ENTRY_WAILING_WEED, 0, 4, 0, 6, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Wailing Weed - On Death - Emote Line 0");
DELETE FROM `creature_text` WHERE `entry` = @ENTRY_WAILING_WEED;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@ENTRY_WAILING_WEED, 0, 0, "Wailing Weed emits a shrill cry!", 16, 0, 100, 0, 0, 0, "Wailing Weed");
DELETE FROM `creature_loot_template` WHERE `entry` = @ENTRY_WAILING_WEED AND `item` != 53102;
DELETE FROM `creature_template_emote` WHERE `entry` = @ENTRY_WAILING_WEED;
INSERT INTO `creature_template_emote` (`entry`, `emote`) VALUES
(@ENTRY_WAILING_WEED, 429);