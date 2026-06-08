/*---------------------------------------------------------------------------------------------------------------*/
/*                                             THE SCARLET ENCLAVE                                               */
/*---------------------------------------------------------------------------------------------------------------*/
-- In Service Of The Lich King (quest) - Cosmetic

/*
	 Missing emotes for The Lich King (npcID 25462) as he is playing the sound file when you pick the quest up
*/

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (25462);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(25462, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "The Lich King - On Spawn - Set Phase 1 (No Repeat)"),
(25462, 0, 1, 2, 19, 0, 100, 0, 12593, 0, 0, 0, 4, 14734, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "The Lich King - On Quest 'In Service Of The Lich King' Taken - Play Sound 14734 (No Repeat)"),
(25462, 0, 2, 0, 61, 1, 100, 0, 12593, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "The Lich King - On Link (Phase 1) - Set Phase 2 (No Repeat)"),
(25462, 0, 3, 0, 1, 2, 100, 0, 4000, 4000, 20000, 20000, 5, 25, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "The Lich King - On OOC (Phase 2) - Play Emote 'One-shot Point' (No Repeat)"),
(25462, 0, 4, 0, 1, 2, 100, 0, 7000, 7000, 20000, 20000, 5, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "The Lich King - On OOC (Phase 2) - Play Emote 'One-shot Talk' (No Repeat)"),
(25462, 0, 5, 0, 1, 2, 100, 0, 12000, 12000, 20000, 20000, 5, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "The Lich King - On OOC (Phase 2) - Play Emote 'One-shot Talk' (No Repeat)"),
(25462, 0, 6, 0, 1, 2, 100, 0, 20000, 20000, 20000, 20000, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "The Lich King - On OOC (Phase 2) - Set Phase 1 (No Repeat)");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- The Battle For The Ebon Hold
UPDATE `creature_template` SET `flags_extra` = 64 WHERE `entry` IN (31099, 31096, 31098, 31095, 31100);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- The Endless Hunger  (quest)

UPDATE `creature` SET `spawntimesecs` = 10 WHERE `id` IN (29519, 29520, 29565, 29566, 29567);

DELETE FROM `spell_script_names` WHERE `spell_id` = 51519;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(51519, "spell_death_knight_initiate_visual");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Death Comes From On High  (quest)

DELETE FROM `spell_target_position` WHERE `ID` = 51852;
INSERT INTO `spell_target_position` VALUES
(51852, 2, 609, 2361.2788, -5660.3896, 505.7801, 3.7639, 0);

UPDATE `creature_template` SET `ScriptName` = "npc_high_abbot_landgren" WHERE `entry` = 28558;

DELETE FROM `creature_text` WHERE `entry` = 28558;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28558, 0, 0, "What does the Light say to you now, Abbendis!", 12, 0, 100, 0, 0, 0, 28570, 0, "High Abbot Landgren"),
(28558, 1, 0, "The crowd gasps.", 16, 0, 100, 0, 0, 0, 28581, 0, "High Abbot Landgren"),
(28558, 2, 0, "But none of you could possibly have anything to worry about, right?", 12, 0, 100, 0, 0, 0, 28582, 0, "High Abbot Landgren");

DELETE FROM `creature_text` WHERE `entry` = 28548;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28548, 0, 0, "We fight! We push them back, just as we have always done!", 12, 0, 100, 0, 0, 0, 28568, 0, "High General Abbendis"),
(28548, 1, 0, "The Scourge are a blemish upon these pristine lands.  By the might of my creators, I will crush every last one of their decrepit bones under my heel.", 12, 0, 100, 0, 0, 0, 28569, 0, "High General Abbendis"),
(28548, 2, 0, "SILENCE! The Light has not abandoned us! The Light is stronger than ever among the pure!", 12, 0, 100, 0, 0, 0, 28575, 0, "High General Abbendis"),
(28548, 3, 0, "We are sending crusaders to reclaim what is rightfully ours! Any Scourge that stand in our way will be turned to ashes.", 12, 0, 100, 0, 0, 0, 28578, 0, "High General Abbendis"),
(28548, 4, 0, "The pure of heart will be allowed to remain in New Avalon. Those that the inquisitors find bereft of the holy Light will be turned away.", 12, 0, 100, 0, 0, 0, 28580, 0, "High General Abbendis");

DELETE FROM `creature_text` WHERE `entry` = 28662;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28662, 0, 0, "What are we to do? We've lost everything!", 12, 0, 100, 0, 0, 0, 28567, 0, "Citizen of Havenshire - Male"),
(28662, 1, 0, "The stables and mill are left abandoned! What will happen to our horses?", 12, 0, 100, 0, 0, 0, 28577, 0, "Citizen of Havenshire - Male");

DELETE FROM `creature_text` WHERE `entry` = 28660;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28660, 0, 0, "Nor my husband and brothers!", 12, 0, 100, 0, 0, 0, 28572, 0, "Citizen of Havenshire - Female"),
(28660, 1, 0, "Havenshire is lost!", 12, 0, 100, 0, 0, 0, 28576, 0, "Citizen of Havenshire - Female");

DELETE FROM `creature_text` WHERE `entry` = 28560;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28560, 0, 0, "I didn't see the Light step in to save my wife and children!", 12, 0, 100, 0, 0, 0, 28571, 0, "Citizen of New Avalon - Male"),
(28560, 1, 0, "The Light has abandoned us!", 12, 0, 100, 0, 0, 0, 28574, 0, "Citizen of New Avalon - Male");

DELETE FROM `creature_text` WHERE `entry` = 28559;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28559, 0, 0, "Where do you expect us to stay? New Avalon cannot hold all of us!", 12, 0, 100, 0, 0, 0, 28579, 0, "Citizen of New Avalon - Female");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- The Might of the Scourge (quest)

/*
	Missing event when the quest has been turned in, only a notification pops up at the moment.
*/

UPDATE `creature_template` SET `ScriptName` = "npc_highlord_darion_mograine_acherus" WHERE `entry` = 28444;

DELETE FROM `creature_text` WHERE `entry` = 28444;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28444, 0, 0, "%s calls upon the mighty armies of the Scourge!", 42, 0, 100, 1, 0, 0, 28683, 0, "Highlord Darion Mograine"),
(28444, 1, 0, "Armies of the Scourge, hear my call! The scarlet apocalypse has begun! Tear this land asunder and leave only death in your wake!", 14, 0, 100, 22, 0, 0, 28684, 0, "Highlord Darion Mograine");

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (28444);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Death’s Challenge (quest)

/*
	When you challenge a Death Knight Initiate (npcID 28406), after he says his line the duel notification should show up (Duel starting in… 3… 2… 1…). That is currently missing
	When you defeat the initiate, he should stop for a moment, kneel down and then despawn
*/

