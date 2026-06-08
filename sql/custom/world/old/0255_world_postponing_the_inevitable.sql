-- [SQL] [9514] Quests - Postponing the Inevitable (Eastern Plaguelands) scripted
SET @NPC_PLAGUE_DISSEMINATOR := 45475;
SET @NPC_DARK_ADEPT := 8546;
SET @NPC_SHADOWMAGE := 8550;
SET @ITEM_CONTROL_RUNE := 61037;
SET @ITEM_HIDDEN_STASH := 61387;
SET @SPELL_OVERCHARGE := 84973;
SET @SPELL_OVERCHARGE_EFFECT := 84972;
SET @QUEST := 27420;
UPDATE `creature_template` SET `InhabitType` = 4, `AIName` = "SmartAI" WHERE `entry` = @NPC_PLAGUE_DISSEMINATOR;
UPDATE `creature` SET `spawntimesecs` = 120, `spawndist` = 0, `MovementType` = 0 WHERE `id` = @NPC_PLAGUE_DISSEMINATOR;
DELETE FROM `creature_loot_template` WHERE `item` IN (@ITEM_CONTROL_RUNE, @ITEM_HIDDEN_STASH);
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(@NPC_DARK_ADEPT, @ITEM_CONTROL_RUNE, 60, 1, 0, 1, 1),
(@NPC_DARK_ADEPT, @ITEM_HIDDEN_STASH, 10, 1, 0, 1, 1),
(@NPC_SHADOWMAGE, @ITEM_CONTROL_RUNE, 60, 1, 0, 1, 1),
(@NPC_SHADOWMAGE, @ITEM_HIDDEN_STASH, 10, 1, 0, 1, 1);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceEntry` = @ITEM_CONTROL_RUNE;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(1, @NPC_DARK_ADEPT, @ITEM_CONTROL_RUNE, 0, 0, 9, 0, @QUEST, 0, 0, 0, 0, 0, "", "Plague Disseminator Control Rune will drop only on quest"),
(1, @NPC_SHADOWMAGE, @ITEM_CONTROL_RUNE, 0, 0, 9, 0, @QUEST, 0, 0, 0, 0, 0, "", "Plague Disseminator Control Rune will drop only on quest");
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_PLAGUE_DISSEMINATOR AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_PLAGUE_DISSEMINATOR, 0, 0, 1, 8, 0, 100, 0, @SPELL_OVERCHARGE, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Plague Disseminator - On Spellhit - Die"),
(@NPC_PLAGUE_DISSEMINATOR, 0, 1, 0, 61, 0, 100, 0, @SPELL_OVERCHARGE, 0, 0, 0, 41, 6000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Plague Disseminator - On Spellhit - Despawn");
DELETE FROM `spell_linked_spell` WHERE `spell_effect` = @SPELL_OVERCHARGE_EFFECT;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(@SPELL_OVERCHARGE, @SPELL_OVERCHARGE_EFFECT, 0, "Overcharge casts Overcharge Effect");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = @SPELL_OVERCHARGE;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(13, 1, @SPELL_OVERCHARGE, 0, 0, 31, 0, 3, @NPC_PLAGUE_DISSEMINATOR, 0, 0, 0, "", "Overcharge target Plague Disseminator"),
(13, 1, @SPELL_OVERCHARGE, 0, 0, 36, 0, 0, 0, 0, 0, 0, "", "Overcharge target Plague Disseminator alive");
DELETE FROM `spell_area` WHERE `spell` = @SPELL_OVERCHARGE;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`) VALUES
(@SPELL_OVERCHARGE, 2258, 0, 0, 0, 0, 2, 0); -- The Fungal Vale

-- [SQL] Quests - Postponing the Inevitable (The Nexus) script improved
SET @NPC_QUEST_INVISMAN_BUYING_TIME := 26105;
SET @EVENT_SCRIPT_ID := 17364;
SET @GO_SPELLFOCUS_NEXUS_DIMENSIONAL_RIFT := 300183;
UPDATE `creature_template` SET `minlevel` = 71, `maxlevel` = 71, `unit_flags` = 33554688, `flags_extra` = `flags_extra`|128 WHERE `entry` = @NPC_QUEST_INVISMAN_BUYING_TIME;
DELETE FROM `event_scripts` WHERE `id` = @EVENT_SCRIPT_ID;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(@EVENT_SCRIPT_ID, 0, 8, @NPC_QUEST_INVISMAN_BUYING_TIME, 0, 0, 0, 0, 0, 0);
UPDATE `gameobject_template` SET `data1` = 25 WHERE `entry` = @GO_SPELLFOCUS_NEXUS_DIMENSIONAL_RIFT;