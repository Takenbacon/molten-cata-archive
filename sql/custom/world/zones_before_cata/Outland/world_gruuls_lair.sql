/*---------------------------------------------------------------------------------------------------------------*/
/*                                                 GRUUL'S LAIR                                                  */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `gameobject_template` WHERE `entry` IN
(
    184468,184662
);
INSERT INTO `gameobject_template` (`entry`,`type`,`displayId`,`name`,`IconName`,`castBarCaption`,`unk1`,`faction`,`flags`,`size`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`data0`,`data1`,`data2`,`data3`,`data4`,`data5`,`data6`,`data7`,`data8`,`data9`,`data10`,`data11`,`data12`,`data13`,`data14`,`data15`,`data16`,`data17`,`data18`,`data19`,`data20`,`data21`,`data22`,`data23`,`AIName`,`ScriptName`,`VerifiedBuild`) VALUES
(184468,0,7090,"Doodad_Portcullis_Gronn01","","","",0,36,1,0,0,0,0,0,0,0,0,196608,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",0),
(184662,0,7090,"Doodad_Portcullis_Gronn02","","","",0,36,0.87,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340);

DELETE FROM `gameobject` WHERE `map` = 565 AND `zoneId` = 3923;
SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
--  Doodad_Portcullis_Gronn01
(@GUID + 1, 184468, 565, 3923, 3923, 1, 1, 99.434998, 249.472, 17.34, 3.14767, 0, 0, 0.999735, -0.023035, 180, 100, 1),
--  Doodad_Portcullis_Gronn02
(@GUID + 2, 184662, 565, 3923, 3923, 1, 1, 170.223007, 369.13501, 18, 4.61647, 0, 0, 0.740194, -0.672393, 180, 100, 0);

DELETE FROM `creature_template_mount` WHERE `entry` IN
(
    18831,18832,18834,18835,18836,19044,19389,21350
);

DELETE FROM `creature_template_aura` WHERE `entry` IN
(
    18831,18832,18834,18835,18836,19044,19389,21350
);

DELETE FROM `creature_template_path` WHERE `entry` IN
(
    18831,18832,18834,18835,18836,19044,19389,21350
);

DELETE FROM `creature_template_emote` WHERE `entry` IN
(
    18831,18832,18834,18835,18836,19044,19389,21350
);

DELETE FROM `creature_template_bytes` WHERE `entry` IN
(
    18831,18832,18834,18835,18836,19044,19389,21350
);

DELETE FROM `creature_text` WHERE `entry` IN
(
    18831,18832,18834,18835,18836,19044,19389,21350
);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN
(
    18831,18832,18834,18835,18836,19044,19389,21350
);
/*

DELETE FROM `creature_loot_template` WHERE `entry` IN
(
    18831,18832,18834,18835,18836,19044,19389,21350
);
*/

DELETE FROM `creature_template` WHERE `entry` IN
(
    18831,18832,18834,18835,18836,19044,19389,21350
);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `modelid1`, `modelid2`, `modelid3`, `modelid4`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `rank`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `trainer_type`, `trainer_spell`, `trainer_class`, `trainer_race`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `resistance1`, `resistance2`, `resistance3`, `resistance4`, `resistance5`, `resistance6`, `spell1`, `spell2`, `spell3`, `spell4`, `spell5`, `spell6`, `spell7`, `spell8`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `InhabitType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `ExperienceModifier`, `RacialLeader`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `movementId`, `RegenHealth`, `mechanic_immune_mask`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(21350,0,0,0,0,0,20241,0,0,0,"Gronn-Priest","","",0,72,72,1,45,0,1.71,1.14286,1,1,0,2000,1900,1,1,2,0,2048,0,0,0,0,0,0,7,72,21350,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,9894,12926,"SmartAI",1,3,1,28,15,1,24.950001,1,0,0,0,0,0,0,0,164,1,0,0x00000000,"",12340),
(18835,0,0,0,0,0,12472,0,0,0,"Kiggler the Crazed","","",0,73,73,1,45,0,2.5,1.14286,1,3,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,76,0,0,0,0,0,0,0,0,0,33237,33175,33173,36152,0,0,0,0,0,0,0,0,"",1,3,1,35,30,1,26,1,0,0,0,0,0,0,0,164,1,617299803,0x00000001,"boss_kiggler_the_crazed",12340),
(18831,0,0,0,0,0,18649,0,0,0,"High King Maulgar","Lord of the Ogres","",0,73,73,1,45,0,2.5,1.14286,1,3,0,2300,1701,1,1,1,0,2048,0,0,0,0,0,0,7,76,18831,0,0,0,0,0,0,0,0,28168,33230,33238,16508,0,0,0,0,0,0,255222,311938,"",1,3,1,70,1,1,37.5,1,0,0,0,0,0,0,0,164,1,617299803,0x00000001,"boss_high_king_maulgar",12340),
(18836,0,0,0,0,0,11585,0,0,0,"Blindeye the Seer","","",0,73,73,1,45,0,2.5,1.14286,1,3,0,2000,1701,1,1,2,0,2048,0,0,0,0,0,0,7,76,0,0,0,0,0,0,0,0,0,30991,30992,33152,0,0,0,0,0,0,0,0,0,"",1,3,1,35,20,1,6.55,1,0,0,0,0,0,0,0,164,1,617299803,0x00000001,"boss_blindeye_the_seer",12340),
(18834,0,0,0,0,0,20195,0,0,0,"Olm the Summoner","","",0,73,73,1,45,0,2.5,1.14286,1,3,0,2000,1701,1,1,2,0,2048,0,0,0,0,0,0,7,76,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",1,3,1,35,30,1,16,1,0,0,0,0,0,0,0,164,1,617299803,0x00000001,"boss_olm_the_summoner",12340),
(18832,0,0,0,0,0,20194,0,0,0,"Krosh Firehand","","",0,73,73,1,45,0,2.5,1.14286,1,3,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,76,0,0,0,0,0,0,0,0,0,33051,33054,33061,0,0,0,0,0,0,0,0,0,"",1,3,1,35,30,1,16,1,0,0,0,0,0,0,0,164,1,617299803,0x00000001,"boss_krosh_firehand",12340),
(19389,0,0,0,0,0,18356,0,0,0,"Lair Brute","","",0,72,72,1,45,0,1.71,1.14286,1,1,0,2000,1900,1,1,1,0,2048,0,0,0,0,0,0,7,72,19389,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,12444,16256,"SmartAI",1,3,1,28,1,1,28.75,1,0,0,0,0,0,0,0,164,1,0,0x00000000,"",12340),
(19044,0,0,0,0,0,18698,0,0,0,"Gruul the Dragonkiller","","",0,73,73,1,16,0,2,1.14286,1,3,0,2000,1701,1,1,1,0,2048,0,0,0,0,0,0,7,76,19044,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,280755,366638,"",1,3,1,315,1,1,24.4,1,0,31750,0,0,0,0,0,210,1,617299803,0x00000101,"boss_gruul",12340);

DELETE FROM `creature` WHERE `map` = 565 AND `zoneId` = 3923;
DELETE FROM `creature_formations` WHERE `leaderGUID` NOT IN(SELECT `guid` FROM `creature`);
DELETE FROM `waypoint_data` WHERE `id` NOT IN
(SELECT `path` FROM `creature_path` UNION SELECT `path` FROM `creature_template_path`);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` < 0 AND
-entryorguid NOT IN(SELECT guid FROM creature);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  High King Maulgar
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 18831, 565, 3923, 3923, 1, 1, 0, 1, 145.785995, 190.979004, -11.5417, 3.68118, 604800, 0, 0, 530600, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 18831;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(18831, 0, 0, "Gronn are the real power in Outland!", 14, 0, 100, 0, 0, 11367, 20066, 0, "maulgar SAY_AGGRO"),
(18831, 1, 0, "You will not defeat the hand of Gruul!", 14, 0, 100, 0, 0, 11368, 20067, 0, "maulgar SAY_ENRAGE"),
(18831, 2, 0, "You won\'t kill next one so easy.", 14, 0, 100, 0, 0, 11369, 20068, 0, "maulgar SAY_OGRE_DEATH1"),
(18831, 2, 1, "Pah! Does not prove anything!", 14, 0, 100, 0, 0, 11370, 20069, 0, "maulgar SAY_OGRE_DEATH2"),
(18831, 2, 2, "I\'m not afraid of you!", 14, 0, 100, 0, 0, 11371, 20070, 0, "maulgar SAY_OGRE_DEATH3"),
(18831, 2, 3, "Good, now you fight me!", 14, 0, 100, 0, 0, 11372, 20071, 0, "maulgar SAY_OGRE_DEATH4"),
(18831, 3, 0, "You not so tough after all!", 14, 0, 100, 0, 0, 11373, 20072, 0, "maulgar SAY_SLAY1"),
(18831, 3, 1, "%s laughs.", 14, 0, 100, 0, 0, 11374, 20073, 0, "maulgar SAY_SLAY2"),
(18831, 3, 2, "Maulgar is king!", 14, 0, 100, 0, 0, 11375, 20074, 0, "maulgar SAY_SLAY3"),
(18831, 4, 0, "Gruul... will crush you.", 14, 0, 100, 0, 0, 11376, 20075, 0, "maulgar SAY_DEATH");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 18831;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(18831, 1, 14586, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Krosh Firehand
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 18832, 565, 3923, 3923, 1, 1, 0, 1, 146.227005, 174.240997, -10.7911, 3.37409, 3600, 0, 0, 212450, 101610, 0, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 18832;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(18832, 1, 20718, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Olm the Summoner
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 18834, 565, 3923, 3923, 1, 1, 0, 1, 147.272995, 182.561996, -10.8629, 3.22328, 3600, 0, 0, 212450, 101610, 0, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 18834;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(18834, 1, 13698, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Kiggler the Crazed
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 18835, 565, 3923, 3923, 1, 1, 0, 1, 139.087997, 204.214996, -9.33075, 3.85875, 3600, 0, 0, 212450, 101610, 0, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 18835;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(18835, 1, 13750, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Blindeye the Seer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 18836, 565, 3923, 3923, 1, 1, 0, 1, 142.018997, 198.360001, -10.3485, 3.64425, 3600, 0, 0, 212450, 67740, 0, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 18836;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(18836, 1, 14092, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Gruul the Dragonkiller
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 19044, 565, 3923, 3923, 1, 1, 0, 0, 239.919006, 359.057007, -4.65222, 3.01282, 604800, 0, 0, 2387700, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 19044;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(19044, 0, 0, "Come.... and die.", 14, 0, 100, 0, 0, 11355, 20116, 0, "gruul SAY_AGGRO"),
(19044, 1, 0, "Scurry.", 14, 0, 100, 0, 0, 11356, 20117, 0, "gruul SAY_SLAM1"),
(19044, 1, 1, "No escape.", 14, 0, 100, 0, 0, 11357, 20118, 0, "gruul SAY_SLAM2"),
(19044, 2, 0, "Stay.", 14, 0, 100, 0, 0, 11358, 20119, 0, "gruul SAY_SHATTER1"),
(19044, 2, 1, "Beg for life.", 14, 0, 100, 0, 0, 11359, 20120, 0, "gruul SAY_SHATTER2"),
(19044, 3, 0, "No more.", 14, 0, 100, 0, 0, 11360, 20121, 0, "gruul SAY_SLAY1"),
(19044, 3, 1, "Unworthy.", 14, 0, 100, 0, 0, 11361, 20122, 0, "gruul SAY_SLAY2"),
(19044, 3, 2, "Die.", 14, 0, 100, 0, 0, 11362, 20123, 0, "gruul SAY_SLAY3"),
(19044, 4, 0, "Aaargh...", 14, 0, 100, 0, 0, 11363, 0, 0, "gruul SAY_DEATH"),
(19044, 5, 0, "%s grows in size!", 16, 0, 100, 0, 0, 0, 18790, 0, "gruul EMOTE_GROW");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Lair Brute
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 19389, 565, 3923, 3923, 1, 1, 0, 1, 121.425003, 353.773987, 5.57, 3.99279, 3600, 0, 0, 206640, 0, 2, 0, 0, 0),
(@GUID + 2, 19389, 565, 3923, 3923, 1, 1, 0, 1, 71.595703, 132.589996, -7.95167, 4.43263, 3600, 0, 0, 206640, 0, 2, 0, 0, 0),
(@GUID + 3, 19389, 565, 3923, 3923, 1, 1, 0, 1, 172.649002, 366.046997, 0.48433, 2.92957, 3600, 0, 0, 206640, 0, 0, 0, 0, 0),
(@GUID + 4, 19389, 565, 3923, 3923, 1, 1, 0, 1, 125.596001, 348.752991, 6.45195, 4.19147, 3600, 0, 0, 206640, 0, 0, 0, 0, 0),
(@GUID + 5, 19389, 565, 3923, 3923, 1, 1, 0, 1, 109.885002, 283.227997, 2.01115, 4.39862, 3600, 0, 0, 206640, 0, 0, 0, 0, 0),
(@GUID + 6, 19389, 565, 3923, 3923, 1, 1, 0, 1, 97.259804, 285.684998, 1.92696, 4.6146, 3600, 0, 0, 206640, 0, 0, 0, 0, 0),
(@GUID + 7, 19389, 565, 3923, 3923, 1, 1, 0, 1, 113.293999, 354.382996, 3.60133, 4.55668, 3600, 0, 0, 206640, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (19389);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(19389, 0, 0, 0, 0, 0, 100, 2, 5700, 10500, 8300, 22500, 11, 39171, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Lair Brute - In Combat - Cast 'Mortal Strike'"),
(19389, 0, 1, 0, 0, 0, 100, 2, 17600, 18100, 27100, 34200, 11, 24193, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Lair Brute - In Combat - Cast 'Charge'"),
(19389, 0, 2, 0, 0, 0, 100, 2, 4100, 15300, 6100, 16000, 11, 39174, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Lair Brute - In Combat - Cast 'Cleave'");

DELETE FROM `creature_template_bytes` WHERE `entry` IN (19389);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(19389, 1, 4097);

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 7;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 143.095993, 365.850006, 3.89015, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 166.695999, 366.562988, 1.354, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 143.095993, 365.850006, 3.89015, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 121.425003, 353.773987, 5.57, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 65.624802, 89.872498, -4.76471, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 71.595703, 132.589996, -7.95167, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 7;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 19389;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(19389, 1, 5289, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Gronn-Priest
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21350, 565, 3923, 3923, 1, 1, 0, 1, 104.295998, 288.764008, 1.34641, 4.5584, 3600, 0, 0, 165200, 49635, 2, 0, 0, 0),
(@GUID + 2, 21350, 565, 3923, 3923, 1, 1, 0, 1, 79.552597, 133.903, -7.64774, 3.29974, 3600, 0, 0, 165200, 49635, 0, 0, 0, 0),
(@GUID + 3, 21350, 565, 3923, 3923, 1, 1, 0, 1, 177.063995, 370.781006, 0.472787, 3.12199, 3600, 0, 0, 165200, 49635, 0, 0, 0, 0),
(@GUID + 4, 21350, 565, 3923, 3923, 1, 1, 0, 1, 174.850006, 359.627014, -0.64406, 2.83139, 3600, 0, 0, 165200, 49635, 0, 0, 0, 0),
(@GUID + 5, 21350, 565, 3923, 3923, 1, 1, 0, 1, 67.420403, 140.244003, -7.49576, 4.8234, 3600, 0, 0, 165200, 49635, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21350);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21350, 0, 0, 0, 0, 0, 60, 2, 7500, 7500, 20000, 25000, 11, 36678, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gronn-Priest - In Combat - Cast 'Heal' (No Repeat) (Dungeon)"),
(21350, 0, 1, 0, 0, 0, 75, 2, 2000, 2000, 20000, 23000, 11, 36679, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gronn-Priest - In Combat - Cast 'Renew' (No Repeat) (Dungeon)"),
(21350, 0, 2, 0, 0, 0, 85, 2, 6000, 6000, 15000, 15000, 11, 22884, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Gronn-Priest - In Combat - Cast 'Psychic Scream' (No Repeat) (Dungeon)");

DELETE FROM `creature_template_bytes` WHERE `entry` IN (21350);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(21350, 1, 4097);

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 5;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 115.983002, 347.001007, 4.26726, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 104.295998, 288.764008, 1.34641, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 5;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21350;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21350, 1, 12421, 0, 0, 18019);

/* Damage Buff */
UPDATE `creature_template` SET `DamageModifier` = 20.8 WHERE `entry` = 18832;
UPDATE `creature_template` SET `DamageModifier` = 20.8 WHERE `entry` = 18834;
UPDATE `creature_template` SET `DamageModifier` = 33.8 WHERE `entry` = 18835;
UPDATE `creature_template` SET `DamageModifier` = 8.515 WHERE `entry` = 18836;
UPDATE `creature_template` SET `DamageModifier` = 37.375 WHERE `entry` = 19389;
UPDATE `creature_template` SET `DamageModifier` = 32.435 WHERE `entry` = 21350;

/* Bossess Health and Damage Buff */
-- High King Maulgar
UPDATE `creature_template` SET `DamageModifier` = 48.75 WHERE `entry` = 18831;
-- Gruul the Dragonkiller
UPDATE `creature_template` SET `DamageModifier` = 31.72 WHERE `entry` = 19044;

