/*---------------------------------------------------------------------------------------------------------------*/
/*                                                 THE STOCKADE                                                  */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `gameobject_template` WHERE `entry` IN
(
    75295,75298
);
INSERT INTO `gameobject_template` (`entry`,`type`,`displayId`,`name`,`IconName`,`castBarCaption`,`unk1`,`faction`,`flags`,`size`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`data0`,`data1`,`data2`,`data3`,`data4`,`data5`,`data6`,`data7`,`data8`,`data9`,`data10`,`data11`,`data12`,`data13`,`data14`,`data15`,`data16`,`data17`,`data18`,`data19`,`data20`,`data21`,`data22`,`data23`,`AIName`,`ScriptName`) VALUES
(75295,3,259,"Large Iron Bound Chest","","","",94,2,1,0,0,0,0,0,0,5,4074,0,1,0,0,0,0,0,0,1,0,1,0,0,1,0,0,0,0,0,0,0,0,"",""),
(75298,3,259,"Large Solid Chest","","","",94,0,1,0,0,0,0,0,0,57,4074,0,1,0,0,0,0,0,0,1,0,1,0,0,1,0,0,0,0,0,0,0,0,"","");

DELETE FROM `gameobject` WHERE `map` = 34 AND `zoneId` = 717;
SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
--  Large Iron Bound Chest
(@GUID + 1, 75295, 34, 717, 717, 1, 1, 104.455002, 77.255402, -34.856201, -0.366519, 0, 0, 0.182236, -0.983255, 43200, 100, 1),
(@GUID + 2, 75295, 34, 717, 717, 1, 1, 165.322006, 57.666302, -34.856201, 2.9147, 0, 0, 0.993572, 0.113203, 43200, 100, 1),
--  Large Solid Chest
(@GUID + 3, 75298, 34, 717, 717, 1, 1, 188.602997, 81.584999, -33.939602, 2.47837, 0, 0, 0.945519, 0.325568, 43200, 100, 1),
(@GUID + 4, 75298, 34, 717, 717, 1, 1, 90.592102, -145.882004, -33.939602, 1.44862, 0, 0, 0.66262, 0.748956, 43200, 100, 1),
(@GUID + 5, 75298, 34, 717, 717, 1, 1, 151.690002, -65.130997, -34.856201, -1.18682, 0, 0, 0.559193, -0.829037, 180, 100, 1);

DELETE FROM `creature_template_mount` WHERE `entry` IN
(
    1663,1666,1696,1706,1707,1708,1711,1715,1716,1717,1720
);

DELETE FROM `creature_template_aura` WHERE `entry` IN
(
    1663,1666,1696,1706,1707,1708,1711,1715,1716,1717,1720
);

DELETE FROM `creature_template_path` WHERE `entry` IN
(
    1663,1666,1696,1706,1707,1708,1711,1715,1716,1717,1720
);

DELETE FROM `creature_template_emote` WHERE `entry` IN
(
    1663,1666,1696,1706,1707,1708,1711,1715,1716,1717,1720
);

DELETE FROM `creature_template_bytes` WHERE `entry` IN
(
    1663,1666,1696,1706,1707,1708,1711,1715,1716,1717,1720
);

DELETE FROM `creature_text` WHERE `entry` IN
(
    1663,1666,1696,1706,1707,1708,1711,1715,1716,1717,1720
);
/*

DELETE FROM `creature_equip_template` WHERE `entry` IN
(
    1663,1666,1696,1706,1707,1708,1711,1715,1716,1717,1720
);

DELETE FROM `creature_loot_template` WHERE `entry` IN
(
    1663,1666,1696,1706,1707,1708,1711,1715,1716,1717,1720
);
*/

