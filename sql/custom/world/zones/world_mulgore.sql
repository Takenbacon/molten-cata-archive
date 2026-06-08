/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: The Restless Earth
DELETE FROM `smart_scripts` WHERE `entryorguid` = 36845 AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (3684500, 3684501) AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(36845, 0, 0, 0, 8, 0, 100, 0, 69453, 0, 0, 0, 87, 3684500, 3684501, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Agitated Earth Spirit - On SpellHit - Call Random Event"),
(3684500, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 33, 39021, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Agitated Earth Spirit - Give KC"),
(3684500, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 2, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Agitated Earth Spirit - Change faction"),
(3684500, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 41, 3000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Agitated Earth Spirit - Forced Despawn"),
(3684501, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Agitated Earth Spirit - Change faction"),
(3684501, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 2, 16, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Agitated Earth Spirit - Change faction");

UPDATE `quest_template` SET `RequiredNpcOrGo1` = 39021 WHERE `ID` = 14491;

DELETE FROM `creature_text` WHERE `entry` = 36845;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(36845, 0, 0, "The spirit is displeased and attacks!", 41, 0, 100, 0, 0, 0, 0, 0, "Agitated Earth Spirit");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Kyle's Gone Missing
DELETE FROM `creature` WHERE `id` = 23616;
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 23616, 1, 215, 222, 1, 1, 1100, 2, -2338.520, -378.221, -8.077, 4.098, 120, 0, 0, 6986, 0, 2, 0, 0, 0);

UPDATE `creature_template` SET `MovementType` = 2 WHERE `entry` = 23616;

DELETE FROM `waypoint_data` WHERE `id` = 2361600;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(2361600, 1, -2343.473, -401.365, -8.645, 0, 0, 1, 0, 0, 0),
(2361600, 2, -2391.637, -440.199, -8.410, 0, 0, 1, 0, 0, 0),
(2361600, 3, -2459.020, -485.801, -9.134, 0, 0, 1, 0, 0, 0),
(2361600, 4, -2391.637, -440.199, -8.410, 0, 0, 1, 0, 0, 0),
(2361600, 5, -2343.473, -401.365, -8.645, 0, 0, 1, 0, 0, 0),
(2361600, 6, -2325.267, -399.023, -8.200, 0, 0, 1, 0, 0, 0),
(2361600, 7, -2315.469, -391.911, -8.675, 0, 0, 1, 0, 0, 0),
(2361600, 8, -2318.724, -373.825, -9.213, 0, 0, 1, 0, 0, 0),
(2361600, 9, -2338.520, -378.221, -8.077, 0, 0, 1, 0, 0, 0);

DELETE FROM `creature_template_path` WHERE `entry` = 23616;
DELETE FROM `creature_path` WHERE `guid` = @GUID + 1;
INSERT INTO `creature_path` VALUES
(@GUID + 1, 2361600);

DELETE FROM `creature_text` WHERE `entry` = 23616;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(23616, 0, 0, "Kyle the Frenzied howls in delight at the sight of his lunch!", 41, 0, 100, 0, 0, 0, 0, 0, "Kyle"),
(23616, 1, 0, "Kyle the Frenzied eats his lunch.", 41, 0, 100, 0, 0, 0, 0, 0, "Kyle"),
(23616, 2, 0, "Kyle the Frenzied thanks you with a special dance.", 41, 0, 100, 0, 0, 0, 0, 0, "Kyle");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Winterhoof Cleansing
UPDATE `quest_template` SET `prevQuestId` = 20440 WHERE `Id` = 24440;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Rite of Wisdom
UPDATE `quest_template` SET `prevQuestId` = 20441 WHERE `Id` = 773;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Supervisor Fizsprocket
DELETE FROM `disables` WHERE `SourceType` = 1 AND `entry` = 765;
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(1, 765, 0, 0, 0, "Supervisor Fizsprocket: DEPRECATED");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: The Venture Co
DELETE FROM `disables` WHERE `SourceType` = 1 AND `entry` = 764;
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(1, 764, 0, 0, 0, "The Venture Co: DEPRECATED");