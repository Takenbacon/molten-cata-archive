/*---------------------------------------------------------------------------------------------------------------*/
/*                                              THE FORGE OF SOULS                                               */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `gameobject_template` WHERE `entry` IN
(
    196391,196392,201600,201960,201961
);
INSERT INTO `gameobject_template` (`entry`,`type`,`displayId`,`name`,`IconName`,`castBarCaption`,`unk1`,`faction`,`flags`,`size`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`data0`,`data1`,`data2`,`data3`,`data4`,`data5`,`data6`,`data7`,`data8`,`data9`,`data10`,`data11`,`data12`,`data13`,`data14`,`data15`,`data16`,`data17`,`data18`,`data19`,`data20`,`data21`,`data22`,`data23`,`AIName`,`ScriptName`,`VerifiedBuild`) VALUES
(196391,31,8196,"Doodad_InstanceNewPortal_Purple01","","","",0,0,2.72,0,0,0,0,0,0,632,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340),
(201960,31,8197,"Doodad_InstanceNewPortal_Purple_Skull02","","","",0,0,1.57,0,0,0,0,0,0,658,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340),
(196392,31,8197,"Doodad_InstanceNewPortal_Purple_Skull01","","","",0,0,2.72,0,0,0,0,0,0,632,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340),
(201600,5,9195,"Crucible Brazier","","","",0,0,3.5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340),
(201961,31,8196,"Doodad_InstanceNewPortal_Purple02","","","",0,0,1.57,0,0,0,0,0,0,658,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340);

DELETE FROM `gameobject` WHERE `map` = 632 AND `zoneId` = 4809 AND `guid` NOT IN (SELECT DISTINCT `guid` FROM game_event_gameobject);
SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
--  Doodad_InstanceNewPortal_Purple01
(@GUID + 1, 196391, 632, 4809, 4809, 3, 1, 4925.100098, 2170.290039, 641.94397, 2.04489, 0, 0, -0.325568, 0.945519, 6000, 100, 1),
--  Doodad_InstanceNewPortal_Purple_Skull01
(@GUID + 2, 196392, 632, 4809, 4809, 3, 1, 4925.100098, 2170.290039, 641.94397, 2.04489, 0, 0, -0.325568, 0.945519, 6000, 100, 1),
--  Crucible Brazier
(@GUID + 3, 201600, 632, 4809, 4809, 3, 1, 5672.200195, 2520.550049, 709.107971, -0.610864, 0, 0, 0, 1, 6000, 100, 1),
--  Doodad_InstanceNewPortal_Purple_Skull02
(@GUID + 4, 201960, 632, 4809, 4809, 3, 1, 5684.100098, 2536.370117, 716.859009, -2.23116, 0, 0, -0.325568, 0.945519, 6000, 100, 1),
--  Doodad_InstanceNewPortal_Purple02
(@GUID + 5, 201961, 632, 4809, 4809, 3, 1, 5684.100098, 2536.370117, 716.859009, -2.23116, 0, 0, -0.325568, 0.945519, 6000, 100, 1);

DELETE FROM `creature_template_mount` WHERE `entry` IN
(
    2110,14881,36478,36497,36499,36502,36508,36516,36522,36551,36564,36620,36666,36967,
    37094,37583,37596,37779,37569,36498,37568,37677,37567,37565,37564,38193,37566,37563,
    37608,37797
);

DELETE FROM `creature_template_aura` WHERE `entry` IN
(
    2110,14881,36478,36497,36499,36502,36508,36516,36522,36551,36564,36620,36666,36967,
    37094,37583,37596,37779,37569,36498,37568,37677,37567,37565,37564,38193,37566,37563,
    37608,37797
);

DELETE FROM `creature_template_path` WHERE `entry` IN
(
    2110,14881,36478,36497,36499,36502,36508,36516,36522,36551,36564,36620,36666,36967,
    37094,37583,37596,37779,37569,36498,37568,37677,37567,37565,37564,38193,37566,37563,
    37608,37797
);

DELETE FROM `creature_template_emote` WHERE `entry` IN
(
    2110,14881,36478,36497,36499,36502,36508,36516,36522,36551,36564,36620,36666,36967,
    37094,37583,37596,37779,37569,36498,37568,37677,37567,37565,37564,38193,37566,37563,
    37608,37797
);

DELETE FROM `creature_template_bytes` WHERE `entry` IN
(
    2110,14881,36478,36497,36499,36502,36508,36516,36522,36551,36564,36620,36666,36967,
    37094,37583,37596,37779,37569,36498,37568,37677,37567,37565,37564,38193,37566,37563,
    37608,37797
);

DELETE FROM `creature_text` WHERE `entry` IN
(
    2110,14881,36478,36497,36499,36502,36508,36516,36522,36551,36564,36620,36666,36967,
    37094,37583,37596,37779,37569,36498,37568,37677,37567,37565,37564,38193,37566,37563,
    37608,37797
);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN
(
    2110,14881,36478,36497,36499,36502,36508,36516,36522,36551,36564,36620,36666,36967,
    37094,37583,37596,37779,37569,36498,37568,37677,37567,37565,37564,38193,37566,37563,
    37608,37797
);