--  Death Knight Initiate
DELETE FROM `creature` WHERE `id` = 28406;
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 28406, 609, 4298, 4356, 1, 1, 25412, 1, 2435.570068, -5752.25, 153.682007, 6.03884, 60, 0, 0, 2614, 2117, 0, 0, 0, 0),
(@GUID + 2, 28406, 609, 4298, 4356, 1, 1, 25412, 1, 2439.02002, -5753.129883, 153.679001, 2.79253, 60, 0, 0, 2614, 2117, 0, 0, 0, 0),
(@GUID + 3, 28406, 609, 4298, 4356, 1, 1, 25375, 1, 2381.649902, -5662.370117, 154.169998, 1.44862, 60, 0, 0, 2614, 2117, 0, 0, 0, 0),
(@GUID + 4, 28406, 609, 4298, 4356, 1, 1, 25375, 1, 2382, -5659.109863, 154.332001, 4.59022, 60, 0, 0, 2614, 2117, 0, 0, 0, 0),
(@GUID + 5, 28406, 609, 4298, 4356, 1, 1, 25412, 1, 2334.030029, -5696.310059, 154.005005, 5.32325, 60, 0, 0, 2614, 2117, 0, 0, 0, 0),
(@GUID + 6, 28406, 609, 4298, 4356, 1, 1, 25412, 1, 2336.52002, -5699.580078, 154.005005, 2.26893, 60, 0, 0, 2614, 2117, 0, 0, 0, 0),
(@GUID + 7, 28406, 609, 4298, 4356, 1, 1, 25424, 1, 2349.02002, -5682.490234, 154.003998, 2.18166, 60, 0, 0, 2614, 2117, 0, 0, 0, 0),
(@GUID + 8, 28406, 609, 4298, 4356, 1, 1, 25424, 1, 2347.199951, -5680.350098, 154.003006, 5.37561, 60, 0, 0, 2614, 2117, 0, 0, 0, 0),
(@GUID + 9, 28406, 609, 4298, 4356, 1, 1, 25375, 1, 2369.060059, -5703.359863, 153.921997, 0.787455, 60, 0, 0, 2614, 2117, 0, 0, 0, 0),
(@GUID + 10, 28406, 609, 4298, 4356, 1, 1, 25375, 1, 2410.1208, -5730.8974, 153.9215, 4.4096, 60, 0, 0, 2614, 2117, 0, 0, 0, 0),
(@GUID + 11, 28406, 609, 4298, 4356, 1, 1, 25375, 1, 2412.6843, -5739.6611, 153.9955, 3.6004, 60, 0, 0, 2614, 2117, 2, 0, 0, 0),
(@GUID + 12, 28406, 609, 4298, 4356, 1, 1, 25375, 1, 2411.6052, -5644.6113, 157.5729, 3.4298, 60, 0, 0, 2614, 2117, 2, 0, 0, 0),
(@GUID + 13, 28406, 609, 4298, 4356, 1, 1, 25375, 1, 2307.8168, -5633.1044, 149.6408, 5.2435, 60, 0, 0, 2614, 2117, 2, 0, 0, 0),
(@GUID + 14, 28406, 609, 4298, 4356, 1, 1, 25375, 1, 2356.0971, -5749.1499, 153.9229, 2.3300, 60, 0, 0, 2614, 2117, 2, 0, 0, 0),
(@GUID + 15, 28406, 609, 4298, 4356, 1, 1, 25375, 1, 2315.2143, -5719.3847, 153.9201, 5.4762, 60, 0, 0, 2614, 2117, 2, 0, 0, 0),
(@GUID + 16, 28406, 609, 4298, 4356, 1, 1, 25375, 1, 2364.8005, -5702.3427, 153.9221, 0.1514, 60, 0, 0, 2614, 2117, 2, 0, 0, 0),
(@GUID + 17, 28406, 609, 4298, 4356, 1, 1, 25375, 1, 2303.5405, -5676.6513, 153.8221, 4.7244, 60, 0, 0, 2614, 2117, 0, 0, 0, 0);

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 10 AND @GUID + 17;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 10, 1, 2395.2128, -5743.3999, 153.9217, 0, 0, 0, 0, 100),
(@GUID + 10, 2, 2370.3049, -5720.2036, 153.9217, 0, 0, 0, 0, 100),
(@GUID + 10, 3, 2369.6735, -5708.3227, 153.9371, 1.343, 0, 10000, 0, 100),
(@GUID + 10, 4, 2370.3049, -5720.2036, 153.9217, 0, 0, 0, 0, 100),
(@GUID + 10, 5, 2395.2128, -5743.3999, 153.9217, 0, 0, 0, 0, 100),
(@GUID + 10, 6, 2410.1208, -5730.8974, 153.9215, 0, 0, 5000, 0, 100),
(@GUID + 11, 1, 2379.9614, -5752.7280, 154.1204, 0, 0, 0, 0, 100),
(@GUID + 11, 2, 2352.5527, -5755.9375, 153.9217, 0, 0, 10000, 0, 100),
(@GUID + 11, 3, 2349.1806, -5745.8461, 153.9217, 0, 0, 0, 0, 100),
(@GUID + 11, 4, 2330.3657, -5746.6616, 153.9201, 0, 0, 10000, 0, 100),
(@GUID + 11, 5, 2349.1806, -5745.8461, 153.9217, 0, 0, 0, 0, 100),
(@GUID + 11, 6, 2352.5527, -5755.9375, 153.9217, 0, 0, 0, 0, 100),
(@GUID + 11, 7, 2379.9614, -5752.7280, 154.1204, 0, 0, 0, 0, 100),
(@GUID + 11, 8, 2412.6843, -5739.6611, 153.9955, 0, 0, 5000, 0, 100),
(@GUID + 12, 1, 2385.8569, -5659.2094, 154.3076, 0, 0, 10000, 0, 100),
(@GUID + 12, 2, 2411.6052, -5644.6113, 157.5729, 0, 0, 5000, 0, 100),
(@GUID + 13, 1, 2332.4436, -5680.2856, 153.9201, 0, 0, 0, 0, 100),
(@GUID + 13, 2, 2337.3469, -5694.6650, 153.9218, 4.1674, 0, 10000, 0, 100),
(@GUID + 13, 3, 2332.4436, -5680.2856, 153.9201, 0, 0, 0, 0, 100),
(@GUID + 13, 4, 2307.8168, -5633.1044, 149.6408, 0, 0, 5000, 0, 100),
(@GUID + 14, 1, 2341.7941, -5745.2880, 153.9229, 0, 0, 0, 0, 100),
(@GUID + 14, 2, 2320.9355, -5762.3076, 153.9201, 0, 0, 10000, 0, 100),
(@GUID + 14, 3, 2341.7941, -5745.2880, 153.9229, 0, 0, 0, 0, 100),
(@GUID + 14, 4, 2356.0971, -5749.1499, 153.9229, 0, 0, 5000, 0, 100),
(@GUID + 15, 1, 2345.1535, -5753.8583, 153.9224, 0, 0, 5000, 0, 100),
(@GUID + 15, 2, 2315.2143, -5719.3847, 153.9201, 0, 0, 5000, 0, 100),
(@GUID + 16, 1, 2385.1547, -5733.1933, 153.9223, 0, 0, 5000, 0, 100),
(@GUID + 16, 2, 2408.6154, -5761.6762, 152.9516, 0, 0, 5000, 0, 100),
(@GUID + 16, 3, 2385.1547, -5733.1933, 153.9223, 0, 0, 5000, 0, 100),
(@GUID + 16, 4, 2364.8005, -5702.3427, 153.9221, 0.2174, 0, 10000, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 10 AND @GUID + 17;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 10, @GUID + 10),
(@GUID + 11, @GUID + 11),
(@GUID + 12, @GUID + 12),
(@GUID + 13, @GUID + 13),
(@GUID + 14, @GUID + 14),
(@GUID + 15, @GUID + 15),
(@GUID + 16, @GUID + 16);

DELETE FROM `creature_text` WHERE `entry` = 28406;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28406, 0, 0, "No potions!", 12, 0, 100, 0, 0, 0, 29265, 0, "dk initiate SAY_DUEL_A"),
(28406, 0, 1, "Remember this day, $n, for it is the day that you will be thoroughly owned.", 12, 0, 100, 0, 0, 0, 29270, 0, "dk initiate SAY_DUEL_B"),
(28406, 0, 2, "I\'m going to tear your heart out, cupcake!", 12, 0, 100, 0, 0, 0, 29263, 0, "dk initiate SAY_DUEL_C"),
(28406, 0, 3, "I\'m going to tear your heart out, cupcake!", 12, 0, 100, 0, 0, 0, 29263, 0, "dk initiate SAY_DUEL_D"),
(28406, 0, 4, "Here come the tears...", 12, 0, 100, 0, 0, 0, 29264, 0, "dk initiate SAY_DUEL_E"),
(28406, 0, 5, "You have challenged death itself!", 12, 0, 100, 0, 0, 0, 29262, 0, "dk initiate SAY_DUEL_F"),
(28406, 0, 6, "The Lich King will see his true champion on this day!", 12, 0, 100, 0, 0, 0, 29268, 0, "dk initiate SAY_DUEL_G"),
(28406, 0, 7, "You\'re going down!", 12, 0, 100, 0, 0, 0, 29266, 0, "dk initiate SAY_DUEL_H"),
(28406, 0, 8, "You don\'t stand a chance, $n.", 12, 0, 100, 0, 0, 0, 29267, 0, "dk initiate SAY_DUEL_I"),
(28406, 1, 0, "The duel will begin in...", 42, 0, 100, 0, 0, 0, 29258, 0, "dk initiate SAY_DUEL_BEGIN_IN"),
(28406, 2, 0, "3...", 42, 0, 100, 0, 0, 0, 29259, 0, "dk initiate SAY_DUEL_BEGIN_3"),
(28406, 3, 0, "2...", 42, 0, 100, 0, 0, 0, 29260, 0, "dk initiate SAY_DUEL_BEGIN_2"),
(28406, 4, 0, "1...", 42, 0, 100, 0, 0, 0, 29261, 0, "dk initiate SAY_DUEL_BEGIN_1");

DELETE FROM `gossip_menu` WHERE `entry` IN (9765);
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(9765, 13433);

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (9765);
INSERT INTO `gossip_menu_option` (`menu_id`,`id`,`option_icon`,`option_text`,`OptionBroadcastTextID`,`option_id`,`npc_option_npcflag`,`action_menu_id`,`action_poi_id`,`box_coded`,`box_money`,`box_text`,`BoxBroadcastTextID`) VALUES
(9765, 0, 0, "I challenge you, death knight!", 29255, 1, 1, 0, 0, 0, 0, "", 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 9765 AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(15, 9765, 0, 0, 0, 9, 0, 12733, 0, 0, 0, 0, "", "Death Knight Initiate - Gossip Option - Quest Condition");

DELETE FROM `npc_text` WHERE `ID` IN (13433);
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`BroadcastTextID0`,`lang0`,`Probability0`,`em0_0`,`em0_1`,`em0_2`,`em0_3`,`em0_4`,`em0_5`,`text1_0`,`text1_1`,`BroadcastTextID1`,`lang1`,`Probability1`,`em1_0`,`em1_1`,`em1_2`,`em1_3`,`em1_4`,`em1_5`,`text2_0`,`text2_1`,`BroadcastTextID2`,`lang2`,`Probability2`,`em2_0`,`em2_1`,`em2_2`,`em2_3`,`em2_4`,`em2_5`,`text3_0`,`text3_1`,`BroadcastTextID3`,`lang3`,`Probability3`,`em3_0`,`em3_1`,`em3_2`,`em3_3`,`em3_4`,`em3_5`,`text4_0`,`text4_1`,`BroadcastTextID4`,`lang4`,`Probability4`,`em4_0`,`em4_1`,`em4_2`,`em4_3`,`em4_4`,`em4_5`,`text5_0`,`text5_1`,`BroadcastTextID5`,`lang5`,`Probability5`,`em5_0`,`em5_1`,`em5_2`,`em5_3`,`em5_4`,`em5_5`,`text6_0`,`text6_1`,`BroadcastTextID6`,`lang6`,`Probability6`,`em6_0`,`em6_1`,`em6_2`,`em6_3`,`em6_4`,`em6_5`,`text7_0`,`text7_1`,`BroadcastTextID7`,`lang7`,`Probability7`,`em7_0`,`em7_1`,`em7_2`,`em7_3`,`em7_4`,`em7_5`,`VerifiedBuild`) VALUES
(13433,"Are you challenging me, $g brother:sister;?","Are you challenging me, $g brother:sister;?",29254,0,1,0,397,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,11723);

DELETE FROM `creature_aura` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 17;

DELETE FROM `creature_mount` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 17;
INSERT INTO `creature_mount` (`guid`, `mount`) VALUES
(@GUID + 10, 26308);

