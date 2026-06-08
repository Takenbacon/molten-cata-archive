-- [SQL] [13026] Quests - Deep in the Bowels of The Underhalls (a,h) scripted
SET @NPC_APPRENTICE_OSTERKILGR := 30409;
SET @SPELL_BLAST_WAVE := 60290;
SET @SPELL_FIREBALL := 14034;
SET @KILL_CREDIT := 30412;
SET @QUEST := 13042;
SET @CGUID := 124239;
UPDATE `creature_template` SET `ScriptName` = "", `AIName` = "SmartAI" WHERE `entry` = @NPC_APPRENTICE_OSTERKILGR;
DELETE FROM `creature_loot_template` WHERE `entry` = @NPC_APPRENTICE_OSTERKILGR AND `item` = 42772;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES 
(@NPC_APPRENTICE_OSTERKILGR, 42772, 100, 1, 0, 1, 1);
DELETE FROM `creature` WHERE `id` = @NPC_APPRENTICE_OSTERKILGR;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(@CGUID, @NPC_APPRENTICE_OSTERKILGR, 571, 1, 1, 0, 1, 7895.97, 3296.92, 632.704, 3.944, 120, 5, 0, 12600, 3994, 1, 0, 0, 0, 0);
DELETE FROM `pool_creature` WHERE `guid` = @CGUID;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_APPRENTICE_OSTERKILGR;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = @NPC_APPRENTICE_OSTERKILGR;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_APPRENTICE_OSTERKILGR, 0, 0, 0, 0, 0, 100, 0, 5000, 7000, 5000, 7000, 11, @SPELL_BLAST_WAVE, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Apprentice Osterkilgr - IC - Cast Blast Wave"),
(@NPC_APPRENTICE_OSTERKILGR, 0, 1, 0, 0, 0, 100, 0, 1000, 2000, 1000, 2000, 11, @SPELL_FIREBALL, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Apprentice Osterkilgr - IC - Cast Fireball"),
(@NPC_APPRENTICE_OSTERKILGR, 0, 2, 0, 2, 0, 100, 0, 40, 80, 12000, 12000, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Apprentice Osterkilgr - At 80% HP - Say random Line 0"),
(@NPC_APPRENTICE_OSTERKILGR, 0, 3, 4, 2, 0, 100, 1, 0, 40, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Apprentice Osterkilgr - At 40% HP - Say Line 1"),
(@NPC_APPRENTICE_OSTERKILGR, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, @KILL_CREDIT, 0, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Apprentice Osterkilgr - At 40% HP - KC");
DELETE FROM `creature_ai_texts` WHERE `entry` IN (-10020, -10021);
DELETE FROM `creature_text` WHERE `entry` = @NPC_APPRENTICE_OSTERKILGR;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_APPRENTICE_OSTERKILGR, 0, 0, "You've come for the doctor's plans! You'll only find death!", 12, 0, 100, 0, 0, 0, "Apprentice Osterkilgr"),
(@NPC_APPRENTICE_OSTERKILGR, 0, 1, "I have no time for this!", 12, 0, 100, 0, 0, 0, "Apprentice Osterkilgr"),
(@NPC_APPRENTICE_OSTERKILGR, 0, 2, "I will never give you the information you seek!", 12, 0, 100, 0, 0, 0, "Apprentice Osterkilgr"),
(@NPC_APPRENTICE_OSTERKILGR, 0, 3, "I will not let you destroy our hard work! Nergeld will be the end of you all!", 12, 0, 100, 0, 0, 0, "Apprentice Osterkilgr"),
(@NPC_APPRENTICE_OSTERKILGR, 0, 4, "I'll kill you little one and then I will add your body parts to what we're creating!", 12, 0, 100, 0, 0, 0, "Apprentice Osterkilgr"),
(@NPC_APPRENTICE_OSTERKILGR, 0, 5, "Nergeld is only the first of a new army of vargul-powered flesh giants. You've not known fear until now!", 12, 0, 100, 0, 0, 0, "Apprentice Osterkilgr"),
(@NPC_APPRENTICE_OSTERKILGR, 0, 6, "When the doctor returns, your pitiful Shadow Vault will be laid to waste.", 12, 0, 100, 0, 0, 0, "Apprentice Osterkilgr"),
(@NPC_APPRENTICE_OSTERKILGR, 0, 7, "You waste my time. I will tell you nothing!", 12, 0, 100, 0, 0, 0, "Apprentice Osterkilgr"),
(@NPC_APPRENTICE_OSTERKILGR, 0, 8, "You're too late, puny one.", 12, 0, 100, 0, 0, 0, "Apprentice Osterkilgr"),
(@NPC_APPRENTICE_OSTERKILGR, 1, 0, "The doctor entrusted me with the plans to Nergeld, our flesh giant amalgamation made entirely of vargul! It will be the most powerful creation of its kind and a whole legion of them will be created to destroy your pitiful forces!", 12, 0, 100, 0, 0, 0, "Apprentice Osterkilgr");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = @NPC_APPRENTICE_OSTERKILGR;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 3, @NPC_APPRENTICE_OSTERKILGR, 0, 0, 9, 0, @QUEST, 0, 0, 0, 0, "", "Only execute SAI when player has quest");