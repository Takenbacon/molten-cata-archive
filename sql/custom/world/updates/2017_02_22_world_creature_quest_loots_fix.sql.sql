/*---------------------------------------------------------------------------------------------------------------*/
-- {$Jadefang} npc#49822 will now spawn correctly
UPDATE `creature_template` SET `modelid1` = 36636, `unit_flags` = 32832, `AIName` = 'SmartAI' WHERE `entry` = 49822;

DELETE FROM `creature` WHERE `id` = 49822;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+1,49822, 646, 5042, 5293, 1, 1, 0, 0, 2133.82, -223.174, -166.578, 5.85599, 28800, 0, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `creature_model_info` WHERE `DisplayID` = 36636;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`) VALUES 
(36636, 4, 5, 2);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 49822;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(49822, 0, 0, 0, 0, 0, 100, 0, 6000, 7000, 17000, 19000, 11, 86571, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Jadefang - In Combat - Cast Shale Flurry");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Sambas} npc#50159 will now spawn and use its abilities correctly
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = "SmartAI" WHERE `entry` = 50159;

DELETE FROM `pool_creature` WHERE `pool_entry` = 50159;
DELETE FROM `pool_template` WHERE `entry` = 50159;

DELETE FROM `creature` WHERE `id` = 50159;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+1,50159, 0, 4922, 4922, 1, 1, 0, 0, -3189.343, -4857.288, 129.548, 5.784, 28800, 15, 0, 0, 0, 1, 0, 0, 0),
(@GUID+2,50159, 0, 4922, 4922, 1, 1, 0, 0, -3519.813, -4691.831, 117.729, 5.635, 28800, 15, 0, 0, 0, 1, 0, 0, 0),
(@GUID+3,50159, 0, 4922, 4922, 1, 1, 0, 0, -2958.388, -5025.935, 145.613, 3.026, 28800, 15, 0, 0, 0, 1, 0, 0, 0),
(@GUID+4,50159, 0, 4922, 4922, 1, 1, 0, 0, -3051.733, -6074.701, 92.1001, 2.328, 28800, 15, 0, 0, 0, 1, 0, 0, 0),
(@GUID+5,50159, 0, 4922, 4922, 1, 1, 0, 0, -4026.722, -4452.719, 172.504, 0.641, 28800, 15, 0, 0, 0, 1, 0, 0, 0);

DELETE FROM `creature_model_info` WHERE `DisplayID` = 37352;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`) VALUES 
(37352, 0.3, 1.5, 2);

INSERT INTO `pool_template` (`entry`, `max_limit`, `description`) VALUES
(50159, 1, "Sambas");