DELETE FROM `creature_bytes` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 17;
INSERT INTO `creature_bytes` (`guid`, `index`, `bytes`) VALUES
(@GUID + 1, 0, 65536),
(@GUID + 1, 1, 1),
(@GUID + 2, 0, 65536),
(@GUID + 2, 1, 1),
(@GUID + 3, 0, 65536),
(@GUID + 3, 1, 1),
(@GUID + 4, 0, 65536),
(@GUID + 4, 1, 1),
(@GUID + 5, 0, 65536),
(@GUID + 5, 1, 1),
(@GUID + 6, 0, 65536),
(@GUID + 6, 1, 1),
(@GUID + 7, 0, 65536),
(@GUID + 7, 1, 1),
(@GUID + 8, 0, 65536),
(@GUID + 8, 1, 1),
(@GUID + 9, 0, 65536),
(@GUID + 9, 1, 1),
(@GUID + 10, 0, 65536),
(@GUID + 10, 1, 1),
(@GUID + 11, 0, 65536),
(@GUID + 11, 1, 1),
(@GUID + 12, 0, 65536),
(@GUID + 12, 1, 1),
(@GUID + 13, 0, 65536),
(@GUID + 13, 1, 1),
(@GUID + 14, 0, 65536),
(@GUID + 14, 1, 1),
(@GUID + 15, 0, 65536),
(@GUID + 15, 1, 1),
(@GUID + 16, 0, 65536),
(@GUID + 16, 1, 1),
(@GUID + 17, 0, 65536),
(@GUID + 17, 1, 1);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 28406;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(28406, 1, 38707, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Tonight We Dine In Havenshire (quest)

DELETE FROM `gameobject` WHERE `id` = 190691;

UPDATE `creature_template` SET `unit_flags` = 33587200, `InhabitType` = 4 WHERE `entry` = 28655;
UPDATE `creature_template` SET `unit_flags` = 33587200, `InhabitType` = 4, `ScriptName` = "npc_rain_of_darkness_dummy" WHERE `entry` = 28643;

DELETE FROM `spell_script_names` WHERE `spell_id` = 52149;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(52149, "spell_rain_of_darkness");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Abandoned Mail (quest)

/*
	After taking and turning in the quest from Abandoned Mail (objectID 190917),
	nothing appears in the nearby Mailbox (objectID 190914).
*/

UPDATE `quest_template` SET `RewardMailTemplateId` = 236 WHERE `Id` = 12711;

DELETE FROM `mail_loot_template` WHERE `Entry` = 236;
INSERT INTO `mail_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(236, 39317, 0, 100, 0, 1, 0, 1, 1, "Abandoned Mail Quest Reward");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Grand Theft Palomino (quest)

UPDATE `creature_template` SET `unit_flags` = 33280 WHERE `entry` = 28606;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 52264;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 52264;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(13, 1, 52264, 0, 0, 31, 0, 3, 28653, 0, 0, 0, "", "Deliver Stolen Horse - Implicit Target - Entry Condition"),
(17, 0, 52264, 0, 0, 29, 0, 28653, 5, 0, 0, 0, "", "Deliver Stolen Horse - Spell Cast - Near Creature Condition");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Into the Realm of Shadows (quest)

DELETE FROM  `creature` WHERE `id` IN (28768, 28782);

UPDATE `creature_template` SET `type_flags` = 2056 WHERE `entry` = 28768;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 28768, 609, 4298, 4347, 1, 32, 25684, 1, 2086.530029, -5881.25, 106.273003, 0.543352, 360, 5, 0, 3921, 0, 1, 0, 0, 0),
(@GUID + 2, 28768, 609, 4298, 4348, 1, 32, 25684, 1, 2001.26001, -5751.77002, 102.643997, 0.171432, 360, 5, 0, 3921, 0, 1, 0, 0, 0),
(@GUID + 3, 28768, 609, 4298, 4347, 1, 32, 25684, 1, 2073.77002, -5827.160156, 104.783997, 3.93079, 360, 5, 0, 3921, 0, 1, 0, 0, 0),
(@GUID + 4, 28768, 609, 4298, 4347, 1, 32, 25684, 1, 2148.629883, -5845.540039, 103.681, 0.626997, 360, 5, 0, 3921, 0, 1, 0, 0, 0),
(@GUID + 5, 28768, 609, 4298, 4347, 1, 32, 25684, 1, 2140.100098, -5800.919922, 102.348, 1.6613, 360, 5, 0, 3921, 0, 1, 0, 0, 0),
(@GUID + 6, 28768, 609, 4298, 4349, 1, 32, 25684, 1, 2075.100098, -5732.319824, 102.842003, 3.24235, 360, 5, 0, 3921, 0, 1, 0, 0, 0),
(@GUID + 7, 28768, 609, 4298, 4350, 1, 32, 25684, 1, 2182.72998, -5809.5, 103.587997, 3.35844, 360, 5, 0, 3921, 0, 1, 0, 0, 0),
(@GUID + 8, 28768, 609, 4298, 4349, 1, 32, 25684, 1, 2119.040039, -5762.200195, 100.628998, 5.44513, 360, 5, 0, 3921, 0, 1, 0, 0, 0),
(@GUID + 9, 28768, 609, 4298, 4365, 1, 32, 25684, 1, 2418.840088, -5861.220215, 107.627998, 0.918315, 360, 5, 0, 3921, 0, 1, 0, 0, 0),
(@GUID + 10, 28768, 609, 4298, 4347, 1, 32, 25684, 1, 2269.110107, -5882.029785, 103.672997, 3.32927, 360, 5, 0, 3921, 0, 1, 0, 0, 0),
(@GUID + 11, 28768, 609, 4298, 4350, 1, 32, 25684, 1, 2209.469971, -5781.72998, 103.903, 1.30337, 360, 5, 0, 3921, 0, 1, 0, 0, 0);

UPDATE `creature_template` SET `faction` = 2096, `unit_flags` = 32768, `ScriptName` = "npc_acherus_deathcharger" WHERE `entry` = 28782;
DELETE FROM `vehicle_template_accessory` WHERE `entry` = 28782;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 9739 AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(15, 9739, 0, 0, 0, 9, 0, 12687, 0, 0, 0, 0, "", "Salanar the Horseman - Gossip Option - Quest Condition");

DELETE FROM `creature_text` WHERE `entry` = 28788;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28788, 0, 0, "Impressive, death knight. Return to me in the world of the living for your reward.", 12, 0, 100, 2, 0, 0, 28835, 0, "Salanar the Horseman");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- The Gift That Keeps On Giving (quest)

/*
	- When the Gift of the Harvester (itemID ) is used on a Scarlet Miner (npcID 28822) and the Scarlet Ghost (npcID 28846) spawns,
	  it does not auto aggro players and it does not despawn
	- If using the item spawns a Scarlet Ghoul (npcID 28845), the ghoul does not say anything
	- Scarlet Ghoul (npcID 28845) melee damage is 1
*/

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = 28846;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 28846;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(28846, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 50, 0, 0, 0, 0, 0, 0, "Scarlet Ghost - On Spawn - Attack Nearest Player"),
(28846, 0, 1, 0, 1, 0, 100, 0, 20000, 20000, 10000, 10000, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Scarlet Ghost - On OOC - Despawn");

DELETE FROM `creature_text` WHERE `entry` = 28845;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28845, 0, 0, "So hungry...", 12, 0, 100, 0, 0, 0, 28955, 0, "Scarlet Ghoul"),
(28845, 0, 1, "Must feed...", 12, 0, 100, 0, 0, 0, 28956, 0, "Scarlet Ghoul"),
(28845, 0, 2, "GIVE ME BRAINS!", 12, 0, 100, 0, 0, 0, 28957, 0, "Scarlet Ghoul"),
(28845, 0, 3, "Smell flesh... close...", 12, 0, 100, 0, 0, 0, 28958, 0, "Scarlet Ghoul"),
(28845, 0, 4, "Mommy?", 12, 0, 100, 0, 0, 0, 28959, 0, "Scarlet Ghoul");

UPDATE `gameobject_template` SET `ScriptName` = "go_gift_of_the_harvester" WHERE `entry` = 190769;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Massacre At Light’s Point (quest)

UPDATE `creature_template` SET `unit_flags` = 0, `AIName` = '', `ScriptName` = "npc_scarlet_cannon" WHERE `entry` = 28833;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 28833;

DELETE FROM `spell_script_names` WHERE `spell_id` IN (52589, 52588);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(52589, "spell_skeletal_gryphon_escape");

UPDATE `creature` SET `spawntimesecs` = 10 WHERE `id` IN (28834, 28850);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Runebladed Sword (npcID 28476) - Cosmetic

/*
	The unit should not be selectable and it should not have a nameplate
*/

UPDATE `creature_template` SET `unit_flags` = 33685506 WHERE `entry` = 28476;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Death Knight Initiate (npcID 28393) - Cosmetic

/*
	One is spawned behind the teleporter, in the air http://pokit.org/get/img/7fb2ef66a255e3b95258a49c83d68a8b.jpg 
*/

DELETE FROM `creature` WHERE `id` =  28393;
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 28393, 609, 4298, 4342, 1, 5, 0, 0, 2482.540039, -5539.439941, 420.72699, 1.41372, 360, 0, 0, 2614, 0, 0, 0, 0, 0),
(@GUID + 2, 28393, 609, 4298, 4342, 1, 5, 0, 0, 2480.100098, -5532.430176, 420.733002, 3.9968, 360, 0, 0, 2614, 0, 0, 0, 0, 0),
(@GUID + 3, 28393, 609, 4298, 4342, 1, 5, 0, 0, 2484.870117, -5535.149902, 421.470001, 3.89208, 360, 0, 0, 2614, 0, 0, 0, 0, 0),
(@GUID + 4, 28393, 609, 4298, 4342, 1, 5, 0, 0, 2515.48999, -5580.580078, 420.72699, 3.03687, 360, 0, 0, 2614, 0, 0, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Lord Thorval (npcID 28472)

/*
	Missing scripted event with the Disciples of blood
*/

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = 28472;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 28472;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(28472, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 53, 0, 28472, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On Spawn - Start WP"),
(28472, 0, 1, 2, 40, 0, 100, 0, 1, 0, 0, 0, 54, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On WP Reached (1) - Pause 1 Second"),
(28472, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On Link - Talk"),
(28472, 0, 3, 4, 40, 0, 100, 0, 2, 0, 0, 0, 54, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On WP Reached (2) - Pause 1 Second"),
(28472, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On Link - Talk"),
(28472, 0, 5, 6, 40, 0, 100, 0, 3, 0, 0, 0, 54, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On WP Reached (3) - Pause 1 Second"),
(28472, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On Link - Talk"),
(28472, 0, 7, 8, 40, 0, 100, 0, 4, 0, 0, 0, 54, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On WP Reached (4) - Pause 1 Second"),
(28472, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On Link - Talk"),
(28472, 0, 9, 10, 40, 0, 100, 0, 5, 0, 0, 0, 54, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On WP Reached (5) - Pause 1 Second"),
(28472, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On Link - Talk"),
(28472, 0, 11, 12, 40, 0, 100, 0, 6, 0, 0, 0, 54, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On WP Reached (6) - Pause 1 Second"),
(28472, 0, 12, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On Link - Talk"),
(28472, 0, 13, 14, 40, 0, 100, 0, 7, 0, 0, 0, 54, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On WP Reached (7) - Pause 1 Second"),
(28472, 0, 14, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On Link - Talk"),
(28472, 0, 15, 16, 40, 0, 100, 0, 8, 0, 0, 0, 54, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On WP Reached (8) - Pause 1 Second"),
(28472, 0, 16, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On Link - Talk"),
(28472, 0, 17, 18, 40, 0, 100, 0, 9, 0, 0, 0, 54, 5000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On WP Reached (9) - Pause 5 Seconds"),
(28472, 0, 18, 19, 61, 0, 100, 0, 0, 0, 0, 0, 66, 4.449, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 4.449, "Lord Thorval - On Link - Set Orientation"),
(28472, 0, 19, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On Link - Talk"),
(28472, 0, 20, 21, 40, 0, 100, 0, 10, 0, 0, 0, 54, 20000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On WP Reached (10) - Pause 20 Seconds"),
(28472, 0, 21, 0, 61, 0, 100, 0, 0, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lord Thorval - On Link - Set Orientation");

DELETE FROM `creature_text` WHERE `entry` = 28472;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28472, 0, 0, "As disciples of blood, you strive to master the very lifeforce of your enemies.", 12, 0, 100, 0, 0, 0, 29867, 0, "Lord Thorval"),
(28472, 1, 0, "Be it by blade or incantation, blood feeds our attacks and weakens our foes.", 12, 0, 100, 0, 0, 0, 29868, 0, "Lord Thorval"),
(28472, 2, 0, "True masters learn to make blood serve more than just their strength in battle.", 12, 0, 100, 0, 0, 0, 29869, 0, "Lord Thorval"),
(28472, 3, 0, "Stripping energy from our foes, both fighting and fallen, allows us to persevere where lesser beings fall exhausted.", 12, 0, 100, 0, 0, 0, 29870, 0, "Lord Thorval"),
(28472, 4, 0, "And every foe that falls, energy sapped and stolen, only further fuels our assault.", 12, 0, 100, 0, 0, 0, 29871, 0, "Lord Thorval"),
(28472, 5, 0, "As masters of blood, we know battle without end...", 12, 0, 100, 0, 0, 0, 29872, 0, "Lord Thorval"),
(28472, 6, 0, "We know hunger never to be quenched...", 12, 0, 100, 0, 0, 0, 29873, 0, "Lord Thorval"),
(28472, 7, 0, "We know power never to be overcome...", 12, 0, 100, 0, 0, 0, 29874, 0, "Lord Thorval"),
(28472, 8, 0, "As masters of blood, we are masters of life and death itself.  Against us, even hope falls drained and lifeless.", 12, 0, 100, 0, 0, 0, 29875, 0, "Lord Thorval");

DELETE FROM waypoints where entry = 28472;
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(28472, 1, 2523.8041, -5543.7934, 377.0255, "First Quote - 1 Second"),
(28472, 2, 2532.2946, -5556.4985, 377.0629, "Second Quote - 1 Second"),
(28472, 3, 2523.8041, -5543.7934, 377.0255, "Third Quote - 1 Second"),
(28472, 4, 2532.2946, -5556.4985, 377.0629, "Fourth Quote - 1 Second"),
(28472, 5, 2523.8041, -5543.7934, 377.0255, "Fifth Quote - 1 Second"),
(28472, 6, 2532.2946, -5556.4985, 377.0629, "Sixth Quote - 1 Second"),
(28472, 7, 2523.8041, -5543.7934, 377.0255, "Seventh Quote - 1 Second"),
(28472, 8, 2532.2946, -5556.4985, 377.0629, "Eighth Quote - 1 Second"),
(28472, 9, 2523.8041, -5543.7934, 377.0255, "Ninth Quote, Face Students - 5 Seconds"),
(28472, 10, 2527.9753, -5549.1630, 377.0367, "Home Position - 20 Seconds");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Eye of Acherus

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 28511;
INSERT INTO `waypoint_spline_data` VALUES
(28511, 1, 1, 1957.4, -5844.1, 273.867),
(28511, 1, 2, 1758.01, -5876.79, 166.867);

UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` IN (28558, 28548);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Scarlet Peasant

/*
	Can attack the players, when attacked, the mob should say its line, face the player and kneel
*/

UPDATE `creature_template` SET `ScriptName` = "npc_scarlet_peasant" WHERE `entry` = 28557;

DELETE FROM `creature_text` WHERE `entry` = 28557;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28557, 0, 0, "Please, no! Spare me!", 12, 0, 100, 0, 0, 0, 29009, 0, "Scarlet Peasant"),
(28557, 0, 1, "Don't kill me! I only took this job for the benefits!", 12, 0, 100, 0, 0, 0, 29010, 0, "Scarlet Peasant"),
(28557, 0, 2, "Let me live! I'll do whatever you say!", 12, 0, 100, 0, 0, 0, 29011, 0, "Scarlet Peasant"),
(28557, 0, 3, "I've got five kids, $g man:lady;! They'll die without me!", 12, 0, 100, 0, 0, 0, 29012, 0, "Scarlet Peasant"),
(28557, 0, 4, "You don't have to do this! Nobody has to die!", 12, 0, 100, 0, 0, 0, 29013, 0, "Scarlet Peasant"),
(28557, 0, 5, "I picked the wrong week to quit drinkin'!", 12, 0, 100, 0, 0, 0, 29014, 0, "Scarlet Peasant"),
(28557, 0, 6, "Ungh... I... I think I pooped...", 12, 0, 100, 0, 0, 0, 29015, 0, "Scarlet Peasant"),
(28557, 0, 7, "I... I got a sick grandma at home... I... I'm all she's got, $g mister:miss;.", 12, 0, 100, 0, 0, 0, 29016, 0, "Scarlet Peasant");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Scarlet Medic

