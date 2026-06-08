-- [SQL] Quests - A New Master scripted
SET @ENTRY_TWILIGHT_INFERNO_LORD := 39974;
SET @ENTRY_SUBJUGATED_INFERNO_LORD := 40093;
SET @KILL_CREDIT := 40099;
SET @SPELL_SUBJUGATE := 74763;
SET @SPELL_SUMMON_SUBJUGATED_INFERNO_LORD := 74760;
SET @SPELL_DIZZY := 69526;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 3, `faction_A` = 2146, `faction_H` = 2146, `mindmg` = 307, `maxdmg` = 459, `attackpower` = 115, `dmg_multiplier` = 1.4, `unit_class` = 8, `unit_flags` = 32768, `AIName` = 'SmartAI', `WDBVerified` = 15595 WHERE `entry` = @ENTRY_TWILIGHT_INFERNO_LORD;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 3, `faction_A` = 35, `faction_H` = 35, `mindmg` = 307, `maxdmg` = 459, `attackpower` = 115, `dmg_multiplier` = 1.4, `unit_class` = 8, `unit_flags` = 32768, `WDBVerified` = 15595 WHERE `entry` = @ENTRY_SUBJUGATED_INFERNO_LORD;
DELETE FROM `creature` WHERE `id` = @ENTRY_SUBJUGATED_INFERNO_LORD;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @ENTRY_TWILIGHT_INFERNO_LORD AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Aggro - Set Phase 1"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 1, 0, 4, 1, 100, 1, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Aggro - Stop Moving"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 2, 0, 4, 1, 100, 1, 0, 0, 0, 0, 11, 32707, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Aggro - Cast Incinerate"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 3, 0, 4, 1, 100, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Aggro - Say Random Line 0"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 4, 0, 9, 1, 100, 0, 0, 40, 3400, 4700, 11, 32707, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - IC - Cast Incinerate"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 5, 0, 9, 1, 100, 0, 40, 100, 0, 0, 21, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Range - Start Moving when not in Incinerate Range"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 6, 0, 9, 1, 100, 0, 10, 15, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Range - Stop Moving at 15 Yards"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 7, 0, 9, 1, 100, 0, 0, 40, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Range - Stop Moving when in Incinerate Range"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 8, 0, 3, 1, 100, 0, 0, 15, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Low Mana - Set Phase 2 at 15% Mana"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 9, 0, 3, 2, 100, 0, 0, 15, 0, 0, 21, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Low Mana - Start Moving at 15% Mana"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 10, 0, 3, 2, 100, 0, 30, 100, 100, 100, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Enough Mana - Set Phase 1 When Mana is above 30%"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 11, 0, 2, 2, 100, 1, 0, 15, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Low Health - Set Phase 3 at 15% HP"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 12, 0, 2, 3, 100, 1, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Low Health - Flee at 15% HP"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 13, 0, 7, 3, 100, 1, 0, 0, 0, 0, 22, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Evade - Reset"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 14, 0, 2, 3, 100, 1, 0, 15, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Low Health - Say Text at 15% HP"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 15, 16, 0, 1, 100, 0, 4000, 7000, 17000, 17000, 11, 11962, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - IC - Cast Immolate"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 16, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - IC - Say Random Line 1"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 17, 0, 0, 1, 100, 0, 9000, 9000, 11000, 13000, 11, 13339, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - IC - Cast Fire Blast"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 18, 0, 6, 0, 100, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Death - Say Random Line 2"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 19, 20, 8, 0, 100, 0, @SPELL_SUBJUGATE, 0, 10000, 10000, 33, @KILL_CREDIT, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Spellhit - KC"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 20, 21, 61, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_SUMMON_SUBJUGATED_INFERNO_LORD, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Spellhit - Cast Summon Subjugated Inferno Lord"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 21, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Twilight Inferno Lord - On Spellhit - Despawn");
DELETE FROM `creature_text` WHERE `entry` = @ENTRY_TWILIGHT_INFERNO_LORD;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 1, "You will make an excellent sacrifice.", 12, 0, 100, 0, 0, 0, "Twilight Inferno Lord"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 2, "All will be ash.", 12, 0, 100, 0, 0, 0, "Twilight Inferno Lord"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 3, "Flames below, obey the call of the Twilight's Hammer!", 12, 0, 100, 0, 0, 0, "Twilight Inferno Lord"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 0, 4, "The end of all things is upon us!", 12, 0, 100, 0, 0, 0, "Twilight Inferno Lord"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 1, 0, "This world will burn.", 12, 0, 100, 0, 0, 0, "Twilight Inferno Lord"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 1, 1, "You only delay the inevitable.", 12, 0, 100, 0, 0, 0, "Twilight Inferno Lord"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 2, 0, "The flames... they lick... they bite... always biting...", 12, 0, 100, 0, 0, 0, "Twilight Inferno Lord"),
(@ENTRY_TWILIGHT_INFERNO_LORD, 2, 1, "I just want to set the world on fire....", 12, 0, 100, 0, 0, 0, "Twilight Inferno Lord");
DELETE FROM `spell_scripts` WHERE `id` = @SPELL_SUBJUGATE;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = @SPELL_SUBJUGATE;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = @SPELL_SUMMON_SUBJUGATED_INFERNO_LORD;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, @SPELL_SUBJUGATE, 0, 0, 31, 1, 3, @ENTRY_TWILIGHT_INFERNO_LORD, 0, 0, 0, '', "Subjugate targets Twilight Inferno Lord"),
(17, 0, @SPELL_SUBJUGATE, 0, 0, 36, 1, 0, 0, 0, 1, 0, '', "Subjugate targets dead Twilight Inferno Lord"),
(13, 1, @SPELL_SUMMON_SUBJUGATED_INFERNO_LORD, 0, 0, 31, 0, 3, @ENTRY_TWILIGHT_INFERNO_LORD, 0, 0, 0, '', "Summon Subjugated Inferno Lord targets Twilight Inferno Lord"),
(13, 1, @SPELL_SUMMON_SUBJUGATED_INFERNO_LORD, 0, 0, 36, 0, 0, 0, 0, 1, 0, '', "Summon Subjugated Inferno Lord targets dead Twilight Inferno Lord");
DELETE FROM `creature_template_aura` WHERE `entry` = @ENTRY_SUBJUGATED_INFERNO_LORD;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@ENTRY_SUBJUGATED_INFERNO_LORD, @SPELL_DIZZY);