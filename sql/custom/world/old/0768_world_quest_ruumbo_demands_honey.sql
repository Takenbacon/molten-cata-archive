-- [SQL] [9523] [Blue's report] Quests - Ruumbo Demands Honey scripted
-- [SQL] Quests - Ruumbo Demands Justice fixed
-- [SQL] [9524] Quests - Dance for Ruumbo! scripted
SET @GO_TOTEM_OF_RUUMBO := 206585;
SET @NPC_FELWOOD_HONEY_BUNNY := 47308;
SET @NPC_ROMOS_STANDARD_BUNNY := 37522;
SET @NPC_DRIZLE := 48460;
SET @NPC_FERLI := 48461;
SET @NPC_RUUMBOS_SILLY_DANCE_CREDIT := 47555;
SET @GO_SPELLFOCUS_DEADWOOD_HONEY_HIVE := 301091;
SET @SPELL_SWIPE_HONEY := 88254;
SET @SPELL_BEES_BEES := 88425;
SET @SPELL_SPASH_BEES := 88426;
SET @SPELL_RUUMBOS_SILLY_DANCE := 88665;
SET @SPELL_SIT := 91298;
SET @ITEM_DEADWOOD_HONEY_GLOB := 62820;
SET @QUEST_RUUMBO_DEMANDS_HONEY := 27989;
SET @QUEST_DANCE_FOR_RUUMBO := 27995;
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` IN (@NPC_FELWOOD_HONEY_BUNNY, @NPC_ROMOS_STANDARD_BUNNY);
UPDATE `creature_template` SET `minlevel` = 45, `maxlevel` = 45, `speed_walk` = 0.666668, `speed_run` = 0.992063, `mindmg` = 66, `maxdmg` = 99, `attackpower` = 25, `baseattacktime` = 2000, `unit_flags` = 32768, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` IN (@NPC_DRIZLE, @NPC_FERLI);
UPDATE `gameobject_template` SET `flags` = 32, `data3` = 0, `AIName` = "SmartGameObjectAI", `WDBVerified` = 15595 WHERE `entry` = @GO_TOTEM_OF_RUUMBO;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = @SPELL_SWIPE_HONEY;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, @SPELL_SWIPE_HONEY, 0, 0, 31, 0, 3, @NPC_FELWOOD_HONEY_BUNNY, 0, 0, 0, "", "Swipe Honey targets Felwood Honey Bunny"),
(17, 0, @SPELL_SWIPE_HONEY, 0, 0, 29, 0, @NPC_FELWOOD_HONEY_BUNNY, 5, 0, 0, 0, "", "Swipe Honey can be casted near Felwood Honey Bunny");
DELETE FROM `gameobject` WHERE `id` = @GO_SPELLFOCUS_DEADWOOD_HONEY_HIVE;
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` = @NPC_FELWOOD_HONEY_BUNNY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_FELWOOD_HONEY_BUNNY, @NPC_ROMOS_STANDARD_BUNNY, @NPC_DRIZLE, @NPC_FERLI);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_FELWOOD_HONEY_BUNNY, @NPC_ROMOS_STANDARD_BUNNY, @NPC_DRIZLE, @NPC_FERLI) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @GO_TOTEM_OF_RUUMBO AND `source_type` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_DRIZLE*100 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_FELWOOD_HONEY_BUNNY, 0, 0, 1, 8, 0, 100, 0, @SPELL_SWIPE_HONEY, 0, 0, 0, 56, @ITEM_DEADWOOD_HONEY_GLOB, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Felwood Honey Bunny - On Spellhit - Add item"),
(@NPC_FELWOOD_HONEY_BUNNY, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Felwood Honey Bunny - On Spellhit - Despawn"),
(@NPC_FELWOOD_HONEY_BUNNY, 0, 2, 0, 8, 0, 60, 0, @SPELL_SWIPE_HONEY, 0, 0, 0, 11, @SPELL_BEES_BEES, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Felwood Honey Bunny - On Spellhit - Cast Bees! BEES!"),
(@NPC_ROMOS_STANDARD_BUNNY, 0, 0, 0, 10, 0, 100, 0, 1, 8, 10000, 10000, 11, @SPELL_SPASH_BEES, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Romo's Standard Bunny - On LoS - Remove Bees! BEES! aura"),
(@GO_TOTEM_OF_RUUMBO, 1, 0, 1, 19, 0, 100, 0, @QUEST_DANCE_FOR_RUUMBO, 0, 0, 0, 85, @SPELL_RUUMBOS_SILLY_DANCE, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Totem Of Ruumbo - On Quest Accept - Cast Ruumbo's Silly Dance"),
(@GO_TOTEM_OF_RUUMBO, 1, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 5, 10, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Totem Of Ruumbo - On Quest Accept - Emote Dance"),
(@GO_TOTEM_OF_RUUMBO, 1, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_DRIZLE, 8, 0, 0, 0, 0, 8, 0, 0, 0, 3852.05, -1323.41, 211.731, -0.777, "Nepenthe-Totem Of Ruumbo - On Script - Summon Drizle"),
(@GO_TOTEM_OF_RUUMBO, 1, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_FERLI, 8, 0, 0, 0, 0, 8, 0, 0, 0, 3852.05, -1323.41, 211.731, -0.777, "Nepenthe-Totem Of Ruumbo - On Script - Summon Ferli"),
(@NPC_DRIZLE, 0, 0, 0, 63, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_DRIZLE*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Drizle - Just Created - Run Script"),
(@NPC_DRIZLE*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_SIT, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Drizle Cast Sit"),
(@NPC_DRIZLE*100, 9, 1, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Drizle Say Line 0"),
(@NPC_DRIZLE*100, 9, 2, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 11, @NPC_FERLI, 50, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Ferli Say Line 0"),
(@NPC_DRIZLE*100, 9, 3, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 5, 30, 0, 0, 0, 0, 0, 18, 20, 0, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Remove Emote Dance from player"),
(@NPC_DRIZLE*100, 9, 4, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Drizle Say Line 1"),
(@NPC_DRIZLE*100, 9, 5, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 97, 30, 10, 0, 0, 0, 0, 1, 0, 0, 0, 3850.448486, -1328.191406, 210.994507, 4.575102, "Nepenthe-Drizle - On Script - Drizle Fall out of the totem"),
(@NPC_DRIZLE*100, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 11, @NPC_FERLI, 50, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Set Data 1 1 Ferli"),
(@NPC_DRIZLE*100, 9, 7, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 11, @NPC_FERLI, 50, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Ferli Say Line 1"),
(@NPC_DRIZLE*100, 9, 8, 0, 0, 0, 100, 0, 0, 0, 0, 0, 33, @NPC_RUUMBOS_SILLY_DANCE_CREDIT, 0, 0, 0, 0, 0, 18, 20, 0, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - KC"),
(@NPC_DRIZLE*100, 9, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 28, @SPELL_SIT, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Drizle Remove Aura Sit"),
(@NPC_DRIZLE*100, 9, 10, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 1, 2, 0, 0, 0, 0, 11, @NPC_FERLI, 50, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Set Data 1 2 Ferli"),
(@NPC_DRIZLE*100, 9, 11, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Drizle Say Line 2"),
(@NPC_DRIZLE*100, 9, 12, 0, 0, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Drizle Set Run"),
(@NPC_DRIZLE*100, 9, 13, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 3814.430908, -1401.112549, 203.355164, 4.223166, "Nepenthe-Drizle - On Script - Drizle Move to pos"),
(@NPC_DRIZLE*100, 9, 15, 0, 0, 0, 100, 0, 0, 0, 0, 0, 41, 8000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Drizle Despawn"),
(@NPC_DRIZLE*100, 9, 16, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 45, 1, 3, 0, 0, 0, 0, 11, @NPC_FERLI, 50, 0, 0, 0, 0, 0, "Nepenthe-Drizle - On Script - Set Data 1 3 Ferli"),
(@NPC_FERLI, 0, 0, 1, 63, 0, 100, 0, 0, 0, 0, 0, 83, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ferli - Just Created - Remove Questgiver Flag"),
(@NPC_FERLI, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_SIT, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ferli - Just Created - Cast Sit"),
(@NPC_FERLI, 0, 2, 0, 38, 0, 100, 0, 1, 1, 0, 0, 97, 30, 10, 0, 0, 0, 0, 1, 0, 0, 0, 3855.170410, -1320.033936, 211.823410, 0.073702, "Nepenthe-Ferli - On Data set 1 1 - Fall out of the totem"),
(@NPC_FERLI, 0, 3, 0, 38, 0, 100, 0, 1, 2, 0, 0, 28, @SPELL_SIT, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ferli - On Data set 1 2 - Remove Aura Sit"),
(@NPC_FERLI, 0, 4, 5, 38, 0, 100, 0, 1, 3, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ferli - On Data set 1 3 - Set Run"),
(@NPC_FERLI, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 3938.814941, -1283.538208, 227.566406, 0.278738, "Nepenthe-Ferli - On Data set 1 3 - Move to pos"),
(@NPC_FERLI, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 8000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ferli - On Data set 1 3 - Despawn");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = @NPC_ROMOS_STANDARD_BUNNY;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, @NPC_ROMOS_STANDARD_BUNNY, 0, 0, 9, 1, @QUEST_RUUMBO_DEMANDS_HONEY, 0, 0, 0, 0, "", "Smart script enabled only if on quest");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_DRIZLE, @NPC_FERLI);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_DRIZLE, 0, 0, "Hee hee... hee hee hee... ha ha ha!", 12, 0, 100, 0, 0, 0, "Drizle"),
(@NPC_FERLI, 0, 0, "Shh! They can hear you, dummy!", 12, 0, 100, 0, 0, 0, "Ferli"),
(@NPC_DRIZLE, 1, 0, "Don't call me dummy, dummy!", 12, 0, 100, 0, 0, 0, "Drizle"),
(@NPC_FERLI, 1, 0, "Ow! Now they can see us!", 12, 0, 100, 0, 0, 0, "Ferli"),
(@NPC_DRIZLE, 2, 0, "Run!", 12, 0, 100, 0, 0, 0, "Drizle");