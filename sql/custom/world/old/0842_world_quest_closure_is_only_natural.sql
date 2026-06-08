-- [SQL] [11575] Quests - Closure is Only Natural scripted
SET @GO_DEMON_GATE := 194493;
SET @NPC_DEMON_GATE_BUNNY := 33767;
SET @SPELL_GNARL_BOUGH := 63578;
SET @SPELL_GNARL_BOUGH_DUMMY := 63579;
UPDATE `quest_template` SET `NextQuestIdChain` = 13792, `WDBVerified` = 15595 WHERE `Id` = 13766;
UPDATE `creature_template` SET `faction_A` = 16, `faction_H` = 16, `flags_extra` = 2, `AIName` = "SmartAI" WHERE `entry` = @NPC_DEMON_GATE_BUNNY;
UPDATE `gameobject` SET `spawntimesecs` = 120 WHERE `id` = @GO_DEMON_GATE;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_DEMON_GATE_BUNNY AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_DEMON_GATE_BUNNY*100 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_DEMON_GATE_BUNNY, 0, 0, 1, 8, 0, 100, 0, @SPELL_GNARL_BOUGH_DUMMY, 0, 120000, 120000, 33, @NPC_DEMON_GATE_BUNNY, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Demon Gate Master Bunny - On Spellhit - KC"),
(@NPC_DEMON_GATE_BUNNY, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_DEMON_GATE_BUNNY*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Demon Gate Master Bunny - On Spellhit - Run Script"),
(@NPC_DEMON_GATE_BUNNY*100, 9, 0, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 9, 0, 0, 0, 0, 0, 0, 15, @GO_DEMON_GATE, 8, 0, 0, 0, 0, 0, "Nepenthe-Demon Gate Master Bunny - On Script - Activate GO"),
(@NPC_DEMON_GATE_BUNNY*100, 9, 1, 0, 0, 0, 100, 0, 65000, 65000, 65000, 65000, 32, 0, 0, 0, 0, 0, 0, 15, @GO_DEMON_GATE, 8, 0, 0, 0, 0, 0, "Nepenthe-Demon Gate Master Bunny - On Script - Reset GameObject");
DELETE FROM `conditions` WHERE `SourceEntry` IN (@SPELL_GNARL_BOUGH, @SPELL_GNARL_BOUGH_DUMMY) AND `SourceTypeOrReferenceId` IN (13, 17);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, @SPELL_GNARL_BOUGH, 0, 0, 30, 0, @GO_DEMON_GATE, 5, 0, 1, 0, 0, "", "Gnarl's Bough can't be casted too close to Demon Gate"),
(17, 0, @SPELL_GNARL_BOUGH, 0, 0, 30, 0, @GO_DEMON_GATE, 20, 0, 0, 0, 0, "", "Gnarl's Bough can be casted near Demon Gate");