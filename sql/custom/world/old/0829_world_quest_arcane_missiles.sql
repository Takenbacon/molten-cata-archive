-- [SQL] [Kysio's report] Quests - Arcane Missiles for Worgen hotfixed
-- [SQL] [Kysio's report] Quests - Charge for Worgen hotfixed
-- [SQL] [Kysio's report] Quests - Steady Shot for Worgen hotfixed
-- [SQL] [Kysio's report] Quests - Eviscerate for Worgen hotfixed
-- [SQL] [Kysio's report] Quests - Immolate for Worgen hotfixed
SET @NPC_BLOODFANG_WORGEN := 35118;
UPDATE `creature_template` SET `faction_A` = 2179, `faction_H` = 2179, `npcflag` = 2, `baseattacktime` = 2000, `unit_flags` = 32768, `dynamicflags` = 0, `AIName` = "SmartAI", `ScriptName` = "", `WDBVerified` = 15595 WHERE `entry` = @NPC_BLOODFANG_WORGEN;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_BLOODFANG_WORGEN AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_BLOODFANG_WORGEN, 0, 0, 1, 2, 0, 100, 1, 0, 30, 0, 0, 11, 8599, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bloodfang Worgen - at 30% HP - Cast Enrage"),
(@NPC_BLOODFANG_WORGEN, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bloodfang Worgen - at 30% HP - Say Text"),
(@NPC_BLOODFANG_WORGEN, 0, 2, 0, 8, 0, 100, 1, 100, 0, 0, 0, 33, 44175, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bloodfang Worgen - On Spellhit Charge - Quest Credit"),
(@NPC_BLOODFANG_WORGEN, 0, 3, 0, 8, 0, 100, 1, 56641, 0, 0, 0, 33, 44175, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bloodfang Worgen - On Spellhit Steady Shot - Quest Credit"),
(@NPC_BLOODFANG_WORGEN, 0, 4, 0, 8, 0, 100, 1, 2098, 0, 0, 0, 33, 44175, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bloodfang Worgen - On Spellhit Eviscerate - Quest Credit"),
(@NPC_BLOODFANG_WORGEN, 0, 5, 0, 8, 0, 100, 1, 5143, 0, 0, 0, 33, 44175, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bloodfang Worgen - On Spellhit Arcane Missiles - Quest Credit"),
(@NPC_BLOODFANG_WORGEN, 0, 6, 0, 8, 0, 100, 1, 348, 0, 0, 0, 33, 44175, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bloodfang Worgen - On Spellhit Immolate - Quest Credit");
DELETE FROM `creature_text` WHERE `entry` = @NPC_BLOODFANG_WORGEN;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_BLOODFANG_WORGEN, 0, 0, "%s goes into a frenzy!", 16, 0, 100, 0, 0, 0, "Bloodfang Worgen");