DELETE FROM `creature` WHERE `map` = 632 AND `zoneId` = 4809;
DELETE FROM `creature_formations` WHERE `leaderGUID` NOT IN(SELECT `guid` FROM `creature`);
DELETE FROM `waypoint_data` WHERE `id` NOT IN
(SELECT `path` FROM `creature_path` UNION SELECT `path` FROM `creature_template_path`);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` < 0 AND
-entryorguid NOT IN(SELECT guid FROM creature);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Black Rat
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 2110, 632, 4809, 4809, 3, 1, 1141, 0, 5263.450195, 2158.679932, 652.880981, 4.36381, 86400, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 2110, 632, 4809, 4809, 3, 1, 1141, 0, 4951.950195, 2268.51001, 638.775024, 3.67789, 86400, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 2110, 632, 4809, 4809, 3, 1, 1141, 0, 5438.470215, 2456.139893, 706.023987, 4.98272, 86400, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 2110, 632, 4809, 4809, 3, 1, 1141, 0, 5339.930176, 2467.929932, 686.366028, 0.99781, 86400, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 2110, 632, 4809, 4809, 3, 1, 1141, 0, 5521.27002, 2566.969971, 706.059998, 4.12831, 86400, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 2110, 632, 4809, 4809, 3, 1, 1141, 0, 5214.209961, 2157.620117, 652.445007, 0.05109, 86400, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 2110, 632, 4809, 4809, 3, 1, 1141, 0, 5171.209961, 2132.149902, 652.270996, 6.10537, 86400, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 2110, 632, 4809, 4809, 3, 1, 1141, 0, 5577.470215, 2420.659912, 705.85199, 2.71392, 86400, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 9, 2110, 632, 4809, 4809, 3, 1, 1141, 0, 4909.149902, 2199.340088, 638.732971, 2.79548, 86400, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (2110);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(2110, 1, 4097);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Spider
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 14881, 632, 4809, 4809, 3, 1, 2536, 0, 5391.830078, 2435.149902, 694.567993, 3.24042, 86400, 0, 0, 8, 0, 0, 0, 0, 0),
(@GUID + 2, 14881, 632, 4809, 4809, 3, 1, 2536, 0, 5575.620117, 2425.830078, 705.85199, 5.60289, 86400, 0, 0, 8, 0, 0, 0, 0, 0),
(@GUID + 3, 14881, 632, 4809, 4809, 3, 1, 9829, 0, 5001.060059, 2181.23999, 638.866028, 5.12723, 86400, 0, 0, 8, 0, 0, 0, 0, 0),
(@GUID + 4, 14881, 632, 4809, 4809, 3, 1, 1160, 0, 5047.22998, 2134.399902, 650.638977, 5.7802, 86400, 0, 0, 8, 0, 0, 0, 0, 0),
(@GUID + 5, 14881, 632, 4809, 4809, 3, 1, 1160, 0, 5600.279785, 2429.610107, 705.85199, 3.98854, 86400, 0, 0, 8, 0, 0, 0, 0, 0);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (14881);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(14881, 1, 1);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Soulguard Watchman
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 36478, 632, 4809, 4809, 3, 1, 30269, 1, 5343.5, 2451.439941, 686.366028, 2.73427, 86400, 0, 0, 75600, 0, 2, 0, 0, 0),
(@GUID + 2, 36478, 632, 4809, 4809, 3, 1, 30269, 1, 5253.109863, 2529.320068, 676.518005, 4.49242, 86400, 0, 0, 75600, 0, 2, 0, 0, 0),
(@GUID + 3, 36478, 632, 4809, 4809, 3, 1, 30269, 1, 5211.870117, 2203.100098, 655.671021, 1.73282, 86400, 0, 0, 75600, 0, 2, 0, 0, 0),
(@GUID + 4, 36478, 632, 4809, 4809, 3, 1, 30269, 1, 4948.859863, 2219.709961, 638.817017, 3.14159, 86400, 0, 0, 75600, 0, 0, 0, 0, 0),
(@GUID + 5, 36478, 632, 4809, 4809, 3, 1, 30269, 1, 5207.919922, 2202.5, 655.627014, 1.73264, 86400, 0, 0, 75600, 0, 0, 0, 0, 0),
(@GUID + 6, 36478, 632, 4809, 4809, 3, 1, 30269, 1, 5345.069824, 2455.110107, 686.369995, 2.73418, 86400, 0, 0, 75600, 0, 0, 0, 0, 0),
(@GUID + 7, 36478, 632, 4809, 4809, 3, 1, 30269, 1, 5249.209961, 2530.169922, 676.656006, 4.4926, 86400, 0, 0, 75600, 0, 0, 0, 0, 0),
(@GUID + 8, 36478, 632, 4809, 4809, 3, 1, 30269, 1, 4941.029785, 2234.76001, 638.817017, 4.08407, 86400, 0, 0, 75600, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 36478;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(36478, 0, 0, "%s goes into a frenzy!", 16, 0, 100, 0, 0, 0, 38630, 0, "Soulguard Watchman");

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (36478,37569);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36478, 0, 0, 0, 0, 0, 50, 6, 0, 10000, 16000, 20000, 11, 69056, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Watchman - In Combat - Cast 'Shroud of Runes'"),
(36478, 0, 1, 2, 0, 2, 100, 6, 0, 2000, 30000, 35000, 11, 69053, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Watchman - In Combat - Cast 'Unholy Rage' (Dungeon) (Phase 2)"),
(36478, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Watchman - In Combat - Say Line 0 (Dungeon)"),
(36478, 0, 3, 0, 4, 0, 100, 6, 0, 0, 0, 0, 39, 20, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Watchman - On Aggro - Call For Help (Dungeon)"),
(36478, 0, 4, 0, 2, 0, 100, 7, 0, 50, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Watchman - On 50% HP - Set Phase 2");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 8;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 5343.490234, 2451.449951, 686.370972, 0, 0, 2000, 0, 100),
(@GUID + 1, 2, 5378.410156, 2432.820068, 692.093994, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 5416.899902, 2443.120117, 699.455994, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 5436.709961, 2454.300049, 705.838989, 0, 0, 0, 0, 100),
(@GUID + 1, 5, 5454.459961, 2471.790039, 705.994995, 0, 0, 2000, 0, 100),
(@GUID + 1, 6, 5436.709961, 2454.300049, 705.838989, 0, 0, 0, 0, 100),
(@GUID + 1, 7, 5416.899902, 2443.120117, 699.455994, 0, 0, 0, 0, 100),
(@GUID + 1, 8, 5378.410156, 2432.820068, 692.093994, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 5252.25, 2530.560059, 676.41803, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 5248.899902, 2519.100098, 677.960999, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 5248.040039, 2501.689941, 677.960999, 0, 0, 0, 0, 100),
(@GUID + 2, 4, 5254.240234, 2483.820068, 677.960999, 0, 0, 3000, 0, 100),
(@GUID + 2, 5, 5248.040039, 2501.689941, 677.960999, 0, 0, 0, 0, 100),
(@GUID + 2, 6, 5248.899902, 2519.100098, 677.960999, 0, 0, 0, 0, 100),
(@GUID + 2, 7, 5252.25, 2530.560059, 676.41803, 0, 0, 0, 0, 100),
(@GUID + 2, 8, 5258.910156, 2538.699951, 675.229004, 0, 0, 2000, 0, 100),
(@GUID + 2, 9, 5258.629883, 2538.25, 675.229004, 0, 0, 0, 0, 100),
(@GUID + 3, 1, 5212.540039, 2202.5, 655.580017, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 5207.52002, 2230.659912, 659.947998, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 5200.680176, 2266.399902, 665.429016, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 5196.47998, 2279.469971, 665.429016, 0, 0, 0, 0, 100),
(@GUID + 3, 5, 5200.680176, 2266.399902, 665.429016, 0, 0, 0, 0, 100),
(@GUID + 3, 6, 5207.52002, 2230.659912, 659.947998, 0, 0, 0, 0, 100),
(@GUID + 3, 7, 5216.180176, 2184.629883, 652.802002, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 8;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 36478;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(36478, 1, 52011, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Bronjahm
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 36497, 632, 4809, 4809, 3, 1, 30226, 1, 5297.310059, 2506.459961, 686.151001, 3.24631, 86400, 0, 0, 539240, 166760, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 36497;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(36497, 0, 0, "Finally, a captive audience!", 14, 0, 100, 0, 0, 16595, 38486, 0, "bronjham SAY_AGGRO"),
(36497, 1, 0, "Fodder for the engine.", 14, 0, 100, 0, 0, 16596, 38490, 0, "bronjham SAY_SLAY_1"),
(36497, 1, 1, "Another soul to strengthen the host!", 14, 0, 100, 0, 0, 16597, 38491, 0, "bronjham SAY_SLAY_2"),
(36497, 2, 0, "The Devourer awaits...", 14, 0, 100, 0, 0, 16598, 38487, 0, "bronjham SAY_DEATH"),
(36497, 3, 0, "The vortex of the harvested calls to you!", 14, 0, 100, 0, 0, 16599, 38488, 0, "bronjham SAY_SOUL_STORM"),
(36497, 4, 0, "I will sever your soul from your body!", 14, 0, 100, 0, 0, 16600, 38489, 0, "bronjham SAY_CORRUPT_SOUL");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 36497;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(36497, 1, 49363, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Soulguard Reaper
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 36499, 632, 4809, 4809, 3, 1, 30178, 1, 5049.430176, 2143.320068, 649.567993, 1.11701, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0),
(@GUID + 2, 36499, 632, 4809, 4809, 3, 1, 30178, 1, 5134.790039, 2290.830078, 665.512024, 2.51327, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0),
(@GUID + 3, 36499, 632, 4809, 4809, 3, 1, 30178, 1, 5130.290039, 2307.51001, 666.39801, 3.9968, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0),
(@GUID + 4, 36499, 632, 4809, 4809, 3, 1, 30151, 1, 5236.689941, 2414.72998, 671.784973, 5.77704, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0),
(@GUID + 5, 36499, 632, 4809, 4809, 3, 1, 30178, 1, 5024.430176, 2157.73999, 641.119019, 0.645772, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0),
(@GUID + 6, 36499, 632, 4809, 4809, 3, 1, 30178, 1, 5231.560059, 2433.199951, 671.784973, 2.51327, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (36499,37568);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36499, 0, 0, 0, 1, 0, 100, 7, 0, 0, 0, 0, 11, 68797, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Reaper - Out of Combat - Cast 'Soulguard Channel' (Dungeon)"),
(36499, 0, 1, 0, 0, 0, 100, 6, 5000, 6000, 7000, 9000, 11, 69058, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Soulguard Reaper - In Combat - Cast 'Shadow Lance' (Dungeon)"),
(36499, 0, 2, 0, 0, 0, 100, 2, 7000, 9000, 8000, 10000, 11, 69060, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Soulguard Reaper - In Combat - Cast 'Frost Nova' (Dungeon)"),
(36499, 0, 3, 0, 0, 0, 100, 4, 7000, 9000, 8000, 10000, 11, 70209, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Soulguard Reaper - In Combat - Cast 'Frost Nova' (Dungeon)"),
(36499, 0, 4, 0, 4, 0, 100, 6, 0, 0, 0, 0, 39, 30, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Reaper - On Aggro - Call For Help (Dungeon)");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 36499;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(36499, 1, 49654, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Devourer of Souls
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 36502, 632, 4809, 4809, 3, 1, 30148, 0, 5661.75, 2507.389893, 708.911987, 4.08407, 86400, 0, 0, 647088, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 36502;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(36502, 0, 0, "You dare look upon the host of souls? I SHALL DEVOUR YOU WHOLE!", 14, 0, 100, 0, 0, 16884, 38012, 0, "devoureur SAY_FACE_ANGER_AGGRO"),
(36502, 0, 1, "You dare look upon the host of souls? I SHALL DEVOUR YOU WHOLE!", 14, 0, 100, 0, 0, 16890, 38012, 0, "devoureur SAY_FACE_DESIRE_AGGRO"),
(36502, 1, 0, "Damnation!", 14, 0, 100, 0, 0, 16885, 38548, 0, "devoureur SAY_FACE_ANGER_SLAY_1"),
(36502, 1, 1, "Doomed for eternity!", 14, 0, 100, 0, 0, 16886, 38549, 0, "devoureur SAY_FACE_ANGER_SLAY_2"),
(36502, 2, 0, "Damnation!", 14, 0, 100, 0, 0, 16896, 38548, 0, "devoureur SAY_FACE_SORROW_SLAY_1"),
(36502, 2, 1, "Doomed for eternity!", 14, 0, 100, 0, 0, 16897, 38549, 0, "devoureur SAY_FACE_SORROW_SLAY_2"),
(36502, 3, 0, "Damnation!", 14, 0, 100, 0, 0, 16891, 38548, 0, "devoureur SAY_FACE_DESIRE_SLAY_1"),
(36502, 3, 1, "Doomed for eternity!", 14, 0, 100, 0, 0, 16892, 38549, 0, "devoureur SAY_FACE_DESIRE_SLAY_2"),
(36502, 4, 0, "The swell of souls will not be abated! You only delay the inevitable.", 14, 0, 100, 0, 0, 16887, 38547, 0, "devoureur SAY_FACE_ANGER_DEATH"),
(36502, 4, 1, "The swell of souls will not be abated! You only delay the inevitable.", 14, 0, 100, 0, 0, 16898, 38547, 0, "devoureur SAY_FACE_SORROW_DEATH"),
(36502, 4, 2, "The swell of souls will not be abated! You only delay the inevitable.", 14, 0, 100, 0, 0, 16893, 38547, 0, "devoureur SAY_FACE_DESIRE_DEATH"),
(36502, 5, 0, "%s casts |cFFFFFF00Mirrored Soul!|r", 41, 0, 100, 0, 0, 0, 37368, 0, "devoureur EMOTE_MIRRORED_SOUL"),
(36502, 6, 0, "%s begins to |cFFFF0000Unleash Souls!|r", 41, 0, 100, 0, 0, 0, 36659, 0, "devoureur EMOTE_UNLEASH_SOUL"),
(36502, 7, 0, "SUFFERING! ANGUISH! CHAOS! RISE AND FEED!", 14, 0, 100, 0, 0, 16888, 38019, 0, "devoureur SAY_FACE_ANGER_UNLEASH_SOUL"),
(36502, 7, 1, "SUFFERING! ANGUISH! CHAOS! RISE AND FEED!", 14, 0, 100, 0, 0, 16899, 38019, 0, "devoureur SAY_FACE_SORROW_UNLEASH_SOUL"),
(36502, 7, 2, "SUFFERING! ANGUISH! CHAOS! RISE AND FEED!", 14, 0, 100, 0, 0, 16894, 38019, 0, "devoureur SAY_FACE_DESIRE_UNLEASH_SOUL"),
(36502, 8, 0, "%s begins to cast Wailing Souls!", 41, 0, 100, 0, 0, 0, 36658, 0, "devoureur EMOTE_WAILING_SOUL"),
(36502, 9, 0, "Stare into the abyss and see your end.", 14, 0, 100, 0, 0, 16889, 38020, 0, "devoureur SAY_FACE_ANGER_WAILING_SOUL"),
(36502, 9, 1, "Stare into the abyss and see your end.", 14, 0, 100, 0, 0, 16895, 38020, 0, "devoureur SAY_FACE_DESIRE_WAILING_SOUL");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Soulguard Beam Focus Target
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 36508, 632, 4809, 4809, 3, 1, 11686, 0, 5194.080078, 2450.530029, 639.265991, 4.43314, 86400, 0, 0, 42, 0, 0, 0, 0, 0),
(@GUID + 2, 36508, 632, 4809, 4809, 3, 1, 11686, 0, 5051.529785, 2163.590088, 621.22699, 0.05236, 86400, 0, 0, 42, 0, 0, 0, 0, 0),
(@GUID + 3, 36508, 632, 4809, 4809, 3, 1, 11686, 0, 5108.160156, 2290.100098, 652.948975, 4.43314, 86400, 0, 0, 42, 0, 0, 0, 0, 0),
(@GUID + 4, 36508, 632, 4809, 4809, 3, 1, 11686, 0, 5256.379883, 2400.040039, 648.833008, 5.89921, 86400, 0, 0, 42, 0, 0, 0, 0, 0);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (36508);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(36508, 0, 33554432),
(36508, 1, 1);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Soulguard Animator
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 36516, 632, 4809, 4809, 3, 1, 30168, 1, 5164.600098, 2339.47998, 668.244019, 0.698132, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0),
(@GUID + 2, 36516, 632, 4809, 4809, 3, 1, 30168, 1, 5244.319824, 2564.969971, 675.312012, 5.48033, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0),
(@GUID + 3, 36516, 632, 4809, 4809, 3, 1, 30268, 1, 5175.049805, 2143.929932, 652.35498, 4.38078, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0),
(@GUID + 4, 36516, 632, 4809, 4809, 3, 1, 30168, 1, 5185.279785, 2340.879883, 668.244019, 2.53073, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0),
(@GUID + 5, 36516, 632, 4809, 4809, 3, 1, 30169, 1, 5328.910156, 2575.790039, 675.312012, 4.06662, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0),
(@GUID + 6, 36516, 632, 4809, 4809, 3, 1, 30168, 1, 5266.609863, 2540.889893, 675.312012, 2.25148, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0),
(@GUID + 7, 36516, 632, 4809, 4809, 3, 1, 30169, 1, 5165.089844, 2120.25, 652.35498, 1.0472, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0),
(@GUID + 8, 36516, 632, 4809, 4809, 3, 1, 30268, 1, 5316.950195, 2549.840088, 675.312012, 1.20428, 86400, 0, 0, 81900, 15976, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (36516,37567);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36516, 0, 0, 0, 1, 0, 100, 7, 1000, 1000, 1000, 1000, 11, 68834, 0, 0, 0, 0, 0, 9, 36522, 1, 15, 0, 0, 0, 0, "Soulguard Animator - Out of Combat - Cast 'Soulguard Channel Beam02' (Dungeon)"),
(36516, 0, 1, 0, 0, 1, 100, 6, 20000, 25000, 20000, 25000, 11, 69562, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Animator - In Combat - Cast 'Raise Dead' (Dungeon)"),
(36516, 0, 2, 0, 0, 0, 100, 6, 7000, 9000, 9000, 11000, 11, 69131, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Soulguard Animator - In Combat - Cast 'Soul Sickness' (Dungeon)"),
(36516, 0, 3, 0, 0, 0, 100, 6, 9000, 11000, 7000, 9000, 11, 69128, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Soulguard Animator - In Combat - Cast 'Soul Siphon' (Dungeon)"),
(36516, 0, 4, 0, 0, 0, 100, 2, 4000, 5000, 3500, 4500, 11, 69068, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Soulguard Animator - In Combat - Cast 'Shadow Bolt' (Dungeon)"),
(36516, 0, 5, 0, 0, 0, 100, 4, 4000, 5000, 3500, 4500, 11, 70208, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Soulguard Animator - In Combat - Cast 'Shadow Bolt' (Dungeon)"),
(36516, 0, 6, 7, 4, 0, 100, 6, 0, 0, 0, 0, 39, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Animator - On Aggro - Call For Help (Dungeon)"),
(36516, 0, 7, 0, 61, 0, 100, 6, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Animator - On Aggro - Set Event Phase 1 (Dungeon)"),
(36516, 0, 8, 9, 38, 0, 100, 7, 0, 2, 0, 0, 45, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Animator - On Data Set 0 2 - Set Data 0 0 (No Repeat) (Dungeon)"),
(36516, 0, 9, 0, 61, 0, 100, 6, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Animator - On Data Set 0 2 - Set Event Phase 2 (No Repeat) (Dungeon)"),
(36516, 0, 10, 11, 38, 0, 100, 7, 0, 3, 0, 0, 45, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Animator - On Data Set 0 3 - Set Data 0 0 (No Repeat) (Dungeon)"),
(36516, 0, 11, 0, 61, 0, 100, 6, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Animator - On Data Set 0 3 - Set Event Phase 1 (No Repeat) (Dungeon)");

DELETE FROM `spell_script_names` WHERE `spell_id` = 69131;
INSERT INTO `spell_script_names` VALUES
(69131, "spell_soul_sickness");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 36516;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(36516, 1, 52010, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Soul Horror
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 36522, 632, 4809, 4809, 3, 1, 22701, 0, 5256.790039, 2552.379883, 675.312012, 4.32842, 86400, 0, 0, 75600, 0, 0, 0, 0, 0),
(@GUID + 2, 36522, 632, 4809, 4809, 3, 1, 22701, 0, 5321.839844, 2561.850098, 675.312012, 5.20108, 86400, 0, 0, 75600, 0, 0, 0, 0, 0),
(@GUID + 3, 36522, 632, 4809, 4809, 3, 1, 22701, 0, 5174.470215, 2348.919922, 668.244019, 3.26377, 86400, 0, 0, 75600, 0, 0, 0, 0, 0),
(@GUID + 4, 36522, 632, 4809, 4809, 3, 1, 22701, 0, 5167.850098, 2130.76001, 652.270996, 3.38266, 86400, 0, 0, 75600, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (36522,37565);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36522, 0, 0, 0, 0, 0, 100, 2, 5000, 6000, 5000, 6000, 11, 69088, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Soul Horror - In Combat - Cast 'Soul Strike' (No Repeat) (Dungeon)"),
(36522, 0, 1, 0, 0, 0, 100, 4, 5000, 6000, 5000, 6000, 11, 70211, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Soul Horror - In Combat - Cast 'Soul Strike' (No Repeat) (Dungeon)"),
(36522, 0, 4, 0, 4, 0, 100, 6, 0, 0, 0, 0, 39, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soul Horror - On Aggro - Call For Help (No Repeat) (Dungeon)");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Spiteful Apparition
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 36551, 632, 4809, 4809, 3, 1, 25942, 0, 5414.790039, 2447.139893, 698.742004, 3.12365, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 2, 36551, 632, 4809, 4809, 3, 1, 25942, 0, 4955.930176, 2246.48999, 638.84198, 4.34893, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 3, 36551, 632, 4809, 4809, 3, 1, 25942, 0, 5218.109863, 2172.909912, 652.531006, 2.02187, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 4, 36551, 632, 4809, 4809, 3, 1, 25942, 0, 5120.580078, 2350.600098, 668.161011, 5.09885, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 5, 36551, 632, 4809, 4809, 3, 1, 25942, 0, 5261.740234, 2463.100098, 677.960022, 2.33989, 86400, 20, 0, 1, 0, 1, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (36551,37564);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36551, 0, 0, 1, 25, 0, 100, 6, 0, 0, 0, 0, 11, 69105, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spiteful Apparition - On Reset - Cast 'Soul Horror Visual' (Dungeon)"),
(36551, 0, 1, 2, 61, 0, 100, 6, 0, 0, 0, 0, 11, 69136, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spiteful Apparition - On Reset - Cast 'Spiteful Apparition Visual' (Dungeon)"),
(36551, 0, 2, 0, 61, 0, 100, 6, 0, 0, 0, 0, 11, 41253, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spiteful Apparition - On Reset - Cast 'Greater Invisibility' (Dungeon)"),
(36551, 0, 3, 0, 10, 0, 100, 6, 0, 10, 3000, 4000, 28, 41253, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spiteful Apparition - Within 0-10 Range Out of Combat LoS - Remove Aura 'Greater Invisibility' (Dungeon)"),
(36551, 0, 4, 0, 0, 0, 100, 2, 7000, 9000, 7000, 9000, 11, 68895, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Spiteful Apparition - In Combat - Cast 'Spite' (Normal)"),
(36551, 0, 5, 0, 0, 0, 100, 4, 7000, 9000, 7000, 9000, 11, 70212, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Spiteful Apparition - In Combat - Cast 'Spite' (Heroic)");

DELETE FROM `creature_template_bytes` WHERE `entry` IN (36551,37564);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(36551, 1, 1);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Soulguard Bonecaster
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 36564, 632, 4809, 4809, 3, 1, 30270, 0, 5016.379883, 2154.330078, 640.112976, 2.28766, 86400, 0, 0, 94500, 3994, 2, 0, 0, 0),
(@GUID + 2, 36564, 632, 4809, 4809, 3, 1, 30270, 0, 5142.259766, 2283.030029, 665.429016, 1.55812, 86400, 0, 0, 94500, 3994, 2, 0, 0, 0),
(@GUID + 3, 36564, 632, 4809, 4809, 3, 1, 30270, 0, 5181.870117, 2359.080078, 668.244019, 3.76991, 86400, 0, 0, 94500, 3994, 0, 0, 0, 0),
(@GUID + 4, 36564, 632, 4809, 4809, 3, 1, 30270, 0, 5240.899902, 2427.550049, 671.784973, 0.226893, 86400, 0, 0, 94500, 3994, 0, 0, 0, 0),
(@GUID + 5, 36564, 632, 4809, 4809, 3, 1, 30270, 0, 5179.939941, 2126.870117, 652.270996, 3.2287, 86400, 0, 0, 94500, 3994, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (36564,38193);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36564, 0, 0, 0, 1, 0, 100, 7, 1000, 1000, 1000, 1000, 11, 68834, 0, 0, 0, 0, 0, 9, 36522, 1, 15, 0, 0, 0, 0, "Soulguard Bonecaster - Out of Combat - Cast 'Soulguard Channel Beam02' (No Repeat) (Dungeon)"),
(36564, 0, 1, 0, 0, 4, 100, 6, 20000, 25000, 20000, 25000, 11, 69562, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - In Combat - Cast 'Raise Dead' (No Repeat) (Dungeon)"),
(36564, 0, 2, 0, 0, 0, 100, 2, 5000, 7000, 6000, 8000, 11, 69080, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - In Combat - Cast 'Bone Volley' (No Repeat) (Dungeon)"),
(36564, 0, 3, 0, 0, 0, 100, 4, 5000, 7000, 6000, 8000, 11, 70206, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - In Combat - Cast 'Bone Volley' (No Repeat) (Dungeon)"),
(36564, 0, 4, 0, 0, 0, 100, 2, 5000, 7000, 7000, 9000, 11, 69069, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - In Combat - Cast 'Shield of Bones' (No Repeat) (Dungeon)"),
(36564, 0, 5, 0, 0, 0, 100, 4, 5000, 7000, 7000, 9000, 11, 70207, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - In Combat - Cast 'Shield of Bones' (No Repeat) (Dungeon)"),
(36564, 0, 6, 0, 25, 0, 100, 6, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - On Reset - Set Event Phase 1 (No Repeat) (Dungeon)"),
(36564, 0, 7, 0, 38, 1, 100, 6, 0, 1, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - On Data Set 0 1 - Set Event Phase 2 (No Repeat) (Dungeon)"),
(36564, 0, 8, 0, 1, 2, 100, 7, 0, 0, 0, 0, 11, 68797, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - Out of Combat - Cast 'Soulguard Channel' (No Repeat) (Dungeon)"),
(36564, 0, 9, 10, 4, 0, 100, 6, 0, 0, 0, 0, 39, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - On Aggro - Call For Help (Dungeon)"),
(36564, 0, 10, 0, 61, 0, 100, 6, 0, 0, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - On Aggro - Set Event Phase 3 (Dungeon)"),
(36564, 0, 11, 12, 38, 0, 100, 7, 0, 2, 0, 0, 45, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - On Data Set 0 2 - Set Data 0 0 (No Repeat) (Dungeon)"),
(36564, 0, 12, 0, 61, 0, 100, 6, 0, 0, 0, 0, 22, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - On Data Set 0 2 - Set Event Phase 4 (No Repeat) (Dungeon)"),
(36564, 0, 13, 14, 38, 0, 100, 7, 0, 3, 0, 0, 45, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - On Data Set 0 3 - Set Data 0 0 (No Repeat) (Dungeon)"),
(36564, 0, 14, 0, 61, 0, 100, 6, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Bonecaster - On Data Set 0 3 - Set Event Phase 2 (No Repeat) (Dungeon)");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 5;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 5016.089844, 2154.830078, 639.952026, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 5027.069824, 2145.25, 644.179993, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 5039.129883, 2138.649902, 648.007019, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 5027.069824, 2145.25, 644.179993, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 5142.209961, 2282.600098, 665.429016, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 5145.169922, 2294.73999, 665.429016, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 5140.910156, 2306.060059, 665.429016, 0, 0, 0, 0, 100),
(@GUID + 2, 4, 5133.470215, 2315.389893, 666.812988, 0, 0, 0, 0, 100),
(@GUID + 2, 5, 5140.910156, 2306.060059, 665.429016, 0, 0, 0, 0, 100),
(@GUID + 2, 6, 5145.169922, 2294.73999, 665.429016, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 5;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Soulguard Adept
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 36620, 632, 4809, 4809, 3, 1, 30242, 1, 5158.319824, 2133.77002, 652.35498, 0, 86400, 0, 0, 65520, 35256, 0, 0, 0, 0),
(@GUID + 2, 36620, 632, 4809, 4809, 3, 1, 30240, 1, 5162.509766, 2354.949951, 668.244019, 5.35816, 86400, 0, 0, 65520, 35256, 0, 0, 0, 0),
(@GUID + 3, 36620, 632, 4809, 4809, 3, 1, 30240, 1, 5136.799805, 2297.300049, 665.512024, 2.74017, 86400, 0, 0, 65520, 35256, 0, 0, 0, 0),
(@GUID + 4, 36620, 632, 4809, 4809, 3, 1, 30240, 1, 5034.669922, 2150.51001, 644.835022, 0.750492, 86400, 0, 0, 65520, 35256, 0, 0, 0, 0),
(@GUID + 5, 36620, 632, 4809, 4809, 3, 1, 30240, 1, 5222.140137, 2425.179932, 671.784973, 2.67035, 86400, 0, 0, 65520, 35256, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (36620,37566);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36620, 0, 0, 0, 1, 0, 100, 7, 1000, 1000, 1000, 1000, 11, 68834, 0, 0, 0, 0, 0, 9, 36522, 1, 15, 0, 0, 0, 0, "Soulguard Adept - Out of Combat - Cast 'Soulguard Channel Beam02' (No Repeat) (Dungeon)"),
(36620, 0, 1, 0, 0, 4, 100, 6, 20000, 25000, 20000, 25000, 11, 69562, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - In Combat - Cast 'Raise Dead' (No Repeat) (Dungeon)"),
(36620, 0, 2, 0, 0, 0, 100, 2, 7000, 8000, 3500, 4500, 11, 69068, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - In Combat - Cast 'Shadow Bolt' (No Repeat) (Dungeon)"),
(36620, 0, 3, 0, 0, 0, 100, 4, 7000, 8000, 3500, 4500, 11, 70208, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - In Combat - Cast 'Shadow Bolt' (No Repeat) (Dungeon)"),
(36620, 0, 4, 0, 0, 0, 100, 2, 6000, 7000, 8000, 10000, 11, 69066, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - In Combat - Cast 'Drain Life' (No Repeat) (Dungeon)"),
(36620, 0, 5, 0, 0, 0, 100, 4, 6000, 7000, 8000, 10000, 11, 70213, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - In Combat - Cast 'Drain Life' (No Repeat) (Dungeon)"),
(36620, 0, 6, 0, 74, 0, 100, 2, 0, 60, 18000, 22000, 11, 69564, 1, 0, 0, 0, 0, 9, 0, 0, 40, 0, 0, 0, 0, "Soulguard Adept - In Combat - Cast 'Shadow Mend' (No Repeat) (Dungeon)"),
(36620, 0, 7, 0, 74, 0, 100, 4, 0, 60, 18000, 22000, 11, 70205, 1, 0, 0, 0, 0, 9, 0, 0, 40, 0, 0, 0, 0, "Soulguard Adept - In Combat - Cast 'Shadow Mend' (No Repeat) (Dungeon)"),
(36620, 0, 8, 0, 25, 0, 100, 6, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - On Reset - Set Event Phase 1 (No Repeat) (Dungeon)"),
(36620, 0, 9, 0, 38, 1, 100, 6, 0, 1, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - On Data Set 0 1 - Set Event Phase 2 (No Repeat) (Dungeon)"),
(36620, 0, 10, 0, 1, 2, 100, 7, 0, 0, 0, 0, 11, 68797, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - Out of Combat - Cast 'Soulguard Channel' (No Repeat) (Dungeon)"),
(36620, 0, 11, 12, 4, 0, 100, 6, 0, 0, 0, 0, 39, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - On Aggro - Call For Help (Dungeon)"),
(36620, 0, 12, 0, 61, 0, 100, 6, 0, 0, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - On Aggro - Set Event Phase 3 (Dungeon)"),
(36620, 0, 13, 14, 38, 0, 100, 7, 0, 2, 0, 0, 45, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - On Data Set 0 2 - Set Data 0 0 (No Repeat) (Dungeon)"),
(36620, 0, 14, 0, 61, 0, 100, 6, 0, 0, 0, 0, 22, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - On Data Set 0 2 - Set Event Phase 4 (No Repeat) (Dungeon)"),
(36620, 0, 15, 16, 38, 0, 100, 7, 0, 3, 0, 0, 45, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - On Data Set 0 3 - Set Data 0 0 (No Repeat) (Dungeon)"),
(36620, 0, 16, 0, 61, 0, 100, 6, 0, 0, 0, 0, 22, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Soulguard Adept - On Data Set 0 3 - Set Event Phase 3 (No Repeat) (Dungeon)");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 36620;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(36620, 1, 49709, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Spectral Warden
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 36666, 632, 4809, 4809, 3, 1, 30283, 0, 5574.279785, 2429.22998, 705.85199, 2.4892, 86400, 0, 0, 163800, 0, 2, 0, 0, 0),
(@GUID + 2, 36666, 632, 4809, 4809, 3, 1, 30283, 0, 5515.52002, 2473.120117, 705.85199, 5.59384, 86400, 0, 0, 163800, 0, 2, 0, 0, 0),
(@GUID + 3, 36666, 632, 4809, 4809, 3, 1, 30283, 0, 5503.810059, 2540.649902, 706.007019, 0.869454, 86400, 0, 0, 163800, 0, 2, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (36666,37563);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(36666, 0, 0, 0, 25, 0, 100, 6, 0, 0, 0, 0, 11, 69144, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spectral Warden - On Reset - Cast 'Shadowform'"),
(36666, 0, 1, 0, 0, 0, 100, 6, 5000, 6000, 9000, 10000, 11, 69633, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Spectral Warden - In Combat - Cast 'Veil of Shadow'"),
(36666, 0, 2, 0, 0, 0, 100, 2, 9000, 11000, 5000, 6000, 11, 69633, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Spectral Warden - In Combat - Cast 'Veil of Shadow'"),
(36666, 0, 3, 0, 0, 0, 100, 6, 9000, 11000, 5000, 6000, 11, 69148, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Spectral Warden - In Combat - Cast 'Wail of Souls'");

DELETE FROM `creature_template_bytes` WHERE `entry` IN (36666,37563);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(36666, 1, 1);

DELETE FROM `creature_bytes` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 3;
INSERT INTO `creature_bytes` (`guid`, `index`, `bytes`) VALUES
(@GUID + 1, 0, 1),
(@GUID + 2, 0, 1),
(@GUID + 3, 0, 1);

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 3;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 5574.089844, 2429.209961, 705.85199, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 5563.370117, 2436.77002, 705.85199, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 5552.709961, 2444.800049, 705.85199, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 5589.410156, 2417.100098, 705.85199, 0, 0, 5000, 0, 100),
(@GUID + 1, 5, 5618.549805, 2452.48999, 705.854004, 0, 0, 0, 0, 100),
(@GUID + 1, 6, 5589.410156, 2417.100098, 705.85199, 0, 0, 2000, 0, 100),
(@GUID + 2, 1, 5516.27002, 2473.080078, 705.853027, 0, 0, 2000, 0, 100),
(@GUID + 2, 2, 5532.189941, 2460.97998, 705.853027, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 5516.27002, 2473.080078, 705.853027, 0, 0, 0, 0, 100),
(@GUID + 2, 4, 5484.490234, 2497.149902, 705.984009, 0, 0, 3000, 0, 100),
(@GUID + 3, 1, 5526.009766, 2569.75, 706.002991, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 5517.790039, 2556.27002, 706.002991, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 5497.140137, 2532.790039, 706.002991, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 5483.640137, 2513.22998, 706.004028, 0, 0, 0, 0, 100),
(@GUID + 3, 5, 5501.399902, 2540.25, 706.004028, 0, 0, 3000, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 3;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Spiteful Apparition (Ambient)
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5354, 2638.469971, 708.054993, 4.59733, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 2, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5265.569824, 2432.02002, 701.377014, 3.63718, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 3, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5191.390137, 2458.25, 678.255981, 2.81074, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 4, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5025.560059, 2267.169922, 666.945984, 5.4152, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 5, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5413.089844, 2511.570068, 694.297974, 2.76239, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 6, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5157.799805, 2174.139893, 658.492004, 3.24658, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 7, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 4972.640137, 2333.050049, 695.10199, 5.66443, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 8, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5171.490234, 2256.110107, 690.679993, 2.60054, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 9, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5101.850098, 2381.800049, 677.781982, 1.08128, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 10, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5162.140137, 2210.959961, 655.807007, 0.994582, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 11, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5404.629883, 2546.050049, 706.27301, 1.59983, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 12, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5428.77002, 2526.850098, 734.169006, 1.01224, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 13, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5044.100098, 2190.929932, 624.692993, 3.42614, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 14, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5114.319824, 2181.379883, 735.398987, 4.05162, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 15, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5235.990234, 2378.540039, 677.893005, 4.02475, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 16, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5031.669922, 2238.560059, 613.426025, 1.41738, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 17, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5247.089844, 2246.199951, 681.309998, 0.789253, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 18, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5362.609863, 2475.090088, 714.913025, 3.94789, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 19, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5073.600098, 2310.550049, 637.73999, 4.86644, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 20, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5225.549805, 2446.530029, 727.687012, 2.98576, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 21, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5279.5, 2565.98999, 697.721985, 1.833, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 22, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5215.509766, 2518.889893, 708.463013, 2.37365, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 23, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5134.459961, 2258.570068, 741.955994, 5.86101, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 24, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5235.439941, 2595.77002, 678.036011, 3.88626, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 25, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5210.600098, 2521.639893, 662.434021, 2.37365, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 26, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5162.160156, 2410.600098, 684.487976, 4.17406, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 27, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5076.569824, 2282.360107, 673.323975, 0.583281, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 28, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5347.450195, 2416.959961, 723.416992, 3.322, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 29, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 4998.160156, 2317.449951, 634.666992, 4.193, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 30, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5474.359863, 2570.860107, 713.153015, 1.35076, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 31, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5096.129883, 2221.459961, 615.609009, 3.92608, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 32, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5093.970215, 2248.389893, 690.171997, 1.82974, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 33, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5369.609863, 2516.830078, 675.416992, 5.45565, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 34, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5506.080078, 2603.179932, 741.34198, 5.76592, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 35, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5374.470215, 2572.129883, 688.075012, 4.58622, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 36, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5432.680176, 2552.590088, 737.890991, 5.14535, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 37, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5039.120117, 2308.719971, 656.117981, 4.40159, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 38, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5228.939941, 2324.840088, 674.002991, 6.09975, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 39, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5168.149902, 2450.600098, 691.870972, 0.988097, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 40, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5052.899902, 2258.77002, 704.163025, 4.19035, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 41, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5271.910156, 2394.939941, 691.614014, 4.70573, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 42, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5063.379883, 2266.25, 624.213013, 5.3183, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 43, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5084.379883, 2161.77002, 632.497009, 6.23749, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 44, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5245.200195, 2250.040039, 662.45697, 6.19976, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 45, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5222.990234, 2385.939941, 720.648987, 1.55245, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 46, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5158.459961, 2206.310059, 664.419006, 5.81372, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 47, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5068.52002, 2336.459961, 736.596008, 4.67301, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 48, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5221.459961, 2457.090088, 628.685974, 4.96214, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 49, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5125.799805, 2380.649902, 673.578979, 0.97391, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 50, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5326.910156, 2410.159912, 700.288025, 0.583039, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 51, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5023.410156, 2286.469971, 625.741028, 4.75018, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 52, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5467.779785, 2594.5, 712.015991, 0.525133, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 53, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5275.640137, 2414.310059, 660.484985, 0.004732, 86400, 20, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 54, 36967, 632, 4809, 4809, 3, 1, 25942, 0, 5301.649902, 2620.080078, 698.33197, 5.21633, 86400, 20, 0, 1, 0, 1, 0, 0, 0);

DELETE FROM `creature_template_aura` WHERE `entry` IN (36967);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(36967, 69658),
(36967, 69663);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (36967);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(36967, 1, 1);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Crucible of Souls
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 37094, 632, 4809, 4809, 3, 1, 30822, 0, 5672.290039, 2520.689941, 713.439026, 0.959931, 86400, 0, 0, 12600, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (37094);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37094, 0, 0, 1, 8, 0, 0, 0, 69922, 0, 0, 0, 11, 70663, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Crucible of Souls - On Spellhit 'Temper Quel'Delar' - Cast 'Shadow Nova'"),
(37094, 0, 1, 0, 61, 0, 0, 0, 69922, 0, 0, 0, 11, 69956, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Crucible of Souls - On Spellhit 'Temper Quel'Delar' - Cast 'Return Tempered Quel'Delar'");

DELETE FROM `creature_template_aura` WHERE `entry` IN (37094);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(37094, 69859);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (37094);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(37094, 1, 1);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Dark Ranger Kalira
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 37583, 632, 4809, 4809, 3, 1, 30686, 1, 4902.830078, 2212.830078, 638.817017, 0.349066, 86400, 0, 0, 75600, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (37583,37608);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37583, 0, 0, 0, 0, 0, 100, 2, 0, 0, 2300, 3900, 11, 31942, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Ranger Kalira - In Combat CMC - Cast 'Multi-Shot' (Normal Dungeon)"),
(37583, 0, 1, 0, 0, 0, 100, 4, 0, 0, 2300, 3900, 11, 31942, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Ranger Kalira - In Combat CMC - Cast 'Multi-Shot' (Heroic Dungeon)");

DELETE FROM `creature_template_bytes` WHERE `entry` IN (37583,37608);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(37583, 1, 2);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 37583;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(37583, 1, 34284, 34284, 34269, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Lady Sylvanas Windrunner
DELETE FROM `creature` WHERE `id` = 37597;
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 37596, 632, 4809, 4809, 3, 1, 28213, 1, 4899.97998, 2208.159912, 638.817017, 0.349066, 86400, 0, 0, 6972500, 85160, 0, 0, 0, 0),
(@GUID + 2, 37597, 632, 4809, 4809, 3, 1, 30867, 1, 4899.97998, 2208.159912, 638.817017, 0.349066, 86400, 0, 0, 6972500, 85160, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 37596;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(37596, 0, 0, "The Argent Crusade and the Knights of the Ebon Blade have assaulted the gates of the Icecrown Citadel and are preparing for a massive attack upon the Scourge. Our mission is a bit more subtle, but equally as important.", 12, 0, 100, 0, 0, 17038, 37380, 0, "sylvanas SAY_INTRO_1"),
(37596, 1, 0, "With the attention of the Lich King turned towards the front gate, we\'ll be working our way through the side in search of information that will enable us to defeat him - once and for all.", 12, 0, 100, 0, 0, 17039, 37381, 0, "sylvanas SAY_INTRO_2"),
(37596, 2, 0, "Our scouts have reported that the Lich King has a private chamber, outside of the Frozen Throne, deep within a place called the Halls of Reflection. That is our target, champions. ", 12, 0, 100, 0, 0, 17040, 37382, 0, "sylvanas SAY_INTRO_3"),
(37596, 3, 0, "We will cut a swath of destruction through this cursed place and find a way to enter the Halls of Reflection. If there is anything of value to be found here, it will be found in the halls.", 12, 0, 100, 0, 0, 17041, 37383, 0, "sylvanas SAY_INTRO_4"),
(37596, 4, 0, "Your first mission is to destroy the machines of death within this malevolent engine of souls and clear a path for our soldiers. ", 12, 0, 100, 0, 0, 17042, 37376, 0, "sylvanas SAY_INTRO_5"),
(37596, 5, 0, "The Dark Lady watches over you. Make haste!", 12, 0, 100, 0, 0, 17043, 37384, 0, "sylvanas SAY_INTRO_6");

DELETE FROM `gossip_menu` WHERE `entry` IN (10971);
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(10971, 15206);

DELETE FROM `npc_text` WHERE `ID` IN (15206);
INSERT INTO `npc_text` (`ID`,`text0_0`,`text0_1`,`BroadcastTextID0`,`lang0`,`Probability0`,`em0_0`,`em0_1`,`em0_2`,`em0_3`,`em0_4`,`em0_5`,`text1_0`,`text1_1`,`BroadcastTextID1`,`lang1`,`Probability1`,`em1_0`,`em1_1`,`em1_2`,`em1_3`,`em1_4`,`em1_5`,`text2_0`,`text2_1`,`BroadcastTextID2`,`lang2`,`Probability2`,`em2_0`,`em2_1`,`em2_2`,`em2_3`,`em2_4`,`em2_5`,`text3_0`,`text3_1`,`BroadcastTextID3`,`lang3`,`Probability3`,`em3_0`,`em3_1`,`em3_2`,`em3_3`,`em3_4`,`em3_5`,`text4_0`,`text4_1`,`BroadcastTextID4`,`lang4`,`Probability4`,`em4_0`,`em4_1`,`em4_2`,`em4_3`,`em4_4`,`em4_5`,`text5_0`,`text5_1`,`BroadcastTextID5`,`lang5`,`Probability5`,`em5_0`,`em5_1`,`em5_2`,`em5_3`,`em5_4`,`em5_5`,`text6_0`,`text6_1`,`BroadcastTextID6`,`lang6`,`Probability6`,`em6_0`,`em6_1`,`em6_2`,`em6_3`,`em6_4`,`em6_5`,`text7_0`,`text7_1`,`BroadcastTextID7`,`lang7`,`Probability7`,`em7_0`,`em7_1`,`em7_2`,`em7_3`,`em7_4`,`em7_5`,`VerifiedBuild`) VALUES
(15206,"","We have no time to waste, $c. Why do you delay here?",37548,0,1,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,"","",0,0,0,0,0,0,0,0,0,12340);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 37596;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(37596, 1, 2179, 0, 42775, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Dark Ranger Loralen
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 37779, 632, 4809, 4809, 3, 1, 30687, 1, 4899.850098, 2205.899902, 638.817017, 5.49779, 86400, 0, 0, 75600, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (37779,37797);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(37779, 0, 0, 0, 0, 0, 100, 2, 0, 0, 2300, 3900, 11, 31942, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Ranger Loralen - In Combat CMC - Cast 'Multi-Shot' (Normal Dungeon)"),
(37779, 0, 1, 0, 0, 0, 100, 4, 0, 0, 2300, 3900, 11, 70513, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Ranger Loralen - In Combat CMC - Cast 'Multi-Shot' (Heroic Dungeon)");

DELETE FROM `creature_template_emote` WHERE `entry` IN (37779,37797);
INSERT INTO `creature_template_emote` (`entry`, `emote`) VALUES
(37779, 433);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (37779,37797);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(37779, 1, 1);

DELETE FROM `creature_emote` WHERE `guid` = @GUID + 1;
INSERT INTO `creature_emote` (`guid`, `emote`) VALUES
(@GUID + 1, 433);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 37779;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(37779, 1, 34284, 34284, 34269, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 
/*                                                    OUTRO                                                      */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `waypoint_spline_data` WHERE `c_entry` IN (37584, 37496, 37587, 37588, 37497, 37498, 38161, 38160);
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(38160, 1, 1, 5618.7239, 2452.8232, 705.8569),
(38160, 1, 2, 5625.0048, 2463.7373, 707.0999),
(38160, 1, 3, 5626.0131, 2472.6486, 708.6962),
(38160, 1, 4, 5626.6362, 2482.3193, 708.6962),
(38161, 1, 1, 5618.7239, 2452.8232, 705.8569),
(38161, 1, 2, 5625.0048, 2463.7373, 707.0999),
(38161, 1, 3, 5626.0131, 2472.6486, 708.6962),
(38161, 1, 4, 5626.6362, 2482.3193, 708.6962),
(37496, 4, 1, 5617.9794, 2450.3281, 705.8520),
(37496, 4, 2, 5630.0844, 2469.8649, 708.6962),
(37496, 4, 3, 5633.6127, 2518.2075, 708.6962),
(37496, 5, 1, 5616.7944, 2453.0627, 705.8520),
(37496, 5, 2, 5628.4658, 2473.3398, 708.6962),
(37496, 5, 3, 5638.5512, 2524.4133, 708.6962),
(37496, 6, 1, 5614.0366, 2453.3481, 705.8520),
(37496, 6, 2, 5625.2099, 2472.4948, 708.6962),
(37496, 6, 3, 5643.1572, 2530.6330, 708.6962),
(37584, 4, 1, 5617.9794, 2450.3281, 705.8520),
(37584, 4, 2, 5630.0844, 2469.8649, 708.6962),
(37584, 4, 3, 5633.6127, 2518.2075, 708.6962),
(37584, 5, 1, 5616.7944, 2453.0627, 705.8520),
(37584, 5, 2, 5628.4658, 2473.3398, 708.6962),
(37584, 5, 3, 5638.5512, 2524.4133, 708.6962),
(37584, 6, 1, 5614.0366, 2453.3481, 705.8520),
(37584, 6, 2, 5625.2099, 2472.4948, 708.6962),
(37584, 6, 3, 5643.1572, 2530.6330, 708.6962),
(37496, 7, 1, 5609.6645, 2434.8403, 705.8518),
(37496, 7, 2, 5621.0175, 2447.9487, 705.8518),
(37496, 7, 3, 5641.5571, 2466.4150, 708.6964),
(37496, 7, 4, 5695.7246, 2505.1701, 708.6964),
(37496, 7, 5, 5711.2338, 2520.9680, 714.7082),
(37496, 7, 6, 5709.4438, 2525.3559, 714.6928),
(37496, 7, 7, 5697.4023, 2523.5910, 714.6917),
(37496, 8, 1, 5613.1928, 2440.5976, 705.8518),
(37496, 8, 2, 5620.0048, 2448.9150, 705.8518),
(37496, 8, 3, 5640.5825, 2469.1047, 708.6962),
(37496, 8, 4, 5692.2333, 2508.0273, 708.6959),
(37496, 8, 5, 5709.1303, 2520.1455, 714.5028),
(37496, 8, 6, 5706.5766, 2525.9423, 714.6917),
(37496, 8, 7, 5693.5947, 2523.0722, 714.6917),
(37496, 9, 1, 5610.2363, 2439.8635, 705.8518),
(37496, 9, 2, 5618.3994, 2450.4465, 705.8518),
(37496, 9, 3, 5638.1489, 2471.6008, 708.6962),
(37496, 9, 4, 5690.4458, 2511.8278, 708.6959),
(37496, 9, 5, 5706.8540, 2519.9394, 713.9128),
(37496, 9, 6, 5707.0078, 2524.9707, 714.6922),
(37496, 9, 7, 5689.8505, 2522.9150, 714.6917),
(37584, 7, 1, 5609.6645, 2434.8403, 705.8518),
(37584, 7, 2, 5621.0175, 2447.9487, 705.8518),
(37584, 7, 3, 5641.5571, 2466.4150, 708.6964),
(37584, 7, 4, 5695.7246, 2505.1701, 708.6964),
(37584, 7, 5, 5711.2338, 2520.9680, 714.7082),
(37584, 7, 6, 5709.4438, 2525.3559, 714.6928),
(37584, 7, 7, 5697.4023, 2523.5910, 714.6917),
(37584, 8, 1, 5613.1928, 2440.5976, 705.8518),
(37584, 8, 2, 5620.0048, 2448.9150, 705.8518),
(37584, 8, 3, 5640.5825, 2469.1047, 708.6962),
(37584, 8, 4, 5692.2333, 2508.0273, 708.6959),
(37584, 8, 5, 5709.1303, 2520.1455, 714.5028),
(37584, 8, 6, 5706.5766, 2525.9423, 714.6917),
(37584, 8, 7, 5693.5947, 2523.0722, 714.6917),
(37584, 9, 1, 5610.2363, 2439.8635, 705.8518),
(37584, 9, 2, 5618.3994, 2450.4465, 705.8518),
(37584, 9, 3, 5638.1489, 2471.6008, 708.6962),
(37584, 9, 4, 5690.4458, 2511.8278, 708.6959),
(37584, 9, 5, 5706.8540, 2519.9394, 713.9128),
(37584, 9, 6, 5707.0078, 2524.9707, 714.6922),
(37584, 9, 7, 5689.8505, 2522.9150, 714.6917),
(37496, 10, 1, 5608.2060, 2442.1540, 705.8516),
(37496, 10, 2, 5616.5000, 2453.2797, 705.8525),
(37496, 10, 3, 5633.2006, 2475.3127, 708.6962),
(37496, 10, 4, 5657.3588, 2536.0930, 708.6962),
(37496, 10, 5, 5664.6435, 2556.5085, 714.7015),
(37496, 10, 6, 5668.3115, 2555.3588, 714.6923),
(37496, 10, 7, 5669.2167, 2537.2373, 714.6920),
(37496, 11, 1, 5608.2329, 2445.5221, 705.8516),
(37496, 11, 2, 5615.3505, 2454.1530, 705.8519),
(37496, 11, 3, 5630.7519, 2477.3291, 708.6962),
(37496, 11, 4, 5654.8066, 2537.1745, 708.6962),
(37496, 11, 5, 5661.8935, 2556.3237, 714.2887),
(37496, 11, 6, 5668.9311, 2556.7050, 714.6915),
(37496, 11, 7, 5668.7197, 2540.9218, 714.6920),
(37496, 12, 1, 5603.2797, 2439.0300, 705.8522),
(37496, 12, 2, 5613.8588, 2454.7358, 705.8525),
(37496, 12, 3, 5627.1416, 2477.0590, 708.6962),
(37496, 12, 4, 5650.9394, 2538.8132, 708.6962),
(37496, 12, 5, 5660.1992, 2559.4743, 714.7421),
(37496, 12, 6, 5669.5209, 2559.1259, 714.6920),
(37496, 12, 7, 5668.2021, 2544.1530, 714.6920),
(37584, 10, 1, 5608.2060, 2442.1540, 705.8516),
(37584, 10, 2, 5616.5000, 2453.2797, 705.8525),
(37584, 10, 3, 5633.2006, 2475.3127, 708.6962),
(37584, 10, 4, 5657.3588, 2536.0930, 708.6962),
(37584, 10, 5, 5664.6435, 2556.5085, 714.7015),
(37584, 10, 6, 5668.3115, 2555.3588, 714.6923),
(37584, 10, 7, 5669.2167, 2537.2373, 714.6920),
(37584, 11, 1, 5608.2329, 2445.5221, 705.8516),
(37584, 11, 2, 5615.3505, 2454.1530, 705.8519),
(37584, 11, 3, 5630.7519, 2477.3291, 708.6962),
(37584, 11, 4, 5654.8066, 2537.1745, 708.6962),
(37584, 11, 5, 5661.8935, 2556.3237, 714.2887),
(37584, 11, 6, 5668.9311, 2556.7050, 714.6915),
(37584, 11, 7, 5668.7197, 2540.9218, 714.6920),
(37584, 12, 1, 5603.2797, 2439.0300, 705.8522),
(37584, 12, 2, 5613.8588, 2454.7358, 705.8525),
(37584, 12, 3, 5627.1416, 2477.0590, 708.6962),
(37584, 12, 4, 5650.9394, 2538.8132, 708.6962),
(37584, 12, 5, 5660.1992, 2559.4743, 714.7421),
(37584, 12, 6, 5669.5209, 2559.1259, 714.6920),
(37584, 12, 7, 5668.2021, 2544.1530, 714.6920),
(37497, 13, 1, 5616.6757, 2442.7531, 705.8524),
(37497, 13, 2, 5625.6557, 2453.7019, 705.8801),
(37497, 13, 3, 5640.5063, 2465.6264, 708.6960),
(37497, 14, 1, 5635.9603, 2467.4531, 708.6962),
(37497, 15, 1, 5629.3071, 2472.9096, 708.6962),
(37497, 16, 1, 5610.3710, 2448.0163, 705.8524),
(37497, 16, 2, 5619.8969, 2459.2265, 705.8935),
(37497, 16, 3, 5626.6669, 2477.2609, 708.6960),
(37587, 13, 1, 5616.6757, 2442.7531, 705.8524),
(37587, 13, 2, 5625.6557, 2453.7019, 705.8801),
(37587, 13, 3, 5640.5063, 2465.6264, 708.6960),
(37587, 14, 1, 5635.9603, 2467.4531, 708.6962),
(37587, 15, 1, 5629.3071, 2472.9096, 708.6962),
(37587, 16, 1, 5610.3710, 2448.0163, 705.8524),
(37587, 16, 2, 5619.8969, 2459.2265, 705.8935),
(37587, 16, 3, 5626.6669, 2477.2609, 708.6960),
(37497, 17, 1, 5638.6835, 2470.7951, 708.6962),
(37497, 17, 2, 5695.0957, 2506.1147, 708.6962),
(37497, 17, 3, 5709.7255, 2521.3339, 714.7083),
(37497, 17, 4, 5690.5034, 2538.6491, 714.6921),
(37497, 18, 1, 5631.5976, 2476.5043, 708.6962),
(37497, 18, 2, 5653.9736, 2539.8740, 708.6962),
(37497, 18, 3, 5663.5629, 2557.6301, 714.7082),
(37497, 18, 4, 5684.7758, 2542.9055, 714.6920),
(37587, 17, 1, 5638.6835, 2470.7951, 708.6962),
(37587, 17, 2, 5695.0957, 2506.1147, 708.6962),
(37587, 17, 3, 5709.7255, 2521.3339, 714.7083),
(37587, 17, 4, 5690.5034, 2538.6491, 714.6921),
(37587, 18, 1, 5631.5976, 2476.5043, 708.6962),
(37587, 18, 2, 5653.9736, 2539.8740, 708.6962),
(37587, 18, 3, 5663.5629, 2557.6301, 714.7082),
(37587, 18, 4, 5684.7758, 2542.9055, 714.6920),
(37498, 19, 1, 5620.1176, 2448.1760, 705.8527),
(37498, 19, 2, 5636.3164, 2462.9697, 708.6719),
(37498, 19, 3, 5680.5683, 2481.3840, 708.6961),
(37498, 20, 1, 5620.4355, 2451.5927, 705.8588),
(37498, 20, 2, 5635.9453, 2466.5478, 708.6961),
(37498, 20, 3, 5685.6220, 2487.8754, 708.6961),
(37498, 21, 1, 5616.9414, 2451.3845, 705.8527),
(37498, 21, 2, 5633.1621, 2468.0065, 708.6961),
(37498, 21, 3, 5689.7138, 2492.8422, 708.6961),
(37588, 19, 1, 5620.1176, 2448.1760, 705.8527),
(37588, 19, 2, 5636.3164, 2462.9697, 708.6719),
(37588, 19, 3, 5680.5683, 2481.3840, 708.6961),
(37588, 20, 1, 5620.4355, 2451.5927, 705.8588),
(37588, 20, 2, 5635.9453, 2466.5478, 708.6961),
(37588, 20, 3, 5685.6220, 2487.8754, 708.6961),
(37588, 21, 1, 5616.9414, 2451.3845, 705.8527),
(37588, 21, 2, 5633.1621, 2468.0065, 708.6961),
(37588, 21, 3, 5689.7138, 2492.8422, 708.6961);

DELETE FROM `waypoint_spline_data` WHERE `c_entry` IN (37583, 37774, 37779, 37582);
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(37774, 1, 1, 1047.6508, 113.9294, 628.1567),
(37774, 2, 1, 5638.6835, 2470.7951, 708.6962),
(37774, 2, 2, 5695.0957, 2506.1147, 708.6962),
(37774, 2, 3, 5709.7255, 2521.3339, 714.7083),
(37774, 2, 4, 5690.5034, 2538.6491, 714.6921),
(37583, 1, 1, 1047.6508, 113.9294, 628.1567),
(37583, 2, 1, 5638.6835, 2470.7951, 708.6962),
(37583, 2, 2, 5695.0957, 2506.1147, 708.6962),
(37583, 2, 3, 5709.7255, 2521.3339, 714.7083),
(37583, 2, 4, 5685.2001, 2529.2792, 714.6916),
(37582, 1, 1, 1054.9333, 132.1798, 628.1574),
(37582, 1, 2, 1019.0864, 157.5582, 628.1574),
(37582, 1, 3, 993.21948, 162.6417, 628.1574),
(37582, 1, 4, 958.71960, 154.0491, 628.1564),
(37582, 3, 1, 5631.5976, 2476.5043, 708.6962),
(37582, 3, 2, 5653.9736, 2539.8740, 708.6962),
(37582, 3, 3, 5663.5629, 2557.6301, 714.7082),
(37582, 3, 4, 5684.7758, 2542.9055, 714.6920),
(37779, 1, 1, 1054.9333, 132.1798, 628.1574),
(37779, 1, 2, 1019.0864, 157.5582, 628.1574),
(37779, 1, 3, 993.21948, 162.6417, 628.1574),
(37779, 1, 4, 958.71960, 154.0491, 628.1564),
(37779, 3, 1, 5631.5976, 2476.5043, 708.6962),
(37779, 3, 2, 5653.9736, 2539.8740, 708.6962),
(37779, 3, 3, 5663.5629, 2557.6301, 714.7082),
(37779, 3, 4, 5677.6274, 2535.4721, 714.6916);

DELETE FROM `areatrigger_teleport` WHERE `ID` = 5688;
DELETE FROM `areatrigger_scripts` WHERE `entry` = 5688;
INSERT INTO `areatrigger_scripts` VALUES
(5688, "at_forge_of_souls_exit_portal");

/*---------------------------------------------------------------------------------------------------------------*/
/*                                                Creatures Loot                                                 */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `reference_loot_template` WHERE `entry` IN
(
    35051,35052
);
INSERT INTO `reference_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(35051, 49789, 0, 0, 0, 1, 1, 1, 1, ""),
(35051, 49790, 0, 0, 0, 1, 1, 1, 1, ""),
(35051, 49791, 0, 0, 0, 1, 1, 1, 1, ""),
(35051, 49792, 0, 0, 0, 1, 1, 1, 1, ""),
(35051, 49793, 0, 0, 0, 1, 1, 1, 1, ""),
(35051, 49794, 0, 0, 0, 1, 1, 1, 1, ""),
(35051, 49795, 0, 0, 0, 1, 1, 1, 1, ""),
(35051, 49796, 0, 0, 0, 1, 1, 1, 1, ""),
(35051, 49797, 0, 0, 0, 1, 1, 1, 1, ""),
(35051, 49798, 0, 0, 0, 1, 1, 1, 1, ""),
(35051, 49799, 0, 0, 0, 1, 1, 1, 1, ""),
(35051, 49800, 0, 0, 0, 1, 1, 1, 1, ""),
(35052, 50198, 0, 0, 0, 1, 1, 1, 1, ""),
(35052, 50203, 0, 0, 0, 1, 1, 1, 1, ""),
(35052, 50206, 0, 0, 0, 1, 1, 1, 1, ""),
(35052, 50207, 0, 0, 0, 1, 1, 1, 1, ""),
(35052, 50208, 0, 0, 0, 1, 1, 1, 1, ""),
(35052, 50209, 0, 0, 0, 1, 1, 1, 1, ""),
(35052, 50210, 0, 0, 0, 1, 1, 1, 1, ""),
(35052, 50211, 0, 0, 0, 1, 1, 1, 1, ""),
(35052, 50212, 0, 0, 0, 1, 1, 1, 1, ""),
(35052, 50213, 0, 0, 0, 1, 1, 1, 1, ""),
(35052, 50214, 0, 0, 0, 1, 1, 1, 1, ""),
(35052, 50215, 0, 0, 0, 1, 1, 1, 1, "");

