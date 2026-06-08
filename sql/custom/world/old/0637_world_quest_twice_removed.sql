-- [SQL] [Implex' report] [11480] Quests - Twice Removed scripted
-- [SQL] [Kysio's report] [11480] Exploits - Call Withered Ent will only be usable on a dead Darkscale Scout
SET @NPC_WITHERED_ENT := 34009;
SET @NPC_DARKSCALE_SCOUT := 33206;
SET @NPC_LADY_JANIRA := 33207;
SET @KILL_CREDIT := 34010;
SET @SPELL_CALL_WITHERED_ENT := 64306;
SET @SPELL_WITHERED_TOUCH := 11442;
UPDATE `creature_template` SET `faction_A` = 79, `faction_H` = 79, `mindmg` = 14, `maxdmg` = 22, `attackpower` = 5, `baseattacktime` = 2000, `unit_flags` = 32768, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_WITHERED_ENT;
UPDATE `creature_template` SET `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_LADY_JANIRA;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_WITHERED_ENT, @NPC_LADY_JANIRA) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_WITHERED_ENT, 0, 0, 0, 0, 0, 100, 0, 2000, 3500, 19000, 22000, 11, @SPELL_WITHERED_TOUCH, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Withered Ent - IC - Cast Withered Touch"),
(@NPC_WITHERED_ENT, 0, 1, 2, 54, 0, 100, 0, 0, 0, 0, 0, 33, @KILL_CREDIT, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Withered Ent - Just Summoned - KC"),
(@NPC_WITHERED_ENT, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 11, @NPC_DARKSCALE_SCOUT, 100, 0, 0, 0, 0, 0, "Nepenthe-Withered Ent - Just Summoned - Attack Darkscale Scout"),
(@NPC_LADY_JANIRA, 0, 0, 1, 4, 0, 100, 1, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - On Aggro - Stop Moving"),
(@NPC_LADY_JANIRA, 0, 1, 2, 61, 0, 100, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - On Aggro - Say Random Line 0"),
(@NPC_LADY_JANIRA, 0, 2, 3, 61, 0, 100, 1, 0, 0, 0, 0, 11, 15547, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - On Aggro - Cast Shoot"),
(@NPC_LADY_JANIRA, 0, 3, 4, 61, 0, 100, 1, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - On Aggro - Stop Melee Attack"),
(@NPC_LADY_JANIRA, 0, 4, 0, 61, 0, 100, 1, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - On Aggro - Set Phase 1"),
(@NPC_LADY_JANIRA, 0, 5, 6, 9, 1, 100, 0, 5, 30, 2300, 3900, 11, 15547, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Cast Shoot"),
(@NPC_LADY_JANIRA, 0, 6, 0, 61, 1, 100, 0, 0, 0, 0, 0, 40, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Set Ranged Weapon Model"),
(@NPC_LADY_JANIRA, 0, 7, 8, 9, 1, 100, 0, 30, 80, 0, 0, 21, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Start Moving when not in Shoot Range"),
(@NPC_LADY_JANIRA, 0, 8, 0, 61, 1, 100, 0, 0, 0, 0, 0, 20, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Start Melee Attack when not in Shoot Range"),
(@NPC_LADY_JANIRA, 0, 9, 10, 9, 1, 100, 0, 0, 10, 0, 0, 21, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Start Moving when not in Shoot Range"),
(@NPC_LADY_JANIRA, 0, 10, 11, 61, 1, 100, 0, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Set Melee Weapon Model when not in Shoot Range"),
(@NPC_LADY_JANIRA, 0, 11, 0, 61, 1, 100, 0, 0, 0, 0, 0, 20, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Start Melee Attack when not in Shoot Range"),
(@NPC_LADY_JANIRA, 0, 12, 13, 9, 1, 100, 0, 11, 25, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Stop Moving at 25 Yards"),
(@NPC_LADY_JANIRA, 0, 13, 14, 61, 1, 100, 0, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Stop Melee Attack at 25 Yards"),
(@NPC_LADY_JANIRA, 0, 14, 0, 61, 1, 100, 0, 0, 0, 0, 0, 40, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Set Ranged Weapon Model at 25 Yards"),
(@NPC_LADY_JANIRA, 0, 15, 16, 7, 1, 100, 1, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Set Melee Weapon Model on Evade"),
(@NPC_LADY_JANIRA, 0, 16, 0, 61, 1, 100, 1, 0, 0, 0, 0, 22, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Reset on Evade"),
(@NPC_LADY_JANIRA, 0, 17, 0, 2, 1, 100, 1, 0, 15, 0, 0, 22, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - At 15% HP - Set Phase 2"),
(@NPC_LADY_JANIRA, 0, 18, 0, 2, 2, 100, 1, 0, 15, 0, 0, 25, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 2 - Flee at 15% HP"),
(@NPC_LADY_JANIRA, 0, 19, 20, 7, 2, 100, 1, 0, 0, 0, 0, 40, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 2 - Set Melee Weapon Model on Evade"),
(@NPC_LADY_JANIRA, 0, 20, 0, 61, 2, 100, 1, 0, 0, 0, 0, 22, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 2 - Reset on Evade"),
(@NPC_LADY_JANIRA, 0, 21, 0, 2, 2, 100, 1, 0, 15, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 2 - Say Text at 15% HP"),
(@NPC_LADY_JANIRA, 0, 22, 0, 2, 1, 100, 0, 0, 40, 14000, 21000, 11, 11642, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lady Janira - Phase 1 - Cast Heal at 40% HP");
DELETE FROM `creature_text` WHERE `entry` = @NPC_LADY_JANIRA;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_LADY_JANIRA, 0, 0, "Queen Azshara will return and your land will be forfeit.", 12, 0, 100, 0, 0, 0, "Lady Janira"),
(@NPC_LADY_JANIRA, 0, 1, "The age of the night elves is coming to a close.", 12, 0, 100, 0, 0, 0, "Lady Janira"),
(@NPC_LADY_JANIRA, 0, 2, "We will suffer no interruptions!", 12, 0, 100, 0, 0, 0, "Lady Janira"),
(@NPC_LADY_JANIRA, 0, 3, "You live on borrowed time. The sea will consume you.", 12, 0, 100, 0, 0, 0, "Lady Janira"),
(@NPC_LADY_JANIRA, 4, 0, "%s attempts to run away in fear!", 16, 0, 100, 0, 0, 0, "Lady Janira");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = @SPELL_CALL_WITHERED_ENT;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, @SPELL_CALL_WITHERED_ENT, 0, 0, 31, 0, 3, @NPC_DARKSCALE_SCOUT, 0, 0, 0, 0, "", "Call Withered Ent targets dead Darkscale Scout"),
(13, 1, @SPELL_CALL_WITHERED_ENT, 0, 0, 36, 1, 0, 0, 0, 1, 0, 0, "" ,"Call Withered Ent targets dead Darkscale Scout");