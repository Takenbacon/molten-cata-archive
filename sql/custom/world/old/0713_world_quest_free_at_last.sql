-- [SQL] [TC] [2630] Quests - Free At Last scripted
SET @NPC_RUNED_GIANT := 26417;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (@NPC_RUNED_GIANT, @NPC_RUNED_GIANT*100);
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@NPC_RUNED_GIANT; 
DELETE FROM `smart_scripts` WHERE `entryorguid`=@NPC_RUNED_GIANT AND `source_type`=0;
DELETE FROM `smart_scripts` WHERE `entryorguid`= @NPC_RUNED_GIANT*100 AND `source_type`=9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_RUNED_GIANT, 0, 0, 0, 8, 0, 25, 0, 47604, 0, 10000, 10000, 80, @NPC_RUNED_GIANT*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Runed Giant - Start Script for Free At Last'),
(@NPC_RUNED_GIANT*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 2, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Runed Giant - Change Faction'),
(@NPC_RUNED_GIANT*100, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Runed Giant - Stop Attack'),
(@NPC_RUNED_GIANT*100, 9, 2, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 33, 26783, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Runed Giant - Quest Credit'),
(@NPC_RUNED_GIANT*100, 9, 3, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Runed Giant - Say Lines'),
(@NPC_RUNED_GIANT*100, 9, 4, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Runed Giant - Despawn'),
(@NPC_RUNED_GIANT*100, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Runed Giant - Reset Faction');
DELETE FROM `creature_text` WHERE `entry`=@NPC_RUNED_GIANT;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES 
(@NPC_RUNED_GIANT, 0, 0, 'I thought I was doomed. Thank you for freeing me.', 12, 0, 100, 0, 0, 0, 'Runed Giant'),
(@NPC_RUNED_GIANT, 0, 1, 'You have my gratitude.', 12, 0, 100, 0, 0, 0, 'Runed Giant'),
(@NPC_RUNED_GIANT, 0, 2, 'I never thought I''d be free from that terrible spell!', 12, 0, 100, 0, 0, 0, 'Runed Giant'),
(@NPC_RUNED_GIANT, 0, 3, 'Thank you, small one.', 12, 0, 100, 0, 0, 0, 'Runed Giant');