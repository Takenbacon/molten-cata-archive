-- [SQL] [TC] [1733] Quests - Magic Carpet Ride scripted
SET @NPC_YANNI := 25459;
SET @NPC_AMAZING_FLYING_CARPET := 25460;
SET @SPELL_FORCECAST_CALL_OF_THE_CARPET := 45600;
SET @SPELL_CALL_OF_THE_CARPET := 45601;
SET @SPELL_RIDE_VEHICLE := 46598;
SET @SPELL_FORCECAST_RIDE_CARPET := 45603;
SET @SPELL_RIDE_CARPET := 45602;
SET @SPELL_FLIGHT := 61307;
SET @GOSSIP := 9162;
SET @NPC_TEXT := 12417;
SET @VEHICLE_ID := 126;
SET @QUEST_MAGIC_CARPET_RIDE := 11636;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_YANNI,@NPC_AMAZING_FLYING_CARPET);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_YANNI,@NPC_AMAZING_FLYING_CARPET) AND `source_type`=0;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_AMAZING_FLYING_CARPET*100,@NPC_AMAZING_FLYING_CARPET*100+1) AND `source_type`=9;
INSERT INTO `smart_scripts`(`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`)VALUES
(@NPC_YANNI,0,0,0,62,0,100,0,@GOSSIP,0,0,0,85,@SPELL_FORCECAST_CALL_OF_THE_CARPET,0,0,0,0,0,7,0,0,0,0,0,0,0, "Nepenthe-Yanni - On Gossip select - Cast Call of the Carpet on player"),
(@NPC_YANNI,0,1,0,62,0,100,0,@GOSSIP,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, "Nepenthe-Yanni - On Gossip select - Close gossip"),
(@NPC_AMAZING_FLYING_CARPET,0,0,0,25,0,100,0,0,0,0,0,80,@NPC_AMAZING_FLYING_CARPET*100,0,0,0,0,0,1,0,0,0,0,0,0,0, "Nepenthe-Amazing Carpet - On Reset - Run Script 1"),
(@NPC_AMAZING_FLYING_CARPET*100,9,0,0,0,0,100,0,1000,1000,0,0,11,@SPELL_FORCECAST_RIDE_CARPET,0,0,0,0,0,23,0,0,0,0,0,0,0, "Nepenthe-Amazing Carpet - On Script 1 - Cast Ride Carpet on summoner"),
(@NPC_AMAZING_FLYING_CARPET*100,9,1,0,0,0,100,0,100,100,0,0,53,1,@NPC_AMAZING_FLYING_CARPET,0,@QUEST_MAGIC_CARPET_RIDE,0,0,1,0,0,0,0,0,0,0, "Nepenthe-Amazing Carpet - On Script 1 - Waypoint start"),
(@NPC_AMAZING_FLYING_CARPET,0,1,0,40,0,100,0,14,0,0,0,80,@NPC_AMAZING_FLYING_CARPET*100+1,0,0,0,0,0,1,0,0,0,0,0,0,0, "Nepenthe-Amazing Carpet - On WP end - Run Script 2"),
(@NPC_AMAZING_FLYING_CARPET*100+1,9,0,0,0,0,100,0,0,0,0,0,15,@QUEST_MAGIC_CARPET_RIDE,0,0,0,0,0,23,0,0,0,0,0,0,0, "Nepenthe-Amazing Carpet - On Script 2 - Quest credit"),
(@NPC_AMAZING_FLYING_CARPET*100+1,9,1,0,0,0,100,0,0,0,0,0,28,@SPELL_RIDE_CARPET,0,0,0,0,0,23,0,0,0,0,0,0,0, "Nepenthe-Amazing Carpet - On Script 2 - Remove aura Ride Carpet"),
(@NPC_AMAZING_FLYING_CARPET*100+1,9,2,0,0,0,100,0,0,0,0,0,28,@SPELL_RIDE_VEHICLE,0,0,0,0,0,23,0,0,0,0,0,0,0, "Nepenthe-Amazing Carpet - On Script 2 - Remove aura Ride Vehicle"),
(@NPC_AMAZING_FLYING_CARPET*100+1,9,3,0,0,0,100,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0, "Nepenthe-Amazing Carpet - On Script 2 - Despawn");
DELETE FROM `waypoints` WHERE `entry`=@NPC_AMAZING_FLYING_CARPET;
INSERT INTO `waypoints` (`entry`,`pointid`,`position_x`,`position_y`,`position_z`,`point_comment`) VALUES
(@NPC_AMAZING_FLYING_CARPET,1,2751.96,6133.514,214.3789, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,2,2728.81,6146.472,213.5733, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,3,2634.248,6188.829,185.9068, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,4,2597.958,6255.91,159.7123, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,5,2538.717,6307.643,138.9901, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,6,2393.912,6321.946,85.79566, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,7,2420.326,6461.604,89.3512, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,8,2439.194,6494.39,84.93455, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,9,2496.371,6496.766,78.76788, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,10,2567.008,6550.509,79.90676, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,11,2652.553,6572.071,58.54562, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,12,2725.122,6642.299,41.57339, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,13,2773.236,6694.341,25.49007, "Amazing Carpet"),
(@NPC_AMAZING_FLYING_CARPET,14,2797.658,6718.523,9.212306, "Amazing Carpet");
DELETE FROM `creature_template_aura` WHERE `entry` IN (@NPC_AMAZING_FLYING_CARPET,@NPC_YANNI);
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(@NPC_AMAZING_FLYING_CARPET,@SPELL_FLIGHT);
DELETE FROM `creature_template_bytes` WHERE `entry` IN (@NPC_AMAZING_FLYING_CARPET,@NPC_YANNI);
INSERT INTO `creature_template_bytes` (`entry`,`index`,`bytes`) VALUES
(@NPC_AMAZING_FLYING_CARPET,1,257),
(@NPC_YANNI,1,257);
-- Update gossip_menu to proper entry from sniff (delete wrong one 21233)
UPDATE `creature_template` SET `gossip_menu_id`=@GOSSIP,`AiName`= "SmartAI" WHERE `entry`=@NPC_YANNI;
UPDATE `creature_template` SET `exp`=2,`minlevel`=72,`maxlevel`=72,`unit_flags`=`unit_flags`|520,`speed_run`=1.42857,`VehicleId`=@VEHICLE_ID,`faction_A`=1801,`faction_H`=1801,`npcflag`=16777216,`AiName`="SmartAI",`InhabitType`=5 WHERE `entry`=@NPC_AMAZING_FLYING_CARPET;
UPDATE `creature_model_info` SET `bounding_radius`=0.31,`combat_reach`=1,`gender`=2 WHERE `modelid`=28082; -- Amazing Flying Carpet
DELETE FROM `gossip_menu` WHERE `entry` IN (21233,@GOSSIP);
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES
(@GOSSIP,@NPC_TEXT);
UPDATE `quest_template` SET `SpecialFlags`=`SpecialFlags`|2 WHERE `Id`=@QUEST_MAGIC_CARPET_RIDE;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (14, 15) AND `SourceGroup`=@GOSSIP;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`Comment`) VALUES
(15,@GOSSIP,0,0,9,@QUEST_MAGIC_CARPET_RIDE,0,0,0,"Show gossip option if on quest");
DELETE FROM `spell_target_position` WHERE `id`=@SPELL_CALL_OF_THE_CARPET;
INSERT INTO `spell_target_position` (`id`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(@SPELL_CALL_OF_THE_CARPET,571,2753.64,6131.41,210.4463,2.892622);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=@SPELL_RIDE_CARPET;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13,1,@SPELL_RIDE_CARPET,0,0,31,1,3,@NPC_AMAZING_FLYING_CARPET,0,0,0, "", "Ride Carpet - Target Amazing Flying Carpet");
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=@NPC_AMAZING_FLYING_CARPET;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(@NPC_AMAZING_FLYING_CARPET,@SPELL_RIDE_VEHICLE,2,0);