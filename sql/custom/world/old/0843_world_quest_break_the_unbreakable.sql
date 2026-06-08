-- [SQL] [9503] Quests - Break the Unbreakable scripted
SET @GO_JADEFIRE_BARRIER := 206625;
SET @NPC_XAVATHRAS := 9454;
SET @EVENT_SCRIPTS_ID := 27019;
SET @SPELL_SLASH_OF_TICHONDRIUS := 88697;
DELETE FROM `conditions` WHERE `SourceEntry` = @SPELL_SLASH_OF_TICHONDRIUS AND `SourceTypeOrReferenceId` IN (13, 17);
DELETE FROM `spell_area` WHERE `spell` = @SPELL_SLASH_OF_TICHONDRIUS;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`) VALUES
(@SPELL_SLASH_OF_TICHONDRIUS, 2481, 0, 0, 0, 0, 2, 0);
UPDATE `gameobject_template` SET `flags` = 32, `data10` = 1, `WDBVerified` = 15595 WHERE `entry` = @GO_JADEFIRE_BARRIER;
DELETE FROM `event_scripts` WHERE `id` = @EVENT_SCRIPTS_ID;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(@EVENT_SCRIPTS_ID, 2, 10, @NPC_XAVATHRAS, 120000, 0, 4581.29, -228.356, 299.614, 4.66003);
DELETE FROM `creature` WHERE `id` = @NPC_XAVATHRAS;
UPDATE `creature_template` SET `mingold` = 299, `maxgold` = 299, `AIName` = "SmartAI" WHERE `entry` = @NPC_XAVATHRAS;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_XAVATHRAS;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_XAVATHRAS AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_XAVATHRAS, 0, 0, 0, 9, 0, 100, 0, 0, 5, 21000, 26000, 11, 13443, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Xavathras - On Close Range - Cast Rend"),
(@NPC_XAVATHRAS, 0, 1, 0, 2, 0, 100, 1, 0, 30, 0, 0, 11, 8599, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Xavathras - On 30% HP - Cast Enrage"),
(@NPC_XAVATHRAS, 0, 2, 0, 2, 0, 100, 1, 0, 30, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Xavathras - On 30% HP - Say Line 0");
DELETE FROM `creature_text` WHERE `entry` = @NPC_XAVATHRAS;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_XAVATHRAS, 0, 0, "Face me, $r, and know the legion's wrath!", 12, 0, 100, 0, 0, 0, "Xavathras");