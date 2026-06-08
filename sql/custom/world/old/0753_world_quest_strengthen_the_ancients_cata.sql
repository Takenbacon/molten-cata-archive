-- [SQL] [194] Quests - Strengthen the Ancients (both factions) scripted
SET @NPC_WOODLANDS_WALKER := 26421;
SET @NPC_LOTHALOR_ANCIENT := 26321;
SET @NPC_CORRUPTED_LOTHALOR_ANCIENT := 26333;
DELETE FROM `creature_template_aura` WHERE `entry` IN (@NPC_WOODLANDS_WALKER, @NPC_LOTHALOR_ANCIENT, @NPC_CORRUPTED_LOTHALOR_ANCIENT);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_LOTHALOR_ANCIENT, 47044), -- Lothalor Ancient (Cosmetic - Confused State Visual (Big))
(@NPC_CORRUPTED_LOTHALOR_ANCIENT, 32566), -- Corrupted Lothalor Ancient (Purple Banish State)
(@NPC_CORRUPTED_LOTHALOR_ANCIENT, 46967); -- Corrupted Lothalor Ancient (Purple Banish State - Breath)
UPDATE `creature_template` SET `npcflag` = 1, `AIName` = "SmartAI", `ScriptName` = "" WHERE `entry` = @NPC_WOODLANDS_WALKER;
UPDATE `creature_template` SET `AIName` = "SmartAI", `ScriptName` = "" WHERE `entry` = @NPC_LOTHALOR_ANCIENT;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_WOODLANDS_WALKER, @NPC_LOTHALOR_ANCIENT);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_WOODLANDS_WALKER, @NPC_WOODLANDS_WALKER*100+0, @NPC_WOODLANDS_WALKER*100+1, @NPC_LOTHALOR_ANCIENT);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_WOODLANDS_WALKER,0,0,0,2,0,100,1,0,50,0,0,11,50994,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Woodlands Walker - at 50% HP - Cast Toughen Hide"),
(@NPC_WOODLANDS_WALKER,0,1,2,64,0,100,1,0,0,0,0,64,1,0,0,0,0,0,7,0,0,0,0,0,0,0,"Nepenthe-Woodlands Walker - On gossip hello - Store Target"),
(@NPC_WOODLANDS_WALKER,0,2,3,61,0,100,1,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0,"Nepenthe-Woodlands Walker - On gossip hello - Close gossip"),
(@NPC_WOODLANDS_WALKER,0,3,0,61,0,100,1,0,0,0,0,88,@NPC_WOODLANDS_WALKER*100+0,@NPC_WOODLANDS_WALKER*100+1,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Woodlands Walker - On link - Run random script"),
(@NPC_WOODLANDS_WALKER*100+0,9,0,0,0,0,100,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Woodlands Walker - On Script 1 - Emote 0"),
(@NPC_WOODLANDS_WALKER*100+0,9,1,0,0,0,100,0,1000,1000,0,0,2,16,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Woodlands Walker - On Script 1 - Set faction monster"),
(@NPC_WOODLANDS_WALKER*100+1,9,0,0,0,0,100,0,0,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Woodlands Walker - On Script 2 - Emote 1"),
(@NPC_WOODLANDS_WALKER*100+1,9,1,0,0,0,100,0,1000,1000,0,0,11,47550,0,0,0,0,0,12,1,0,0,0,0,0,0,"Nepenthe-Woodlands Walker - On Script 2 - Cast Create Bark of the Walkers"),
(@NPC_WOODLANDS_WALKER*100+1,9,2,0,0,0,100,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Woodlands Walker - On Script 2 - Despawn"),
(@NPC_LOTHALOR_ANCIENT,0,0,0,8,0,100,0,47530,0,60000,60000,33,@NPC_LOTHALOR_ANCIENT,0,0,0,0,0,7,0,0,0,0,0,0,0,"Nepenthe-Lothalor Ancient - On Spellhit - KC");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_WOODLANDS_WALKER, @NPC_LOTHALOR_ANCIENT);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_WOODLANDS_WALKER,0,0,"The %s is angered by your request and attacks!",16,0,100,0,0,0,"Woodlands Walker"),
(@NPC_WOODLANDS_WALKER,1,0,"Breaking off a piece of its bark, the %s hands it to you before departing.",16,0,100,0,0,0,"Woodlands Walker"),
(@NPC_LOTHALOR_ANCIENT,0,0,"The %s gives you its thanks.",16,0,100,0,0,1525,"Lothalor Ancient");
-- Assign scripts to spells
DELETE FROM `spell_script_names` WHERE `spell_id` IN (47575, 47530);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(47575, "spell_q12096_q12092_dummy"),
(47530, "spell_q12096_q12092_bark");