-- [SQL] [Kysio's request] Quests - Monitoring the Rift: Cleftcliff Anomaly scripted
-- [SQL] [Kysio's request] [3660] Quests - Monitoring the Rift: Sundered Chasm scripted
-- [SQL] [Kysio's request] [10660] Quests - Monitoring The Rift: Winterfin Cavern scripted
SET @NPC_BOREAN_WESTRIFT_CLEFTRIFF_ANOMALY := 25310;
SET @NPC_BOREAN_WESTRIFT_CAVERN_ANOMALY := 25309;
SET @NPC_BOREAN_WESTRIFT_CHASM_ANOMALY := 25308;
SET @QUEST_CLEFTCLIFF_ANOMALY := 11576;
SET @QUEST_WINTERFIN_CAVERN := 12728;
SET @QUEST_SUNDERED_CHASM := 11582;
SET @SPELL_CALCULATE_SEISMIC_READINGS := 45414;
UPDATE `quest_template` SET `SpecialFlags` = 32, `RequiredNpcOrGo1` = @NPC_BOREAN_WESTRIFT_CLEFTRIFF_ANOMALY, `RequiredNpcOrGoCount1` = 1, `RequiredSpellCast1` = 0, `DetailsEmote1` = 4, `DetailsEmote2` = 1, `DetailsEmote3` = 1, `DetailsEmoteDelay2` = 500, `DetailsEmoteDelay3` = 1000, `OfferRewardEmote1` = 5, `OfferRewardEmote2` = 1 WHERE `Id` = @QUEST_CLEFTCLIFF_ANOMALY;
UPDATE `quest_template` SET `SpecialFlags` = 32, `RequiredNpcOrGo1` = @NPC_BOREAN_WESTRIFT_CHASM_ANOMALY, `RequiredNpcOrGoCount1` = 1, `RequiredSpellCast1` = 0, `DetailsEmote1` = 1, `DetailsEmote2` = 1, `DetailsEmoteDelay2` = 1000 WHERE `Id` = @QUEST_SUNDERED_CHASM;
UPDATE `quest_template` SET `SpecialFlags` = 32, `RequiredNpcOrGo1` = @NPC_BOREAN_WESTRIFT_CAVERN_ANOMALY, `RequiredNpcOrGoCount1` = 1, `RequiredSpellCast1` = 0, `DetailsEmote1` = 1, `DetailsEmote2` = 1 WHERE `Id` = @QUEST_WINTERFIN_CAVERN;
UPDATE `creature_template` SET `flags_extra` = 0, `ScriptName` = "", `AIName` = "SmartAI" WHERE `entry` IN (@NPC_BOREAN_WESTRIFT_CLEFTRIFF_ANOMALY, @NPC_BOREAN_WESTRIFT_CHASM_ANOMALY, @NPC_BOREAN_WESTRIFT_CAVERN_ANOMALY);
UPDATE `creature` SET `spawntimesecs` = 60, `unit_flags` = 0, `equipment_id` = 0, `modelid` = 19595 WHERE `id` IN (@NPC_BOREAN_WESTRIFT_CLEFTRIFF_ANOMALY, @NPC_BOREAN_WESTRIFT_CHASM_ANOMALY, @NPC_BOREAN_WESTRIFT_CAVERN_ANOMALY);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_BOREAN_WESTRIFT_CLEFTRIFF_ANOMALY, @NPC_BOREAN_WESTRIFT_CHASM_ANOMALY, @NPC_BOREAN_WESTRIFT_CAVERN_ANOMALY);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_BOREAN_WESTRIFT_CLEFTRIFF_ANOMALY, @NPC_BOREAN_WESTRIFT_CHASM_ANOMALY, @NPC_BOREAN_WESTRIFT_CAVERN_ANOMALY) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_BOREAN_WESTRIFT_CLEFTRIFF_ANOMALY, 0, 0, 0, 8, 0, 100, 0, @SPELL_CALCULATE_SEISMIC_READINGS, 0, 15000, 15000, 33, @NPC_BOREAN_WESTRIFT_CLEFTRIFF_ANOMALY, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Borean - Westrift Cleftcliff Anomaly - On Spellhit - Quest Credit"),
(@NPC_BOREAN_WESTRIFT_CHASM_ANOMALY, 0, 0, 0, 8, 0, 100, 0, @SPELL_CALCULATE_SEISMIC_READINGS, 0, 15000, 15000, 33, @NPC_BOREAN_WESTRIFT_CHASM_ANOMALY, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Borean - Westrift Chasm Anomaly - On Spellhit - Quest Credit"),
(@NPC_BOREAN_WESTRIFT_CAVERN_ANOMALY, 0, 0, 0, 8, 0, 100, 0, @SPELL_CALCULATE_SEISMIC_READINGS, 0, 15000, 15000, 33, @NPC_BOREAN_WESTRIFT_CAVERN_ANOMALY, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Borean - Westrift Cavern Anomaly - On Spellhit - Quest Credit");