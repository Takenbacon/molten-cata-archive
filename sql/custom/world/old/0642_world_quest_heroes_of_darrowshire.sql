-- [SQL] [11726] [Implex' report] Quests - Heroes of Darrowshire scripted
SET @NPC_CARLIN_REDPATH := 11063;
SET @GOSSIP_CARLIN_REDPATH := 3864;
SET @ITEM_EXETENDED_ANNALS_OF_DARROWSHIRE := 13202;
SET @QUEST_HEROES_OF_DARROWSHIRE := 27388;
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (@NPC_CARLIN_REDPATH, @GOSSIP_CARLIN_REDPATH);
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(@GOSSIP_CARLIN_REDPATH, 0, 0, "Chromie said you could provide me the Extended Annals of Darrowshire.", 1, 1, 0, 0, 0, 0, "");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = @GOSSIP_CARLIN_REDPATH;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, @GOSSIP_CARLIN_REDPATH, 0, 0, 9, @QUEST_HEROES_OF_DARROWSHIRE, 0, 0, 0, "", "Only show gossip menu if player is on quest");
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @NPC_CARLIN_REDPATH;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_CARLIN_REDPATH;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_CARLIN_REDPATH AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_CARLIN_REDPATH, 0, 0, 0, 62, 0, 100, 0, @GOSSIP_CARLIN_REDPATH, 0, 0, 0, 56, @ITEM_EXETENDED_ANNALS_OF_DARROWSHIRE, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Carlin Redpath - On gossip select - Add Item"),
(@NPC_CARLIN_REDPATH, 0, 1, 0, 62, 0, 100, 0, @GOSSIP_CARLIN_REDPATH, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Carlin Redpath - On gossip select - Close gossip");