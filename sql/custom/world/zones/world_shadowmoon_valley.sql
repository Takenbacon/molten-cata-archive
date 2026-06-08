UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (17008, 21310, 21049, 21024, 21052, 21291, 21292, 21293, 21318);
DELETE FROM `creature` WHERE `id` IN (17008, 21310, 21049, 21024, 21027, 21052, 21291, 21292, 21293, 21318);
DELETE FROM `spell_area` WHERE `quest_start` = 10528;
DELETE FROM `spell_area` WHERE `quest_end` = 10528;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(60197, 3752, 10528, 0, 0, 0, 2, 1, 64, 0),
(60194, 3752, 0, 10528, 0, 0, 2, 1, 0, 11);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Shadowmoon Valley Invisible Trigger (Tiny)
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21310, 530, 3520, 3928, 1, 1, 0, 0, -3611.429932, 1842.130005, 47.255299, 4.17134, 300, 0, 0, 6986, 0, 0, 0, 0, 0),
(@GUID + 2, 21310, 530, 3520, 3752, 1, 1, 0, 0, -3795.850098, 2595.909912, 90.120598, 4.7822, 300, 0, 0, 6986, 0, 0, 0, 0, 0),
(@GUID + 3, 21310, 530, 3520, 3752, 1, 1, 0, 0, -3791.27002, 2519.060059, 81.125, 6.02139, 300, 0, 0, 6986, 0, 0, 0, 0, 0),
(@GUID + 4, 21310, 530, 3520, 3752, 1, 1, 0, 0, -3797.370117, 2603.22998, 92.709, 0.750492, 300, 0, 0, 6986, 0, 0, 0, 0, 0),
(@GUID + 5, 21310, 530, 3520, 3752, 1, 1, 0, 0, -3696.449951, 2682.179932, 113.567001, 0.925025, 300, 0, 0, 6986, 0, 0, 0, 0, 0),
(@GUID + 6, 21310, 530, 3520, 3752, 1, 1, 0, 0, -3802.939941, 2594.5, 92.709, 1.6057, 300, 0, 0, 6986, 0, 0, 0, 0, 0),
(@GUID + 7, 21310, 530, 3520, 3752, 1, 1, 0, 0, -3794.050049, 2588.719971, 92.709, 1.90546, 300, 0, 0, 6986, 0, 0, 0, 0, 0),
(@GUID + 8, 21310, 530, 3520, 3752, 1, 1, 0, 0, -3788.540039, 2597.47998, 92.709, 3.38201, 300, 0, 0, 6986, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21310;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21310, 0, 0, "A flaming vortex takes shape.", 16, 0, 100, 0, 0, 0, 19303, 0, "Shadowmoon Valley Invisible Trigger (Tiny)");

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21310);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21310, 0, 3, 0, 54, 0, 100, 0, 0, 0, 0, 0, 80, 2131000, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - On Spawn - Run Script");

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` BETWEEN -(@GUID + 8) AND -(@GUID + 1);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(-(@GUID + 6), 0, 0, 0, 1, 0, 100, 1, 0, 0, 0, 0, 11, 36558, 0, 0, 0, 0, 0, 19, 21292, 30, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - OOC no repeat - Cast Ar'tor's Prison"),
(-(@GUID + 7), 0, 0, 0, 1, 0, 100, 1, 0, 0, 0, 0, 11, 36558, 0, 0, 0, 0, 0, 19, 21292, 30, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - OOC no repeat - Cast Ar'tor's Prison"),
(-(@GUID + 8), 0, 0, 0, 1, 0, 100, 1, 0, 0, 0, 0, 11, 36558, 0, 0, 0, 0, 0, 19, 21292, 30, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - OOC no repeat - Cast Ar'tor's Prison"),
(-(@GUID + 4), 0, 0, 0, 1, 0, 100, 1, 0, 0, 0, 0, 11, 36558, 0, 0, 0, 0, 0, 19, 21292, 30, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - OOC no repeat - Cast Ar'tor's Prison");

DELETE FROM `smart_scripts` WHERE `source_type`=9 AND `entryorguid` IN (2131000);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(2131000, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Say Line 1"),
(2131000, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 3, 3, 0, 0, 0, 0, 19, 17008, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Set Data 3 3 on Gul'Dan"),
(2131000, 9, 3, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 17008, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Say Line 1 on Gul'Dan"),
(2131000, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, 21049, 0, 200, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Set Data 1 1 on Spirit of the Past"),
(2131000, 9, 5, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 45, 4, 4, 0, 0, 0, 0, 19, 17008, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Set Data 4 4 on Gul'Dan"),
(2131000, 9, 6, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 17008, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Set Data 1 1 on Gul'Dan"),
(2131000, 9, 7, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 19, 17008, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Say Line 2 on Gul'Dan"),
(2131000, 9, 8, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, 21052, 0, 200, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Set Data 1 1 on Camera Shaker - Altar of Damnation"),
(2131000, 9, 9, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 19, 17008, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Say Line 3 on Gul'Dan"),
(2131000, 9, 10, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 12, 21181, 2, 600000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Summon Cyrukh the Firelord <The Dirge of Karabor>"),
(2131000, 9, 11, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 19, 17008, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Say Line 4 on Gul'Dan"),
(2131000, 9, 12, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 21181, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Say Line 4 on Cyrukh the Firelord <The Dirge of Karabor>"),
(2131000, 9, 13, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 107, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Summon Group"),
(2131000, 9, 14, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 21685, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Say Line 1 on Oronok Torn-heart"),
(2131000, 9, 15, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 19, 17008, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Say Line 5 on Gul'Dan"),
(2131000, 9, 16, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 1, 5, 0, 0, 0, 0, 0, 19, 17008, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Say Line 6 on Gul'Dan"),
(2131000, 9, 17, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 2, 2, 0, 0, 0, 0, 19, 17008, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Set Data 2 2 on Gul'Dan"),
(2131000, 9, 18, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 1, 5, 0, 0, 0, 0, 0, 19, 21685, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Say Line 2 on Oronok Torn-heart"),
(2131000, 9, 19, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 21685, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Set Data 1 1 on Oronok Torn-heart"),
(2131000, 9, 20, 0, 0, 0, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Shadowmoon Valley Invisible Trigger (Tiny) - Script - Despawn");

DELETE FROM `creature_template_bytes` WHERE `entry` IN (21310);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(21310, 1, 4097);

DELETE FROM `creature_aura` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 8;
INSERT INTO `creature_aura` (`guid`, `aura`) VALUES
(@GUID + 4, 60194),
(@GUID + 6, 60194),
(@GUID + 7, 60194),
(@GUID + 8, 60194);

DELETE FROM `creature_bytes` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 8;
INSERT INTO `creature_bytes` (`guid`, `index`, `bytes`) VALUES
(@GUID + 4, 1, 4097),
(@GUID + 5, 1, 4097),
(@GUID + 6, 1, 4097),
(@GUID + 7, 1, 4097),
(@GUID + 8, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Gul\'dan
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 17008, 530, 3520, 3928, 1, 1, 0, 1, -3593.399902, 1858.130005, 48.444099, 4.95674, 120, 0, 0, 6986, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 17008;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(17008, 0, 0, "Be silent! The shattering is soon to come!", 12, 0, 100, 15, 0, 0, 18701, 0, "Gul'dan"),
(17008, 1, 0, "Bear witness to the undeniable power of our dark master!", 12, 0, 100, 0, 0, 0, 18702, 0, "Gul'dan"),
(17008, 2, 0, "With his gift, I shall raze this land and reform it!", 12, 0, 100, 0, 0, 0, 18703, 0, "Gul'dan"),
(17008, 3, 0, "Watch! See the ground shatter before us! Watch as the energy flows! It will feed our armies...", 12, 0, 100, 0, 0, 0, 18704, 0, "Gul'dan"),
(17008, 4, 0, "We will never be without power! I have secured our future! Bask in my glory!", 12, 0, 100, 0, 0, 0, 18705, 0, "Gul'dan"),
(17008, 5, 0, "It... is... done...", 12, 0, 100, 0, 0, 0, 18706, 0, "Gul'dan");

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (17008);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(17008, 0, 0, 0, 38, 0, 100, 0, 1, 1, 0, 0, 11, 35996, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Guldan - On Data Set 1 1 - Cast Guldan Channel"),
(17008, 0, 1, 0, 38, 0, 100, 0, 2, 2, 0, 0, 28, 35996, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Guldan - On Data Set 2 2 - Remove Aura Guldan Channel"),
(17008, 0, 2, 0, 38, 0, 100, 0, 3, 3, 0, 0, 66, 0, 0, 0, 0, 0, 0, 19, 21049, 100, 0, 0, 0, 0, 0, "Guldan - On Data Set 3 3 - Set Orientation"),
(17008, 0, 3, 0, 38, 0, 100, 0, 4, 4, 0, 0, 66, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 4.95674, "Guldan - On Data Set 3 3 - Set Orientation");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 17008;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(17008, 1, 23450, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Spirit of the Past
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3593, 1874.939941, 47.324001, 4.81711, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 2, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3593.699951, 1898.859985, 47.3237, 4.79965, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 3, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3593.219971, 1890.380005, 47.3237, 4.79965, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 4, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3596.139893, 1898.140015, 47.3237, 4.85202, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 5, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3591.580078, 1883.180054, 47.3237, 4.83456, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 6, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3594.399902, 1882.540039, 47.3237, 4.81711, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 7, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3596.070068, 1890.119995, 47.3237, 4.88692, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 8, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3601.830078, 1879.869995, 47.3237, 4.92183, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 9, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3603.919922, 1896.099976, 47.3237, 4.85202, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 10, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3606.409912, 1886.650024, 47.3237, 5.06145, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 11, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3604.76001, 1879.140015, 47.3237, 5.13127, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 12, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3606.429932, 1895.699951, 47.3237, 4.90438, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 13, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3603.649902, 1887.709961, 47.3237, 4.83456, 300, 0, 0, 3984, 2434, 0, 0, 0, 0),
(@GUID + 14, 21049, 530, 3520, 3928, 1, 1, 0, 0, -3600.100098, 1873.26001, 47.323799, 4.90438, 300, 0, 0, 3984, 2434, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21049;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21049, 0, 0, "You have damned us all... We are lost.", 12, 0, 100, 20, 0, 0, 18700, 0, "Spirit of the Past"),
(21049, 0, 1, "Stop! You must stop!", 12, 0, 100, 20, 0, 0, 18698, 0, "Spirit of the Past"),
(21049, 0, 2, "Do not do this, Gul\'dan! The elements will never forgive us!", 12, 0, 100, 20, 0, 0, 18697, 0, "Spirit of the Past"),
(21049, 0, 3, "Think of our younglings, Gul\'dan! You will destroy us all!", 12, 0, 100, 20, 0, 0, 18699, 0, "Spirit of the Past"),
(21049, 0, 4, "We will take from the land if it refuses to give!", 12, 0, 100, 15, 0, 0, 18696, 0, "Spirit of the Past"),
(21049, 0, 5, "Tear the land asunder, Gul\'dan! Sever the tie!", 12, 0, 100, 15, 0, 0, 18694, 0, "Spirit of the Past"),
(21049, 0, 6, "They have abandoned us! Do not forget!", 12, 0, 100, 15, 0, 0, 18695, 0, "Spirit of the Past");

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21049);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21049, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spirit of the Past - On spawn - set Phase 1"),
(21049, 0, 1, 0, 1, 1, 100, 0, 0, 180000, 90000, 180000, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spirit of the Past - OOC (Phase 1) - Say Line 0"),
(21049, 0, 2, 0, 38, 0, 100, 0, 1, 1, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spirit of the Past - On Data Set 1 1 - set Phase 2"),
(21049, 0, 3, 0, 1, 2, 100, 0, 300000, 300000, 300000, 300000, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spirit of the Past - OOC (Phase 2) - Set Phase 1");

DELETE FROM `creature_template_bytes` WHERE `entry` IN (21049);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(21049, 0, 8),
(21049, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Earthmender Torlok
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21024, 530, 3520, 3928, 1, 1, 0, 1, -3600.149902, 1904.569946, 47.365398, 4.93928, 300, 0, 0, 5409, 3080, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21024;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21024, 0, 0, "Stand back, $n. The spirits may lash out.", 12, 0, 100, 1, 0, 0, 18749, 0, "Earthmender Torlok"),
(21024, 1, 0, "We wish to help you, spirit. We seek your wisdom.", 12, 0, 100, 1, 0, 0, 18753, 0, "Earthmender Torlok"),
(21024, 2, 0, "You are right, spirit. It was my people that did this to you. Allow us to make it right.", 12, 0, 100, 1, 0, 0, 18757, 0, "Earthmender Torlok"),
(21024, 3, 0, "Please tell us this: Who or what is Cyrukh?", 12, 0, 100, 1, 0, 0, 18758, 0, "Earthmender Torlok"),
(21024, 4, 0, "The... The fire lord? An elemental lord was unearthed? Of course... Gul\'dan you were a damned fool!", 12, 0, 100, 6, 0, 0, 18760, 0, "Earthmender Torlok"),
(21024, 5, 0, "There must be a way.", 12, 0, 100, 0, 0, 0, 18762, 0, "Earthmender Torlok"),
(21024, 6, 0, "Do not doubt my comrades and I, spirit. Tell us how to conjure the fire lord. My allies will destroy him.", 12, 0, 100, 1, 0, 0, 18764, 0, "Earthmender Torlok"),
(21024, 7, 0, "We will find these words. We will summon your master and we will destroy him.", 12, 0, 100, 1, 0, 0, 18768, 0, "Earthmender Torlok"),
(21024, 8, 0, "%s nods.", 16, 0, 100, 273, 0, 0, 18756, 0, "Earthmender Torlok"),
(21024, 9, 0, "Now to recover the lost words!", 12, 0, 100, 5, 0, 0, 18778, 0, "Earthmender Torlok"),
(21024, 10, 0, "%s bows.", 16, 0, 100, 2, 0, 0, 18752, 0, "Earthmender Torlok"),
(21024, 11, 0, "I hear what you hear, brother. Look behind you...", 12, 0, 100, 1, 0, 0, 19336, 0, "Earthmender Torlok to Cyrukh the Firelord");

DELETE FROM `gossip_menu` WHERE `entry` IN (8238);
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(8238, 10250);

DELETE FROM `npc_text` WHERE `ID` IN (10250);
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`BroadcastTextID0`,`lang0`,`Probability0`,`em0_0`,`em0_1`,`em0_2`,`em0_3`,`em0_4`,`em0_5`,`text1_0`,`text1_1`,`BroadcastTextID1`,`lang1`,`Probability1`,`em1_0`,`em1_1`,`em1_2`,`em1_3`,`em1_4`,`em1_5`,`text2_0`,`text2_1`,`BroadcastTextID2`,`lang2`,`Probability2`,`em2_0`,`em2_1`,`em2_2`,`em2_3`,`em2_4`,`em2_5`,`text3_0`,`text3_1`,`BroadcastTextID3`,`lang3`,`Probability3`,`em3_0`,`em3_1`,`em3_2`,`em3_3`,`em3_4`,`em3_5`,`text4_0`,`text4_1`,`BroadcastTextID4`,`lang4`,`Probability4`,`em4_0`,`em4_1`,`em4_2`,`em4_3`,`em4_4`,`em4_5`,`text5_0`,`text5_1`,`BroadcastTextID5`,`lang5`,`Probability5`,`em5_0`,`em5_1`,`em5_2`,`em5_3`,`em5_4`,`em5_5`,`text6_0`,`text6_1`,`BroadcastTextID6`,`lang6`,`Probability6`,`em6_0`,`em6_1`,`em6_2`,`em6_3`,`em6_4`,`em6_5`,`text7_0`,`text7_1`,`BroadcastTextID7`,`lang7`,`Probability7`,`em7_0`,`em7_1`,`em7_2`,`em7_3`,`em7_4`,`em7_5`,`VerifiedBuild`) VALUES
(10250,"It is here that Gul\'dan severed the tie between orcs and the elemental spirits. His unquenchable thirst for power could not be satiated with the complete annihilation of the draenei. He had to also destroy Draenor, razing the land and siphoning all of its energies for use in his war.$B$BNow all that is left are remnants of his madness.$B$BLook to the altar, $r - the land is forever haunted...","",18736,0,1,0,1,0,1,0,25,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,12340);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21024);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21024, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - On Spawn - Set Phase 1"),
(21024, 0, 1, 0, 20, 1, 100, 0, 10481, 0, 0, 0, 80, 2120400, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - On Quest Reward - Enraged Spirits of Air - Run Script 1"),
(21024, 0, 2, 0, 38, 1, 100, 0, 1, 1, 0, 0, 80, 2102401, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - On Data Set 1 1 - Run Script 2");

DELETE FROM `smart_scripts` WHERE `source_type`=9 AND `entryorguid` IN (2120400,2102401);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(2120400, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Set Phase 2"),
(2102401, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Set Phase 2"),
(2120400, 9, 1, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say Line 1"),
(2102401, 9, 1, 0, 0, 0, 100, 0, 15000, 15000, 0, 0, 1, 6, 0, 0, 0, 0, 0, 19, 21685, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Say Line 6 (Oronok Torn-heart)"),
(2120400, 9, 2, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 107, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Summon Group"),
(2102401, 9, 2, 0, 0, 0, 100, 0, 20000, 20000, 0, 0, 1, 11, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Say Line 11"),
(2120400, 9, 3, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 66, 0, 0, 0, 0, 0, 0, 19, 21071, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Set Orientation"),
(2102401, 9, 3, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 107, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Summon Group 2"),
(2120400, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 10, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say Line 1"),
(2102401, 9, 4, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 7, 0, 0, 0, 0, 0, 19, 21685, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Say Line 7 (Oronok Torn-heart)"),
(2120400, 9, 5, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 21129, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say"),
(2102401, 9, 5, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 19, 21739, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Say Line 1 (Redeemed Spirit of Earth)"),
(2120400, 9, 6, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 21130, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say"),
(2102401, 9, 6, 0, 0, 0, 100, 0, 9000, 9000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 21740, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Say Line 0 (Redeemed Spirit of Fire)"),
(2120400, 9, 7, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say Line 1"),
(2102401, 9, 7, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Say Line 8"),
(2120400, 9, 8, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 21131, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say"),
(2102401, 9, 8, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 21739, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Say Line 0 (Redeemed Spirit of Earth)"),
(2120400, 9, 9, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 21132, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say"),
(2102401, 9, 9, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 19, 21685, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Say Line 1 (Oronok Torn-heart)"),
(2120400, 9, 10, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say Line 1"),
(2102401, 9, 10, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 19, 21685, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Say Line 2 (Oronok Torn-heart)"),
(2120400, 9, 11, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say Line 1"),
(2102401, 9, 11, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 1, 3, 0, 0, 0, 0, 0, 19, 21685, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Say Line 3 (Oronok Torn-heart)"),
(2120400, 9, 12, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 19, 21129, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say"),
(2102401, 9, 12, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 45, 6, 6, 0, 0, 0, 0, 19, 21685, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Set Data 6 6 Oronok Torn-heart"),
(2120400, 9, 13, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say Line 1"),
(2102401, 9, 13, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 3, 3, 0, 0, 0, 0, 19, 21686, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Set Data 3 3 Borak, Son of Oronok"),
(2120400, 9, 14, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 19, 21130, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say"),
(2102401, 9, 14, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 3, 3, 0, 0, 0, 0, 19, 21687, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Set Data 3 3 Gromtor, Son of Oronok"),
(2120400, 9, 15, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say Line 1"),
(2102401, 9, 15, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 41, 0, 0, 0, 0, 0, 0, 19, 21685, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Despawn "),
(2120400, 9, 16, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 19, 21131, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say"),
(2102401, 9, 16, 0, 0, 0, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 19, 21686, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Despawn"),
(2120400, 9, 17, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say Line 1"),
(2102401, 9, 17, 0, 0, 0, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 19, 21687, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Despawn"),
(2120400, 9, 18, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 19, 21132, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say"),
(2102401, 9, 18, 0, 0, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script 2 - Set Phase 1"),
(2120400, 9, 19, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 19, 21129, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say"),
(2120400, 9, 20, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 19, 21130, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say"),
(2120400, 9, 21, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say Line 1"),
(2120400, 9, 22, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 3, 0, 0, 0, 0, 0, 19, 21129, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say"),
(2120400, 9, 23, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say Line 1"),
(2120400, 9, 24, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 9, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Say Line 1"),
(2120400, 9, 25, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 66, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 4.93928, "Earthmender Torlok <The Earthen Ring> - Script - Say Line 1"),
(2120400, 9, 26, 0, 0, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthmender Torlok <The Earthen Ring> - Script - Set Phase 1");

DELETE FROM `creature_template_bytes` WHERE `entry` IN (21024);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(21024, 1, 4097);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21024;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21024, 1, 12329, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Earthmender Wilda
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21027, 530, 3520, 3749, 1, 1, 0, 0, -2705.659912, 1301.040039, 32.569302, 5.83769, 1560, 0, 0, 11178, 6310, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21027;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21027, 0, 0, "I sense the tortured spirits, $n. They are this way. Come quickly!", 12, 0, 100, 0, 0, 0, 18668, 0, "wilda SAY_WIL_START"),
(21027, 1, 0, "Watch out!", 12, 0, 100, 0, 0, 0, 32401, 0, "wilda SAY_WIL_AGGRO1"),
(21027, 1, 1, "Naga attackers! Defend yourself!", 12, 0, 100, 0, 0, 0, 18688, 0, "wilda SAY_WIL_AGGRO2"),
(21027, 2, 0, "Grant me protection, $n. I must break through their foul magic!", 12, 0, 100, 0, 0, 0, 18669, 0, "wilda SAY_WIL_PROGRESS1"),
(21027, 3, 0, "The naga of Coilskar are exceptionally cruel to their prisoners. It is a miracle that I survived inside that watery prison for as long as I did. Earthmother be praised.", 12, 0, 100, 0, 0, 0, 18685, 0, "wilda SAY_WIL_PROGRESS2"),
(21027, 3, 1, "Lady Vashj must answer for these atrocities. She must be brought to justice!", 12, 0, 100, 0, 0, 0, 18684, 0, "wilda SAY_WIL_PROGRESS4"),
(21027, 3, 2, "The tumultuous nature of the great waterways of Azeroth and Draenor are a direct result of tormented water spirits.", 12, 0, 100, 0, 0, 0, 18675, 0, "wilda SAY_WIL_PROGRESS5"),
(21027, 4, 0, "Now we must find the exit.", 12, 0, 100, 0, 0, 0, 18670, 0, "wilda SAY_WIL_FIND_EXIT"),
(21027, 5, 0, "It shouldn\'t be much further, $n. The exit is just up ahead.", 12, 0, 100, 0, 0, 0, 18671, 0, "wilda SAY_WIL_JUST_AHEAD"),
(21027, 6, 0, "Thank you, $n. Please return to my brethren at the Altar of Damnation, near the Hand of Gul\'dan, and tell them that Wilda is safe. May the Earthmother watch over you...", 12, 0, 100, 0, 0, 0, 18672, 0, "wilda SAY_WIL_END");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Camera Shaker - Altar of Damnation
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21052, 530, 3520, 3928, 1, 1, 0, 0, -3599.27002, 1886.390015, 47.3237, 2.23402, 300, 5, 0, 6986, 0, 1, 0, 0, 0),
(@GUID + 2, 21052, 530, 3520, 3928, 1, 1, 0, 0, -3600.080078, 1897.719971, 58.393299, 6.07375, 300, 5, 0, 6986, 0, 1, 0, 0, 0),
(@GUID + 3, 21052, 530, 3520, 3747, 1, 1, 0, 0, -3604.459961, 1818.839966, 38.7117, 3.7001, 300, 5, 0, 6986, 0, 1, 0, 0, 0),
(@GUID + 4, 21052, 530, 3520, 3747, 1, 1, 0, 0, -3630.72998, 1816.949951, 39.125, 3.9968, 300, 5, 0, 6986, 0, 1, 0, 0, 0),
(@GUID + 5, 21052, 530, 3520, 3747, 1, 1, 0, 0, -3600.899902, 1783.410034, 48.599602, 2.94854, 300, 5, 0, 6986, 0, 1, 0, 0, 0),
(@GUID + 6, 21052, 530, 3520, 3747, 1, 1, 0, 0, -3588.689941, 1796.150024, 45.768101, 4.05594, 300, 5, 0, 6986, 0, 1, 0, 0, 0),
(@GUID + 7, 21052, 530, 3520, 3747, 1, 1, 0, 0, -3646.389893, 1801.329956, 39.705898, 0.069813, 300, 5, 0, 6986, 0, 1, 0, 0, 0),
(@GUID + 8, 21052, 530, 3520, 3747, 1, 1, 0, 0, -3591.51001, 1769.77002, 59.998001, 3.66645, 300, 5, 0, 6986, 0, 1, 0, 0, 0),
(@GUID + 9, 21052, 530, 3520, 3747, 1, 1, 0, 0, -3609.810059, 1778.619995, 54.120701, 2.5152, 300, 5, 0, 6986, 0, 1, 0, 0, 0),
(@GUID + 10, 21052, 530, 3520, 3747, 1, 1, 0, 0, -3561.669922, 1796.849976, 39.732601, 5.63741, 300, 5, 0, 6986, 0, 1, 0, 0, 0),
(@GUID + 11, 21052, 530, 3520, 3747, 1, 1, 0, 0, -3564.51001, 1807.390015, 39.858002, 1.36136, 300, 5, 0, 6986, 0, 1, 0, 0, 0),
(@GUID + 12, 21052, 530, 3520, 3520, 1, 1, 0, 0, -2684.550049, 1508.040039, 18.9785, 0.488692, 300, 5, 0, 6986, 0, 1, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21052);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21052, 0, 0, 0, 1, 2, 100, 0, 0, 0, 500, 1000, 11, 35997, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Camera Shaker - Altar of Damnation - OOC (Phase 2) - Cast Fel Flames"),
(21052, 0, 1, 0, 1, 2, 100, 0, 30000, 30000, 30000, 30000, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Camera Shaker - Altar of Damnation - OOC (Phase 2) - Set Phase 1"),
(21052, 0, 2, 0, 1, 2, 100, 0, 0, 1000, 1000, 3000, 11, 35757, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Camera Shaker - Altar of Damnation - OOC (Phase 2) - Cast Ultris Destroyed"),
(21052, 0, 3, 0, 38, 0, 100, 0, 1, 1, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Camera Shaker - Altar of Damnation -On Data Set 1 1 - Set Phase 2");

DELETE FROM `creature_template_bytes` WHERE `entry` IN (21052);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(21052, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Grom\'tor, Son of Oronok
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21291, 530, 3520, 3750, 1, 1, 0, 1, -2815.419922, 1771.030029, 59.1017, 4.96708, 300, 0, 0, 6986, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21291;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21291, 0, 0, "I\'m through asking nicely, fish-man.", 12, 0, 100, 25, 0, 0, 18954, 0, "Grom'tor, Son of Oronok"),
(21291, 1, 0, "Where is the Cipher of Damnation? I know a third of it is in this village.", 12, 0, 100, 6, 0, 0, 18955, 0, "Grom'tor, Son of Oronok"),
(21291, 2, 0, "No... Of course not. What was I thinking? Why would you have a third of the Cipher of Damnation?", 12, 0, 100, 274, 0, 0, 18958, 0, "Grom'tor, Son of Oronok"),
(21291, 3, 0, "I feel so stupid. Maybe I should unchain you and set you free?", 12, 0, 100, 11, 0, 0, 18959, 0, "Grom'tor, Son of Oronok"),
(21291, 4, 0, "DO I HONESTLY LOOK THAT STUPID TO YOU, NAGA? NOW YOU FEEL PAIN!", 12, 0, 100, 5, 0, 0, 18960, 0, "Grom'tor, Son of Oronok"),
(21291, 5, 0, "%s spits on the Coilskar naga.", 16, 0, 100, 5, 0, 0, 18962, 0, "Grom'tor, Son of Oronok"),
(21291, 6, 0, "GET UP YOU ROTTEN PIECE OF TRASH! GET UP BEFORE I END YOU!", 12, 0, 100, 5, 0, 0, 18963, 0, "Grom'tor, Son of Oronok"),
(21291, 7, 0, "I\'m listening...", 12, 0, 100, 273, 0, 0, 18966, 0, "Grom'tor, Son of Oronok");

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21291);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21291, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 53, 0, 21291, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Respawn - Start Waypoint (No Repeat)"),
(21291, 0, 1, 0, 1, 0, 100, 0, 10000, 30000, 240000, 240000, 80, 2129100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - Out of Combat - Run Script (No Repeat)");

DELETE FROM `smart_scripts` WHERE `source_type`=9 AND `entryorguid` IN (2129100);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(2129100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 54, 16000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Pause Waypoint"),
(2129100, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, -2814.73999, 1774.839966, 59.499401, 0, "Grom'tor, Son of Oronok - On Script - Move To Self"),
(2129100, 9, 2, 0, 0, 0, 100, 0, 1200, 1200, 0, 0, 66, 0, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Set Orientation Closest Creature 'Coilskar Commander'"),
(2129100, 9, 3, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 0"),
(2129100, 9, 4, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 1"),
(2129100, 9, 5, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 5, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Play Emote 5"),
(2129100, 9, 6, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 0"),
(2129100, 9, 7, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 65, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Resume Waypoint"),
(2129100, 9, 8, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 1"),
(2129100, 9, 9, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 2"),
(2129100, 9, 10, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 54, 26000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Pause Waypoint"),
(2129100, 9, 11, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 3"),
(2129100, 9, 12, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 2"),
(2129100, 9, 13, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 69, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, -2814.73999, 1774.839966, 59.499401, 0, "Grom'tor, Son of Oronok - On Script - Move To Self"),
(2129100, 9, 14, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 66, 0, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Set Orientation Closest Creature 'Coilskar Commander'"),
(2129100, 9, 15, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 4"),
(2129100, 9, 16, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 5, 25, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Play Emote 25"),
(2129100, 9, 17, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 11, 36538, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Cast 'Grom'tor Assault 01'"),
(2129100, 9, 18, 0, 0, 0, 100, 0, 1200, 1200, 0, 0, 11, 36540, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Cast 'Grom'tor Assault 03'"),
(2129100, 9, 19, 0, 0, 0, 100, 0, 1200, 1200, 0, 0, 11, 36538, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Cast 'Grom'tor Assault 01'"),
(2129100, 9, 20, 0, 0, 0, 100, 0, 1200, 1200, 0, 0, 11, 36538, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Cast 'Grom'tor Assault 01'"),
(2129100, 9, 21, 0, 0, 0, 100, 0, 1200, 1200, 0, 0, 11, 36540, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Cast 'Grom'tor Assault 03'"),
(2129100, 9, 22, 0, 0, 0, 100, 0, 1200, 1200, 0, 0, 11, 36539, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Cast 'Grom'tor Assault 02'"),
(2129100, 9, 23, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 5"),
(2129100, 9, 24, 0, 0, 0, 100, 0, 500, 500, 0, 0, 1, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 6"),
(2129100, 9, 25, 0, 0, 0, 100, 0, 2500, 2500, 0, 0, 65, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Resume Waypoint"),
(2129100, 9, 26, 0, 0, 0, 100, 0, 2500, 2500, 0, 0, 54, 16000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Pause Waypoint"),
(2129100, 9, 27, 0, 0, 0, 100, 0, 100, 100, 0, 0, 66, 0, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Set Orientation Closest Creature 'Coilskar Commander'"),
(2129100, 9, 28, 0, 0, 0, 100, 0, 500, 500, 0, 0, 1, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 7"),
(2129100, 9, 29, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 4"),
(2129100, 9, 30, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 1, 5, 0, 0, 0, 0, 0, 19, 21295, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Say Line 5"),
(2129100, 9, 31, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 65, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Grom'tor, Son of Oronok - On Script - Resume Waypoint");

DELETE FROM `waypoints` WHERE `entry` IN (21291);
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`) VALUES
(21291, 1, -2817.189941, 1777.810059, 60.3517),
(21291, 2, -2815.419922, 1771.030029, 59.1017);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (21291);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(21291, 1, 4097);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21291;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21291, 1, 30661, 30662, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Ar\'tor, Son of Oronok
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21292, 530, 3520, 3752, 1, 1, 0, 0, -3795.830078, 2595.22998, 94.1175, 4.79965, 120, 0, 0, 6986, 0, 0, 0, 0, 0);

