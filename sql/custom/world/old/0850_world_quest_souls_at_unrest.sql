-- [SQL] [Blue's report] Quests - Souls at Unrest scripted
-- [SQL] [Blue's report] Quests - A Name from the Past fixed
SET @NPC_UNDEAD_MINER := 26891;
SET @SPELL_BURN_CORPSE := 48974;
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` = @NPC_UNDEAD_MINER;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_UNDEAD_MINER AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_UNDEAD_MINER, 0, 0, 0, 0, 0, 100, 0, 5000, 7000, 6000, 9000, 11, 52608, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Undead Miner - IC - Cast Throw Lantern"),
(@NPC_UNDEAD_MINER, 0, 1, 0, 9, 0, 100, 0, 0, 5, 8000, 11000, 11, 48374, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Undead Miner - On Close Range - Cast Puncture Wound"),
(@NPC_UNDEAD_MINER, 0, 2, 0, 8, 0, 100, 0, @SPELL_BURN_CORPSE, 0, 0, 0, 41, 4000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Undead Miner - On Spellhit - Despawn");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = @SPELL_BURN_CORPSE;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, @SPELL_BURN_CORPSE, 0, 0, 31, 1, 3, @NPC_UNDEAD_MINER, 0, 0, 0, "", "Spell Burn Corpse targets Undead Miner"),
(17, 0, @SPELL_BURN_CORPSE, 0, 0, 36, 1, 0, 0, 0, 1, 0, "", "Spell Burn Corpse targets Undead Miner corpse");