/*
	Either cannot or will not move if its target is out of line of sight
*/

DELETE FROM `smart_scripts` WHERE `source_type`= 0 AND `entryorguid` = 28608;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(28608, 0, 0, 0, 1, 0, 100, 0, 1000, 1000, 1800000, 1800000, 11, 13864, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Scarlet Medic - Out of Combat - Cast 'Power Word: Fortitude' (No Repeat)"),
(28608, 0, 1, 0, 4, 0, 30, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Scarlet Medic - On Aggro - Say Line 0 (No Repeat)"),
(28608, 0, 2, 0, 0, 0, 100, 0, 0, 0, 3400, 4800, 11, 15498, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Scarlet Medic - In Combat - Cast 'Holy Smite'");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Mobs in the Havenshire Lumber Mill drop no gold

UPDATE `creature_template` SET `mingold` = '92', `maxgold` = '125' WHERE `entry` IN (28557, 28576, 28577, 28941, 28942);
UPDATE `creature_template` SET `mingold` = '114', `maxgold` = '154' WHERE `entry` IN (28608, 28609);
UPDATE `creature_template` SET `mingold` = '117', `maxgold` = '158' WHERE `entry` IN (28611, 28769);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Instructor Razuvious (npcID 28357)

/*
	The creature should use the talk animation instead of cheer when a quest is turned in or taken
*/

UPDATE `quest_template` SET `EmoteOnComplete` = 1 WHERE `ID` IN (12619, 12636);
UPDATE `quest_template` SET `DetailsEmote1` = 1 WHERE `ID` IN (12848, 12636, 12842, 12619, 12593);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- The Lich king is supposed to whisper to the player from time to time while he is killing creatures in Havenshire Lumber Mill

UPDATE `creature_template` SET `ScriptName` = "npc_havenshire_lich_king" WHERE `entry` = 28765;

DELETE FROM `creature_text` WHERE `entry` = 28765;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28765, 0, 0, "No mercy.", 15, 0, 100, 0, 0, 14771, 28771, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 1, "Kill them all.", 15, 0, 100, 0, 0, 14772, 28772, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 2, "Mercy is for the weak.", 15, 0, 100, 0, 0, 14773, 28773, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 3, "End it.", 15, 0, 100, 0, 0, 14774, 28774, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 4, "Finish it.", 15, 0, 100, 0, 0, 14775, 28775, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 5, "No survivors.", 15, 0, 100, 0, 0, 14776, 28776, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 6, "Kill or be killed, $n.", 15, 0, 100, 0, 0, 14777, 28777, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 7, "Do not hesitate.", 15, 0, 100, 0, 0, 14778, 28778, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 8, "Harness your rage and focus!", 15, 0, 100, 0, 0, 14779, 28779, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 9, "Strike it down!", 15, 0, 100, 0, 0, 14780, 28780, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 10, "Suffering to the conquered!", 15, 0, 100, 0, 0, 14781, 28781, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 11, "Show it the meaning of terror.", 15, 0, 100, 0, 0, 14782, 28782, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 12, "End its miserable life.", 15, 0, 100, 0, 0, 14783, 28783, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 13, "Give in to the darkness, death knight.", 15, 0, 100, 0, 0, 14784, 28784, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 14, "Do you think it would hesitate to kill you? A monster like you?", 15, 0, 100, 0, 0, 14785, 28785, 0, "The Lich King - Whisper to players in Havenshire"),
(28765, 0, 15, "Living or dead, you will serve me.", 15, 0, 100, 0, 0, 14786, 28786, 0, "The Lich King - Whisper to players in Havenshire");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Gothik the Harvester (questID 12697)

/*
	Should only be available after you’ve completed : 12678, 12679, 12733, 12711, 12687.
*/

UPDATE `quest_template` SET `PrevQuestId` = 12733 WHERE `ID` = 12697;
UPDATE `quest_template` SET `ExclusiveGroup` = -12733 WHERE `ID` IN (12678, 12679, 12733, 12711, 12687);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Slow respawn time for multiple quest objects

UPDATE `gameobject` SET `spawntimesecs` = 30 WHERE `id` IN (190947, 190938, 190937, 191084);
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `id` IN 
(
    28945, 29032, 29061, 29065, 29067, 29068, 29070, 29071, 29072, 29073, 29074
);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- The Plaguebringer’s Request (questID 12716)

/*
	- Plague Cauldron (objectID 190936) should not be spawned / not be seen, until this quest has been completed.
	- After quest has been completed, an event should happen that spawns the cauldron. 
*/

DELETE FROM `spell_area` WHERE `spell` = 52707;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(52707, 4298, 12716, 0, 0, 0, 2, 1, 64, 0);

UPDATE `gameobject_template` SET `ScriptName` = "go_plague_cauldron" WHERE `entry` = 190936;

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = 28919;

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` = 28919;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(28919, 0, 0, 1, 20, 0, 100, 0, 12716, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Noth the Plaguebringer - On Quest Rewarded - Set Orientation"),
(28919, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Noth the Plaguebringer - On Link - Talk"),
(28919, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 11, 52706, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Noth the Plaguebringer - On Link - Cast 'Create Plague Cauldron'");

DELETE FROM `creature_text` WHERE `entry` = 28919;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28919, 0, 0, "My task is done!", 12, 0, 100, 0, 0, 0, 29070, 0, "Noth the Plaguebringer");

DELETE FROM `spell_target_position` WHERE `ID` = 52706;
INSERT INTO `spell_target_position` VALUES
(52706, 0, 609, 1993.15, -5826.18, 100.506, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Patchwerk Respawn Timer
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_acherus_patchwerk" WHERE `entry` = 31099;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Noth’s Special Brew (questID 12717)

/*
	Should only be able to give the quest in at Plague Cauldron (objectID 190936)
	and not Noth the Plaguebringer (npcID 28919) as well.
*/

DELETE FROM `creature_questender` WHERE `quest`  = 12717;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Behind Scarlet Lines (questID 12723)
-- Brothers In Death (questID 12725)

/*
	- Should only be available after completing 12720 and 12722.
	- Orbaz Bloodbane (npcID 28914) does not say his text when you get close to giving quest in. Vid 2 @ 40:30
	- When you accept the quest Orbaz Bloodbane (npcID 28914) and Thassarian (npcID 28913) should do texts.
*/

UPDATE `quest_template` SET `ExclusiveGroup` = -12720 WHERE `ID` IN (12720, 12722);

DELETE FROM `creature_text` WHERE `entry` = 28914;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28914, 0, 0, "Make haste, $n. Use the portal!", 12, 0, 100, 25, 0, 0, 29443, 0, "Orbaz Bloodlane"),
(28914, 1, 0, "Up here, $n. You weren't followed, were you?", 12, 0, 100, 25, 0, 0, 29178, 0, "Orbaz Bloodlane"),
(28914, 2, 0, "Why do you care, Thassarian?", 12, 0, 100, 1, 0, 0, 29189, 0, "Orbaz Bloodlane"),
(28914, 3, 0, "His weakness led to his capture.", 12, 0, 100, 1, 0, 0, 29190, 0, "Orbaz Bloodlane"),
(28914, 4, 0, "To hell with you, Thassarian.", 12, 0, 100, 1, 0, 0, 29189, 0, "Orbaz Bloodlane");

DELETE FROM `creature_text` WHERE `entry` = 28913;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28913, 0, 0, "What, Orbaz? That he's a blood elf?", 12, 0, 100, 1, 0, 0, 29192, 0, "Thassarian"),
(28913, 1, 0, "In life we were hated enemies - this is true...", 12, 0, 100, 1, 0, 0, 29193, 0, "Thassarian"),
(28913, 2, 0, "But in death... We are the children of the damned. The orphaned sons and daughters of the Scourge.", 12, 0, 100, 1, 0, 0, 29194, 0, "Thassarian"),
(28913, 3, 0, "In death we are brothers.", 12, 0, 100, 1, 0, 0, 29195, 0, "Thassarian");

DELETE FROM `smart_scripts` WHERE `entryorguid` = 28914 AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 2891400 AND `source_type` = 9;

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_se_orbaz_bloodbane" WHERE `entry` = 28914;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_se_thassarian" WHERE `entry` = 28913;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 9769 AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(15, 9769, 0, 0, 0, 28, 0, 12757, 0, 0, 0, 0, "", "Orbaz Bloodbane - Gossip Option - Quest Condition");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Noth The Plaguebringer (npcID 28919)

/*
	- Dialogue button does not work. Vid 2 @ 25:00
	- When you open his gossip and click on his quest “The Plaguebringer’s request” or “Noth’s Special Brew” , he does the /cheer animation (should not).
	  Should not do /cheer animation when you give in a quest.
*/

UPDATE `gossip_menu_option` SET `action_menu_id` = 9753 WHERE `menu_id` = 9754 AND `id` = 0;
UPDATE `quest_template` SET `DetailsEmote1` = 1, `EmoteOnComplete` = 1 WHERE `ID` IN (12717, 12716);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Prince Valanar (npcID 28907)

/*
	- His height is wrong, should stand on podium.
*/

UPDATE `creature_template` SET `unit_flags` = 32768 WHERE `entry` = 28907;
DELETE FROM `creature_template_bytes` WHERE `entry` = 28907;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(28907, 1, 50331648);

UPDATE `creature` SET `position_z` = 158.024 WHERE `id` = 28907;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Bloody Breakout (questID 12727)

UPDATE `creature` SET `spawntimesecs` = 30 WHERE `id` = 28912;
DELETE FROM `creature_aura` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` =  28912);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- An End to All Things (questID 12779) and The Battle for Ebon Hold (questID 13166)

/*
	NPC respawn timer too long.
*/

UPDATE `creature` SET `spawntimesecs` = 10 WHERE `id` IN (29102, 29103, 29150, 29104, 31099, 31095, 31096, 31098, 31099, 31100);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Death Knight initiates
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 28406;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Quests having cheer emotes
UPDATE `quest_template` SET `DetailsEmote1` = 1 WHERE `QuestSortID` = -372 AND `DetailsEmote1` = 4;
UPDATE `quest_template` SET `DetailsEmote2` = 1 WHERE `QuestSortID` = -372 AND `DetailsEmote2` = 4;
UPDATE `quest_template` SET `DetailsEmote3` = 1 WHERE `QuestSortID` = -372 AND `DetailsEmote3` = 4;
UPDATE `quest_template` SET `DetailsEmote4` = 1 WHERE `QuestSortID` = -372 AND `DetailsEmote4` = 4;
UPDATE `quest_template` SET `EmoteOnComplete` = 1 WHERE `QuestSortID` = -372 AND `EmoteOnComplete` = 4;
UPDATE `quest_template` SET `EmoteOnIncomplete` = 1 WHERE `QuestSortID` = -372 AND `EmoteOnIncomplete` = 4;
UPDATE `quest_template` SET `OfferRewardEmote1` = 1 WHERE `QuestSortID` = -372 AND `OfferRewardEmote1` = 4;
UPDATE `quest_template` SET `OfferRewardEmote2` = 1 WHERE `QuestSortID` = -372 AND `OfferRewardEmote2` = 4;
UPDATE `quest_template` SET `OfferRewardEmote3` = 1 WHERE `QuestSortID` = -372 AND `OfferRewardEmote3` = 4;
UPDATE `quest_template` SET `OfferRewardEmote4` = 1 WHERE `QuestSortID` = -372 AND `OfferRewardEmote4` = 4;
UPDATE `quest_template` SET `EmoteOnComplete` = 11 WHERE `ID` = 12701;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
-- Quests light of dawn
DELETE FROM `creature_template` WHERE `entry` IN
(
    29206,29219,29190,29186,29183,29200,29204,29199,29173,29182,29174,29181,29177,29178,
    29179,29180,29176,29175
);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `modelid1`, `modelid2`, `modelid3`, `modelid4`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `rank`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `trainer_type`, `trainer_spell`, `trainer_class`, `trainer_race`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `resistance1`, `resistance2`, `resistance3`, `resistance4`, `resistance5`, `resistance6`, `spell1`, `spell2`, `spell3`, `spell4`, `spell5`, `spell6`, `spell7`, `spell8`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `InhabitType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `ExperienceModifier`, `RacialLeader`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `movementId`, `RegenHealth`, `mechanic_immune_mask`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(29173,0,0,0,0,0,25444,0,0,0,"Highlord Darion Mograine","","",9795,83,83,2,2100,3,1,1.14286,1,3,0,2000,2000,1,1,2,768,2048,0,0,0,0,0,0,6,2092,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1000,500,1,35,1,0,0,0,0,0,0,0,0,1,8388624,0x00080000,"npc_light_of_dawn_highlord_darion_mograine",12340),
(29174,0,0,0,0,0,26057,26058,0,0,"Defender of the Light","The Argent Dawn","",0,55,58,0,2088,0,1,1.14286,1,1,0,2000,2000,1,1,2,32768,2048,0,0,0,0,0,0,7,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,30,30,1,7.5,1,0,0,0,0,0,0,0,133,1,0,0x00000000,"npc_light_of_dawn_defender_of_the_light",12340),
(29175,0,0,0,0,0,25965,0,0,0,"Highlord Tirion Fordring","","",0,83,83,2,2088,2,1,1.14286,1,3,0,2000,2000,1,1,2,33536,2048,0,0,0,0,0,0,7,44,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1000,200,1,35,1,0,0,0,0,0,0,0,0,1,0,0x00080000,"",12340),
(29176,0,0,0,0,0,25966,0,0,0,"Korfax, Champion of the Light","","",0,75,75,2,2088,0,1,1.14286,1,1,0,2000,2000,1,1,1,32768,2048,0,0,0,0,0,0,7,40,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,120,1,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"npc_light_of_dawn_korfax_champion_of_the_light",12340),
(29177,0,0,0,0,0,25967,0,0,0,"Commander Eligor Dawnbringer","","",0,75,75,2,2088,0,1,1.14286,1,1,0,2000,2000,1,1,2,32768,2048,0,0,0,0,0,0,7,40,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,100,100,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"npc_light_of_dawn_commander_eligor_dawnbringer",12340),
(29178,0,0,0,0,0,25968,0,0,0,"Lord Maxwell Tyrosus","","",0,75,75,2,2088,0,1,1.14286,1,1,0,2000,2000,1,1,2,32768,2048,0,0,0,0,0,0,7,40,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,100,1,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"npc_light_of_dawn_chapel_hero",12340),
(29179,0,0,0,0,0,25969,0,0,0,"Leonid Barthalomew the Revered","","",0,73,73,2,2088,0,1,1.14286,1,1,0,2000,2000,1,1,1,32768,2048,0,0,0,0,0,0,7,40,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,90,1,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"npc_light_of_dawn_chapel_hero",12340),
(29180,0,0,0,0,0,25970,0,0,0,"Duke Nicholas Zverenhoff","","",0,74,74,2,2088,0,1,1.14286,1,1,0,2000,2000,1,1,1,32768,2048,0,0,0,0,0,0,7,40,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,100,1,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"npc_light_of_dawn_chapel_hero",12340),
(29181,0,0,0,0,0,25971,0,0,0,"Rayne","","",0,75,75,2,2088,0,1,1.14286,1,1,0,2000,2000,1,1,2,32768,2048,0,0,0,0,0,0,7,40,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,85,85,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"npc_light_of_dawn_rayne",12340),
(29182,0,0,0,0,0,25972,0,0,0,"Rimblat Earthshatter","","",0,75,75,2,2088,0,1,1.14286,1,1,0,2000,2000,1,1,2,32768,2048,0,0,0,0,0,0,7,40,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,85,85,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"npc_light_of_dawn_rimblat_earthshatter",12340),
(29183,0,0,0,0,0,24191,0,0,0,"The Lich King","","",0,83,83,2,2100,0,1,1.14286,1,3,0,2000,2000,1,1,1,33536,2048,0,0,0,0,0,0,6,44,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,2000,500,1,35,1,0,0,0,0,0,0,0,169,0,8388624,0x00080000,"npc_light_of_dawn_lich_king",12340),
(29186,0,0,0,0,0,12819,0,0,0,"Rampaging Abomination","","",0,60,60,1,2100,0,1,1.14286,1,1,0,2000,2000,1,1,1,32768,2048,0,0,0,0,0,0,6,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,25,1,1,2.4,1,0,0,0,0,0,0,0,0,1,8388624,0x00000000,"npc_light_of_dawn_rampaging_abomination",12340),
(29190,0,0,0,0,0,25012,0,0,0,"Flesh Behemoth","","",0,70,70,2,2100,0,1,1.14286,1,1,0,2000,2000,1,1,1,32768,2048,0,0,0,0,0,0,6,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,20,1,1,7.5,1,0,0,0,0,0,0,0,199,1,8388624,0x00000000,"npc_light_of_dawn_flesh_behemoth",12340),
(29199,0,0,0,0,0,25446,0,0,0,"Koltira Deathweaver","","",0,60,60,1,2100,0,1,1.14286,1,1,0,2000,2000,1,1,1,32768,2048,0,0,0,0,0,0,6,6152,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,500,100,1,2.4,1,0,0,0,0,0,0,0,0,1,8388624,0x00000000,"npc_light_of_dawn_death_knight",12340),
(29200,0,0,0,0,0,25447,0,0,0,"Thassarian","","",0,60,60,1,2100,0,1,1.14286,1,1,0,2000,2000,1,1,1,32768,2048,0,0,0,0,0,0,6,6152,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,500,100,1,2.4,1,0,0,0,0,0,0,0,0,1,8388624,0x00000000,"npc_light_of_dawn_death_knight",12340),
(29204,0,0,0,0,0,25448,0,0,0,"Orbaz Bloodbane","","",0,60,60,1,2100,0,1,1.14286,1,1,0,2000,2000,1,1,1,32768,2048,0,0,0,0,0,0,6,6152,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,500,100,1,2.4,1,0,0,0,0,0,0,0,0,1,8388624,0x00000000,"npc_light_of_dawn_death_knight",12340),
(29206,0,0,0,0,0,25241,0,0,0,"Warrior of the Frozen Wastes","","",0,72,74,2,2100,0,1,1.14286,1,1,0,2000,2000,1,1,1,32768,2048,0,0,0,0,0,0,6,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,10,1,1,7.5,1,0,0,0,0,0,0,0,0,1,8388624,0x00000000,"npc_light_of_dawn_warrior_of_the_frozen_wastes",12340),
(29219,0,0,0,0,0,24998,24999,25526,24997,"Volatile Ghoul","","",0,56,57,0,2100,0,1,1.14286,1,0,0,2000,2000,1,1,1,32768,2048,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,5,1,1,1,1,0,0,0,0,0,0,0,0,1,8388624,0x00000000,"npc_light_of_dawn_acherus_ghoul",12340);

DELETE FROM `creature_text` WHERE `entry` = 29175;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29175, 24, 0, "You cannot win, Darion!", 14, 0, 100, 0, 0, 14584, 29743, 0, "Highlord Tirion Fordring"),
(29175, 25, 0, "Bring them before the chapel!", 14, 0, 100, 0, 0, 14585, 29756, 0, "Highlord Tirion Fordring"),
(29175, 27, 0, "Have you learned nothing, boy? You have become all that your father fought against! Like that coward, Arthas, you allowed yourself to be consumed by the darkness, the hate... feeding upon the misery of those you tortured and killed!", 12, 0, 100, 0, 0, 14586, 29744, 0, "Highlord Tirion Fordring"),
(29175, 28, 0, "Your master knows what lies beneath the chapel. That is why he dares not show his face! He\'s sent you and your death knights to meet their doom, Darion.", 12, 0, 100, 0, 0, 14587, 29745, 0, "Highlord Tirion Fordring"),
(29175, 29, 0, "What you are feeling right now is the anguish of a thousand lost souls! Souls that you and your master brought here! The Light will tear you apart, Darion!", 12, 0, 100, 0, 0, 14588, 29746, 0, "Highlord Tirion Fordring"),
(29175, 46, 0, "You\'re a damned monster, Arthas!", 12, 0, 100, 0, 0, 14589, 29783, 0, "Highlord Tirion Fordring"),
(29175, 53, 0, "ARTHAS!!!!", 14, 0, 100, 0, 0, 14591, 29803, 0, "Highlord Tirion Fordring"),
(29175, 55, 0, "Your end.", 14, 0, 100, 0, 0, 14592, 29861, 0, "Highlord Tirion Fordring"),
(29175, 59, 0, "Rise, Darion, and listen...", 12, 0, 100, 0, 0, 14593, 29835, 0, "Highlord Tirion Fordring"),
(29175, 60, 0, "We have all been witness to a terrible tragedy. The blood of good men has been shed upon this soil! Honorable knights, slain defending their lives -- our lives!", 12, 0, 100, 0, 0, 14594, 29843, 0, "Highlord Tirion Fordring"),
(29175, 61, 0, "And while such things can never be forgotten, we must remain vigilant in our cause!", 12, 0, 100, 0, 0, 14595, 29845, 0, "Highlord Tirion Fordring"),
(29175, 62, 0, "The Lich King must answer for what he has done, and must not be allowed to cause further destruction in our world.", 12, 0, 100, 0, 0, 14596, 29846, 0, "Highlord Tirion Fordring"),
(29175, 63, 0, "I make a promise to you now, brothers and sisters: the Lich King will be defeated! On this day, I call for a union.", 12, 0, 100, 0, 0, 14597, 29847, 0, "Highlord Tirion Fordring"),
(29175, 64, 0, "The Argent Dawn and the Order of the Silver Hand will come together as one! We will succeed where so many before us have failed!", 12, 0, 100, 0, 0, 14598, 29848, 0, "Highlord Tirion Fordring"),
(29175, 65, 0, "We will take the fight to Arthas, and we will tear down the walls of Icecrown!", 12, 0, 100, 0, 0, 14599, 29849, 0, "Highlord Tirion Fordring"),
(29175, 66, 0, "The Argent Crusade comes for you, Arthas!", 14, 0, 100, 0, 0, 14600, 29850, 0, "Highlord Tirion Fordring"),
(29175, 79, 0, "%s gasps for air.", 16, 0, 100, 0, 0, 0, 37502, 0, "Highlord Tirion Fordring"),
(29175, 83, 0, "%s charges towards the Lich King, Ashbringer in hand and strikes the Lich King.", 16, 0, 100, 0, 0, 0, 0, 0, "Highlord Tirion Fordring");

DELETE FROM `creature_text` WHERE `entry` = 29182;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29182, 200, 0, "%s falls unconscious.", 41, 0, 100, 0, 0, 0, 0, 0, "Hero falls");

DELETE FROM `creature_text` WHERE `entry` = 29181;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29181, 200, 0, "%s falls unconscious.", 41, 0, 100, 0, 0, 0, 0, 0, "Hero falls");

DELETE FROM `creature_text` WHERE `entry` = 29177;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29177, 200, 0, "%s falls unconscious.", 41, 0, 100, 0, 0, 0, 0, 0, "Hero falls");

DELETE FROM `creature_text` WHERE `entry` = 29179;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29179, 200, 0, "%s falls unconscious.", 41, 0, 100, 0, 0, 0, 0, 0, "Hero falls");

DELETE FROM `creature_text` WHERE `entry` = 29180;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29180, 200, 0, "%s falls unconscious.", 41, 0, 100, 0, 0, 0, 0, 0, "Hero falls");

DELETE FROM `creature_text` WHERE `entry` = 29176;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29176, 6, 0, "Scourge armies approach!", 14, 0, 100, 0, 0, 0, 29724, 0, "Korfax, Champion of the Light"),
(29176, 200, 0, "%s falls unconscious.", 41, 0, 100, 0, 0, 0, 0, 0, "Hero falls");

DELETE FROM `creature_text` WHERE `entry` = 29178;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29178, 7, 0, "Stand fast, brothers and sisters! The Light will prevail!", 14, 0, 100, 0, 0, 14487, 29723, 0, "Lord Maxwell Tyrosus"),
(29178, 49, 0, "ATTACK!!!", 14, 0, 100, 0, 0, 14488, 61812, 0, "Lord Maxwell Tyrosus"),
(29178, 200, 0, "%s falls unconscious.", 41, 0, 100, 0, 0, 0, 0, 0, "Hero falls");

DELETE FROM `creature_text` WHERE `entry` = 29204;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29204, 71, 0, "%s flees.", 16, 0, 100, 0, 0, 0, 29758, 0, "Orbaz");

DELETE FROM `creature_text` WHERE `entry` = 29183;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29183, 42, 0, "Touching...", 14, 0, 100, 0, 0, 14803, 29779, 0, "The Lich King"),
(29183, 44, 0, "He is mine now...", 12, 0, 100, 0, 0, 14805, 29780, 0, "The Lich King"),
(29183, 45, 0, "Pathetic...", 12, 0, 100, 0, 0, 14804, 29782, 0, "The Lich King"),
(29183, 47, 0, "You were right, Fordring. I did send them in to die. Their lives are meaningless, but yours...", 12, 0, 100, 0, 0, 14806, 29784, 0, "The Lich King"),
(29183, 48, 0, "How simple it was to draw the great Tirion Fordring out of hiding. You\'ve left yourself exposed, paladin. Nothing will save you.", 12, 0, 100, 0, 0, 14807, 29785, 0, "The Lich King"),
(29183, 50, 0, "APOCALYPSE!", 14, 0, 100, 0, 0, 14808, 38049, 0, "The Lich King"),
(29183, 54, 0, "What is this?", 14, 0, 100, 0, 0, 14809, 32584, 0, "The Lich King"),
(29183, 56, 0, "Impossible...", 14, 0, 100, 0, 0, 14810, 38080, 0, "The Lich King"),
(29183, 57, 0, "This... is not over!", 14, 0, 100, 0, 0, 14811, 29826, 0, "The Lich King"),
(29183, 58, 0, "When next we meet, it won\'t be on holy ground, paladin.", 14, 0, 100, 0, 0, 14812, 29827, 0, "The Lich King"),
(29183, 78, 0, "%s casts a spell on Tirion.", 16, 0, 100, 0, 0, 0, 0, 0, "The Lich King"),
(29183, 80, 0, "%s casts a powerful spell, killing the Defenders and knocking back the others.", 16, 0, 100, 0, 0, 0, 0, 0, "The Lich King"),
(29183, 84, 0, "%s disappears. Tirion walks over to where Darion lay", 16, 0, 100, 0, 0, 0, 0, 0, "The Lich King");

DELETE FROM `creature_text` WHERE `entry` = 29173;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29173, 0, 0, "Soldiers of the Scourge, stand ready! Prepare to unleash your fury upon the Argent Dawn!", 14, 0, 100, 0, 0, 14677, 29694, 0, "Highlord Darion Mograine"),
(29173, 1, 0, "The sky weeps at the glorious devastation of these lands! Soon, Azeroth\'s futile tears will rain down upon us!", 14, 0, 100, 0, 0, 14678, 29696, 0, "Highlord Darion Mograine"),
(29173, 2, 0, "Death knights of Acherus, the death march begins!", 14, 0, 100, 0, 0, 14681, 29697, 0, "Highlord Darion Mograine"),
(29173, 3, 0, "Soldiers of the Scourge, death knights of Acherus, minions of the darkness: hear the call of the Highlord!", 14, 0, 100, 0, 0, 14679, 29699, 0, "Highlord Darion Mograine"),
(29173, 4, 0, "RISE!", 14, 0, 100, 0, 0, 14680, 31198, 0, "Highlord Darion Mograine"),
(29173, 5, 0, "The skies turn red with the blood of the fallen! The Lich King watches over us, minions! Leave only ashes and misery in your destructive wake!", 14, 0, 100, 0, 0, 14682, 29722, 0, "Highlord Darion Mograine"),
(29173, 8, 0, "Kneel before the Highlord!", 12, 0, 100, 0, 0, 14683, 29727, 0, "Highlord Darion Mograine"),
(29173, 8, 1, "You stand no chance!", 12, 0, 100, 0, 0, 14684, 29728, 0, "Highlord Darion Mograine"),
(29173, 8, 2, "The Scourge will destroy this place!", 12, 0, 100, 0, 0, 14685, 29729, 0, "Highlord Darion Mograine"),
(29173, 8, 3, "Your life is forfeit.", 12, 0, 100, 0, 0, 14686, 62815, 0, "Highlord Darion Mograine"),
(29173, 8, 4, "Life is meaningless without suffering!", 12, 0, 100, 0, 0, 14687, 29731, 0, "Highlord Darion Mograine"),
(29173, 8, 5, "How much longer will your forces hold out?", 12, 0, 100, 0, 0, 14688, 29732, 0, "Highlord Darion Mograine"),
(29173, 8, 6, "The Argent Dawn is finished!", 12, 0, 100, 0, 0, 14689, 29733, 0, "Highlord Darion Mograine"),
(29173, 8, 7, "Spare no one!", 12, 0, 100, 0, 0, 14690, 29734, 0, "Highlord Darion Mograine"),
(29173, 8, 8, "What is this?! My... I cannot strike...", 12, 0, 100, 0, 0, 14691, 29735, 0, "Highlord Darion Mograine"),
(29173, 8, 9, "OBEY ME, BLADE!", 14, 0, 100, 0, 0, 14692, 29736, 0, "Highlord Darion Mograine"),
(29173, 8, 10, "You will do as I command! I am in control here!", 12, 0, 100, 0, 0, 14693, 29737, 0, "Highlord Darion Mograine"),
(29173, 8, 11, "I... I cannot... The blade fights me...", 12, 0, 100, 0, 0, 14694, 29738, 0, "Highlord Darion Mograine"),
(29173, 8, 12, "What is happening to me?", 12, 0, 100, 0, 0, 14695, 29739, 0, "Highlord Darion Mograine"),
(29173, 8, 13, "Power... wanes...", 12, 0, 100, 0, 0, 14696, 29740, 0, "Highlord Darion Mograine"),
(29173, 8, 14, "Ashbringer defies me...", 12, 0, 100, 0, 0, 14697, 29741, 0, "Highlord Darion Mograine"),
(29173, 8, 15, "Minions, come to my aid!", 12, 0, 100, 0, 0, 14698, 29742, 0, "Highlord Darion Mograine"),
(29173, 26, 0, "Stand down, death knights. We have lost. The Light... this place... no hope...", 12, 0, 100, 0, 0, 14699, 29760, 0, "Highlord Darion Mograine"),
(29173, 30, 0, "Save your breath, old man. It might be the last you ever draw.", 12, 0, 100, 0, 0, 14700, 29761, 0, "Highlord Darion Mograine"),
(29173, 32, 0, "Father!", 12, 0, 100, 0, 0, 14701, 29767, 0, "Highlord Darion Mograine"),
(29173, 33, 0, "Argh... what... is...", 12, 0, 100, 0, 0, 14702, 29768, 0, "Highlord Darion Mograine"),
(29173, 43, 0, "You... betrayed me. You betrayed us all, monster! Face the might of Mograine!", 14, 0, 100, 0, 0, 14707, 29781, 0, "Highlord Darion Mograine"),
(29173, 51, 0, "That day is not today...", 12, 0, 100, 0, 0, 14708, 29824, 0, "Highlord Darion Mograine"),
(29173, 52, 0, "Tirion!", 14, 0, 100, 0, 0, 14709, 29801, 0, "Highlord Darion Mograine"),
(29173, 67, 0, "So too do the Knights of the Ebon Blade. Although our kind has no place in your world, we will fight to bring an end to the Lich King. This I vow!", 12, 0, 100, 0, 0, 14710, 29851, 0, "Highlord Darion Mograine"),
(29173, 68, 0, "Thousands of Scourge rise up at the Highlord\'s command.", 16, 0, 100, 0, 0, 0, 0, 0, ""),
(29173, 69, 0, "The army marches towards Light\'s Hope Chapel.", 16, 0, 100, 0, 0, 0, 0, 0, ""),
(29173, 70, 0, "After over a hundred Defenders of the Light fall, Highlord Tirion Fordring arrives.", 16, 0, 100, 0, 0, 0, 0, 0, ""),
(29173, 72, 0, "%s kneels in defeat before Tirion Fordring.", 41, 0, 100, 0, 0, 0, 29759, 0, "Highlord Darion Mograine"),
(29173, 77, 0, "%s becomes himself again...and is now angry.", 16, 0, 100, 0, 0, 0, 0, 0, "Highlord Darion Mograine"),
(29173, 81, 0, "%s throws the Corrupted Ashbringer to Tirion, who catches it. Tirion becomes awash with Light, and the Ashbringer is cleansed.", 16, 0, 100, 0, 0, 0, 0, 0, "Highlord Darion Mograine"),
(29173, 82, 0, "%s collapses.", 16, 0, 100, 0, 0, 0, 29802, 0, "Highlord Darion Mograine"),
(29173, 85, 0, "Light washes over the chapel ? the Light of Dawn is uncovered.", 16, 0, 100, 0, 0, 0, 0, 0, "");

DELETE FROM `creature_text` WHERE `entry` = 29227;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29227, 31, 0, "My son! My dear, beautiful boy!", 12, 0, 100, 0, 0, 14493, 29762, 0, "Highlord Alexandros Mograine"),
(29227, 36, 0, "Nothing could have kept me away from here, Darion. Not from my home and family.", 12, 0, 100, 0, 0, 14494, 29773, 0, "Highlord Alexandros Mograine"),
(29227, 38, 0, "Darion Mograine, you are barely of age to hold a sword, let alone battle the undead hordes of Lordaeron! I could not bear losing you. Even the thought...", 12, 0, 100, 0, 0, 14495, 29775, 0, "Highlord Alexandros Mograine"),
(29227, 40, 0, "My son, there will come a day when you will command the Ashbringer and, with it, mete out justice across this land. I have no doubt that when that day finally comes, you will bring pride to our people and that Lordaeron will be a better place because of you. But, my son, that day is not today.", 12, 0, 100, 0, 0, 14496, 29777, 0, "Highlord Alexandros Mograine"),
(29227, 41, 0, "Do not forget...", 12, 0, 100, 0, 0, 14497, 29778, 0, "Highlord Alexandros Mograine"),
(29227, 73, 0, "%s arrives.", 16, 0, 100, 0, 0, 0, 0, 0, "Highlord Alexandros Mograine"),
(29227, 76, 0, "%s disappears, and the Lich King appears.", 16, 0, 100, 0, 0, 0, 0, 0, "Alexandros");

DELETE FROM `creature_text` WHERE `entry` = 29228;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(29228, 34, 0, "Father, you have returned!", 12, 0, 100, 0, 0, 14703, 29769, 0, "Darion Mograine"),
(29228, 35, 0, "You have been gone a long time, Father. I thought...", 12, 0, 100, 0, 0, 14704, 29770, 0, "Darion Mograine"),
(29228, 37, 0, "Father, I wish to join you in the war against the undead. I want to fight! I can sit idle no longer!", 12, 0, 100, 0, 0, 14705, 29774, 0, "Darion Mograine"),
(29228, 39, 0, "If I die, Father, I would rather it be on my feet, standing in defiance against the undead legions! If I die, let me die with you!", 12, 0, 100, 0, 0, 14706, 29776, 0, "Darion Mograine"),
(29228, 74, 0, "%s becomes a shade of his past, and walks up to his father.", 16, 0, 100, 0, 0, 0, 0, 0, "Highlord Darion Mograine"),
(29228, 75, 0, "%s hugs his father.", 16, 0, 100, 0, 0, 0, 29771, 0, "Darion Mograine");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 29227;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(29227, 1, 13262, 0, 0, 18019);

DELETE FROM `gossip_menu` WHERE `entry` IN (9795);
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(9795, 13482),
(9795, 13485);

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (9795);
INSERT INTO `gossip_menu_option` (`menu_id`,`id`,`option_icon`,`option_text`,`OptionBroadcastTextID`,`option_id`,`npc_option_npcflag`,`action_menu_id`,`action_poi_id`,`box_coded`,`box_money`,`box_text`,`BoxBroadcastTextID`) VALUES
(9795, 1, 0, "I am ready, Highlord. Let the siege of Light\'s Hope begin!", 29691, 1, 1, 0, 0, 0, 0, "", 0);

DELETE FROM `npc_text` WHERE `ID` IN (13482,13485);
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`BroadcastTextID0`,`lang0`,`Probability0`,`em0_0`,`em0_1`,`em0_2`,`em0_3`,`em0_4`,`em0_5`,`text1_0`,`text1_1`,`BroadcastTextID1`,`lang1`,`Probability1`,`em1_0`,`em1_1`,`em1_2`,`em1_3`,`em1_4`,`em1_5`,`text2_0`,`text2_1`,`BroadcastTextID2`,`lang2`,`Probability2`,`em2_0`,`em2_1`,`em2_2`,`em2_3`,`em2_4`,`em2_5`,`text3_0`,`text3_1`,`BroadcastTextID3`,`lang3`,`Probability3`,`em3_0`,`em3_1`,`em3_2`,`em3_3`,`em3_4`,`em3_5`,`text4_0`,`text4_1`,`BroadcastTextID4`,`lang4`,`Probability4`,`em4_0`,`em4_1`,`em4_2`,`em4_3`,`em4_4`,`em4_5`,`text5_0`,`text5_1`,`BroadcastTextID5`,`lang5`,`Probability5`,`em5_0`,`em5_1`,`em5_2`,`em5_3`,`em5_4`,`em5_5`,`text6_0`,`text6_1`,`BroadcastTextID6`,`lang6`,`Probability6`,`em6_0`,`em6_1`,`em6_2`,`em6_3`,`em6_4`,`em6_5`,`text7_0`,`text7_1`,`BroadcastTextID7`,`lang7`,`Probability7`,`em7_0`,`em7_1`,`em7_2`,`em7_3`,`em7_4`,`em7_5`,`VerifiedBuild`) VALUES
(13482,"Here is where I sacrificed everything to free my father. Now I come to destroy it...","",29690,0,1,0,1,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,11403),
(13485,"Here is where I sacrificied everything to free my father. Now I come to destroy it...","",29703,0,1,0,1,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,11723);

DELETE FROM `creature_template_mount` WHERE `entry` IN (29200,29204,29199,29175);

DELETE FROM `creature` WHERE `id` IN (29200,29204,29199,29175,29190);

DELETE FROM `creature_template_aura` WHERE `entry` IN (29190,29186,29199);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(29190, 53627),
(29186, 53624);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry`
IN (53644,53679,53683,53680,53677,53685,53210,53701,53705,53706,53778);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 53644, 1, 31, 3, 29206, 0, 0, '', ''),
(13, 1, 53644, 2, 31, 3, 29219, 0, 0, '', ''),
(13, 1, 53644, 3, 31, 3, 29190, 0, 0, '', ''),
(13, 1, 53644, 4, 31, 3, 29186, 0, 0, '', ''),
(13, 1, 53679, 0, 31, 3, 29183, 0, 0, '', ''),
(13, 1, 53683, 0, 31, 3, 29183, 0, 0, '', ''),
(13, 1, 53680, 0, 31, 3, 29173, 0, 0, '', ''),
(13, 3, 53677, 0, 31, 3, 29227, 0, 0, '', ''),
(13, 3, 53685, 0, 31, 3, 29175, 0, 0, '', ''),
(13, 1, 53210, 1, 31, 3, 29176, 0, 0, '', ''),
(13, 1, 53210, 2, 31, 3, 29178, 0, 0, '', ''),
(13, 1, 53210, 3, 31, 3, 29179, 0, 0, '', ''),
(13, 1, 53210, 4, 31, 3, 29180, 0, 0, '', ''),
(13, 1, 53210, 5, 31, 3, 29177, 0, 0, '', ''),
(13, 1, 53210, 6, 31, 3, 29181, 0, 0, '', ''),
(13, 1, 53210, 7, 31, 3, 29174, 0, 0, '', ''),
(13, 1, 53210, 8, 31, 3, 29182, 0, 0, '', ''),
(13, 1, 53701, 0, 31, 3, 29175, 0, 0, '', ''),
(13, 3, 53705, 0, 31, 3, 29183, 0, 0, '', ''),
(13, 3, 53706, 0, 31, 3, 29183, 0, 0, '', ''),
(13, 1, 53778, 0, 31, 3, 29173, 0, 0, '', '');