DELETE FROM `gossip_menu` WHERE `entry` IN (8287);
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(8287, 10323);

DELETE FROM `npc_text` WHERE `ID` IN (10323);
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`BroadcastTextID0`,`lang0`,`Probability0`,`em0_0`,`em0_1`,`em0_2`,`em0_3`,`em0_4`,`em0_5`,`text1_0`,`text1_1`,`BroadcastTextID1`,`lang1`,`Probability1`,`em1_0`,`em1_1`,`em1_2`,`em1_3`,`em1_4`,`em1_5`,`text2_0`,`text2_1`,`BroadcastTextID2`,`lang2`,`Probability2`,`em2_0`,`em2_1`,`em2_2`,`em2_3`,`em2_4`,`em2_5`,`text3_0`,`text3_1`,`BroadcastTextID3`,`lang3`,`Probability3`,`em3_0`,`em3_1`,`em3_2`,`em3_3`,`em3_4`,`em3_5`,`text4_0`,`text4_1`,`BroadcastTextID4`,`lang4`,`Probability4`,`em4_0`,`em4_1`,`em4_2`,`em4_3`,`em4_4`,`em4_5`,`text5_0`,`text5_1`,`BroadcastTextID5`,`lang5`,`Probability5`,`em5_0`,`em5_1`,`em5_2`,`em5_3`,`em5_4`,`em5_5`,`text6_0`,`text6_1`,`BroadcastTextID6`,`lang6`,`Probability6`,`em6_0`,`em6_1`,`em6_2`,`em6_3`,`em6_4`,`em6_5`,`text7_0`,`text7_1`,`BroadcastTextID7`,`lang7`,`Probability7`,`em7_0`,`em7_1`,`em7_2`,`em7_3`,`em7_4`,`em7_5`,`VerifiedBuild`) VALUES
(10323,"Ar\'tor\'s lifeless body remains suspended in mid-air by demonic magic. They take from him, even in death...","",18971,0,1,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21292);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21292, 0, 0, 0, 20, 0, 100, 0, 10528, 0, 0, 0, 45, 0, 1, 0, 0, 0, 0, 19, 21318, 20, 0, 0, 0, 0, 0, "Ar'tor, Son of Oronok - -On quest Rewarded - Set Data");

