-- [SQL] [Kysio's report] [4152] Quests - Soothing Spirits scripted
SET @ENTRY_FORLORN_SPIRIT := 43923;
SET @ENTRY_CLOUD := 43925;
SET @KILL_CREDIT := 43930;
SET @SPELL_SUMMON := 82194;
SET @SPELL_HIT := 82198;
SET @SPELL_PERIODIC_AURA := 82199;
SET @QUEST := 26777;
-- removing quest_template hack which didn't even work
UPDATE `quest_template` SET `RequiredNpcOrGo1` = @KILL_CREDIT, `RequiredSpellCast1` = '0', `WDBVerified` = '15595' WHERE `Id` = @QUEST;
UPDATE `creature_template` SET `modelid1` = '11686', `modelid2` = '0' WHERE `entry` = @ENTRY_CLOUD;
UPDATE `creature_template` SET `AIName` = 'SmartAI', `mechanic_immune_mask` = '8388624' WHERE `entry` = @ENTRY_FORLORN_SPIRIT;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY_FORLORN_SPIRIT AND `source_type`='0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_FORLORN_SPIRIT, '0', '0', '0', '0', '0', '100', '0', '5000', '8000', '15000', '21000', '11', '81193', '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Forlorn Spirit - IC - Cast Unrelenting Anguish"),
(@ENTRY_FORLORN_SPIRIT, '0', '1', '2', '8', '0', '100', '0', @SPELL_HIT, '0', '60000', '60000', '33', @KILL_CREDIT, '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Forlorn Spirit - On Spellhit - KC"),
(@ENTRY_FORLORN_SPIRIT, '0', '2', '3', '61', '0', '100', '0', '0', '0', '0', '0', '46', '5', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Forlorn Spirit - On Spellclick - Move to Pos Cloud"),
(@ENTRY_FORLORN_SPIRIT, '0', '3', '0', '61', '0', '100', '0', '0', '0', '0', '0', '41', '5000', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Forlorn Spirit - On Spellclick - Delayed Despawn");
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = @SPELL_SUMMON;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(@SPELL_SUMMON, @SPELL_HIT, '0', "Soothing Incense Cloud summon - Soothing Incense Cloud hit");
DELETE FROM `creature_template_aura` WHERE `entry` = @ENTRY_CLOUD;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@ENTRY_CLOUD, @SPELL_PERIODIC_AURA);