DELETE FROM `creature_template` WHERE `entry` IN
(
    1663,1666,1696,1706,1707,1708,1711,1715,1716,1717,1720
);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `modelid1`, `modelid2`, `modelid3`, `modelid4`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `rank`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `trainer_type`, `trainer_spell`, `trainer_class`, `trainer_race`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `resistance1`, `resistance2`, `resistance3`, `resistance4`, `resistance5`, `resistance6`, `spell1`, `spell2`, `spell3`, `spell4`, `spell5`, `spell6`, `spell7`, `spell8`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `InhabitType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `ExperienceModifier`, `RacialLeader`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `movementId`, `RegenHealth`, `mechanic_immune_mask`, `flags_extra`, `ScriptName`) VALUES
(1711,0,0,0,0,0,2145,0,0,0,"Defias Convict","","",0,23,24,0,17,0,1,1.14286,1,1,0,2000,2000,1,1,1,32832,2048,0,0,0,0,0,0,7,0,1711,1711,0,0,10,10,10,10,10,6253,16244,8242,16509,0,0,0,0,0,0,127,171,"SmartAI",1,3,1,3,1,1,5,1,0,2909,0,0,0,0,0,0,1,0,0x00000000,""),
(1663,0,0,0,0,0,2149,0,0,0,"Dextren Ward","","",0,25,25,0,41,0,1,1.14286,1,1,0,2400,2000,1,1,1,32832,2048,0,0,0,0,0,0,7,0,1663,1663,0,0,0,0,0,0,0,5246,11976,2457,0,0,0,0,0,0,0,135,181,"SmartAI",1,3,1,3,1,1,3.5,1,0,2909,3628,0,0,0,0,0,1,617299803,0x00000000,""),
(1666,0,0,0,0,0,825,0,0,0,"Kam Deepfury","","",0,25,25,0,41,0,1,1.14286,1,1,0,2000,2000,1,1,1,32832,2048,0,0,0,0,0,0,7,0,1666,1666,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,153,205,"SmartAI",1,3,1,3,1,1,1.7,1,0,3640,0,0,0,0,0,0,1,617299803,0x00000000,""),
(1696,0,0,0,0,0,517,0,0,0,"Targorr the Dread","","",0,24,24,0,41,0,1,1.14286,1,1,0,2000,2000,1,1,1,32832,2048,0,0,0,0,0,0,7,0,1696,1696,0,0,0,0,0,0,0,8599,3391,0,0,0,0,0,0,0,0,123,165,"SmartAI",1,3,1,3,1,1,4,1,0,3630,0,0,0,0,0,0,1,617299803,0x00000000,""),
(1706,0,0,0,0,0,2148,0,0,0,"Defias Prisoner","","",0,23,23,0,290,0,1,1.14286,1,1,0,2000,2000,1,1,1,32832,2048,0,0,0,0,0,0,7,0,1706,1706,0,0,10,10,10,10,10,11978,6713,16509,0,0,0,0,0,0,0,121,163,"SmartAI",1,3,1,3,1,1,5,1,0,2909,0,0,0,0,0,0,1,0,0x00000000,""),
(1707,0,0,0,0,0,2144,0,0,0,"Defias Captive","","",0,23,23,0,17,0,1,1.14286,1,1,0,2000,2000,1,1,1,32832,2048,0,0,0,0,0,0,7,0,1707,1707,0,0,10,10,10,10,10,15657,17230,16509,0,0,0,0,0,0,0,121,163,"SmartAI",1,3,1,3,1,1,4.5,1,0,2909,0,0,0,0,0,0,1,0,0x00000000,""),
(1708,0,0,0,0,0,2146,0,0,0,"Defias Inmate","","",0,23,24,0,17,0,1,1.14286,1,1,0,2000,2000,1,1,1,32832,2048,0,0,0,0,0,0,7,0,1708,1708,0,0,10,10,10,10,10,6547,7165,6253,0,0,0,0,0,0,0,131,176,"SmartAI",1,3,1,3,1,1,4.5,1,0,2909,0,0,0,0,0,0,1,0,0x00000000,""),
(1715,0,0,0,0,0,2147,0,0,0,"Defias Insurgent","","",0,24,24,0,17,0,1,1.14286,1,1,0,2600,2000,1,1,1,32832,2048,0,0,0,0,0,0,7,0,1715,1715,0,0,10,10,10,10,10,9128,13730,6253,0,0,0,0,0,0,0,133,179,"SmartAI",1,3,1,3,1,1,3.5,1,0,2909,0,0,0,0,0,0,1,0,0x00000000,""),
(1716,0,0,0,0,0,1621,0,0,0,"Bazil Thredd","","",0,25,25,0,17,0,1,1.14286,1,1,0,2000,2000,1,1,1,32832,2048,0,0,0,0,0,0,7,0,1716,1716,0,0,0,0,0,0,0,9128,7964,29651,0,0,0,0,0,0,0,170,226,"SmartAI",1,3,1,3,1,1,6,1,0,2926,2909,0,0,0,0,0,1,617299803,0x00000000,""),
(1717,0,0,0,0,0,3250,0,0,0,"Hamhock","","",0,25,25,0,17,0,1,1.14286,1,1,0,2000,2000,1,1,2,64,2048,0,0,0,0,0,0,7,0,1717,1717,0,0,0,0,0,0,0,6742,421,0,0,0,0,0,0,0,0,147,196,"SmartAI",1,3,1,3,1,1,5,1,0,0,0,0,0,0,0,0,1,617299803,0x00000000,""),
(1720,0,0,0,0,0,2142,0,0,0,"Bruegal Ironknuckle","","",0,25,25,0,17,0,1.51,1.14286,1,2,0,2000,2000,1,1,1,32832,2048,0,0,0,0,0,0,7,0,1720,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,210,279,"SmartAI",1,3,1,3,1,1,3.5,1,0,2909,0,0,0,0,0,0,1,0,0x00000000,"");

DELETE FROM `creature` WHERE `map` = 34 AND `zoneId` = 717;
DELETE FROM `creature_formations` WHERE `leaderGUID` NOT IN(SELECT `guid` FROM `creature`);
DELETE FROM `waypoint_data` WHERE `id` NOT IN
(SELECT `path` FROM `creature_path` UNION SELECT `path` FROM `creature_template_path`);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` < 0 AND
-entryorguid NOT IN(SELECT guid FROM creature);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Dextren Ward
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 1663, 34, 717, 717, 1, 1, 0, 1, 166.789001, 134.787003, -33.939602, 1.78929, 43200, 0, 0, 2097, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=1663;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(1663, 0, 0, 0, 1, 0, 100, 3, 1000, 1000, 0, 0, 11, 7165, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dextren Ward - Out of Combat - Cast 'Battle Stance' (No Repeat)"),
(1663, 0, 1, 0, 0, 0, 100, 2, 7000, 9600, 14000, 22300, 11, 19134, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dextren Ward - In Combat - Cast 'Frightening Shout' (No Repeat)"),
(1663, 0, 2, 0, 0, 0, 100, 2, 4800, 7200, 9600, 21600, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dextren Ward - In Combat - Cast 'Strike' (No Repeat)"),
(1663, 0, 3, 0, 2, 0, 100, 3, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Dextren Ward - Between 0-15% Health - Flee For Assist (No Repeat)");

DELETE FROM `creature_template_bytes` WHERE `entry` = 1663;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(1663, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Kam Deepfury
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 1666, 34, 717, 717, 1, 1, 0, 1, 142.643997, -71.8536, -34.856201, 4.49228, 43200, 0, 0, 2097, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=1666;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(1666, 0, 0, 0, 0, 0, 100, 3, 1200, 5900, 0, 0, 11, 7164, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Kam Deepfury - In Combat - Cast 'Defensive Stance' (No Repeat)"),
(1666, 0, 1, 0, 0, 0, 100, 2, 2400, 5900, 9300, 24600, 11, 8242, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Kam Deepfury - In Combat - Cast 'Shield Slam' (No Repeat)"),
(1666, 0, 2, 0, 0, 0, 100, 2, 16200, 16200, 18200, 26400, 11, 3419, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Kam Deepfury - In Combat - Cast 'Improved Blocking' (No Repeat)"),
(1666, 0, 3, 0, 2, 0, 100, 3, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Kam Deepfury - Between 0-15% Health - Flee For Assist (No Repeat)");

DELETE FROM `creature_template_bytes` WHERE `entry` = 1666;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(1666, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Targorr the Dread
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 1696, 34, 717, 717, 1, 1, 0, 1, 159.582001, 1.25311, -25.606199, 6.25925, 43200, 0, 0, 1953, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 1696;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(1696, 0, 0, "%s goes into a frenzy!", 16, 0, 100, 0, 0, 0, 38630, 0, "Targorr the Dread");

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=1696;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(1696, 0, 0, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 674, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Targorr the Dread - On Aggro - Cast 'Dual Wield' (No Repeat)"),
(1696, 0, 1, 0, 0, 0, 100, 2, 2000, 4000, 5000, 8000, 11, 12787, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Targorr the Dread - In Combat - Cast 'Thrash' (No Repeat)"),
(1696, 0, 2, 0, 2, 0, 100, 3, 0, 30, 0, 0, 11, 8599, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Targorr the Dread - Between 0-30% Health - Cast 'Enrage' (No Repeat)"),
(1696, 0, 3, 0, 2, 0, 100, 3, 0, 30, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Targorr the Dread - Between 0-30% Health - Say Line 0 (No Repeat)");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Defias Prisoner
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 1706, 34, 717, 717, 1, 1, 0, 1, 162.725998, 59.167702, -34.856201, 4.46164, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 2, 1706, 34, 717, 717, 1, 1, 0, 1, 165.944, 1.0911, -25.606199, 2.88702, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 3, 1706, 34, 717, 717, 1, 1, 0, 1, 150.992996, 39.109501, -34.7729, 2.50405, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 4, 1706, 34, 717, 717, 1, 1, 0, 1, 110.512001, -14.289, -26.4396, 2.07694, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 5, 1706, 34, 717, 717, 1, 1, 0, 1, 110.986, -29.1003, -26.4396, 4.23787, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 6, 1706, 34, 717, 717, 1, 1, 0, 1, 83.954803, 30.597401, -26.4396, 0.369557, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 7, 1706, 34, 717, 717, 1, 1, 0, 1, 131.149002, 3.33946, -25.5229, 1.50787, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 8, 1706, 34, 717, 717, 1, 1, 0, 1, 127.144997, -1.40234, -25.5229, 2.26893, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 9, 1706, 34, 717, 717, 1, 1, 0, 1, 93.468399, 3.03369, -25.5229, 3.50811, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 10, 1706, 34, 717, 717, 1, 1, 0, 1, 81.5075, -2.03578, -25.5229, 2.77507, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 11, 1706, 34, 717, 717, 1, 1, 0, 1, 167.363007, 127.883003, -33.856201, 0.959931, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 12, 1706, 34, 717, 717, 1, 1, 0, 1, 88.572998, -15.4623, -26.4396, 4.33564, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 13, 1706, 34, 717, 717, 1, 1, 0, 1, 186.274002, 86.9216, -33.856201, 3.42742, 43200, 0, 0, 1815, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=1706;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(1706, 0, 0, 0, 13, 0, 100, 2, 5000, 10000, 0, 0, 11, 1766, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Defias Prisoner - In Combat - Cast 'Kick'"),
(1706, 0, 1, 0, 0, 0, 100, 2, 5000, 8000, 9600, 16600, 11, 6713, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Defias Prisoner - In Combat - Cast 'Disarm' (No Repeat)"),
(1706, 0, 2, 0, 2, 0, 100, 3, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Defias Prisoner - Between 0-15% Health - Flee For Assist (No Repeat)"),
(1706, 0, 3, 0, 11, 0, 100, 3, 1, 34, 0, 0, 2, 17, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Defias Prisoner - On Respawn - Set Faction 17 (No Repeat)"),
(1706, 0, 4, 0, 0, 0, 100, 2, 3000, 6000, 11000, 17000, 11, 16509, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Defias Prisoner - In Combat - Cast Rend");

DELETE FROM `creature_template_bytes` WHERE `entry` = 1706;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(1706, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Defias Captive
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 1707, 34, 717, 717, 1, 1, 0, 1, 148.352997, 65.076202, -34.7729, 5.40655, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 2, 1707, 34, 717, 717, 1, 1, 0, 1, 153.705002, 3.6997, -25.606199, 5.67859, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 3, 1707, 34, 717, 717, 1, 1, 0, 1, 147.451996, 111.814003, -35.189602, 3.40928, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 4, 1707, 34, 717, 717, 1, 1, 0, 1, 115.026001, 46.723499, -34.7729, 4.31096, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 5, 1707, 34, 717, 717, 1, 1, 0, 1, 148.537994, 103.18, -35.189602, 4.52629, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 6, 1707, 34, 717, 717, 1, 1, 0, 1, 134.054001, 70.9823, -33.856201, 6.04937, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 7, 1707, 34, 717, 717, 1, 1, 0, 1, 102.686996, -28.874399, -26.4396, 6.02139, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 8, 1707, 34, 717, 717, 1, 1, 0, 1, 140.337997, 3.08356, -25.5229, 5.99824, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 9, 1707, 34, 717, 717, 1, 1, 0, 1, 82.324501, -10.6106, -26.4396, 0.371108, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 10, 1707, 34, 717, 717, 1, 1, 0, 1, 192.770996, 91.339996, -33.856201, 5.44344, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 11, 1707, 34, 717, 717, 1, 1, 0, 1, 103.239998, 12.9131, -26.4396, 1.16937, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 12, 1707, 34, 717, 717, 1, 1, 0, 1, 86.812698, 21.069099, -26.4396, 4.59022, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 13, 1707, 34, 717, 717, 1, 1, 0, 1, 108.735001, 21.5291, -26.5229, 2.66238, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 14, 1707, 34, 717, 717, 1, 1, 0, 1, 110.662003, -0.797785, -25.5229, 0.30335, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 15, 1707, 34, 717, 717, 1, 1, 0, 1, 110.492996, 42.892399, -34.7729, 3.87516, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 16, 1707, 34, 717, 717, 1, 1, 0, 1, 80.682999, 16.757401, -26.4396, 2.04204, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 17, 1707, 34, 717, 717, 1, 1, 0, 1, 131.167007, 40.935398, -33.856201, 1.98968, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 18, 1707, 34, 717, 717, 1, 1, 0, 1, 110.413002, 30.1479, -26.4396, 5.35283, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 19, 1707, 34, 717, 717, 1, 1, 0, 1, 87.736, -28.965799, -26.4396, 1.5708, 43200, 0, 0, 1815, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=1707;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(1707, 0, 0, 0, 0, 0, 100, 2, 2100, 4000, 2200, 7100, 11, 7159, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Defias Captive - In Combat - Cast 'Backstab' (No Repeat)"),
(1707, 0, 1, 0, 0, 0, 100, 2, 1800, 13500, 1000, 9500, 11, 3427, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Defias Captive - In Combat - Cast 'Infected Wound' (No Repeat)"),
(1707, 0, 2, 0, 2, 0, 100, 3, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Defias Captive - Between 0-15% Health - Flee For Assist (No Repeat)");

DELETE FROM `creature_template_bytes` WHERE `entry` = 1707;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(1707, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Defias Inmate
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 1708, 34, 717, 717, 1, 1, 0, 1, 114.612999, -86.3965, -33.939602, 5.65375, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 2, 1708, 34, 717, 717, 1, 1, 0, 1, 161.132996, 54.0252, -34.856201, 4.38428, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 3, 1708, 34, 717, 717, 1, 1, 0, 1, 141.994995, 84.112503, -33.939602, 3.0374, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 4, 1708, 34, 717, 717, 1, 1, 0, 1, 152.804001, -69.512901, -34.7729, 4.67092, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 5, 1708, 34, 717, 717, 1, 1, 0, 1, 150.261002, -76.767197, -34.856201, 2.28934, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 6, 1708, 34, 717, 717, 1, 1, 0, 1, 155.673004, 99.637398, -35.189602, 4.85931, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 7, 1708, 34, 717, 717, 1, 1, 0, 1, 117.699997, -45.888302, -34.7729, 2.96333, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 8, 1708, 34, 717, 717, 1, 1, 0, 1, 123.941002, 119.573997, -33.856201, 3.60874, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 9, 1708, 34, 717, 717, 1, 1, 0, 1, 108.453003, 82.401497, -34.856201, 1.40505, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 10, 1708, 34, 717, 717, 1, 1, 0, 1, 121.623001, 74.722, -34.7729, 0.645772, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 11, 1708, 34, 717, 717, 1, 1, 0, 1, 100.916, 53.251701, -34.7729, 2.70526, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 12, 1708, 34, 717, 717, 1, 1, 0, 1, 96.4198, -54.756401, -34.7729, 2.51327, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 13, 1708, 34, 717, 717, 1, 1, 0, 1, 105.400002, 70.095001, -34.7729, 2.75762, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 14, 1708, 34, 717, 717, 1, 1, 0, 1, 82.6119, -94.840698, -33.856201, 5.54853, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 15, 1708, 34, 717, 717, 1, 1, 0, 1, 123.367996, -61.739799, -33.856201, 3.01942, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 16, 1708, 34, 717, 717, 1, 1, 0, 1, 100.564003, 44.313702, -34.7729, 2.30383, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 17, 1708, 34, 717, 717, 1, 1, 0, 1, 189.205994, 87.3162, -33.856201, 0.762264, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 18, 1708, 34, 717, 717, 1, 1, 0, 1, 156.315994, 109.515999, -35.189602, 2.99417, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 19, 1708, 34, 717, 717, 1, 1, 0, 1, 129.951004, 122.361, -33.856201, 1.54336, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 20, 1708, 34, 717, 717, 1, 1, 0, 1, 128.621994, 49.0336, -33.856201, 4.17134, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 21, 1708, 34, 717, 717, 1, 1, 0, 1, 171.119003, 93.321404, -33.856201, 4.20114, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 22, 1708, 34, 717, 717, 1, 1, 0, 1, 76.228798, 0.302129, -25.5229, 3.49974, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 23, 1708, 34, 717, 717, 1, 1, 0, 1, 119.779999, 128.785004, -33.939602, 6.2394, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 24, 1708, 34, 717, 717, 1, 1, 0, 1, 139.681, -128.899002, -33.856201, 2.90953, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 25, 1708, 34, 717, 717, 1, 1, 0, 1, 141.423996, -120.264, -33.939602, 1.87443, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 26, 1708, 34, 717, 717, 1, 1, 0, 1, 145.488998, 43.367401, -34.7729, 4.00042, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 27, 1708, 34, 717, 717, 1, 1, 0, 1, 176.087006, 142.688004, -33.856201, 2.28023, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 28, 1708, 34, 717, 717, 1, 1, 0, 1, 168.987, 147.931, -33.939602, 1.38903, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 29, 1708, 34, 717, 717, 1, 1, 0, 1, 182.740005, 95.2994, -33.856201, 1.40045, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 30, 1708, 34, 717, 717, 1, 1, 0, 1, 171.059006, 142.024994, -33.939602, 4.49541, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 31, 1708, 34, 717, 717, 1, 1, 0, 1, 151.641006, 60.1077, -34.7729, 2.38636, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 32, 1708, 34, 717, 717, 1, 1, 0, 1, 161.070007, 129.292007, -33.856201, 4.39901, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 33, 1708, 34, 717, 717, 1, 1, 0, 1, 159.931, 39.964298, -34.856201, 0.52169, 43200, 0, 0, 1815, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=1708;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(1708, 0, 0, 0, 1, 0, 100, 3, 1000, 1000, 0, 0, 11, 7165, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Defias Inmate - Out of Combat - Cast 'Battle Stance' (No Repeat)"),
(1708, 0, 1, 0, 0, 0, 100, 2, 1900, 11800, 14200, 36200, 11, 6547, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Defias Inmate - In Combat - Cast 'Rend' (No Repeat)"),
(1708, 0, 2, 0, 2, 0, 100, 3, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Defias Inmate - Between 0-15% Health - Flee For Assist (No Repeat)");

DELETE FROM `creature_template_bytes` WHERE `entry` = 1708;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(1708, 0, 1114112),
(1708, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Defias Convict
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 1711, 34, 717, 717, 1, 1, 0, 1, 70.595001, -83.937897, -33.856201, 4.83093, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 2, 1711, 34, 717, 717, 1, 1, 0, 1, 129.686996, -47.430199, -33.856201, 3.40339, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 3, 1711, 34, 717, 717, 1, 1, 0, 1, 124.704002, -70.852501, -33.939602, 4.719, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 4, 1711, 34, 717, 717, 1, 1, 0, 1, 155.147995, -52.039398, -34.856201, 3.07747, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 5, 1711, 34, 717, 717, 1, 1, 0, 1, 94.854202, -60.1856, -34.7729, 2.61799, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 6, 1711, 34, 717, 717, 1, 1, 0, 1, 111.721001, -41.263599, -34.7729, 2.05949, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 7, 1711, 34, 717, 717, 1, 1, 0, 1, 66.971703, -90.260597, -33.856201, 5.39307, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 8, 1711, 34, 717, 717, 1, 1, 0, 1, 129.414001, 21.691999, -29.216, 1.50148, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 9, 1711, 34, 717, 717, 1, 1, 0, 1, 138.565994, -48.085602, -34.7729, 0.529011, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 10, 1711, 34, 717, 717, 1, 1, 0, 1, 104.110001, -55.813801, -34.7729, 4.83456, 43200, 5, 0, 1815, 0, 1, 0, 0, 0),
(@GUID + 11, 1711, 34, 717, 717, 1, 1, 0, 1, 126.276001, -116.828003, -33.939602, 2.39055, 43200, 0, 0, 1815, 0, 0, 0, 0, 0),
(@GUID + 12, 1711, 34, 717, 717, 1, 1, 0, 1, 95.368401, -128.729004, -33.939602, 2.07435, 43200, 0, 0, 1815, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=1711;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(1711, 0, 0, 0, 1, 0, 100, 3, 1000, 1000, 0, 0, 11, 674, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Defias Convict - Out of Combat - Cast 'Dual Wield' (No Repeat)"),
(1711, 0, 1, 0, 0, 0, 100, 2, 0, 7700, 10300, 13800, 11, 6253, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Defias Convict - In Combat - Cast 'Backhand' (No Repeat)"),
(1711, 0, 2, 0, 2, 0, 100, 3, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Defias Convict - Between 0-15% Health - Flee For Assist (No Repeat)");

DELETE FROM `creature_template_bytes` WHERE `entry` = 1711;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(1711, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Defias Insurgent
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 1715, 34, 717, 717, 1, 1, 0, 1, 77.832497, -88.794296, -33.856201, 1.87365, 43200, 5, 0, 1953, 0, 1, 0, 0, 0),
(@GUID + 2, 1715, 34, 717, 717, 1, 1, 0, 1, 146.893005, -42.785099, -34.856201, 3.56855, 43200, 5, 0, 1953, 0, 1, 0, 0, 0),
(@GUID + 3, 1715, 34, 717, 717, 1, 1, 0, 1, 140.158005, -64.533302, -34.7729, 5.99149, 43200, 5, 0, 1953, 0, 1, 0, 0, 0),
(@GUID + 4, 1715, 34, 717, 717, 1, 1, 0, 1, 110.795998, -65.997299, -34.7729, 3.56047, 43200, 5, 0, 1953, 0, 1, 0, 0, 0),
(@GUID + 5, 1715, 34, 717, 717, 1, 1, 0, 1, 99.386299, -37.6553, -34.7729, 5.84427, 43200, 5, 0, 1953, 0, 1, 0, 0, 0),
(@GUID + 6, 1715, 34, 717, 717, 1, 1, 0, 1, 128.395004, -36.251301, -33.939602, 3.46348, 43200, 5, 0, 1953, 0, 1, 0, 0, 0),
(@GUID + 7, 1715, 34, 717, 717, 1, 1, 0, 1, 95.484596, -105.946999, -35.106201, 0.663225, 43200, 0, 0, 1953, 0, 0, 0, 0, 0),
(@GUID + 8, 1715, 34, 717, 717, 1, 1, 0, 1, 91.795403, -126.046997, -33.939602, 4.01449, 43200, 0, 0, 1953, 0, 0, 0, 0, 0),
(@GUID + 9, 1715, 34, 717, 717, 1, 1, 0, 1, 109.097, -114.238998, -35.106201, 1.43117, 43200, 0, 0, 1953, 0, 0, 0, 0, 0),
(@GUID + 10, 1715, 34, 717, 717, 1, 1, 0, 1, 132.264008, -123.556999, -33.939602, 2.95052, 43200, 0, 0, 1953, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=1715;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(1715, 0, 0, 0, 0, 0, 100, 2, 7300, 23100, 20200, 39400, 11, 9128, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Defias Insurgent - In Combat - Cast 'Battle Shout' (No Repeat)"),
(1715, 0, 1, 0, 0, 0, 100, 2, 9200, 30600, 19800, 24900, 11, 13730, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Defias Insurgent - In Combat - Cast 'Demoralizing Shout' (No Repeat)"),
(1715, 0, 2, 0, 2, 0, 100, 3, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Defias Insurgent - Between 0-15% Health - Flee For Assist (No Repeat)");

DELETE FROM `creature_template_bytes` WHERE `entry` = 1715;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(1715, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Bazil Thredd
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 1716, 34, 717, 717, 1, 1, 0, 1, 89.551804, -136.921997, -33.939602, 5.00727, 43200, 0, 0, 2097, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 1716;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(1716, 0, 0, "Why haven\'t the Stormwind guards come?", 12, 7, 100, 0, 0, 0, 964, 0, "Bazil Thredd");

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=1716;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(1716, 0, 0, 0, 0, 0, 100, 3, 0, 0, 0, 0, 11, 674, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bazil Thredd - In Combat - Cast 'Dual Wield' (No Repeat)"),
(1716, 0, 1, 0, 0, 0, 20, 3, 1000, 1000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bazil Thredd - In Combat - Say Line 0 (No Repeat)"),
(1716, 0, 2, 0, 0, 0, 100, 2, 8000, 10700, 15100, 25900, 11, 7964, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bazil Thredd - In Combat - Cast 'Smoke Bomb' (No Repeat)"),
(1716, 0, 3, 0, 0, 0, 100, 2, 8500, 10200, 26300, 30500, 11, 9128, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bazil Thredd - In Combat - Cast 'Battle Shout' (No Repeat)"),
(1716, 0, 4, 0, 2, 0, 100, 3, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Bazil Thredd - Between 0-15% Health - Flee For Assist (No Repeat)");

DELETE FROM `creature_template_bytes` WHERE `entry` = 1716;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(1716, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Hamhock
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 1717, 34, 717, 717, 1, 1, 0, 1, 105.523003, -105.794998, -35.106201, 1.09956, 43200, 0, 0, 1830, 655, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=1717;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(1717, 0, 0, 0, 0, 0, 100, 2, 5800, 9700, 10500, 10500, 11, 6742, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hamhock - In Combat - Cast 'Bloodlust' (No Repeat)"),
(1717, 0, 1, 0, 0, 0, 100, 2, 5800, 8100, 12900, 19400, 11, 421, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hamhock - In Combat - Cast 'Chain Lightning' (No Repeat)");

DELETE FROM `creature_template_bytes` WHERE `entry` = 1717;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(1717, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Bruegal Ironknuckle
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 1720, 34, 717, 717, 1, 1, 0, 0, 160.050995, 45.709, -34.7729, 3.36848, 43200, 0, 0, 2097, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=1720;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(1720, 0, 0, 0, 2, 0, 100, 3, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Bruegal Ironknuckle - Between 0-15% Health - Flee For Assist (No Repeat)");

DELETE FROM `creature_template_bytes` WHERE `entry` = 1720;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(1720, 1, 4097);

SET @entry 	:= (SELECT max(entry) FROM `pool_template`) +1;

DELETE FROM `pool_template` WHERE `entry` IN (SELECT `pool_entry` FROM `pool_creature` WHERE `guid` = @GUID);

DELETE FROM `pool_creature` WHERE `guid` = @GUID;

INSERT INTO `pool_template`
(`entry`, `max_limit`, `description`)
VALUES
(@entry, 1, "Bruegal Ironknuckle");

INSERT INTO `pool_creature`
(`guid`, `pool_entry`, `chance`, `description`)
VALUES
(@GUID, @entry, 5, "Bruegal Ironknuckle");