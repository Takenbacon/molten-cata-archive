-- [SQL] [Kysio's report] Quests - Cry of the Banshee scripted
-- [SQL] [Kysio's report] Quests - Decimation fixed
-- [SQL] [Kysio's report] Quests - Infiltration fixed
SET @NPC_BANSHEE := 48752;
SET @NPC_SI7_OPERATIVE := 48741;
SET @NPC_SI7_ASSASSIN := 48742;
SET @VEHICLE_ID := 1392; -- hack
SET @SPELL_MATERIALIZE := 34804;
SET @SPELL_CALL_OF_THE_BANSHEE := 90976;
SET @SPELL_CARRIED_BY_BANSHEE_SPELL_TRIGGER := 90874;
SET @SPELL_CARRIED_BY_BANSHEE_CONTROL_VEHICLE := 90873;
SET @QUEST_CRY_OF_THE_BANSHEE := 28538;
SET @QUEST_DECIMATION := 28566;
SET @QUEST_INFILTRATION := 28603;
UPDATE `quest_template` SET `Flags` = 8, `WDBVerified` = 15595 WHERE `Id` = @QUEST_CRY_OF_THE_BANSHEE;
UPDATE `quest_template` SET `Flags` = 134742016, `WDBVerified` = 15595 WHERE `Id` = @QUEST_DECIMATION;
UPDATE `quest_template` SET `PrevQuestId` = @QUEST_DECIMATION, `Flags` = 16252928, `WDBVerified` = 15595 WHERE `Id` = @QUEST_INFILTRATION;
UPDATE `quest_template` SET `PrevQuestId` = @QUEST_DECIMATION, `WDBVerified` = 15595 WHERE `Id` = 28604;
UPDATE `creature_template` SET `speed_run` = 1.14286, `mindmg` = 25, `maxdmg` = 37, `attackpower` = 9, `dmg_multiplier` = 1.2, `WDBVerified` = 15595, `AIName` = "SmartAI" WHERE `entry` IN (@NPC_SI7_OPERATIVE, @NPC_SI7_ASSASSIN);
UPDATE `creature_template` SET `minlevel` = 24, `maxlevel` = 24, `unit_flags` = 512, `VehicleId` = @VEHICLE_ID, `WDBVerified` = 15595, `AIName` = "SmartAI" WHERE `entry` = @NPC_BANSHEE;
UPDATE `creature_template` SET `faction_A` = 1802, `faction_H` = 1802, `AIName` = "", `WDBVerified` = 15595 WHERE `entry` = 46113;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_BANSHEE, @NPC_SI7_OPERATIVE, @NPC_SI7_ASSASSIN);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_BANSHEE, @NPC_SI7_OPERATIVE, @NPC_SI7_ASSASSIN) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_BANSHEE, 0, 0, 1, 1, 0, 100, 1, 200, 200, 0, 0, 11, @SPELL_MATERIALIZE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Banshee - On Spawn - Cast Materialize"),
(@NPC_BANSHEE, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Banshee - On Spawn - Disable Combat Movement"),
(@NPC_BANSHEE, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Banshee - On Spawn - Disable Attack"),
(@NPC_BANSHEE, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 46, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Banshee - On Spawn - Move Forward 8 yards"),
(@NPC_BANSHEE, 0, 4, 0, 1, 0, 100, 0, 5000, 5000, 15000, 15000, 11, @SPELL_CARRIED_BY_BANSHEE_SPELL_TRIGGER, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Banshee - OOC - Cast Carried by Banshee trigger"),
(@NPC_BANSHEE, 0, 5, 6, 38, 0, 100, 0, 1, 1, 0, 0, 46, 50, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Banshee - On Data set 1 1 - Move Forward 10 yards"),
(@NPC_BANSHEE, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Banshee - On Data set 1 1 - Say Line 0"),
(@NPC_BANSHEE, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 33, @NPC_BANSHEE, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Banshee - On Data set 1 1 - KC"),
(@NPC_BANSHEE, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 9000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Banshee - On Data set 1 1 - Delayed Despawn"),
(@NPC_SI7_OPERATIVE, 0, 0, 1, 8, 0, 100, 1, @SPELL_CARRIED_BY_BANSHEE_SPELL_TRIGGER, 0, 30000, 30000, 11, @SPELL_CARRIED_BY_BANSHEE_CONTROL_VEHICLE, 0, 0, 0, 0, 0, 9, @NPC_BANSHEE, 0, 50, 0, 0, 0, 0, "Nepenthe-SI:7 Operative - On Spellhit - Cast Control Vehicle"),
(@NPC_SI7_OPERATIVE, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-SI:7 Operative - On Spellhit - Set React State Passive"),
(@NPC_SI7_OPERATIVE, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-SI:7 Operative - On Spellhit - Disable Combat Movement"),
(@NPC_SI7_OPERATIVE, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-SI:7 Operative - On Spellhit - Disable Attack"),
(@NPC_SI7_OPERATIVE, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, @NPC_BANSHEE, 0, 50, 0, 0, 0, 0, "Nepenthe-SI:7 Operative - On Spellhit - Set Data 1 1 Banshee"),
(@NPC_SI7_OPERATIVE, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 14000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-SI:7 Operative - On Spellhit - Delayed Despawn"),
(@NPC_SI7_ASSASSIN, 0, 0, 1, 8, 0, 100, 1, @SPELL_CARRIED_BY_BANSHEE_SPELL_TRIGGER, 0, 30000, 30000, 11, @SPELL_CARRIED_BY_BANSHEE_CONTROL_VEHICLE, 0, 0, 0, 0, 0, 9, @NPC_BANSHEE, 0, 50, 0, 0, 0, 0, "Nepenthe-SI:7 Assassin - On Spellhit - Cast Control Vehicle"),
(@NPC_SI7_ASSASSIN, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-SI:7 Assassin - On Spellhit - Set React State Passive"),
(@NPC_SI7_ASSASSIN, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-SI:7 Assassin - On Spellhit - Disable Combat Movement"),
(@NPC_SI7_ASSASSIN, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-SI:7 Assassin - On Spellhit - Disable Attack"),
(@NPC_SI7_ASSASSIN, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, @NPC_BANSHEE, 0, 50, 0, 0, 0, 0, "Nepenthe-SI:7 Assassin - On Spellhit - Set Data 1 1 Banshee"),
(@NPC_SI7_ASSASSIN, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 14000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-SI:7 Assassin - On Spellhit - Delayed Despawn");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_BANSHEE, @NPC_SI7_OPERATIVE, @NPC_SI7_ASSASSIN);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_BANSHEE, 0, 0, "Death is only the beginning.", 12, 0, 100, 0, 0, 0, "Banshee");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (@SPELL_CALL_OF_THE_BANSHEE, @SPELL_CARRIED_BY_BANSHEE_SPELL_TRIGGER, @SPELL_CARRIED_BY_BANSHEE_CONTROL_VEHICLE);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, @SPELL_CALL_OF_THE_BANSHEE, 0, 0, 31, 1, 3, @NPC_SI7_OPERATIVE, 0, 0, 0, "", "Spell Call of the Banshee targets SI:7 Operative"),
(17, 0, @SPELL_CALL_OF_THE_BANSHEE, 0, 0, 38, 1, 35, 4, 0, 0, 0, "", "Spell Call of the Banshee targets SI:7 Operative if below 35% hp"),
(17, 0, @SPELL_CALL_OF_THE_BANSHEE, 0, 1, 31, 1, 3, @NPC_SI7_ASSASSIN, 0, 0, 0, "", "Spell Call of the Banshee targets SI:7 Assassin"),
(17, 0, @SPELL_CALL_OF_THE_BANSHEE, 0, 1, 38, 1, 35, 4, 0, 0, 0, "", "Spell Call of the Banshee targets SI:7 Assassin if below 35% hp");