DELETE FROM `creature_template_aura` WHERE `entry` IN (21292);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(21292, 37467);

DELETE FROM `creature_template_emote` WHERE `entry` IN (21292);
INSERT INTO `creature_template_emote` (`entry`, `emote`) VALUES
(21292, 383);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (21292);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(21292, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Borak, Son of Oronok
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21293, 530, 3520, 3520, 1, 1, 0, 0, -4044.389893, 1609.469971, 94.724098, 4.01426, 300, 0, 0, 6986, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21293;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21293, 0, 0, "Hide! Hide before they see you! Back up!", 15, 0, 100, 0, 0, 0, 19180, 0, "Borak"),
(21293, 1, 0, "The time to strike is at hand. Terminate Icarius.", 15, 0, 100, 0, 0, 0, 19181, 0, "Borak"),
(21293, 2, 0, "You have it. Do not lose it again!", 12, 0, 100, 5, 0, 0, 19183, 0, "Borak");

DELETE FROM `gossip_menu` WHERE `entry` IN (8301);
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(8301, 10356);

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (8301);
INSERT INTO `gossip_menu_option` (`menu_id`,`id`,`option_icon`,`option_text`,`OptionBroadcastTextID`,`option_id`,`npc_option_npcflag`,`action_menu_id`,`action_poi_id`,`box_coded`,`box_money`,`box_text`,`BoxBroadcastTextID`) VALUES
(8301, 0, 0, "Borak, I need another bundle of bloodthistle.", 19182, 1, 1, 0, 0, 0, 0, "", 0),
(8301, 1, 0, "I need another disguise, Borak. I lost the last one.", 19252, 1, 1, 0, 0, 0, 0, "", 0);