DELETE FROM `creature_loot_template` WHERE `entry` IN
(
    2110,14881,36478,36497,36499,36502,36508,36516,36522,36551,36564,36620,36666,36967,
    37094,37583,37596,37779,37569,36498,37568,37677,37567,37565,37564,38193,37566,37563,
    37608,37797
);
INSERT INTO `creature_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(36497, 47241, 0, 100, 0, 1, 0, 1, 1, ""),
(36497, 43228, 0, 100, 0, 1, 0, 1, 1, "Stone Keeper's Shard Loot Normal"),
(36497, 49783, 0, 0, 0, 1, 1, 1, 1, ""),
(36497, 49784, 0, 0, 0, 1, 1, 1, 1, ""),
(36497, 49785, 0, 0, 0, 1, 1, 1, 1, ""),
(36497, 49786, 0, 0, 0, 1, 1, 1, 1, ""),
(36497, 49787, 0, 0, 0, 1, 1, 1, 1, ""),
(36497, 49788, 0, 0, 0, 1, 1, 1, 1, ""),
(36497, 50316, 0, 8.5, 0, 1, 0, 1, 1, ""),
(36497, 50317, 0, 38.5, 0, 1, 0, 1, 1, ""),
(36498, 47241, 0, 100, 0, 1, 0, 1, 1, ""),
(36498, 43228, 0, 100, 0, 1, 0, 4, 4, "Stone Keeper's Shard Loot Heroic"),
(36498, 50169, 0, 0, 0, 1, 1, 1, 1, ""),
(36498, 50191, 0, 0, 0, 1, 1, 1, 1, ""),
(36498, 50193, 0, 0, 0, 1, 1, 1, 1, ""),
(36498, 50194, 0, 0, 0, 1, 1, 1, 1, ""),
(36498, 50196, 0, 0, 0, 1, 1, 1, 1, ""),
(36498, 50197, 0, 0, 0, 1, 1, 1, 1, ""),
(36498, 50316, 0, 8.5, 0, 1, 0, 1, 1, ""),
(36498, 50317, 0, 38.5, 0, 1, 0, 1, 1, ""),
(36502, 1, 35051, 100, 0, 1, 1, 2, 2, ""),
(36502, 47241, 0, 100, 0, 1, 0, 1, 1, ""),
(36502, 43228, 0, 100, 0, 1, 0, 1, 1, "Stone Keeper's Shard Loot Normal"),
(37677, 1, 35052, 100, 0, 1, 1, 2, 2, ""),
(37677, 47241, 0, 100, 0, 1, 0, 1, 1, ""),
(37677, 43102, 0, 100, 0, 1, 0, 1, 1, ""),
(37677, 43228, 0, 100, 0, 1, 0, 4, 4, "Stone Keeper's Shard Loot Heroic");