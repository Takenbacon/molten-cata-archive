-- [SQL] Quests - Inciting the Elements scripted
SET @ENTRY_FAERIE_DRAGON := 39921;
SET @ENTRY_TWILIGHT_INCITER := 39926;
SET @SPELL_FEED_BERRIES := 74513;
DELETE FROM `creature` WHERE `id` = @ENTRY_TWILIGHT_INCITER;
UPDATE `creature` SET spawntimesecs = 30 WHERE `id` = @ENTRY_FAERIE_DRAGON;
DELETE FROM `creature_template_aura` WHERE `entry` = @ENTRY_TWILIGHT_INCITER;
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(@ENTRY_TWILIGHT_INCITER, 30991); -- Stealth
UPDATE `creature_template` SET `exp` = 3, `mindmg` = 391, `maxdmg` = 585, `attackpower` = 146, `dmg_multiplier` = 1.1, `baseattacktime` = 2000, `unit_class` = 2, `WDBVerified` = 15595, `AIName` = "SmartAI" WHERE `entry` = @ENTRY_FAERIE_DRAGON;
UPDATE `creature_template` SET `faction_A` = 2232, `faction_H` = 2232, `unit_flags` = 32768, `InhabitType` = 3, `WDBVerified` = 15595, `AIName` = "SmartAI" WHERE `entry` = 39926;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY_FAERIE_DRAGON, @ENTRY_TWILIGHT_INCITER) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @ENTRY_FAERIE_DRAGON*100 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY_FAERIE_DRAGON, 0, 0, 1, 8, 0, 100, 0, @SPELL_FEED_BERRIES, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Faerie Dragon - On Spellhit - Store Target"),
(@ENTRY_FAERIE_DRAGON, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, "Nepenthe-Faerie Dragon - On Spellhit - Say Random Line 0"),
(@ENTRY_FAERIE_DRAGON, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 80, @ENTRY_FAERIE_DRAGON*100, 0, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Faerie Dragon - On Spellhit - Run Script"),
(@ENTRY_FAERIE_DRAGON*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 46, 15, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Faerie Dragon - On Script - Move Forward 15 yards"),
(@ENTRY_FAERIE_DRAGON*100, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @ENTRY_TWILIGHT_INCITER, 3, 90000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Faerie Dragon - On Script - Summon Twilight Inciter"),
(@ENTRY_FAERIE_DRAGON*100, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, "Nepenthe-Faerie Dragon - On Script - Say Line 1"),
(@ENTRY_FAERIE_DRAGON*100, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Faerie Dragon - On Script - Despawn"),
(@ENTRY_TWILIGHT_INCITER, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inciter - On Aggro - Say Random Line 0"),
(@ENTRY_TWILIGHT_INCITER, 0, 1, 0, 0, 0, 100, 0, 8000, 9000, 18000, 19000, 11, 80576, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inciter - IC - Casts Shadowstep"),
(@ENTRY_TWILIGHT_INCITER, 0, 2, 0, 67, 0, 100, 0, 3900, 6900, 0, 0, 11, 37685, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inciter - Behind Target - Casts Backstab");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = @SPELL_FEED_BERRIES;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, @SPELL_FEED_BERRIES, 0, 0, 31, 1, 3, @ENTRY_FAERIE_DRAGON, 0, 0, 0, '', "Feed Berries targets Faerie Dragon");
DELETE FROM `creature_text` WHERE `entry` IN (@ENTRY_FAERIE_DRAGON, @ENTRY_TWILIGHT_INCITER);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@ENTRY_FAERIE_DRAGON, 0, 0, "Meep! $R is good friend. Follow now! We find intruder!", 12, 0, 100, 0, 0, 0, "Faerie Dragon"),
(@ENTRY_FAERIE_DRAGON, 0, 1, "Over here! You must stop them!", 12, 0, 100, 0, 0, 0, "Faerie Dragon"),
(@ENTRY_FAERIE_DRAGON, 0, 2, "Over here, $n!", 12, 0, 100, 0, 0, 0, "Faerie Dragon"),
(@ENTRY_FAERIE_DRAGON, 0, 3, "They hide this way! Quick!", 12, 0, 100, 0, 0, 0, "Faerie Dragon"),
(@ENTRY_FAERIE_DRAGON, 0, 4, "We find evil ones now! Follow!", 12, 0, 100, 0, 0, 0, "Faerie Dragon"),
(@ENTRY_FAERIE_DRAGON, 0, 5, "We finds evil one! Quick!", 12, 0, 100, 0, 0, 0, "Faerie Dragon"),
(@ENTRY_FAERIE_DRAGON, 0, 6, "We finds evil one! Quick!", 12, 0, 100, 0, 0, 0, "Faerie Dragon"),
(@ENTRY_FAERIE_DRAGON, 1, 0, "You must fight now, $n!", 12, 0, 100, 0, 0, 0, "Faerie Dragon"),
(@ENTRY_TWILIGHT_INCITER, 0, 0, "How did you find me? It matters little... you will die!", 12, 0, 100, 0, 0, 0, "Twilight Inciter"),
(@ENTRY_TWILIGHT_INCITER, 0, 1, "I've been spotted? Time to die!", 12, 0, 100, 0, 0, 0, "Twilight Inciter"),
(@ENTRY_TWILIGHT_INCITER, 0, 2, "You might have found me, but you won't bring word back to the others!", 12, 0, 100, 0, 0, 0, "Twilight Inciter"),
(@ENTRY_TWILIGHT_INCITER, 0, 3, "You will not give away my position, $r!", 12, 0, 100, 0, 0, 0, "Twilight Inciter");