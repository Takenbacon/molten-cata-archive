/*---------------------------------------------------------------------------------------------------------------*/
/*                                              MAGTHERIDON'S LAIR                                               */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `gameobject_template` WHERE `entry` IN
(
    181713,183847,184634,184635,184636,184637,184638,184639,184653
);
INSERT INTO `gameobject_template` (`entry`,`type`,`displayId`,`name`,`IconName`,`castBarCaption`,`unk1`,`faction`,`flags`,`size`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`data0`,`data1`,`data2`,`data3`,`data4`,`data5`,`data6`,`data7`,`data8`,`data9`,`data10`,`data11`,`data12`,`data13`,`data14`,`data15`,`data16`,`data17`,`data18`,`data19`,`data20`,`data21`,`data22`,`data23`,`AIName`,`ScriptName`,`VerifiedBuild`) VALUES
(184653,0,7208,"Doodad_Hellfire_Raid_FX01","","","",1375,32,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(181713,10,6896,"Manticron Cube","","","",0,48,1.5,0,0,0,0,0,0,0,0,0,1000,0,0,0,0,0,0,30420,0,0,1,0,0,0,0,0,0,0,0,0,0,"","go_manticron_cube",12340),
(183847,0,7093,"Doodad_HF_Mag_door01","","","",1375,32,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184638,0,7206,"Magtheridon Column 000","","","",1375,32,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184635,0,7206,"Magtheridon Column 002","","","",1375,32,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184634,0,7206,"Magtheridon Column 003","","","",1375,32,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184639,0,7206,"Magtheridon Column 001","","","",1375,32,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184636,0,7206,"Magtheridon Column 004","","","",1375,32,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184637,0,7206,"Magtheridon Column 005","","","",1375,32,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723);

DELETE FROM `gameobject` WHERE `map` = 544 AND `zoneId` = 3836;
SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
--  Manticron Cube
(@GUID + 1, 181713, 544, 3836, 3836, 1, 1, 8.89169, -19.392, 0.630908, 2.44346, 0, 0, 0.939693, 0.34202, 900, 100, 1),
(@GUID + 2, 181713, 544, 3836, 3836, 1, 1, -31.7948, 38.3964, 0.630919, -1.20428, 0, 0, 0.566406, -0.824126, 900, 100, 1),
(@GUID + 3, 181713, 544, 3836, 3836, 1, 1, -31.4977, -34.083199, 0.630935, 1.22173, 0, 0, 0.573576, 0.819152, 900, 100, 1),
(@GUID + 4, 181713, 544, 3836, 3836, 1, 1, -54.230202, 2.32818, 0.630945, 0.017453, 0, 0, 0.008727, 0.999962, 900, 100, 1),
(@GUID + 5, 181713, 544, 3836, 3836, 1, 1, 9.39513, 23.238899, 0.630891, -2.49582, 0, 0, 0.948324, -0.317305, 900, 100, 1),
--  Doodad_HF_Mag_door01
(@GUID + 6, 183847, 544, 3836, 3836, 1, 1, -72.586601, 1.559, 0, 3.14159, 0, 0, 1, 0, 900, 100, 0),
--  Magtheridon Column 003
(@GUID + 7, 184634, 544, 3836, 3836, 1, 1, 17.752199, 34.546398, 0.144816, 0.179666, 0, 0, 0.089712, 0.995968, 900, 100, 1),
--  Magtheridon Column 002
(@GUID + 8, 184635, 544, 3836, 3836, 1, 1, 19.0966, -29.277201, 0.133036, -1.26399, 0, 0, -0.590754, 0.806852, 900, 100, 1),
--  Magtheridon Column 004
(@GUID + 9, 184636, 544, 3836, 3836, 1, 1, -30.885201, 46.672298, -0.497104, 1.23468, 0, 0, 0.578867, 0.815422, 900, 100, 1),
--  Magtheridon Column 005
(@GUID + 10, 184637, 544, 3836, 3836, 1, 1, -60.2491, 27.9361, -0.018443, 1.94711, 0, 0, 0.826891, 0.562362, 900, 100, 1),
--  Magtheridon Column 000
(@GUID + 11, 184638, 544, 3836, 3836, 1, 1, -60.820202, -21.926901, -0.03026, 3.08278, 0, 0, 0.999568, 0.029401, 900, 100, 1),
--  Magtheridon Column 001
(@GUID + 12, 184639, 544, 3836, 3836, 1, 1, -29.769899, -43.4445, -0.522461, -2.37604, 0, 0, 0.927631, -0.373497, 900, 100, 1),
--  Doodad_Hellfire_Raid_FX01
(@GUID + 13, 184653, 544, 3836, 3836, 1, 1, 0, 0, 0, 3.14159, 0, 0, 1, 0, 900, 100, 1);

DELETE FROM `creature_template_mount` WHERE `entry` IN
(
    17256,17257,18829
);

DELETE FROM `creature_template_aura` WHERE `entry` IN
(
    17256,17257,18829
);

DELETE FROM `creature_template_path` WHERE `entry` IN
(
    17256,17257,18829
);

DELETE FROM `creature_template_emote` WHERE `entry` IN
(
    17256,17257,18829
);

DELETE FROM `creature_template_bytes` WHERE `entry` IN
(
    17256,17257,18829
);

DELETE FROM `creature_text` WHERE `entry` IN
(
    17256,17257,18829
);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN
(
    17256,17257,18829
);
/*

DELETE FROM `creature_loot_template` WHERE `entry` IN
(
    17256,17257,18829
);
*/

DELETE FROM `creature_template` WHERE `entry` IN
(
    17256,17257,18829
);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `modelid1`, `modelid2`, `modelid3`, `modelid4`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `rank`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `trainer_type`, `trainer_spell`, `trainer_class`, `trainer_race`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `resistance1`, `resistance2`, `resistance3`, `resistance4`, `resistance5`, `resistance6`, `spell1`, `spell2`, `spell3`, `spell4`, `spell5`, `spell6`, `spell7`, `spell8`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `InhabitType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `ExperienceModifier`, `RacialLeader`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `movementId`, `RegenHealth`, `mechanic_immune_mask`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(17256,0,0,0,0,0,9865,9609,0,0,"Hellfire Channeler","","",0,73,73,1,16,0,1,1.14286,1,3,0,2000,2000,1,1,2,32832,2048,0,0,0,0,0,0,7,108,17370,17256,0,0,0,0,0,0,0,30510,30530,30531,0,0,0,0,0,0,0,0,0,"",1,3,1,25.200001,300,1,35,1,0,0,0,0,0,0,0,0,1,617299803,0x00000000,"npc_hellfire_channeler",12340),
(17257,0,0,0,0,0,18527,0,0,0,"Magtheridon","","",0,73,73,1,14,0,1.3,1.14286,1,3,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,3,108,17257,0,0,0,0,0,0,0,0,0,30619,26662,30616,0,0,0,0,0,0,391255,510938,"",0,3,1,444.5,1,1,35,1,0,0,0,0,0,0,0,164,1,619659263,0x00000001,"boss_magtheridon",12340),
(18829,0,0,0,0,0,11440,11438,0,0,"Hellfire Warder","","",0,72,72,1,16,0,1.3,1.14286,1,3,0,2000,2000,1,1,2,32832,2048,0,0,0,0,0,0,7,108,0,0,0,0,0,0,0,0,0,39175,30530,34436,34437,0,0,0,0,0,0,0,0,"SmartAI",1,3,1,22.4,30,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"",12340);

DELETE FROM `creature` WHERE `map` = 544 AND `zoneId` = 3836;
DELETE FROM `creature_formations` WHERE `leaderGUID` NOT IN(SELECT `guid` FROM `creature`);
DELETE FROM `waypoint_data` WHERE `id` NOT IN
(SELECT `path` FROM `creature_path` UNION SELECT `path` FROM `creature_template_path`);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` < 0 AND
-entryorguid NOT IN(SELECT guid FROM creature);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Hellfire Channeler
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 17256, 544, 3836, 3836, 1, 1, 9865, 1, 10.4777, 23.9914, 0.714224, 3.66519, 604800, 0, 0, 152964, 1016100, 0, 0, 0, 0),
(@GUID + 2, 17256, 544, 3836, 3836, 1, 1, 9865, 1, -31.7645, -35.837399, 0.714268, 1.37881, 604800, 0, 0, 152964, 1016100, 0, 0, 0, 0),
(@GUID + 3, 17256, 544, 3836, 3836, 1, 1, 9865, 1, 10.3369, -19.794201, 0.714241, 2.53073, 604800, 0, 0, 152964, 1016100, 0, 0, 0, 0),
(@GUID + 4, 17256, 544, 3836, 3836, 1, 1, 9865, 1, -55.689098, 2.17024, 0.71428, 0.05236, 604800, 0, 0, 152964, 1016100, 0, 0, 0, 0),
(@GUID + 5, 17256, 544, 3836, 3836, 1, 1, 9865, 1, -31.947901, 40.2201, 0.714251, 4.93928, 604800, 0, 0, 152964, 1016100, 0, 0, 0, 0);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (17256);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(17256, 1, 4097);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 17256;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(17256, 1, 11365, 0, 0, 18019);