DELETE FROM `spell_script_names` WHERE `spell_id`IN (53680,53210,53701);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(53680, "spell_light_of_dawn_rebuke"),
(53210, "spell_light_of_dawn_apocalypse"),
(53701, "spell_light_of_dawn_ashbringer");

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 29204;
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(29204, 1, 1, 2251.84, -5256.99, 75.8106),
(29204, 1, 2, 2243.68, -5253.5, 74.8755),
(29204, 1, 3, 2236.85, -5251.98, 74.7926),
(29204, 1, 4, 2230.01, -5250.47, 75.4036),
(29204, 1, 5, 2219.87, -5247.79, 77.4674),
(29204, 1, 6, 2213.58, -5243.87, 79.491),
(29204, 1, 7, 2205.4, -5237.29, 80.6577),
(29204, 1, 8, 2199.66, -5232.52, 80.25),
(29204, 1, 9, 2192.48, -5227.14, 81.1951),
(29204, 1, 10, 2186.18, -5223.13, 82.3027),
(29204, 1, 11, 2177.63, -5218.33, 81.7827),
(29204, 1, 12, 2168.48, -5212.06, 80.4507),
(29204, 1, 13, 2161.39, -5208.76, 80.9989),
(29204, 1, 14, 2150.55, -5206.66, 81.4081),
(29204, 1, 15, 2140.07, -5206.96, 81.186),
(29204, 1, 16, 2131.21, -5207.46, 81.4858),
(29204, 1, 17, 2124.23, -5207.85, 82.0032),
(29204, 1, 18, 2109.42, -5199.94, 81.3928),
(29204, 1, 19, 2104.88, -5193.01, 80.1315),
(29204, 1, 20, 2097.9, -5182.96, 79.8529);

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 29175;
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(29175, 1, 1, 2170.14, -5267.36, 94.6902),
(29175, 1, 2, 2175.27, -5268.93, 91.7124),
(29175, 1, 3, 2179.95, -5268.86, 90.3979),
(29175, 1, 4, 2185.74, -5267.54, 89.613),
(29175, 1, 5, 2192.07, -5265.94, 87.6993),
(29175, 1, 6, 2197.15, -5264.61, 85.8224),
(29175, 1, 7, 2203.15, -5263.16, 83.4555),
(29175, 1, 8, 2208.84, -5263.09, 81.5192),
(29175, 1, 9, 2214.51, -5265.16, 79.6411),
(29175, 1, 10, 2220.74, -5268.04, 77.7774),
(29175, 1, 11, 2226.53, -5271.08, 77.3135),
(29175, 1, 12, 2232.97, -5274.4, 77.7301),
(29175, 1, 13, 2238.86, -5277.73, 79.1942),
(29175, 1, 14, 2244.8, -5281.2, 81.5551),
(29175, 1, 15, 2250.82, -5284.55, 82.6353),
(29175, 1, 16, 2256.85, -5287.87, 82.0287),
(29175, 1, 17, 2260.71, -5289.81, 82.1618),
(29175, 1, 18, 2266.52, -5292.52, 82.1677),
(29175, 1, 19, 2271.76, -5295.08, 83.0601),
(29175, 1, 20, 2276.39, -5297.32, 84.2954),
(29175, 1, 21, 2281.25, -5299.57, 85.0932),
(29175, 2, 1, 2282.791, -5293.684, 84.11331),
(29175, 2, 2, 2282.825, -5284.295, 82.63342),
(29175, 3, 1, 2266.005, -5271.387, 81.67799),
(29175, 3, 2, 2271.004, -5280.692, 82.00697);

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 29183;
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(29183, 1, 1, 2280.688, -5262.276, 81.08263),
(29183, 1, 2, 2280.571, -5267.348, 81.56746);