DELETE FROM `npc_text` WHERE `ID` IN (10356);
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`BroadcastTextID0`,`lang0`,`Probability0`,`em0_0`,`em0_1`,`em0_2`,`em0_3`,`em0_4`,`em0_5`,`text1_0`,`text1_1`,`BroadcastTextID1`,`lang1`,`Probability1`,`em1_0`,`em1_1`,`em1_2`,`em1_3`,`em1_4`,`em1_5`,`text2_0`,`text2_1`,`BroadcastTextID2`,`lang2`,`Probability2`,`em2_0`,`em2_1`,`em2_2`,`em2_3`,`em2_4`,`em2_5`,`text3_0`,`text3_1`,`BroadcastTextID3`,`lang3`,`Probability3`,`em3_0`,`em3_1`,`em3_2`,`em3_3`,`em3_4`,`em3_5`,`text4_0`,`text4_1`,`BroadcastTextID4`,`lang4`,`Probability4`,`em4_0`,`em4_1`,`em4_2`,`em4_3`,`em4_4`,`em4_5`,`text5_0`,`text5_1`,`BroadcastTextID5`,`lang5`,`Probability5`,`em5_0`,`em5_1`,`em5_2`,`em5_3`,`em5_4`,`em5_5`,`text6_0`,`text6_1`,`BroadcastTextID6`,`lang6`,`Probability6`,`em6_0`,`em6_1`,`em6_2`,`em6_3`,`em6_4`,`em6_5`,`text7_0`,`text7_1`,`BroadcastTextID7`,`lang7`,`Probability7`,`em7_0`,`em7_1`,`em7_2`,`em7_3`,`em7_4`,`em7_5`,`VerifiedBuild`) VALUES
(10356,"Tread lightly, $r. Beyond this bridge lies hell.","",19091,0,1,0,1,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21293);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21293, 0, 0, 0, 38, 0, 100, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 17, 50, 100, 0, 0, 0, 0, 0, "Borak, Son of Oronok - On Data Set 1 1 - Say Line 0 (No Repeat)"),
(21293, 0, 1, 0, 38, 0, 100, 0, 2, 2, 0, 0, 1, 1, 0, 0, 0, 0, 0, 17, 50, 100, 0, 0, 0, 0, 0, "Borak, Son of Oronok - On Data Set 2 2 - Say Line 1 (No Repeat)"),
(21293, 0, 2, 3, 62, 0, 100, 0, 8301, 0, 0, 0, 85, 37064, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Borak, Son of Oronok - On Gossip Option 0 Selected -Cast Create Bundle of Bloodthistle"),
(21293, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Borak, Son of Oronok - On Gossip Option 0 Selected - Close Gossip"),
(21293, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 17, 50, 100, 0, 0, 0, 0, 0, "Borak, Son of Oronok - On Gossip Option 0 Selected - Say Line 2"),
(21293, 0, 5, 3, 62, 0, 100, 0, 8301, 1, 0, 0, 85, 37100, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Borak, Son of Oronok - On Gossip Option 1 Selected -Cast Create Blood Elf Disguise");

DELETE FROM `creature_template_bytes` WHERE `entry` IN (21293);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(21293, 0, 8),
(21293, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Spirit of Ar\'tor
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21318, 530, 3520, 3752, 1, 1, 0, 0, -3800.379883, 2601.100098, 90.142998, 5.48163, 180, 0, 0, 6986, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21318;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21318, 0, 0, "I... I have died... I was in so much pain... engulfed in darkness... Can you see me, $r?", 12, 0, 100, 0, 0, 0, 18993, 0, "Spirit of Ar'tor ");

DELETE FROM `gossip_menu` WHERE `entry` IN (8288);
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(8288, 10327);

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (8288);
INSERT INTO `gossip_menu_option` (`menu_id`,`id`,`option_icon`,`option_text`,`OptionBroadcastTextID`,`option_id`,`npc_option_npcflag`,`action_menu_id`,`action_poi_id`,`box_coded`,`box_money`,`box_text`,`BoxBroadcastTextID`) VALUES
(8288, 0, 0, "I require the aid of another spirit hunter, Ar\'tor.", 19017, 1, 1, 0, 0, 0, 0, "", 0);

DELETE FROM `npc_text` WHERE `ID` IN (10327);
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`BroadcastTextID0`,`lang0`,`Probability0`,`em0_0`,`em0_1`,`em0_2`,`em0_3`,`em0_4`,`em0_5`,`text1_0`,`text1_1`,`BroadcastTextID1`,`lang1`,`Probability1`,`em1_0`,`em1_1`,`em1_2`,`em1_3`,`em1_4`,`em1_5`,`text2_0`,`text2_1`,`BroadcastTextID2`,`lang2`,`Probability2`,`em2_0`,`em2_1`,`em2_2`,`em2_3`,`em2_4`,`em2_5`,`text3_0`,`text3_1`,`BroadcastTextID3`,`lang3`,`Probability3`,`em3_0`,`em3_1`,`em3_2`,`em3_3`,`em3_4`,`em3_5`,`text4_0`,`text4_1`,`BroadcastTextID4`,`lang4`,`Probability4`,`em4_0`,`em4_1`,`em4_2`,`em4_3`,`em4_4`,`em4_5`,`text5_0`,`text5_1`,`BroadcastTextID5`,`lang5`,`Probability5`,`em5_0`,`em5_1`,`em5_2`,`em5_3`,`em5_4`,`em5_5`,`text6_0`,`text6_1`,`BroadcastTextID6`,`lang6`,`Probability6`,`em6_0`,`em6_1`,`em6_2`,`em6_3`,`em6_4`,`em6_5`,`text7_0`,`text7_1`,`BroadcastTextID7`,`lang7`,`Probability7`,`em7_0`,`em7_1`,`em7_2`,`em7_3`,`em7_4`,`em7_5`,`VerifiedBuild`) VALUES
(10327,"I... died.$B$BWhy am I still here? Is there no great hunting ground that I ascend to?$B$BNo... I must first complete my task. Before I can leave this world, the second part of the Cipher of Damnation must be recovered.","I... died.$B$BWhy am I still here? Is there no great hunting ground that I ascend to?$B$BNo... I must first complete my task. Before I can leave this world, the second part of the Cipher of Damnation must be recovered.",18978,0,1,0,1,0,274,0,273,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21318);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21318, 0, 0, 0, 38, 0, 100, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 21, 30, 0, 0, 0, 0, 0, 0, "Spirit of Ar'tor -On Data set - Talk"),
(21318, 0, 1, 2, 62, 0, 100, 0, 8288, 0, 0, 0, 85, 36620, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Spirit of Ar'tor - On Gossip Option 0 Selected - Invoker Cast Spirit of Ar'tor"),
(21318, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Spirit of Ar'tor - On Gossip Option 0 Selected - Close Gossip"),
(21318, 0, 3, 0, 19, 0, 100, 0, 10540, 0, 0, 0, 85, 36620, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Spirit of Ar'tor - On Quest Accept (10540) - Invoker Cast Spirit of Ar'tor");

DELETE FROM `creature_aura` WHERE `guid` = @GUID + 1;
INSERT INTO `creature_aura` (`guid`, `aura`) VALUES
(@GUID + 1, 37497);

DELETE FROM `creature_bytes` WHERE `guid` = @GUID + 1;
INSERT INTO `creature_bytes` (`guid`, `index`, `bytes`) VALUES
(@GUID + 1, 1, 4097);