INSERT INTO `pool_creature` (`guid`, `pool_entry`, `chance`, `description`) VALUES
(@GUID+1, 50159, 0, "Sambas"),
(@GUID+2, 50159, 0, "Sambas"),
(@GUID+3, 50159, 0, "Sambas"),
(@GUID+4, 50159, 0, "Sambas"),
(@GUID+5, 50159, 0, "Sambas");

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 50159;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(50159, 0, 0, 0, 0, 0, 100, 0, 10000, 11000, 26000, 27000, 11, 3149, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Sambas - In Combat - Cast Furious Howl"),
(50159, 0, 1, 0, 9, 0, 100, 0, 5, 45, 2000, 3000, 11, 75002, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Sambas - On Range - Cast Leaping Rush");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Karoma} npc#50138 will now spawn and use its abilities correctly
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = "SmartAI" WHERE `entry` = 50138;

DELETE FROM `pool_creature` WHERE `pool_entry` = 50138;
DELETE FROM `pool_template` WHERE `entry` = 50138;

DELETE FROM `creature` WHERE `id` = 50138;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+1,50138, 0, 4922, 4922, 1, 1, 0, 0, -4053.466, -5288.708, 5.1951, 2.432, 21600, 15, 0, 0, 0, 1, 0, 0, 0),
(@GUID+2,50138, 0, 4922, 4922, 1, 1, 0, 0, -4397.545, -5527.097, 60.547, 3.268, 21600, 15, 0, 0, 0, 1, 0, 0, 0),
(@GUID+3,50138, 0, 4922, 4922, 1, 1, 0, 0, -4282.271, -5898.271, 28.728, 5.081, 21600, 15, 0, 0, 0, 1, 0, 0, 0),
(@GUID+4,50138, 0, 4922, 4922, 1, 1, 0, 0, -4805.679, -5051.981, 149.78, 2.157, 21600, 15, 0, 0, 0, 1, 0, 0, 0),
(@GUID+5,50138, 0, 4922, 4922, 1, 1, 0, 0, -4838.731, -5307.616, 110.39, 2.098, 21600, 15, 0, 0, 0, 1, 0, 0, 0),
(@GUID+6,50138, 0, 4922, 4922, 1, 1, 0, 0, -3624.501, -5587.191, 30.694, 1.841, 21600, 15, 0, 0, 0, 1, 0, 0, 0);

DELETE FROM `creature_model_info` WHERE `DisplayID` = 36726;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`) VALUES 
(36726, 0.3, 1.5, 2);

INSERT INTO `pool_template` (`entry`, `max_limit`, `description`) VALUES
(50138, 1, "Karoma");

INSERT INTO `pool_creature` (`guid`, `pool_entry`, `chance`, `description`) VALUES
(@GUID+1, 50138, 0, "Karoma"),
(@GUID+2, 50138, 0, "Karoma"),
(@GUID+3, 50138, 0, "Karoma"),
(@GUID+4, 50138, 0, "Karoma"),
(@GUID+5, 50138, 0, "Karoma"),
(@GUID+6, 50138, 0, "Karoma");

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 50138;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(50138, 0, 0, 0, 0, 0, 100, 0, 10000, 11000, 26000, 27000, 11, 3149, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Karoma - In Combat - Cast Furious Howl"),
(50138, 0, 1, 0, 9, 0, 100, 0, 5, 45, 2000, 3000, 11, 75002, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Karoma - On Range - Cast Leaping Rush");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Warrior-Matic NX-01} npc#34697 will now train spells correctly to players
UPDATE `creature_template` SET `npcflag` = 51, `unit_flags2` = 33589248 WHERE `entry` = 34697;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Teeming Waterguard} npc#39596 will now use its ability and will attack {$Furious Earthguard} npc#39595
UPDATE `creature_template` SET `faction` = 91, `AIName` = 'SmartAI' WHERE `entry` = 39596;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 39596;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(39596, 0, 0, 0, 0, 0, 100, 0, 9000, 11000, 11000, 13000, 11, 78542, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Teeming Waterguard - In Combat - Cast Splash"),
(39596, 0, 1, 0, 1, 0, 100, 0, 1000, 1000, 1000, 1000, 49, 0, 0, 0, 0, 0, 0, 19, 39595, 50, 0, 0, 0, 0, 0, "Teeming Waterguard - Out of Combat - Looking for nearby Furious Earthguard");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Furious Earthguard} npc#39595 will now use its ability and will attack {$Teeming Waterguard} npc#39596
UPDATE `creature_template` SET `faction` = 1681, `AIName` = 'SmartAI' WHERE `entry` = 39595;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 39595;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(39595, 0, 0, 0, 0, 0, 100, 0, 9000, 11000, 11000, 13000, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Furious Earthguard - In Combat - Cast Earth Spike"),
(39595, 0, 1, 0, 1, 0, 100, 0, 1000, 1000, 1000, 1000, 49, 0, 0, 0, 0, 0, 0, 19, 39596, 50, 0, 0, 0, 0, 0, "Furious Earthguard - Out of Combat - Looking for nearby Teeming Waterguard");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Charge} quest#25147 will now have the correct requirements
UPDATE `quest_template` SET `MinLevel` = 3, `QuestLevel` = 3, `RequiredClasses` = 1, `RequiredRaces` = 2 WHERE `Id` = 25147;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Steady Shot} quest#25139 will now have the correct requirements
UPDATE `quest_template` SET `MinLevel` = 3, `QuestLevel` = 3, `RequiredClasses` = 4, `RequiredRaces` = 2 WHERE `Id` = 25139;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Eviscerate} quest#25141 will now have the correct requirements
UPDATE `quest_template` SET `MinLevel` = 3, `QuestLevel` = 3, `RequiredClasses` = 8, `RequiredRaces` = 2 WHERE `Id` = 25141;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Primal Strike} quest#25143 will now have the correct requirements
UPDATE `quest_template` SET `MinLevel` = 3, `QuestLevel` = 3, `RequiredClasses` = 64, `RequiredRaces` = 2 WHERE `Id` = 25143;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Arcane Missiles} quest#25149 will now have the correct requirements
UPDATE `quest_template` SET `MinLevel` = 3, `QuestLevel` = 3, `RequiredClasses` = 128, `RequiredRaces` = 2 WHERE `Id` = 25149;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Immolate} quest#25145 will now have the correct requirements
UPDATE `quest_template` SET `MinLevel` = 3, `QuestLevel` = 3, `RequiredClasses` = 256, `RequiredRaces` = 258 WHERE `Id` = 25145;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$The Arts of a Priest} quest#24784 will now have the correct requirements and will work correctly
UPDATE `quest_template` SET `MinLevel` = 1, `QuestLevel` = 3, `RequiredClasses` = 16, `RequiredRaces` = 944, `RequiredNpcOrGo1` = 47057 WHERE `Id` = 24784;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$The Arts of a Druid} quest#24766 will now have the correct requirements and will work correctly
UPDATE `quest_template` SET `MinLevel` = 1, `QuestLevel` = 3, `RequiredClasses` = 1024, `RequiredRaces` = 160, `RequiredNpcOrGo1` = 47057 WHERE `Id` = 24766;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Cleanup on Isle E.} quest#26951 will now be removed from the game as intended
UPDATE `quest_template` SET `Flags` = 16384 WHERE `Id` = 26951;

DELETE FROM `creature_queststarter` WHERE `quest` = 26951;
DELETE FROM `creature_questender` WHERE `quest` = 26951;

DELETE FROM `disables` WHERE `sourceType` = 1 AND `entry` = 26951;
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES 
(1, 26951, 0, "", "", "Deprecated quest: Cleanup on Isle E.");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Thazz'ril's Pick} quest#25135 will now have the correct requirements
UPDATE `quest_template` SET `NextQuestId` = 25135 WHERE `Id` = 25134;
UPDATE `quest_template` SET `PrevQuestId` = 25134 WHERE `Id` = 25135;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Securing the Lines} quest#835 will now have no requirements
UPDATE `quest_template` SET `NextQuestId` = 0 WHERE `Id` = 834;
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `Id` = 835;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Players can now only do one of the following quests : {$Conscript of the Horde} quest#840, {$Preserving the Barrens} quest#26642 or {$Warchief's Command: Northern Barrens!} quest#28494
UPDATE `quest_template` SET `ExclusiveGroup` = 840 WHERE `Id` IN (840,26642,28494);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Ignoring the Warnings} quest#25206 will now have no requirements
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `Id` = 25206;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Southsea Pirate} npc#7855, {$Southsea Swashbuckler} npc#7858, {$Southsea Musketeer} npc#40632 and {$Southsea Strongarm} npc#40635 will now give the correct amount of reputation
DELETE FROM `creature_onkill_reputation` WHERE `creature_id` IN (7855,7858,40632,40635);
INSERT INTO `creature_onkill_reputation` (`creature_id`, `RewOnKillRepFaction1`, `RewOnKillRepFaction2`, `MaxStanding1`, `IsTeamAward1`, `RewOnKillRepValue1`, `MaxStanding2`, `IsTeamAward2`, `RewOnKillRepValue2`, `TeamDependent`) VALUES 
(7855, 369, 0, 7, 0, 5, 0, 0, 0, 0),
(7858, 369, 0, 7, 0, 5, 0, 0, 0, 0),
(40632, 369, 0, 7, 0, 5, 0, 0, 0, 0),
(40635, 369, 0, 7, 0, 5, 0, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Megs Dreadshredder} npc#38534 will now spawn correctly
DELETE FROM `creature_template_aura` WHERE `entry` = 38534;
DELETE FROM `creature_aura` WHERE `guid` = (SELECT `guid` FROM `creature` WHERE `id` = 38534);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Ambassador Gaines} npc#38986 will now spawn correctly
DELETE FROM `creature_template_aura` WHERE `entry` = 38986;
DELETE FROM `creature_aura` WHERE `guid` = (SELECT `guid` FROM `creature` WHERE `id` = 38986);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Booty Bay Bruiser} npc#4624 will now give the correct amount of reputation
DELETE FROM `creature_onkill_reputation` WHERE `creature_id` = 4624;
INSERT INTO `creature_onkill_reputation` VALUES
(4624, 87, 21, 7, 0, 125, 7, 1, -625, 0);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Lunk} npc#47269 will now spawn correctly
DELETE FROM `creature_template_aura` WHERE `entry` = 47269;
DELETE FROM `creature_aura` WHERE `guid` = (SELECT `guid` FROM `creature` WHERE `id` = 47269);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Ranger Glynda Nal'Shea} npc#32971 will now spawn correctly
DELETE FROM `creature_template_aura` WHERE `entry` = 32971;
DELETE FROM `creature_aura` WHERE `guid` = (SELECT `guid` FROM `creature` WHERE `id` = 32971);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Zamael Lunthistle} npc#8436 will now spawn correctly
DELETE FROM `creature_template_aura` WHERE `entry` = 8436;
DELETE FROM `creature_aura` WHERE `guid` = (SELECT `guid` FROM `creature` WHERE `id` = 8436);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Anchorite Avuun} npc#17127 will now spawn correctly
DELETE FROM `creature_template_aura` WHERE `entry` = 17127;
DELETE FROM `creature_aura` WHERE `guid` = (SELECT `guid` FROM `creature` WHERE `id` = 17127);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Amakkar} npc#47011 will now spawn correctly
DELETE FROM `creature_template_aura` WHERE `entry` = 47011;
DELETE FROM `creature_aura` WHERE `guid` = (SELECT `guid` FROM `creature` WHERE `id` = 47011);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Overseer Oilfist} npc#14625 will now spawn correctly
DELETE FROM `creature_template_aura` WHERE `entry` = 14625;
DELETE FROM `creature_aura` WHERE `guid` = (SELECT `guid` FROM `creature` WHERE `id` = 14625);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Ariok} npc#48559 will now spawn correctly
DELETE FROM `creature_template_aura` WHERE `entry` = 48559;
DELETE FROM `creature_aura` WHERE `guid` = (SELECT `guid` FROM `creature` WHERE `id` = 48559);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Nimboya} npc#48559 will now spawn correctly
DELETE FROM `creature_template_aura` WHERE `entry` = 2497;
DELETE FROM `creature_aura` WHERE `guid` = (SELECT `guid` FROM `creature` WHERE `id` = 2497);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Razelikh the Defiler} npc#41280 will now spawn correctly
UPDATE `creature_template` SET `minlevel` = 57, `maxlevel` = 57, `faction` = 90 WHERE `entry` = 41280;

DELETE FROM `creature` WHERE `id` = 41280;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+1,41280, 0, 4, 2517, 1, 1, 0, 0, -11234.5, -2842.73, 158.034, 2.19912, 120, 6, 0, 0, 0, 1, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$"Pokey" Thornmantle} npc#43720 will now use its abilities
UPDATE `creature_template` SET `unit_flags` = 32832, `AIName` = 'SmartAI' WHERE `entry` = 43720;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 43720;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(43720, 0, 0, 0, 23, 0, 100, 0, 81653, 0, 1000, 1000, 11, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "\"Pokey\" Thornmantle - On Missing Aura - Cast Bristleback"),
(43720, 0, 1, 0, 0, 0, 100, 0, 4000, 5000, 13000, 17000, 11, 81691, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "\"Pokey\" Thornmantle - In Combat - Cast Quillhorn");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Bristleback Invader} npc#36943 will now use its abilities
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 36943;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 36943;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(36943, 0, 0, 0, 23, 0, 100, 0, 81653, 0, 1000, 1000, 11, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Invader - On Missing Aura - Cast Bristleback"),
(36943, 0, 1, 0, 0, 0, 100, 0, 5000, 6000, 26000, 35000, 11, 11977, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bristleback Invader - In Combat - Cast Rend");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Bristleback Invaders} npc#2952 will now use its abilities
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 2952;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 2952;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(2952, 0, 0, 0, 23, 0, 100, 0, 81653, 0, 1000, 1000, 11, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Invaders - On Missing Aura - Cast Bristleback");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Bristleback Gun Thief} npc#36708 will now use its abilities
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 36708;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 36708;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(36708, 0, 0, 0, 23, 0, 100, 0, 81653, 0, 1000, 1000, 11, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Gun Thief - On Missing Aura - Cast Bristleback"),
(36708, 0, 1, 0, 0, 0, 100, 0, 0, 0, 2000, 2000, 11, 70095, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bristleback Gun Thief - In Combat - Cast Shoot Gun"),
(36708, 0, 2, 0, 0, 0, 100, 0, 15000, 20000, 15000, 20000, 11, 81654, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bristleback Gun Thief - In Combat - Cast Clumsy Shot");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Bristleback Thorncaller} npc#36697 will now use its abilities
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 36697;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 36697;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(36697, 0, 0, 0, 23, 0, 100, 0, 81653, 0, 1000, 1000, 11, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Invader - On Missing Aura - Cast Bristleback"),
(36697, 0, 1, 0, 0, 0, 100, 0, 5000, 6000, 26000, 35000, 11, 31287, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bristleback Invader - In Combat - Cast Entangling Roots");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Thornguard} npc#43599 will now use its abilities
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 43599;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 43599;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(43599, 0, 0, 0, 23, 0, 100, 0, 81653, 0, 1000, 1000, 11, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Thornguard - On Missing Aura - Cast Bristleback"),
(43599, 0, 1, 0, 0, 0, 100, 0, 6000, 7000, 9000, 14000, 11, 15496, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Thornguard - In Combat - Cast Cleave");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Spirit Healer} npc#6491 will now spawn out of Stormwind correctly
DELETE FROM `creature` WHERE `spawntimesecs` = 123 AND `id` = 6491;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+1,6491, 0, 12, 12, 1, 1, 0, 0, -9156.164, 413.073, 92.628, 5.868, 123, 0, 0, 0, 0, 0, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- {$Moonbrook Thugs} npc#42677 will now drop correctly the item Red Bandana item#58117 and item#58118
DELETE FROM `creature_loot_template` WHERE `entry` = 42677 AND `item` IN (58117,58118);
INSERT INTO `creature_loot_template` (`entry`, `item`, `Chance`, `lootmode`, `groupid`, `mincount`, `maxcount`) VALUES 
(42677, 58117, 12, 1, 0, 1, 1),
(42677, 58118, 12, 1, 0, 1, 1);
/*---------------------------------------------------------------------------------------------------------------*/

