/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- [Q] The Dwarven Spy
SET @ENTRY := 15420;
SET @GOSSIP := 21310;
SET @SOURCETYPE := 0;

UPDATE `creature` SET  `spawntimesecs` = 10, `position_x` = 9291.7148, `position_y` = -6684.3823, `position_z` = 22.4332, `orientation` = 5.7497 WHERE `id` = @ENTRY;
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @ENTRY;

-- Waypoints
DELETE FROM `script_waypoint` WHERE `entry`=@ENTRY;
DELETE FROM `waypoints` WHERE `entry`=@ENTRY;
INSERT INTO `waypoints` (`entry`,`pointid`,`position_x`,`position_y`,`position_z`,`point_comment`) VALUES
(@ENTRY,1,9294.78,-6682.51,22.42,'Prospector Anvilward'),
(@ENTRY,2,9298.27,-6667.99,22.42,'Prospector Anvilward'),
(@ENTRY,3,9309.63,-6658.84,22.42,'Prospector Anvilward'),
(@ENTRY,4,9304.43,-6649.31,26.46,'Prospector Anvilward'),
(@ENTRY,5,9298.83,-6648,28.61,'Prospector Anvilward'),
(@ENTRY,6,9291.06,-6653.46,31.83,'Prospector Anvilward'),
(@ENTRY,7,9289.08,-6660.17,31.83,'Prospector Anvilward');

-- Prospector Anvilward
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,1,62,0,100,0,21311,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Prospector Anvilward - On Gossip Select - Set Phase 1"),
(@ENTRY,@SOURCETYPE,1,2,61,1,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,"Prospector Anvilward - On Gossip Select - Close Gossip"),
(@ENTRY,@SOURCETYPE,2,3,61,1,100,0,0,0,0,0,83,1,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Prospector Anvilward - On Gossip Select - Remove npcflag"),
(@ENTRY,@SOURCETYPE,3,0,61,1,100,0,0,0,0,0,22,2,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Prospector Anvilward - On Gossip Select - Set Phase 2"),
(@ENTRY,@SOURCETYPE,4,0,60,2,100,1,3000,3000,0,0,53,0,15420,0,0,0,2,1,0,0,0,0.0,0.0,0.0,0.0,"Prospector Anvilward - On Gossip Select - Start WP"),
(@ENTRY,@SOURCETYPE,5,0,40,2,100,0,1,15420,0,0,1,0,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,"Prospector Anvilward - On WP 1 - Say Line 0"),
(@ENTRY,@SOURCETYPE,6,7,40,2,100,0,6,15420,0,0,54,2500,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Prospector Anvilward - On WP 6 - Pause Path"),
(@ENTRY,@SOURCETYPE,7,0,61,2,100,0,0,0,0,0,1,1,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,"Prospector Anvilward - On WP 6 - Say Line 1"),
(@ENTRY,@SOURCETYPE,8,0,40,2,100,0,7,15420,0,0,2,14,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Prospector Anvilward - On WP 7 - Set Faction"),
(@ENTRY,@SOURCETYPE,9,0,1,0,100,1,10000,10000,24000,29000,1,2,0,0,0,0,0,0,0,0,0,0.0,0.0,0.0,0.0,"Prospector Anvilward - Out of Combat - Say Line 2"),
(@ENTRY,@SOURCETYPE,10,0,6,2,100,0,0,0,0,0,41,5000,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Prospector Anvilward - On Death - Force Despawn");
 
-- Texts
DELETE FROM `creature_text` WHERE `entry`=@ENTRY;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY,0,0,"Very well. Let's see what you have to show me, $N.",12,1,100,0,0,0,'Prospector Anvilward'),
(@ENTRY,1,0,"What manner of trick is this, $r? If you seek to ambush me, I warn you I will not go down quietly!",12,1,100,0,0,0,'Prospector Anvilward'),
(@ENTRY,2,0,"These arcane sanctums of yours are quite... interesting, Mr. Caidanis. I appreciate the information you have given me today.",12,0,100,1,0,0,'Prospector Anvilward');

-- This one was missing..
DELETE FROM `gossip_menu` WHERE `entry`=@GOSSIP AND `text_id`=8239;
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES (@GOSSIP,8239);
DELETE FROM `gossip_menu` WHERE `entry`=@GOSSIP+1 AND `text_id`=8240;
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES (@GOSSIP+1,8240);

-- Insert menu options
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (@GOSSIP+0,@GOSSIP+1);
INSERT INTO `gossip_menu_option` (`menu_id`,`id`,`option_icon`,`option_text`,`option_id`,`npc_option_npcflag`,`action_menu_id`) VALUES
(@GOSSIP+0,0,0,"I need a moment of your time, sir.",1,1,@GOSSIP+1),
(@GOSSIP+1,0,0,"Why... yes, of course. I've something to show you right inside this building, Mr. Anvilward.",1,1,0);

-- Conditions for gossip menu of quest The Dwarven Spy
DELETE FROM `conditions` WHERE `SourceGroup`=@GOSSIP+0 AND `ConditionValue1`=8483;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(15,@GOSSIP+0,0,0,9,8483,0,0,0,'',"Only show first gossip if player is on quest The Dwarven Spy");

-- Caidanis roleplay:

SET @caidanis	:= 15405; -- Ley-Keeper Caidanis

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @caidanis;

DELETE FROM `creature_text` WHERE `entry` = @caidanis;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(15405, 0, 0, "It's been a pleasure, Mr. Anvilward.  I must say your enthusiastic interest in our operations is most... unexpected.", 12, 0, 100, 0, 0, 0, 11718, 0, "Ley-Keeper Caidanis - Chit Chat");

DELETE FROM `smart_scripts` WHERE `entryorguid` = @caidanis AND `source_type` = 0;
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@caidanis, 0, 0, 0, 1, 0, 100, 0, 16000, 16000, 30000, 35000, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Ley-Keeper Caidanis - Out of Combat - Talk");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- [Q] Powering Our Defenses
DELETE FROM `creature_text` WHERE `entry` = 16364;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(16364, 0, 0, "%s releases the last of its energies into the nearby runestone, successfully reactivating it.", 16, 0, 100, 0, 0, 0, 0, 0, "Infused Crystal");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- [Q] Return to Sathiel
UPDATE `creature_template` SET `npcflag` = `npcflag` | 8192 WHERE `entry` = 44036;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_skymistress_gloaming" WHERE `entry` = 16192;