DELETE FROM `conditions` WHERE `SourceEntry` = 30207 AND `SourceTypeOrReferenceId` = 13;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 30207, 0, 1, 31, 0, 3, 17257, 0, 0, 0, 0, '', "Shadow Grasp Target Entry Condition"),
(13, 1, 30207, 0, 2, 31, 0, 3, 21174, 0, 0, 0, 0, '', "Shadow Grasp Target Entry Condition");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Magtheridon
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 17257, 544, 3836, 3836, 1, 1, 18527, 1, -18.7012, 2.24051, -0.320873, 3.00197, 604800, 0, 0, 3369310, 0, 0, 0, 0, 0);

DELETE FROM `creature_model_info` WHERE `DisplayID` = 18527;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`) VALUES
(18527, 10, 10, 0, 0);

DELETE FROM `creature_aura` WHERE `guid` = @GUID + 1;
INSERT INTO `creature_aura` (`guid`, `aura`) VALUES
(@GUID + 1, 30205);

DELETE FROM `creature_bytes` WHERE `guid` = @GUID + 1;
INSERT INTO `creature_bytes` (`guid`, `index`, `bytes`) VALUES
(@GUID + 1, 1, 4097);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 17257;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(17257, 1, 28365, 0, 0, 18019);

DELETE FROM `creature_text` WHERE `entry` = 17257;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(17257, 0, 0, "How long do you believe your pathetic sorcery can hold me?", 14, 0, 100, 0, 0, 10251, 17343, 0, "Magtheridon - Random"),
(17257, 0, 1, "Away, you mindless parasites! My blood is my own!", 14, 0, 100, 0, 0, 10250, 17342, 0, "Magtheridon - Random"),
(17257, 0, 2, "Illidan is an arrogant fool! I will crush him and reclaim Outland as my own!", 14, 0, 100, 0, 0, 10249, 17341, 0, "Magtheridon - Random"),
(17257, 0, 3, "Vermin! Leeches! Take my blood and choke on it!", 14, 0, 100, 0, 0, 10248, 17340, 0, "Magtheridon - Random"),
(17257, 0, 4, "Wretched, meddling insects! Release me, and perhaps I will grant you a merciful death!", 14, 0, 100, 0, 0, 10247, 17339, 0, "Magtheridon - Random"),
(17257, 0, 5, "My blood will be the end of you!", 14, 0, 100, 0, 0, 10252, 17344, 0, "Magtheridon - Random"),
(17257, 1, 0, "Thank you for releasing me. Now... die!", 14, 0, 100, 0, 0, 10254, 0, 0, "Magtheridon - Aggro"),
(17257, 2, 0, "Not again! Not again...", 14, 0, 100, 0, 0, 10256, 17348, 0, "Magtheridon - Draining"),
(17257, 3, 0, "I... am... unleashed!", 14, 0, 100, 0, 0, 10253, 17346, 0, "Magtheridon - Freed"),
(17257, 4, 0, "Did you think me weak? Soft? Who is the weak one now?", 14, 0, 100, 0, 0, 10255, 17349, 0, "Magtheridon - Slay"),
(17257, 5, 0, "I will not be taken so easily! Let the walls of this prison tremble... and fall!", 14, 0, 100, 0, 0, 10257, 17336, 0, "Magtheridon - Phase 3"),
(17257, 6, 0, "The Legion will consume you all!", 14, 0, 100, 0, 0, 10258, 17347, 0, "Magtheridon - Death"),
(17257, 7, 0, "%s's bonds begin to weaken!", 16, 0, 100, 0, 0, 0, 13689, 0, "Magtheridon - Bonds Weaken");

DELETE FROM `conditions` WHERE `SourceEntry` = 30657 AND `SourceTypeOrReferenceId` = 13;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 7, 30657, 0, 1, 31, 0, 3, 21252, 0, 0, 0, 0, '', "Quake Target Entry Condition");

DELETE FROM `spell_script_names` WHERE `spell_id` = 30658;
INSERT INTO `spell_script_names` VALUES
(30658, "spell_magtheridon_quake");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Hellfire Warder
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 18829, 544, 3836, 3836, 1, 1, 11440, 1, -52.790199, 56.230801, 3.26089, 0.246907, 7200, 0, 0, 132160, 99270, 2, 0, 0, 0),
(@GUID + 2, 18829, 544, 3836, 3836, 1, 1, 11440, 1, -47.973202, 60.5261, 5.79901, 0.249972, 7200, 0, 0, 132160, 99270, 2, 0, 0, 0),
(@GUID + 3, 18829, 544, 3836, 3836, 1, 1, 11440, 1, -55.3381, 61.662998, 3.19827, 0.257027, 7200, 0, 0, 132160, 99270, 2, 0, 0, 0),
(@GUID + 4, 18829, 544, 3836, 3836, 1, 1, 11440, 1, 2.00162, -64.400803, 22.8575, 0.645772, 7200, 0, 0, 132160, 99270, 0, 0, 0, 0),
(@GUID + 5, 18829, 544, 3836, 3836, 1, 1, 11440, 1, -8.90767, 68.376999, 22.6632, 1.16937, 7200, 0, 0, 132160, 99270, 0, 0, 0, 0),
(@GUID + 6, 18829, 544, 3836, 3836, 1, 1, 11440, 1, 6.12531, 69.067802, 22.907499, 2.07694, 7200, 0, 0, 132160, 99270, 0, 0, 0, 0),
(@GUID + 7, 18829, 544, 3836, 3836, 1, 1, 11440, 1, -0.181343, 67.185303, 22.829399, 1.5708, 7200, 0, 0, 132160, 99270, 0, 0, 0, 0),
(@GUID + 8, 18829, 544, 3836, 3836, 1, 1, 11440, 1, 34.3106, 6.95704, 45.123299, 0.017453, 7200, 0, 0, 132160, 99270, 0, 0, 0, 0),
(@GUID + 9, 18829, 544, 3836, 3836, 1, 1, 11440, 1, 36.449299, 2.02954, 45.138699, 0.034907, 7200, 0, 0, 132160, 99270, 0, 0, 0, 0),
(@GUID + 10, 18829, 544, 3836, 3836, 1, 1, 11440, 1, 34.586601, -3.04499, 45.122601, 0.069813, 7200, 0, 0, 132160, 99270, 0, 0, 0, 0),
(@GUID + 11, 18829, 544, 3836, 3836, 1, 1, 11440, 1, 5.55054, -64.083801, 22.9179, 2.86234, 7200, 0, 0, 132160, 99270, 0, 0, 0, 0),
(@GUID + 12, 18829, 544, 3836, 3836, 1, 1, 11440, 1, 2.69777, -60.936001, 22.898399, 4.95674, 7200, 0, 0, 132160, 99270, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (18829);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(18829, 0, 0, 0, 0, 0, 75, 2, 4800, 4800, 18400, 27400, 11, 39175, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hellfire Warder - In Combat - Cast 'Shadow Bolt Volley'"),
(18829, 0, 1, 0, 0, 0, 70, 2, 9000, 9000, 14500, 21500, 11, 34437, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hellfire Warder - In Combat - Cast 'Death Coil'"),
(18829, 0, 2, 0, 0, 0, 75, 2, 3000, 3000, 17000, 18000, 11, 34435, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Hellfire Warder - In Combat - Cast 'Rain of Fire'"),
(18829, 0, 3, 0, 0, 0, 75, 2, 4100, 4100, 20000, 23500, 11, 34436, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Hellfire Warder - In Combat - Cast 'Shadow Burst'"),
(18829, 0, 4, 0, 0, 0, 60, 2, 1400, 1400, 7000, 9000, 11, 34439, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Hellfire Warder - In Combat - Cast 'Unstable Affliction'"),
(18829, 0, 5, 0, 0, 0, 75, 2, 57700, 57700, 50000, 50000, 11, 34441, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hellfire Warder - In Combat - Cast 'Shadow Word: Pain'");

DELETE FROM `creature_bytes` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 12;
INSERT INTO `creature_bytes` (`guid`, `index`, `bytes`) VALUES
(@GUID + 4, 1, 4097),
(@GUID + 5, 1, 4097),
(@GUID + 6, 1, 4097),
(@GUID + 7, 1, 4097),
(@GUID + 8, 1, 4097),
(@GUID + 9, 1, 4097),
(@GUID + 10, 1, 4097),
(@GUID + 11, 1, 4097),
(@GUID + 12, 1, 4097);

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 12;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, -52.138401, 55.7327, 3.49043, 0, 0, 0, 0, 100),
(@GUID + 1, 2, -40.940498, 60.884201, 9.2133, 0, 0, 0, 0, 100),
(@GUID + 1, 3, -15.2454, 64.8395, 22.447701, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 1.3771, 62.479401, 22.8113, 0, 0, 0, 0, 100),
(@GUID + 1, 5, 16.3913, 52.837799, 23.0947, 0, 0, 0, 0, 100),
(@GUID + 1, 6, 24.3307, 41.330101, 31.129499, 0, 0, 0, 0, 100),
(@GUID + 1, 7, 37.073002, 22.909201, 42.922699, 0, 0, 0, 0, 100),
(@GUID + 1, 8, 40.573799, 17.849199, 45.119598, 0, 0, 0, 0, 100),
(@GUID + 1, 9, 27.430401, 35.9925, 34.5229, 0, 0, 0, 0, 100),
(@GUID + 1, 10, 14.6117, 52.279598, 22.9799, 0, 0, 0, 0, 100),
(@GUID + 1, 11, 1.14761, 64.878998, 22.788799, 0, 0, 0, 0, 100),
(@GUID + 1, 12, -15.541, 63.6245, 22.312599, 0, 0, 0, 0, 100),
(@GUID + 1, 13, -37.1306, 60.4842, 11.064, 0, 0, 0, 0, 100),
(@GUID + 1, 14, -50.529202, 56.443802, 4.25248, 0, 0, 0, 0, 100),
(@GUID + 1, 15, -60.2663, 51.554199, 0.093987, 0, 0, 0, 0, 100),
(@GUID + 1, 16, -80.433502, 40.034698, -0.404076, 0, 0, 0, 0, 100),
(@GUID + 1, 17, -84.846901, -21.2955, -0.407463, 0, 0, 0, 0, 100),
(@GUID + 1, 18, -78.545403, -36.596802, -0.170894, 0, 0, 0, 0, 100),
(@GUID + 1, 19, -61.320801, -46.4972, -0.360505, 0, 0, 0, 0, 100),
(@GUID + 1, 20, -40.5863, -56.341999, 9.34526, 0, 0, 0, 0, 100),
(@GUID + 1, 21, -15.0931, -59.903301, 22.5063, 0, 0, 0, 0, 100),
(@GUID + 1, 22, 13.6751, -47.987099, 22.9806, 0, 0, 0, 0, 100),
(@GUID + 1, 23, 20.074699, -39.6656, 28.4988, 0, 0, 0, 0, 100),
(@GUID + 1, 24, 40.6408, -14.3598, 45.122002, 0, 0, 0, 0, 100),
(@GUID + 1, 25, 31.6929, -25.623699, 38.412701, 0, 0, 0, 0, 100),
(@GUID + 1, 26, 14.3495, -47.875401, 22.98, 0, 0, 0, 0, 100),
(@GUID + 1, 27, 8.08049, -54.279301, 22.921301, 0, 0, 0, 0, 100),
(@GUID + 1, 28, -15.8007, -60.0378, 22.2069, 0, 0, 0, 0, 100),
(@GUID + 1, 29, -40.695599, -56.149101, 9.26639, 0, 0, 0, 0, 100),
(@GUID + 1, 30, -61.812, -45.819199, -0.360371, 0, 0, 0, 0, 100),
(@GUID + 1, 31, -78.263496, -36.233601, -0.170903, 0, 0, 0, 0, 100),
(@GUID + 1, 32, -87.949799, 5.63329, -0.405027, 0, 0, 0, 0, 100),
(@GUID + 1, 33, -77.180199, 41.376301, -0.40408, 0, 0, 0, 0, 100),
(@GUID + 1, 34, -62.724201, 49.880798, -0.362047, 0, 0, 0, 0, 100),
(@GUID + 1, 35, -53.482101, 53.9016, 2.72844, 0, 0, 0, 0, 100),
(@GUID + 2, 1, -47.687599, 61.757599, 6.00694, 0, 0, 0, 0, 100),
(@GUID + 2, 2, -35.0341, 64.122299, 12.4271, 0, 0, 0, 0, 100),
(@GUID + 2, 3, -14.4068, 65.818298, 22.554899, 0, 0, 0, 0, 100),
(@GUID + 2, 4, 2.94617, 65.282501, 22.8165, 0, 0, 0, 0, 100),
(@GUID + 2, 5, 17.523001, 54.2421, 22.9834, 0, 0, 0, 0, 100),
(@GUID + 2, 6, 26.483999, 43.058102, 31.1973, 0, 0, 0, 0, 100),
(@GUID + 2, 7, 44.2239, 20.329201, 45.1278, 0, 0, 0, 0, 100),
(@GUID + 2, 8, 38.009102, 28.298401, 41.107498, 0, 0, 0, 0, 100),
(@GUID + 2, 9, 30.5438, 38.1077, 34.779202, 0, 0, 0, 0, 100),
(@GUID + 2, 10, 18.0016, 54.200001, 23.060801, 0, 0, 0, 0, 100),
(@GUID + 2, 11, 7.1581, 66.2798, 22.847799, 0, 0, 0, 0, 100),
(@GUID + 2, 12, -16.3592, 66.320702, 21.9872, 0, 0, 0, 0, 100),
(@GUID + 2, 13, -31.6591, 65.891296, 14.1795, 0, 0, 0, 0, 100),
(@GUID + 2, 14, -45.588501, 62.8797, 7.07028, 0, 0, 0, 0, 100),
(@GUID + 2, 15, -63.1609, 53.6987, -0.356382, 0, 0, 0, 0, 100),
(@GUID + 2, 16, -79.076401, 41.816898, -0.13699, 0, 0, 0, 0, 100),
(@GUID + 2, 17, -88.899399, 27.5091, -0.408763, 0, 0, 0, 0, 100),
(@GUID + 2, 18, -92.663803, 2.13451, -0.405162, 0, 0, 0, 0, 100),
(@GUID + 2, 19, -88.4142, -21.535, -0.408314, 0, 0, 0, 0, 100),
(@GUID + 2, 20, -79.370201, -37.9175, -0.124915, 0, 0, 0, 0, 100),
(@GUID + 2, 21, -65.674698, -48.486698, -0.361496, 0, 0, 0, 0, 100),
(@GUID + 2, 22, -49.090801, -56.5928, 5.29949, 0, 0, 0, 0, 100),
(@GUID + 2, 23, -15.7499, -63.367699, 22.2544, 0, 0, 0, 0, 100),
(@GUID + 2, 24, -40.525902, -59.5811, 9.76631, 0, 0, 0, 0, 100),
(@GUID + 2, 25, -63.981602, -49.196602, -0.356333, 0, 0, 0, 0, 100),
(@GUID + 2, 26, -79.377197, -37.073502, -0.14055, 0, 0, 0, 0, 100),
(@GUID + 2, 27, -91.256599, -15.5546, -0.408259, 0, 0, 0, 0, 100),
(@GUID + 2, 28, -89.941101, 12.7402, -0.406718, 0, 0, 0, 0, 100),
(@GUID + 2, 29, -79.3424, 42.209202, -0.212393, 0, 0, 0, 0, 100),
(@GUID + 2, 30, -62.636299, 52.7593, -0.357293, 0, 0, 0, 0, 100),
(@GUID + 2, 31, -48.785599, 60.268398, 5.38581, 0, 0, 0, 0, 100),
(@GUID + 3, 1, -55.234001, 60.508499, 2.99863, 0, 0, 0, 0, 100),
(@GUID + 3, 2, -37.715099, 66.1987, 11.4115, 0, 0, 0, 0, 100),
(@GUID + 3, 3, -14.9284, 68.751099, 22.5529, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 20.810101, 57.270199, 22.990499, 0, 0, 0, 0, 100),
(@GUID + 3, 5, 26.8489, 48.706001, 28.9105, 0, 0, 0, 0, 100),
(@GUID + 3, 6, 47.221401, 22.5543, 45.1353, 0, 0, 0, 0, 100),
(@GUID + 3, 7, 38.5798, 32.621101, 39.619301, 0, 0, 0, 0, 100),
(@GUID + 3, 8, 20.041201, 57.377102, 22.9918, 0, 0, 0, 0, 100),
(@GUID + 3, 9, 2.31412, 72.540398, 22.746901, 0, 0, 0, 0, 100),
(@GUID + 3, 10, -16.014799, 70.391998, 22.164801, 0, 0, 0, 0, 100),
(@GUID + 3, 11, -42.893101, 66.590401, 8.8977, 0, 0, 0, 0, 100),
(@GUID + 3, 12, -64.754601, 57.998501, -0.145019, 0, 0, 0, 0, 100),
(@GUID + 3, 13, -81.132004, 42.338001, -0.340041, 0, 0, 0, 0, 100),
(@GUID + 3, 14, -95.6278, 0.14971, -0.405304, 0, 0, 0, 0, 100),
(@GUID + 3, 15, -80.919098, -38.867699, -0.170906, 0, 0, 0, 0, 100),
(@GUID + 3, 16, -65.398499, -52.528599, -0.353556, 0, 0, 0, 0, 100),
(@GUID + 3, 17, -48.827599, -60.467499, 5.80386, 0, 0, 0, 0, 100),
(@GUID + 3, 18, -15.2278, -66.200104, 22.4984, 0, 0, 0, 0, 100),
(@GUID + 3, 19, 21.2852, -52.670799, 23.0739, 0, 0, 0, 0, 100),
(@GUID + 3, 20, 46.664001, -18.4289, 45.135502, 0, 0, 0, 0, 100),
(@GUID + 3, 21, 21.374001, -53.3218, 22.990299, 0, 0, 0, 0, 100),
(@GUID + 3, 22, -15.51, -66.444, 22.380501, 0, 0, 0, 0, 100),
(@GUID + 3, 23, -44.0308, -62.317699, 8.29794, 0, 0, 0, 0, 100),
(@GUID + 3, 24, -65.640503, -52.402901, -0.352717, 0, 0, 0, 0, 100),
(@GUID + 3, 25, -80.933701, -37.721401, -0.404019, 0, 0, 0, 0, 100),
(@GUID + 3, 26, -94.746002, 10.1514, -0.409091, 0, 0, 0, 0, 100),
(@GUID + 3, 27, -80.018303, 43.611698, -0.404083, 0, 0, 0, 0, 100),
(@GUID + 3, 28, -65.038399, 58.448399, -0.154763, 0, 0, 0, 0, 100),
(@GUID + 3, 29, -56.2019, 63.268902, 3.1689, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 12;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 18829;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(18829, 1, 13751, 0, 0, 18019);

