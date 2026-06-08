/*---------------------------------------------------------------------------------------------------------------*/
/*                                                 TEMPEST KEEP                                                  */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM creature_aura WHERE guid IN (SELECT guid FROM creature WHERE map = 550);
DELETE FROM creature_bytes WHERE guid IN (SELECT guid FROM creature WHERE map = 550);
DELETE FROM creature_emote WHERE guid IN (SELECT guid FROM creature WHERE map = 550);
DELETE FROM creature_formations WHERE memberGUID IN (SELECT guid FROM creature WHERE map = 550);
DELETE FROM creature_formations_turn_points WHERE leaderGUID IN (SELECT guid FROM creature WHERE map = 550);
DELETE FROM waypoint_data WHERE id IN (SELECT guid FROM creature WHERE map = 550);
DELETE FROM creature_path WHERE guid IN (SELECT guid FROM creature WHERE map = 550);
DELETE FROM creature WHERE map = 550;

DELETE FROM `gameobject_template` WHERE `entry` IN
(
    184069,184324,184325,184326,184327,184328,184329,184596,184597
);
INSERT INTO `gameobject_template` (`entry`,`type`,`displayId`,`name`,`IconName`,`castBarCaption`,`unk1`,`faction`,`flags`,`size`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`data0`,`data1`,`data2`,`data3`,`data4`,`data5`,`data6`,`data7`,`data8`,`data9`,`data10`,`data11`,`data12`,`data13`,`data14`,`data15`,`data16`,`data17`,`data18`,`data19`,`data20`,`data21`,`data22`,`data23`,`AIName`,`ScriptName`,`VerifiedBuild`) VALUES
(184597,0,7197,"Doodad_Kael_Explode_FX_Left01","","","",0,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184069,0,7136,"Tempest Bridge Window","","","",0,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184324,0,7131,"Doodad_TK_Arcane_Door_Horiz04","","","",0,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184325,0,7131,"Doodad_TK_Arcane_Door_Horiz03","","","",0,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184326,0,7130,"Doodad_TK_Arcane_Door_Vert03","","","",0,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184327,0,7139,"Doodad_TK_Raid_Door03","","","",0,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184328,0,7130,"Doodad_TK_Arcane_Door_Vert04","","","",0,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184329,0,7139,"Doodad_TK_Raid_Door04","","","",0,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184596,0,7196,"Doodad_Kael_Explode_FX_Right01","","","",0,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723);

DELETE FROM `gameobject` WHERE `map` = 550 AND `zoneId` = 3845;
SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
--  Tempest Bridge Window
(@GUID + 1, 184069, 550, 3845, 3845, 3, 1, 743.057007, 4.63443, 137.796005, 3.14159, 0, 0, 1, -0, 7200, 255, 1),
--  Doodad_TK_Arcane_Door_Horiz04
(@GUID + 2, 184324, 550, 3845, 3845, 3, 1, 676.697998, 43.164299, 48.281399, 0.610865, 0, 0, 1, -0, 7200, 255, 1),
--  Doodad_TK_Arcane_Door_Horiz03
(@GUID + 3, 184325, 550, 3845, 3845, 3, 1, 676.517029, -44.522499, 48.2813, 2.53072, 0, 0, 1, -0, 7200, 255, 1),
--  Doodad_TK_Arcane_Door_Vert03
(@GUID + 4, 184326, 550, 3845, 3845, 3, 1, 654.14502, -76.828003, 48.195, 2.53072, 0, 0, 1, -0, 7200, 255, 1),
--  Doodad_TK_Raid_Door03
(@GUID + 5, 184327, 550, 3845, 3845, 3, 1, 544.538025, -143.139008, 26.345301, 3.4034, 0, 0, 1, -0, 7200, 255, 1),
--  Doodad_TK_Arcane_Door_Vert04
(@GUID + 6, 184328, 550, 3845, 3845, 3, 1, 654.129028, 75.331596, 48.195, 0.610865, 0, 0, 1, -0, 7200, 255, 1),
--  Doodad_TK_Raid_Door04
(@GUID + 7, 184329, 550, 3845, 3845, 3, 1, 544.625977, 141.888, 26.345301, 2.87979, 0, 0, 1, -0, 7200, 255, 1),
--  Doodad_Kael_Explode_FX_Right01
(@GUID + 8, 184596, 550, 3845, 3845, 3, 1, 744.044983, -44.634499, 46.660999, 3.14159, 0, 0, 1, -0, 7200, 255, 1),
--  Doodad_Kael_Explode_FX_Left01
(@GUID + 9, 184597, 550, 3845, 3845, 3, 1, 744.044983, 42.3536, 46.660999, 3.14159, 0, 0, 1, -0, 7200, 255, 1);

DELETE FROM `creature_template_mount` WHERE `entry` IN
(
    12999,15384,18805,19514,19516,19622,20031,20032,20033,20034,20035,20036,20037,20038,
    20039,20040,20041,20042,20043,20044,20045,20046,20047,20048,20049,20050,20052,20060,
    20062,20063,20064,22515,22517,53488
);

DELETE FROM `creature_template_aura` WHERE `entry` IN
(
    12999,15384,18805,19514,19516,19622,20031,20032,20033,20034,20035,20036,20037,20038,
    20039,20040,20041,20042,20043,20044,20045,20046,20047,20048,20049,20050,20052,20060,
    20062,20063,20064,22515,22517,53488
);

DELETE FROM `creature_template_path` WHERE `entry` IN
(
    12999,15384,18805,19514,19516,19622,20031,20032,20033,20034,20035,20036,20037,20038,
    20039,20040,20041,20042,20043,20044,20045,20046,20047,20048,20049,20050,20052,20060,
    20062,20063,20064,22515,22517,53488
);

DELETE FROM `creature_template_emote` WHERE `entry` IN
(
    12999,15384,18805,19514,19516,19622,20031,20032,20033,20034,20035,20036,20037,20038,
    20039,20040,20041,20042,20043,20044,20045,20046,20047,20048,20049,20050,20052,20060,
    20062,20063,20064,22515,22517,53488
);

DELETE FROM `creature_template_bytes` WHERE `entry` IN
(
    12999,15384,18805,19514,19516,19622,20031,20032,20033,20034,20035,20036,20037,20038,
    20039,20040,20041,20042,20043,20044,20045,20046,20047,20048,20049,20050,20052,20060,
    20062,20063,20064,22515,22517,53488
);

DELETE FROM `creature_text` WHERE `entry` IN
(
    12999,15384,18805,19514,19516,19622,20031,20032,20033,20034,20035,20036,20037,20038,
    20039,20040,20041,20042,20043,20044,20045,20046,20047,20048,20049,20050,20052,20060,
    20062,20063,20064,22515,22517,53488
);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN
(
    12999,15384,18805,19514,19516,19622,20031,20032,20033,20034,20035,20036,20037,20038,
    20039,20040,20041,20042,20043,20044,20045,20046,20047,20048,20049,20050,20052,20060,
    20062,20063,20064,22515,22517,53488
);
/*

DELETE FROM `creature_loot_template` WHERE `entry` IN
(
    12999,15384,18805,19514,19516,19622,20031,20032,20033,20034,20035,20036,20037,20038,
    20039,20040,20041,20042,20043,20044,20045,20046,20047,20048,20049,20050,20052,20060,
    20062,20063,20064,22515,22517,53488
);
*/

DELETE FROM `creature_template` WHERE `entry` IN
(
    12999,15384,18805,19514,19516,19622,20031,20032,20033,20034,20035,20036,20037,20038,
    20039,20040,20041,20042,20043,20044,20045,20046,20047,20048,20049,20050,20052,20060,
    20062,20063,20064,22515,22517,53488
);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `modelid1`, `modelid2`, `modelid3`, `modelid4`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `rank`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `trainer_type`, `trainer_spell`, `trainer_class`, `trainer_race`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `resistance1`, `resistance2`, `resistance3`, `resistance4`, `resistance5`, `resistance6`, `spell1`, `spell2`, `spell3`, `spell4`, `spell5`, `spell6`, `spell7`, `spell8`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `InhabitType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `ExperienceModifier`, `RacialLeader`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `movementId`, `RegenHealth`, `mechanic_immune_mask`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(12999,0,0,0,0,0,17519,11686,0,0,"World Invisible Trigger","","",0,80,80,0,114,0,1,1.14286,1,0,0,2000,2000,1,1,1,33587968,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"OutdoorPvPObjectiveAI",0,4,1,1.35,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0x00000082,"",12340),
(15384,0,0,0,0,0,18783,11686,0,0,"OLDWorld Trigger (DO NOT DELETE)","","",0,60,60,0,114,0,1,1.14286,1,0,0,2000,2000,1,1,1,33555200,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1.35,1,1,2.4,1,0,0,0,0,0,0,0,0,1,0,0x00000082,"",12340),
(18805,0,0,0,0,0,18239,0,0,0,"High Astromancer Solarian","","",0,73,73,1,16,0,1.2,1.14286,1,3,6,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,76,18805,0,0,0,0,0,0,0,0,42783,33009,39414,0,0,0,0,0,0,0,873382,1067467,"",0,3,1,350,75,1,35,1,0,0,0,0,0,0,0,188,1,617299803,0x00000001,"boss_high_astromancer_solarian",12340),
(20050,0,0,0,0,0,19507,19508,0,0,"Crimson Hand Inquisitor","","",0,72,72,1,16,0,1.2,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,20050,20050,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,28,15,1,7.5,1,0,0,0,0,0,0,0,167,1,553533439,0x00000000,"",12340),
(19514,0,0,0,0,0,18945,0,0,0,"Al'ar","Phoenix God","",0,73,73,1,16,0,1.1,1.14286,1,3,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,4,108,19514,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1269650,1551795,"",0,4,1,280,1,1,35,1,0,0,0,0,0,0,0,188,1,617299803,0x00000001,"boss_alar",12340),
(19516,0,0,0,0,0,18951,0,0,0,"Void Reaver","","",0,73,73,1,16,0,1.2,1.14286,1,3,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,9,76,19516,0,0,0,0,0,0,0,0,25778,34162,0,0,0,0,0,0,0,0,1044266,1276325,"",0,3,1,525,1,1,35,1,0,0,0,0,0,0,0,225,1,617299803,0x00000101,"boss_void_reaver",12340),
(19622,0,0,0,0,0,20023,0,0,0,"Kael'thas Sunstrider","Lord of the Blood Elves","",0,73,73,1,16,0,1.2,1.14286,1,3,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,108,19622,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1075954,1315055,"",0,5,1,600,500,1,35,1,0,29905,0,0,0,0,0,147,1,617299803,0x00000001,"boss_kaelthas",12340),
(20031,0,0,0,0,0,19386,19387,0,0,"Bloodwarder Legionnaire","","",0,71,71,1,16,0,1,1.14286,1,1,0,1800,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,20031,20031,0,0,0,0,0,0,0,35949,15284,15578,0,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,17.5,1,1,7.5,1,0,0,0,0,0,0,0,150,1,0,0x00000000,"",12340),
(20032,0,0,0,0,0,19388,21000,0,0,"Bloodwarder Vindicator","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,20032,20032,0,0,0,0,0,0,0,39078,37249,13005,37251,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,28,15,1,7.5,1,0,0,0,0,0,0,0,144,1,552549375,0x00000000,"",12340),
(20045,0,0,0,0,0,19474,19475,0,0,"Nether Scryer","","",0,72,72,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,20045,0,0,0,0,0,0,0,0,37126,37135,0,0,0,0,0,0,0,0,7100,11020,"",0,3,1,28,15,1,7.5,1,0,0,0,0,0,0,0,150,1,619659263,0x00000000,"",12340),
(20033,0,0,0,0,0,19390,19391,0,0,"Astromancer","","",0,71,71,1,16,0,1,1.14286,1,1,0,1500,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,20033,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1000,10000,"SmartAI",0,3,1,17.5,10,1,7.5,1,0,0,0,0,0,0,0,144,1,2049,0x00000000,"",12340),
(20041,0,0,0,0,0,19300,0,0,0,"Crystalcore Sentinel","","",0,72,72,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,9,72,20041,0,0,0,0,0,0,0,0,37106,39425,37104,0,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,28,1,1,7.5,1,0,0,0,0,0,0,0,164,1,653230079,0x00000000,"",12340),
(20034,0,0,0,0,0,19392,19393,0,0,"Star Scryer","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,20034,0,0,0,0,0,0,0,0,37122,37124,37126,0,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,17.5,10,1,7.5,1,0,0,0,0,0,0,0,144,1,2049,0x00000000,"",12340),
(20035,0,0,0,0,0,20978,19397,0,0,"Bloodwarder Marshal","","",0,72,72,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,20035,0,0,0,0,0,0,0,0,35949,34996,15589,36132,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,28,1,1,7.5,1,0,0,0,0,0,0,0,150,1,553335807,0x00000000,"",12340),
(20036,0,0,0,0,0,19394,21001,0,0,"Bloodwarder Squire","","",0,71,71,1,16,0,1,1.14286,1,1,0,1600,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,20036,20036,0,0,0,0,0,0,0,39078,37254,39077,37255,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,17.5,10,1,7.5,1,0,0,0,0,0,0,0,150,1,620707839,0x00000000,"",12340),
(20037,0,0,0,0,0,19398,19399,0,0,"Tempest Falconer","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,20037,20051,0,0,0,0,0,0,0,37318,37154,37317,39079,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,17.5,5,1,7.5,1,0,0,0,0,0,0,0,150,1,620707839,0x00000000,"",12340),
(20038,0,0,0,0,0,19298,0,0,0,"Phoenix-Hawk Hatchling","","",0,70,70,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,30,0,0,0,0,1,73,20038,0,70065,0,0,0,0,0,0,37160,37319,0,0,0,0,0,0,10487,0,0,0,"SmartAI",0,3,1,7,1,1,7.5,1,0,0,0,0,0,0,0,167,1,2048,0x00000000,"",12340),
(20039,0,0,0,0,0,19299,0,0,0,"Phoenix-Hawk","","",0,72,72,1,16,0,2,2.5,1,1,0,1800,2000,1,1,1,32768,2048,0,30,0,0,0,0,1,73,20039,0,70066,0,0,0,0,0,0,37319,37160,0,0,0,0,0,0,10486,0,0,0,"SmartAI",0,4,1,52.5,1,1,7.5,1,0,0,0,0,0,0,0,164,1,619659263,0x00000000,"",12340),
(20040,0,0,0,0,0,19410,0,0,0,"Crystalcore Devastator","","",0,72,72,1,16,0,1,1.14286,1,1,6,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,9,72,20040,0,0,0,0,0,0,0,0,35035,35039,37102,0,0,0,0,0,0,0,7100,11020,"",0,3,1,52.5,1,1,7.5,1,0,0,0,0,0,0,0,167,1,552566783,0x00000000,"npc_crystalcore_devastator",12340),
(20042,0,0,0,0,0,19412,19413,0,0,"Tempest-Smith","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,20042,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,17.5,1,1,7.5,1,0,0,0,0,0,0,0,150,1,0,0x00000000,"",12340),
(20043,0,0,0,0,0,19470,19471,0,0,"Apprentice Star Scryer","","",0,70,70,1,16,0,1,1.14286,1,1,0,1500,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,20043,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,2.8,10,1,7.5,1,0,0,0,0,0,0,0,150,1,82778111,0x00000000,"",12340),
(22517,0,0,0,0,0,18783,16925,0,0,"World Trigger (Large AOI)","","",0,60,60,0,114,0,1,0.99206,1,0,0,2000,2000,1,1,1,33555200,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1.35,1,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000082,"",12340),
(20063,0,0,0,0,0,20177,0,0,0,"Master Engineer Telonicus","Advisor to Kael'thas","",0,73,73,1,16,0,1,1.14286,1,3,0,1500,2000,1,1,1,0,2048,0,0,0,0,0,0,7,76,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,36,1,1,7.5,1,0,0,0,0,0,0,0,165,1,619659263,0x00000002,"boss_master_engineer_telonicus",12340),
(20044,0,0,0,0,0,19472,19473,0,0,"Novice Astromancer","","",0,70,70,1,16,0,1,1.14286,1,1,0,1500,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,20044,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1000,10000,"",0,3,1,2.8,10,1,7.5,1,0,0,0,0,0,0,0,144,1,82778111,0x00000000,"",12340),
(20046,0,0,0,0,0,19423,19424,0,0,"Astromancer Lord","","",0,72,72,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,20046,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,28,15,1,7.5,1,0,0,0,0,0,0,0,150,1,619659263,0x00000000,"",12340),
(20047,0,0,0,0,0,19499,19500,0,0,"Crimson Hand Battle Mage","","",0,71,71,1,16,0,1.2,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,20032,20051,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,17.5,15,1,7.5,1,0,0,0,0,0,0,0,167,1,2048,0x00000000,"",12340),
(20048,0,0,0,0,0,19505,19506,0,0,"Crimson Hand Centurion","","",0,71,71,1,16,0,1.2,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,20048,0,0,0,0,0,0,0,0,37268,0,0,0,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,17.5,1,1,7.5,1,0,0,0,0,0,0,0,167,1,2312,0x00000000,"",12340),
(20052,0,0,0,0,0,19254,0,0,0,"Crystalcore Mechanic","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,3,72,20052,20052,0,0,0,0,0,0,0,37121,37123,0,0,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,17.5,5,1,7.5,1,0,0,0,0,0,0,0,144,1,2049,0x00000000,"",12340),
(20049,0,0,0,0,0,19503,19504,0,0,"Crimson Hand Blood Knight","","",0,71,71,1,16,0,1.2,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,20049,20049,0,0,0,0,0,0,0,39078,37257,39077,37260,0,0,0,0,0,0,7100,11020,"SmartAI",0,3,1,28,15,1,7.5,1,0,0,0,0,0,0,0,167,1,619659263,0x00000000,"",12340),
(20060,0,0,0,0,0,20178,0,0,0,"Lord Sanguinar","The Blood Hammer","",0,73,73,1,16,0,1,1.14286,1,3,0,1500,2000,1,1,1,0,2048,0,0,0,0,0,0,7,76,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,38.2182,1,1,7.5,1,0,0,0,0,0,0,0,165,1,619659263,0x00000002,"boss_lord_sanguinar",12340),
(20062,0,0,0,0,0,20237,0,0,0,"Grand Astromancer Capernian","Advisor to Kael'thas","",0,73,73,1,16,0,1,1.14286,1,3,0,1500,1500,1,1,8,0,2048,0,0,0,0,0,0,7,76,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,37.6577,5000,1,7.5,1,0,0,0,0,0,0,0,165,1,619659263,0x00000002,"boss_grand_astromancer_capernian",12340),
(20064,0,0,0,0,0,20236,0,0,0,"Thaladred the Darkener","Advisor to Kael'thas","",0,73,73,1,16,0,1,1.14286,1,3,0,1500,2000,1,1,1,0,2048,0,0,0,0,0,0,7,76,0,0,0,0,0,0,0,0,0,36965,36966,30225,0,0,0,0,0,0,0,0,0,"",0,3,1,36.9004,1,1,7.5,1,0,0,0,0,0,0,0,97,1,619659263,0x00000002,"boss_thaladred_the_darkener",12340),
(22515,0,0,0,0,0,169,16925,0,0,"World Trigger","","",0,60,60,0,114,0,1,0.99206,1,0,0,2000,2000,1,1,1,33555200,2048,0,0,0,0,0,0,10,16778240,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1.35,1,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000082,"",12340);

DELETE FROM `creature` WHERE `map` = 550 AND `zoneId` = 3845;
DELETE FROM `creature_formations` WHERE `leaderGUID` NOT IN(SELECT `guid` FROM `creature`);
DELETE FROM `waypoint_data` WHERE `id` NOT IN
(SELECT `path` FROM `creature_path` UNION SELECT `path` FROM `creature_template_path`);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` < 0 AND
-entryorguid NOT IN(SELECT guid FROM creature);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  World Invisible Trigger
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 12999, 550, 3845, 3845, 3, 1, 0, 0, 425.40799, -0.379617, 80.367996, 0.925025, 7200, 0, 0, 1, 0, 0, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  OLDWorld Trigger (DO NOT DELETE)
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 15384, 550, 3845, 3845, 3, 1, 0, 0, 388.751007, 31.731199, 20.263599, 4.62512, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 15384, 550, 3845, 3845, 3, 1, 0, 0, 388.790985, -33.1059, 20.263599, 4.85202, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 15384, 550, 3845, 3845, 3, 1, 0, 0, 330.343994, -1.1002, 42.8605, 3.1765, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 15384, 550, 3845, 3845, 3, 1, 0, 0, 332.722992, -61.159, 17.979099, 3.64774, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 15384, 550, 3845, 3845, 3, 1, 0, 0, 335.638, 59.4879, 17.9319, 1.8326, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 15384, 550, 3845, 3845, 3, 1, 0, 0, 259.227997, 35.879002, 20.263, 5.0091, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 15384, 550, 3845, 3845, 3, 1, 0, 0, 276.071991, -0.578703, 26.2075, 2.11185, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 15384, 550, 3845, 3845, 3, 1, 0, 0, 258.959015, -38.687099, 20.262899, 5.72468, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 15384;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(15384, 0, 0, "A Guardian of Icecrown enters the fight!", 41, 0, 100, 0, 0, 0, 32804, 0, "OLDWorld Trigger (DO NOT DELETE)");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  High Astromancer Solarian
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 18805, 550, 3845, 3845, 3, 1, 0, 0, 432.73999, -373.644989, 18.0138, 1.39626, 608400, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 18805;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(18805, 0, 0, "Tal anu\'men no sin\'dorei!", 14, 0, 100, 0, 0, 11134, 20849, 0, "solarian SAY_AGGRO"),
(18805, 1, 0, "You are hopelessly outmatched!", 14, 0, 100, 0, 0, 11139, 20854, 0, "solarian SAY_SUMMON1"),
(18805, 2, 0, "I will crush your delusions of grandeur!", 14, 0, 100, 0, 0, 11140, 20855, 0, "solarian SAY_SUMMON2"),
(18805, 3, 0, "Your soul belongs to the abyss!", 14, 0, 100, 0, 0, 11136, 20851, 0, "solarian SAY_KILL1"),
(18805, 3, 1, "By the blood of the Highborne!", 14, 0, 100, 0, 0, 11137, 20852, 0, "solarian SAY_KILL2"),
(18805, 3, 2, "For the Sunwell!", 14, 0, 100, 0, 0, 11138, 20853, 0, "solarian SAY_KILL3"),
(18805, 4, 0, "The warmth of the sun... awaits.", 14, 0, 100, 0, 0, 11135, 20850, 0, "solarian SAY_DEATH"),
(18805, 5, 0, "Enough of this!  Now I call upon the fury of the cosmos itself.", 14, 0, 100, 0, 0, 0, 20372, 0, "solarian SAY_VOIDA"),
(18805, 6, 0, "I become ONE... with the VOID!", 14, 0, 100, 0, 0, 0, 20373, 0, "solarian SAY_VOIDB");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 18805;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(18805, 1, 30485, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Al'ar
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 19514, 550, 3845, 3845, 3, 1, 0, 0, 375.212006, -24.1488, 39.759701, 3.12414, 608400, 10, 0, 1, 0, 1, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Void Reaver
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 19516, 550, 3845, 3845, 3, 1, 0, 0, 424.234985, 403.475006, 14.9773, 4.99164, 608400, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 19516;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(19516, 0, 0, "Alert! You are marked for extermination.", 14, 0, 100, 0, 0, 11213, 20906, 0, "voidreaver SAY_AGGRO"),
(19516, 1, 0, "Extermination successful.", 14, 0, 100, 0, 0, 11215, 20908, 0, "voidreaver SAY_SLAY1"),
(19516, 1, 1, "Invasive lifeform no longer functional.", 14, 0, 100, 0, 0, 11216, 20909, 0, "voidreaver SAY_SLAY2"),
(19516, 1, 2, "Threat neutralized.", 14, 0, 100, 0, 0, 11217, 20910, 0, "voidreaver SAY_SLAY3"),
(19516, 2, 0, "Systems... shutting... d-o-w-n...", 14, 0, 100, 0, 0, 11214, 20907, 0, "voidreaver SAY_DEATH"),
(19516, 3, 0, "Alternative measure commencing...", 14, 0, 100, 0, 0, 11218, 20911, 0, "voidreaver SAY_POUNDING1"),
(19516, 3, 1, "Calculating force parameters...", 14, 0, 100, 0, 0, 11219, 20912, 0, "voidreaver SAY_POUNDING2");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 19516;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(19516, 1, 22738, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Kael'thas Sunstrider
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 19622, 550, 3845, 3845, 3, 1, 0, 0, 795.40802, -1.60475, 48.811798, 3.14159, 608400, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 19622;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(19622, 0, 0, "Energy. Power. My people are addicted to it... a dependence made manifest after the Sunwell was destroyed. Welcome to the future. A pity you are too late to stop it. No one can stop me now! Selama ashal\'anore!", 14, 0, 100, 0, 0, 11256, 20195, 0, "kaelthas SAY_INTRO"),
(19622, 1, 0, "Capernian will see to it that your stay here is a short one.", 14, 0, 100, 0, 0, 11257, 19004, 0, "kaelthas SAY_INTRO_CAPERNIAN"),
(19622, 2, 0, "Well done, you have proven worthy to test your skills against my master engineer, Telonicus.", 14, 0, 100, 0, 0, 11258, 19005, 0, "kaelthas SAY_INTRO_TELONICUS"),
(19622, 3, 0, "Let us see how your nerves hold up against the Darkener, Thaladred! ", 14, 0, 100, 0, 0, 11259, 19006, 0, "kaelthas SAY_INTRO_THALADRED"),
(19622, 4, 0, "You have persevered against some of my best advisors... but none can withstand the might of the Blood Hammer. Behold, Lord Sanguinar!", 14, 0, 100, 0, 0, 11260, 19003, 0, "kaelthas SAY_INTRO_SANGUINAR"),
(19622, 5, 0, "As you see, I have many weapons in my arsenal....", 14, 0, 100, 0, 0, 11261, 19053, 0, "kaelthas SAY_PHASE2_WEAPON"),
(19622, 6, 0, "Perhaps I underestimated you. It would be unfair to make you fight all four advisors at once, but... fair treatment was never shown to my people. I\'m just returning the favor.", 14, 0, 100, 0, 0, 11262, 19060, 0, "kaelthas SAY_PHASE3_ADVANCE"),
(19622, 7, 0, "Alas, sometimes one must take matters into one\'s own hands. Balamore shanal!", 14, 0, 100, 0, 0, 11263, 19195, 0, "kaelthas SAY_PHASE4_INTRO2"),
(19622, 8, 0, "I have not come this far to be stopped! The future I have planned will not be jeopardized! Now you will taste true power!!", 14, 0, 100, 0, 0, 11273, 20208, 0, "kaelthas SAY_PHASE5_NUTS"),
(19622, 9, 0, "You will not prevail!", 14, 0, 100, 0, 0, 11270, 20204, 0, "kaelthas SAY_SLAY1"),
(19622, 9, 1, "You gambled. And lost.", 14, 0, 100, 0, 0, 11271, 20205, 0, "kaelthas SAY_SLAY2"),
(19622, 9, 2, "This was child\'s play.", 14, 0, 100, 0, 0, 11272, 20206, 0, "kaelthas SAY_SLAY3"),
(19622, 10, 0, "Obey me!", 14, 0, 100, 0, 0, 11268, 20202, 0, "kaelthas SAY_MINDCONTROL1"),
(19622, 10, 1, "Bow to my will.", 14, 0, 100, 0, 0, 11269, 18259, 0, "kaelthas SAY_MINDCONTROL2"),
(19622, 11, 0, "Let us see how you fare when your world is turned upside down.", 14, 0, 100, 0, 0, 11264, 20198, 0, "kaelthas SAY_GRAVITYLAPSE1"),
(19622, 11, 1, "Having trouble staying grounded?", 14, 0, 100, 0, 0, 11265, 20199, 0, "kaelthas SAY_GRAVITYLAPSE2"),
(19622, 12, 0, "Anar\'anel belore!", 14, 0, 100, 0, 0, 11267, 20201, 0, "kaelthas SAY_SUMMON_PHOENIX1"),
(19622, 12, 1, "By the power of the sun!", 14, 0, 100, 0, 0, 11266, 20200, 0, "kaelthas SAY_SUMMON_PHOENIX2"),
(19622, 13, 0, "For... Quel\'...Thalas!", 14, 0, 100, 0, 0, 11274, 20207, 0, "kaelthas SAY_DEATH");

REPLACE INTO spell_script_names VALUES
(35941, 'spell_gravity_lapse_tk'),
(45960, 'spell_nether_vapor_lightning'),
(35865, 'spell_summon_nether_vapor'),
(35181, 'spell_alar_dive_bomb_damage'),
(35367, 'spell_alar_dive_bomb');

/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Bloodwarder Legionnaire, Astromancer Lord & Nether Scryer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20031, 550, 3845, 3845, 3, 1, 0, 0, 384.042999, -414.161987, 17.5711, 2.26356, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20031, 550, 3845, 3845, 3, 1, 0, 0, 387.967987, -409.873993, 16.8092, 2.25949, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20031, 550, 3845, 3845, 3, 1, 0, 0, 369.256012, -338.065002, 18.820101, 1.10666, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20031, 550, 3845, 3845, 3, 1, 0, 0, 363.200012, -337.174011, 19.569, 1.13161, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 20031, 550, 3845, 3845, 3, 1, 0, 0, 502.578003, -114.375999, 20.2899, 2.1779, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 20031, 550, 3845, 3845, 3, 1, 0, 0, 507.406006, -140.973999, 20.2556, 1.86455, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 20031, 550, 3845, 3845, 3, 1, 0, 0, 191.375, 3.30484, -2.35456, 3.26377, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 20031, 550, 3845, 3845, 3, 1, 0, 0, 104.794998, 8.55721, -2.25027, 3.80482, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 9, 20031, 550, 3845, 3845, 3, 1, 0, 0, 61.632099, 3.35163, -2.34492, 3.63029, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 10, 20031, 550, 3845, 3845, 3, 1, 0, 0, 104.595001, -11.3571, -2.25123, 2.46091, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 11, 20031, 550, 3845, 3845, 3, 1, 0, 0, 191.412994, -5.72624, -2.35336, 3.01942, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 12, 20031, 550, 3845, 3845, 3, 1, 0, 0, 62.1931, -6.53074, -2.34494, 2.74017, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 13, 20046, 550, 3845, 3845, 3, 1, 0, 0, 508.681, -134.820999, 20.243099, 1.94325, 7200, 0, 0, 1, 0, 2, 0, 0, 0),
(@GUID + 14, 20045, 550, 3845, 3845, 3, 1, 0, 0, 387.678986, -414.606995, 17.2384, 2.37672, 7200, 0, 0, 1, 0, 2, 0, 0, 0),
(@GUID + 15, 20045, 550, 3845, 3845, 3, 1, 0, 0, 359.432007, -353.954987, 19.184999, 1.38369, 7200, 0, 0, 1, 0, 2, 0, 0, 0);

UPDATE `creature_template` SET `speed_walk` = 1.4, `speed_run` = 1.7, `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 20045;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20031,20045,20046);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20031, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 11, 42459, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Legionnaire - On Aggro - Cast 'Dual Wield' (Phase 1) (No Repeat)"),
(20031, 0, 1, 0, 0, 0, 85, 0, 10000, 10000, 27000, 27000, 11, 33500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Legionnaire - In Combat - Cast 'Whirlwind' (Phase 1) (No Repeat)"),
(20031, 0, 2, 0, 0, 0, 85, 0, 20000, 20000, 25000, 25000, 11, 15284, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Legionnaire - In Combat - Cast 'Cleave' (Phase 1) (No Repeat)"),
(20031, 0, 3, 0, 0, 0, 85, 0, 6000, 6000, 22000, 22000, 11, 35949, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Legionnaire - In Combat - Cast 'Bloodthirst' (Phase 1) (No Repeat)"),
(20045, 0, 0, 0, 0, 0, 100, 0, 9000, 11000, 11000, 15000, 11, 37126, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nether Scryer - Cast Arcane Blast"),
(20045, 0, 1, 0, 0, 0, 100, 0, 18000, 22000, 30000, 40000, 11, 37135, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Nether Scryer - Cast Domination"),
(20046, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 11, 38732, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Astromancer Lord - On Aggro - Cast 'Fire Shield' (Phase 1) (No Repeat)"),
(20046, 0, 1, 0, 0, 0, 85, 0, 19000, 19000, 25000, 25000, 11, 37109, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Astromancer Lord - In Combat - Cast 'Fireball Volley' (Phase 1) (No Repeat)"),
(20046, 0, 2, 0, 0, 0, 75, 0, 25000, 25000, 20000, 20000, 11, 37110, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Astromancer Lord - In Combat - Cast 'Fire Blast' (Phase 1) (No Repeat)"),
(20046, 0, 3, 0, 0, 0, 75, 0, 22000, 22000, 29000, 29000, 11, 37289, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Astromancer Lord - In Combat - Cast 'Dragon's Breath' (Phase 1) (No Repeat)");

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (20031,20045,20046);
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20031, 1, 24034, 0, 30147, 0),
(20045, 1, 28456, 0, 0, 0),
(20046, 1, 31612, 0, 0, 0);

DELETE FROM creature_formations WHERE memberGUID IN (SELECT guid FROM creature WHERE map = 550 AND id IN (20031,20045,20046));
INSERT INTO creature_formations (leaderGUID, memberGUID, dist, angle, groupAI) VALUES
(@GUID+13, @GUID+5, 1.5, 300, 2),
(@GUID+13, @GUID+6, 1.5, 60, 2),
(@GUID+13, @GUID+13, 0, 0, 2),
(@GUID+14, @GUID+1, 3, 300, 2),
(@GUID+14, @GUID+2, 3, 60, 2),
(@GUID+14, @GUID+14, 0, 0, 2),
(@GUID+15, @GUID+3, 3, 300, 2),
(@GUID+15, @GUID+4, 3, 60, 2),
(@GUID+15, @GUID+15, 0, 0, 2);

DELETE FROM waypoint_data WHERE id IN (SELECT guid FROM creature WHERE map = 550 AND id IN (20045,20046));
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z) VALUES
(@GUID + 13, 1, 503.319, -121.453, 20.2823), 
(@GUID + 13, 2, 496.341, -110.711, 20.2892), 
(@GUID + 13, 3, 490.484, -103.48, 20.2892), 
(@GUID + 13, 4, 480.412, -92.1092, 20.2892), 
(@GUID + 13, 5, 466.367, -79.8834, 20.2322), 
(@GUID + 13, 6, 474.15, -86.9318, 20.2689), 
(@GUID + 13, 7, 486.685, -99.1093, 20.2907), 
(@GUID + 13, 8, 498.219, -113.726, 20.2907), 
(@GUID + 13, 9, 507.807, -131.071, 20.2565), 
(@GUID + 13, 10, 510.867, -139.938, 20.2405), 
(@GUID + 13, 11, 514.679, -154.642, 20.2366), 
(@GUID + 13, 12, 516.663, -162.548, 20.2374), 
(@GUID + 13, 13, 518.105, -171.746, 20.2535), 
(@GUID + 13, 14, 519.977, -186.75, 20.2897), 
(@GUID + 13, 15, 518.604, -204.196, 20.2897), 
(@GUID + 13, 16, 514.888, -217.694, 20.2897), 
(@GUID + 13, 17, 511.635, -230.084, 20.2613), 
(@GUID + 13, 18, 508.497, -241.345, 20.2225), 
(@GUID + 13, 19, 511.913, -229.054, 20.2684), 
(@GUID + 13, 20, 515.507, -214.439, 20.2899), 
(@GUID + 13, 21, 519.419, -202.241, 20.2899), 
(@GUID + 13, 22, 520.177, -191.769, 20.2899), 
(@GUID + 13, 23, 519.265, -181.309, 20.2781), 
(@GUID + 13, 24, 517.918, -166.179, 20.244), 
(@GUID + 13, 25, 514.025, -150.268, 20.237), 
(@GUID + 13, 26, 510.949, -138.991, 20.2415),
(@GUID + 14, 1, 381.386, -403.449, 16.9985), 
(@GUID + 14, 2, 375.832, -389.353, 16.9869), 
(@GUID + 14, 3, 372.002, -373.482, 17.2109), 
(@GUID + 14, 4, 374.836, -357.349, 17.1014), 
(@GUID + 14, 5, 381.019, -343.427, 17.1187), 
(@GUID + 14, 6, 395.361, -324.032, 17.2456), 
(@GUID + 14, 7, 417.181, -312.941, 17.1354), 
(@GUID + 14, 8, 435.848, -313.851, 16.9454), 
(@GUID + 14, 9, 458.678, -318.557, 17.0539), 
(@GUID + 14, 10, 473.49, -329.841, 16.8929), 
(@GUID + 14, 11, 483.625, -346.943, 16.5841), 
(@GUID + 14, 12, 490.52, -369.283, 16.6629), 
(@GUID + 14, 13, 487.062, -395.898, 16.7853), 
(@GUID + 14, 14, 474.868, -412.995, 16.702), 
(@GUID + 14, 15, 450.406, -428.794, 16.8604), 
(@GUID + 14, 16, 421.754, -433.97, 17.2638), 
(@GUID + 14, 17, 399.743, -423.211, 17.0683), 
(@GUID + 14, 18, 388.101, -414.806, 17.2083),
(@GUID + 15, 1, 376.322, -342.548, 17.7041), 
(@GUID + 15, 2, 385.689, -332.145, 17.5041), 
(@GUID + 15, 3, 393.495, -325.143, 17.3282), 
(@GUID + 15, 4, 402.327, -319.472, 17.3701), 
(@GUID + 15, 5, 413.62, -314.809, 17.0783), 
(@GUID + 15, 6, 427.614, -311.906, 17.1078), 
(@GUID + 15, 7, 435.751, -312.475, 17.1245), 
(@GUID + 15, 8, 449.524, -314.875, 17.1178), 
(@GUID + 15, 9, 462.739, -319.425, 17.1931), 
(@GUID + 15, 10, 471.874, -324.58, 17.2303), 
(@GUID + 15, 11, 478.678, -329.474, 17.3969), 
(@GUID + 15, 12, 485.847, -340.119, 17.2737), 
(@GUID + 15, 13, 489.302, -350.403, 17.01), 
(@GUID + 15, 14, 493.313, -363.771, 17.0768), 
(@GUID + 15, 15, 493.276, -373.54, 17.0222), 
(@GUID + 15, 16, 491.968, -387.465, 17.1111), 
(@GUID + 15, 17, 487.03, -402.187, 17.0196), 
(@GUID + 15, 18, 478.764, -413.471, 17.0392), 
(@GUID + 15, 19, 466.44, -423.165, 17.1218), 
(@GUID + 15, 20, 453.658, -428.77, 16.9392), 
(@GUID + 15, 21, 437.108, -432.635, 17.0871), 
(@GUID + 15, 22, 423.118, -433.439, 17.1477), 
(@GUID + 15, 23, 413.427, -431.567, 17.2535), 
(@GUID + 15, 24, 401.197, -424.757, 17.148), 
(@GUID + 15, 25, 390.163, -415.702, 17.1162), 
(@GUID + 15, 26, 384.08, -408.195, 17.0823), 
(@GUID + 15, 27, 378.785, -397.751, 16.9979), 
(@GUID + 15, 28, 376.576, -383.604, 16.7219), 
(@GUID + 15, 29, 373.26, -372.336, 17.0422), 
(@GUID + 15, 30, 372.37, -359.208, 17.3548);

DELETE FROM creature_path WHERE guid IN (SELECT guid FROM creature WHERE map = 550 AND id IN (20045,20046));
INSERT INTO creature_path VALUES
(@GUID + 13, @GUID + 13),
(@GUID + 14, @GUID + 14),
(@GUID + 15, @GUID + 15);

DELETE FROM creature_formations_turn_points WHERE leaderGUID IN (SELECT guid FROM creature WHERE map = 550 AND id = 20046);
INSERT INTO creature_formations_turn_points  (leaderGUID, wp_id) VALUES
(@GUID + 13, 5),
(@GUID + 13, 18);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Bloodwarder Vindicator
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20032, 550, 3845, 3845, 3, 1, 0, 0, 188.955994, 5.88125, -2.3803, 3.33358, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20032, 550, 3845, 3845, 3, 1, 0, 0, 57.8223, 7.00091, -2.34492, 4.10152, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20032, 550, 3845, 3845, 3, 1, 0, 0, 188.992004, -8.09278, -2.37145, 2.94961, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20032, 550, 3845, 3845, 3, 1, 0, 0, 108.158997, -8.67961, -2.24248, 1.15192, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20032);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20032, 0, 0, 0, 0, 0, 75, 0, 8000, 8000, 20000, 40000, 11, 13005, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Vindicator - In Combat - Cast 'Hammer of Justice' (Phase 1) (No Repeat)"),
(20032, 0, 1, 0, 12, 0, 100, 0, 0, 20, 15000, 15000, 11, 37251, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Vindicator - Target Between 0-20% Health - Cast 'Hammer of Wrath' (Phase 1) (No Repeat)"),
(20032, 0, 2, 0, 14, 0, 100, 0, 200, 30, 20000, 20000, 11, 37254, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Vindicator - Friendly At 200 Health - Cast 'Flash of Light' (Phase 1) (No Repeat)"),
(20032, 0, 3, 0, 14, 0, 100, 0, 200, 30, 60000, 60000, 11, 39078, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Vindicator - Friendly At 200 Health - Cast 'Cleanse' (Phase 1) (No Repeat)"),
(20032, 0, 4, 0, 2, 0, 100, 0, 0, 30, 35000, 35000, 11, 37254, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Vindicator - Between 0-30% Health - Cast 'Flash of Light' (Phase 1) (No Repeat)");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20032;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20032, 1, 30671, 0, 27406, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Astromancer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20033, 550, 3845, 3845, 3, 1, 0, 0, 187.621002, -10.937, -2.3892, 2.86234, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20033, 550, 3845, 3845, 3, 1, 0, 0, 53.319302, 7.81006, -2.34492, 4.5204, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20033, 550, 3845, 3845, 3, 1, 0, 0, 58.571098, -10.2187, -2.34494, 2.26893, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20033, 550, 3845, 3845, 3, 1, 0, 0, 108.603996, 5.36372, -2.24215, 5.11381, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20033);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20033, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 11, 35915, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Astromancer - On Aggro - Cast 'Molten Armor' (Phase 1) (No Repeat)"),
(20033, 0, 1, 0, 0, 0, 85, 0, 19000, 19000, 25000, 25000, 11, 37109, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Astromancer - In Combat - Cast 'Fireball Volley' (Phase 1) (No Repeat)"),
(20033, 0, 2, 0, 0, 0, 75, 0, 25000, 25000, 20000, 20000, 11, 37110, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Astromancer - In Combat - Cast 'Fire Blast' (Phase 1) (No Repeat)");

DELETE FROM `creature_template_aura` WHERE `entry` IN (20033);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(20033, 35915);

DELETE FROM `creature_aura` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 4;
INSERT INTO `creature_aura` (`guid`, `aura`) VALUES
(@GUID + 1, 35915),
(@GUID + 2, 35915),
(@GUID + 3, 35915),
(@GUID + 4, 35915);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20033;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20033, 1, 31608, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Star Scryer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20034, 550, 3845, 3845, 3, 1, 0, 0, 114.112, -8.94633, -2.24276, 1.90241, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20034, 550, 3845, 3845, 3, 1, 0, 0, 53.886101, -10.7066, -2.34495, 1.8326, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20034, 550, 3845, 3845, 3, 1, 0, 0, 188.044998, 8.61233, -2.39762, 3.42085, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20034, 550, 3845, 3845, 3, 1, 0, 0, 113.950996, 5.66478, -2.24247, 4.36332, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20034);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20034, 0, 0, 0, 0, 0, 85, 0, 15000, 15000, 20000, 20000, 11, 37122, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Star Scryer - In Combat - Cast 'Domination' (Phase 1) (No Repeat)"),
(20034, 0, 1, 0, 0, 0, 100, 0, 25000, 25000, 350000, 350000, 11, 37124, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Star Scryer - In Combat - Cast 'Starfall' (Phase 1) (No Repeat)"),
(20034, 0, 2, 0, 0, 0, 75, 0, 30000, 30000, 25000, 25000, 11, 37126, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Star Scryer - In Combat - Cast 'Arcane Blast' (Phase 1) (No Repeat)");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20034;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20034, 1, 31609, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Bloodwarder Marshal
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20035, 550, 3845, 3845, 3, 1, 0, 0, 724.66803, 47.551601, 46.862202, 5.48033, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20035, 550, 3845, 3845, 3, 1, 0, 0, 728.804016, -43.1283, 46.862099, 3.76991, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20035, 550, 3845, 3845, 3, 1, 0, 0, 639.830017, 2.04339, 46.862202, 6.21337, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20035, 550, 3845, 3845, 3, 1, 0, 0, 60.396999, -1.52942, -2.35227, 0.004795, 7200, 0, 0, 1, 0, 2, 0, 0, 0),
(@GUID + 5, 20036, 550, 3845, 3845, 3, 1, 0, 0, 60.151901, 0.705531, -2.34493, 5.72137, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 20036, 550, 3845, 3845, 3, 1, 0, 0, 60.3027, -3.7269, -2.34493, 0.576113, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20035);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20035, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 11, 42459, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Marshal - On Aggro - Cast 'Dual Wield' (Phase 1) (No Repeat)"),
(20035, 0, 1, 0, 0, 0, 75, 0, 10000, 10000, 29000, 29000, 11, 15589, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Marshal - In Combat - Cast 'Whirlwind' (Phase 1) (No Repeat)"),
(20035, 0, 2, 0, 0, 0, 85, 0, 6000, 6000, 22000, 22000, 11, 35949, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Marshal - In Combat - Cast 'Bloodthirst' (Phase 1) (No Repeat)"),
(20035, 0, 3, 0, 0, 0, 85, 0, 20000, 20000, 25000, 25000, 11, 34996, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Marshal - In Combat - Cast 'Uppercut' (Phase 1) (No Repeat)");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20035;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20035, 1, 31611, 0, 31611, 0);

DELETE FROM creature_formations WHERE memberGUID IN (SELECT guid FROM creature WHERE map = 550 AND id IN (20035,20036));
INSERT INTO creature_formations (leaderGUID, memberGUID, dist, angle, groupAI) VALUES
(@GUID+4, @GUID+5, 1.5, 60, 2),
(@GUID+4, @GUID+6, 1.5, 300, 2),
(@GUID+4, @GUID+4, 0, 0, 2);

DELETE FROM waypoint_data WHERE id IN (SELECT guid FROM creature WHERE map = 550 AND id = 20035);
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay) VALUES
(@GUID + 4, 1, 62.9509, -1.49761, -2.42709, 5000),
(@GUID + 4, 2, 111.256, -1.70336, -2.31906, 5000), 
(@GUID + 4, 3, 191.343, -1.23828, -2.42839, 5000), 
(@GUID + 4, 4, 240.427, -0.860258, -2.42839, 0), 
(@GUID + 4, 5, 191.793, -1.2162, -2.42839, 5000), 
(@GUID + 4, 6, 111.218, -1.75141, -2.31959, 5000);

DELETE FROM creature_path WHERE guid IN (SELECT guid FROM creature WHERE map = 550 AND id = 20035);
INSERT INTO creature_path VALUES
(@GUID + 4, @GUID + 4);

DELETE FROM creature_formations_turn_points WHERE leaderGUID IN (SELECT guid FROM creature WHERE map = 550 AND id = 20035);
INSERT INTO creature_formations_turn_points  (leaderGUID, wp_id) VALUES
(@GUID + 4, 1),
(@GUID + 4, 4);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Bloodwarder Squire
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20036, 550, 3845, 3845, 3, 1, 0, 0, 439.472992, -468.015015, 22.1003, 3.90954, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20036, 550, 3845, 3845, 3, 1, 0, 0, 388.687012, -457.694, 22.1003, 1.8326, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20036, 550, 3845, 3845, 3, 1, 0, 0, 512.518005, -425.019989, 22.1003, 0.802851, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20036, 550, 3845, 3845, 3, 1, 0, 0, 531.455994, -366.802002, 22.100201, 3.38594, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 20036, 550, 3845, 3845, 3, 1, 0, 0, 340.303009, -370.587006, 22.1003, 2.28638, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 20036, 550, 3845, 3845, 3, 1, 0, 0, 514.987976, -242.227005, 20.329, 4.45059, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 20036, 550, 3845, 3845, 3, 1, 0, 0, 504.221985, -240.496002, 20.375799, 4.18879, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 20036, 550, 3845, 3845, 3, 1, 0, 0, 502.859009, -151.514008, 22.081301, 1.309, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 9, 20036, 550, 3845, 3845, 3, 1, 0, 0, 504.446014, -156.253006, 21.6161, 0.331613, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 10, 20036, 550, 3845, 3845, 3, 1, 0, 0, 344.225006, -333.592987, 22.1003, 2.28638, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20036);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20036, 0, 0, 0, 0, 0, 75, 0, 6500, 6500, 20000, 40000, 11, 39077, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Squire - In Combat - Cast 'Hammer of Justice' (Phase 1) (No Repeat)"),
(20036, 0, 1, 0, 12, 0, 100, 0, 0, 20, 15000, 15000, 11, 37255, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Squire - Target Between 0-20% Health - Cast 'Hammer of Wrath' (Phase 1) (No Repeat)"),
(20036, 0, 2, 0, 14, 0, 100, 0, 200, 30, 20000, 20000, 11, 37254, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Squire - Friendly At 200 Health - Cast 'Flash of Light' (Phase 1) (No Repeat)"),
(20036, 0, 3, 0, 14, 0, 100, 0, 200, 30, 60000, 60000, 11, 39078, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Squire - Friendly At 200 Health - Cast 'Cleanse' (Phase 1) (No Repeat)"),
(20036, 0, 4, 0, 2, 0, 100, 0, 0, 30, 35000, 35000, 11, 37254, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bloodwarder Squire - Between 0-30% Health - Cast 'Flash of Light' (Phase 1) (No Repeat)");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20036;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20036, 1, 13312, 0, 24322, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Tempest Falconer & Phoenix-Hawk Hatchling
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20037, 550, 3845, 3845, 3, 1, 0, 0, 291.181, 13.2438, -2.38939, 6.23696, 7200, 15, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 2, 20037, 550, 3845, 3845, 3, 1, 0, 0, 299.024994, 27.032499, -2.3894, 0.678321, 7200, 0, 0, 1, 0, 2, 0, 0, 0),
(@GUID + 3, 20037, 550, 3845, 3845, 3, 1, 0, 0, 362.877991, -28.3748, -2.38776, 3.97025, 7200, 15, 0, 1, 0, 1, 0, 0, 0),
(@GUID + 4, 20037, 550, 3845, 3845, 3, 1, 0, 0, 377.75, -16.825399, -2.38644, 3.60934, 7200, 0, 0, 1, 0, 2, 0, 0, 0),
(@GUID + 5, 20038, 550, 3845, 3845, 3, 1, 0, 0, 282.311005, 11.3103, -2.38937, 0.082609, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 20038, 550, 3845, 3845, 3, 1, 0, 0, 285.229004, 20.0516, -2.38936, 5.30217, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 20038, 550, 3845, 3845, 3, 1, 0, 0, 289.549011, 13.6469, -2.38938, 5.804, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 20038, 550, 3845, 3845, 3, 1, 0, 0, 294.394012, 19.843599, -2.38939, 4.73032, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 9, 20038, 550, 3845, 3845, 3, 1, 0, 0, 293.151001, 9.24799, -2.3894, 0.576294, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 10, 20038, 550, 3845, 3845, 3, 1, 0, 0, 298.589996, 15.5155, -2.3894, 4.09528, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 11, 20038, 550, 3845, 3845, 3, 1, 0, 0, 370.266998, -18.514299, -2.38793, 3.60761, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 12, 20038, 550, 3845, 3845, 3, 1, 0, 0, 372.63501, -12.0377, -2.38796, 3.93352, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 13, 20038, 550, 3845, 3845, 3, 1, 0, 0, 374.786011, -20.4844, -2.38678, 4.11309, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 14, 20038, 550, 3845, 3845, 3, 1, 0, 0, 378.266998, -11.5164, -2.38678, 3.80249, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 15, 20038, 550, 3845, 3845, 3, 1, 0, 0, 381.217987, -21.1399, -2.38532, 3.46843, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 16, 20038, 550, 3845, 3845, 3, 1, 0, 0, 382.291992, -15.283, -2.38558, 3.61841, 7200, 0, 0, 1, 0, 0, 0, 0, 0);


DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (20037,20038);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20037, 0, 0, 0, 14, 0, 100, 0, 200, 30, 25000, 25000, 11, 37318, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Tempest Falconer - Friendly At 200 Health - Cast 'Fire Shield' (Phase 1) (No Repeat)"),
(20037, 0, 1, 0, 11, 0, 100, 1, 0, 0, 0, 0, 79, 45, 180, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Tempest Falconer - On Respawn - Set Ranged Movement (Phase 1) (No Repeat)"),
(20037, 0, 2, 0, 0, 0, 100, 0, 5000, 5000, 12000, 17000, 11, 39079, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tempest Falconer - In Combat - Cast 'Shoot' (Phase 1) (No Repeat)"),
(20037, 0, 3, 0, 0, 0, 100, 0, 18000, 18000, 18000, 28000, 11, 37154, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tempest Falconer - In Combat - Cast 'Immolation Arrow' (Phase 1) (No Repeat)"),
(20037, 0, 4, 0, 0, 0, 100, 0, 5000, 9000, 6000, 11000, 11, 37317, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tempest Falconer - In Combat - Cast 'Knockback' (Phase 1) (No Repeat)"),
(20037, 0, 5, 0, 23, 0, 100, 0, 37318, 0, 1000, 1000, 11, 37318, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Tempest Falconer - Has no Aura - Cast 'Fire Shield' (Phase 1) (No Repeat)"),
(20038, 0, 0, 0, 0, 0, 100, 0, 15000, 15000, 35000, 50000, 11, 37160, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Phoenix-Hawk Hatchling - In Combat - Cast 'Silence' (Phase 1) (No Repeat)"),
(20038, 0, 1, 0, 0, 0, 100, 0, 7500, 7500, 25000, 35000, 11, 37319, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Phoenix-Hawk Hatchling - In Combat - Cast 'Wing Buffet' (Phase 1) (No Repeat)");

DELETE FROM `creature_template_aura` WHERE `entry` IN (20037);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(20037, 37318);

DELETE FROM `creature_aura` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 4;
INSERT INTO `creature_aura` (`guid`, `aura`) VALUES
(@GUID + 1, 37318),
(@GUID + 2, 37318),
(@GUID + 3, 37318),
(@GUID + 4, 37318);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20037;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20037, 1, 29405, 0, 0, 0);

DELETE FROM creature_formations WHERE memberGUID IN (SELECT guid FROM creature WHERE map = 550 AND id IN (20037,20038));
INSERT INTO creature_formations (leaderGUID, memberGUID, dist, angle, groupAI) VALUES
(@GUID+2, @GUID+5, 3, 30, 2),
(@GUID+2, @GUID+6, 3, 60, 2),
(@GUID+2, @GUID+7, 3, 90, 2),
(@GUID+2, @GUID+8, 3, 270, 2),
(@GUID+2, @GUID+9, 3, 300, 2),
(@GUID+2, @GUID+10, 3, 330, 2),
(@GUID+2, @GUID+2, 0, 0, 2),
(@GUID+4, @GUID+11, 3, 30, 2),
(@GUID+4, @GUID+12, 3, 60, 2),
(@GUID+4, @GUID+13, 3, 90, 2),
(@GUID+4, @GUID+14, 3, 270, 2),
(@GUID+4, @GUID+15, 3, 300, 2),
(@GUID+4, @GUID+16, 3, 330, 2),
(@GUID+4, @GUID+4, 0, 0, 2);

DELETE FROM waypoint_data WHERE id IN (SELECT guid FROM creature WHERE map = 550 AND id = 20037);
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z, delay) VALUES
(@GUID + 2, 1, 282.862, 23.3283, -2.3894, 0), 
(@GUID + 2, 2, 278.27, 13.113, -2.3894, 0), 
(@GUID + 2, 3, 276.217, -0.724363, -2.3894, 0), 
(@GUID + 2, 4, 277.844, -13.9039, -2.3894, 0), 
(@GUID + 2, 5, 282.033, -24.2535, -2.3894, 0), 
(@GUID + 2, 6, 289.602, -34.7653, -2.3894, 0), 
(@GUID + 2, 7, 300.5, -44.7506, -2.3894, 0), 
(@GUID + 2, 8, 314.42, -50.7764, -2.3894, 0), 
(@GUID + 2, 9, 332.577, -53.5384, -2.3894, 0), 
(@GUID + 2, 10, 349.764, -51.4682, -2.38596, 0), 
(@GUID + 2, 11, 363.176, -45.6849, -2.38578, 0), 
(@GUID + 2, 12, 374.644, -36.1776, -2.38577, 0), 
(@GUID + 2, 13, 383.991, -24.2133, -2.38577, 0), 
(@GUID + 2, 14, 388.191, -11.976, -2.38576, 0), 
(@GUID + 2, 15, 388.665, -0.92588, -2.389, 0), 
(@GUID + 2, 16, 387.605, 11.0709, -2.38611, 0), 
(@GUID + 2, 17, 383.014, 23.8651, -2.386, 0), 
(@GUID + 2, 18, 374.115, 34.8331, -2.386, 0), 
(@GUID + 2, 19, 363.641, 43.18, -2.38599, 0), 
(@GUID + 2, 20, 350.434, 49.5226, -2.38597, 0), 
(@GUID + 2, 21, 332.951, 51.9401, -2.38883, 0), 
(@GUID + 2, 22, 315.797, 48.5326, -2.38883, 0), 
(@GUID + 2, 23, 300.557, 42.8764, -2.38883, 0), 
(@GUID + 2, 24, 290.194, 34.3113, -2.38883, 0), 
(@GUID + 4, 1, 359.689, -24.1183, -2.38806, 0), 
(@GUID + 4, 2, 352.038, -29.9388, -2.38806, 0), 
(@GUID + 4, 3, 343.156, -33.6187, -2.38806, 0), 
(@GUID + 4, 4, 332.293, -34.7916, -2.38945, 0), 
(@GUID + 4, 5, 322.263, -33.8377, -2.38945, 0), 
(@GUID + 4, 6, 312.769, -30.2923, -2.38945, 0), 
(@GUID + 4, 7, 305.215, -24.595, -2.38945, 0), 
(@GUID + 4, 8, 299.824, -17.013, -2.38945, 0), 
(@GUID + 4, 9, 296.407, -9.19914, -2.38945, 0), 
(@GUID + 4, 10, 295.245, -0.781162, -2.38945, 0), 
(@GUID + 4, 11, 296.16, 8.11886, -2.38945, 0), 
(@GUID + 4, 12, 299.274, 15.9242, -2.38945, 0), 
(@GUID + 4, 13, 305.054, 22.7294, -2.38945, 0), 
(@GUID + 4, 14, 312.456, 29.396, -2.38945, 0), 
(@GUID + 4, 15, 322.126, 32.9953, -2.38945, 0), 
(@GUID + 4, 16, 331.947, 34.5156, -2.38945, 0), 
(@GUID + 4, 17, 342.697, 33.1683, -2.38945, 0), 
(@GUID + 4, 18, 352.914, 29.4902, -2.38945, 0), 
(@GUID + 4, 19, 360.298, 23.6474, -2.38945, 0), 
(@GUID + 4, 20, 366.321, 15.7082, -2.38945, 0), 
(@GUID + 4, 21, 369.856, 8.12361, -2.38945, 0), 
(@GUID + 4, 22, 370.806, -0.80009, -2.38945, 0), 
(@GUID + 4, 23, 369.918, -8.78004, -2.38945, 0), 
(@GUID + 4, 24, 365.878, -16.6879, -2.38925, 0);

DELETE FROM creature_path WHERE guid IN (SELECT guid FROM creature WHERE map = 550 AND id = 20037);
INSERT INTO creature_path VALUES
(@GUID + 2, @GUID + 2),
(@GUID + 4, @GUID + 4);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Phoenix-Hawk
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20039, 550, 3845, 3845, 3, 1, 0, 0, 269.596985, -71.9589, 20.180099, 5.86817, 7200, 0, 0, 1, 0, 2, 0, 0, 0),
(@GUID + 2, 20039, 550, 3845, 3845, 3, 1, 0, 0, 374.940002, -82.789299, 20.0375, 3.57221, 7200, 0, 0, 1, 0, 2, 0, 0, 0),
(@GUID + 3, 20039, 550, 3845, 3845, 3, 1, 0, 0, 376.01001, 80.844704, 20.09, 2.65501, 7200, 0, 0, 1, 0, 2, 0, 0, 0),
(@GUID + 4, 20039, 550, 3845, 3845, 3, 1, 0, 0, 277.781006, 73.187897, 20.179701, 0.634807, 7200, 0, 0, 1, 0, 2, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20039);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20039, 0, 0, 0, 0, 0, 75, 2, 20000, 20000, 25000, 25000, 11, 37156, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Phoenix-Hawk - In Combat - Cast 'Dive' (Phase 1) (No Repeat)"),
(20039, 0, 1, 0, 0, 0, 85, 2, 15000, 15000, 19000, 19000, 11, 37159, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Phoenix-Hawk - In Combat - Cast 'Mana Burn' (Phase 1) (No Repeat)");

DELETE FROM `creature_template_aura` WHERE `entry` IN (20039);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(20039, 19818);

DELETE FROM `creature_aura` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 4;
INSERT INTO `creature_aura` (`guid`, `aura`) VALUES
(@GUID + 1, 19818),
(@GUID + 2, 19818),
(@GUID + 3, 19818),
(@GUID + 4, 19818);

DELETE FROM waypoint_data WHERE id IN (SELECT guid FROM creature WHERE map = 550 AND id = 20039);
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z) VALUES
(@GUID + 1, 1, 290.985, -85.1605, 20.1799), 
(@GUID + 1, 2, 314.944, -90.1053, 20.1799), 
(@GUID + 1, 3, 330.067, -91.5126, 20.2599), 
(@GUID + 1, 4, 348.755, -91.8023, 20.248), 
(@GUID + 1, 5, 366.046, -89.1154, 19.934), 
(@GUID + 1, 6, 383.629, -82.9918, 20.1794), 
(@GUID + 1, 7, 394.622, -70.9932, 20.1794), 
(@GUID + 1, 8, 406.757, -53.9448, 20.1794), 
(@GUID + 1, 9, 418.03, -33.5432, 20.1794), 
(@GUID + 1, 10, 424.092, -11.0587, 20.1794), 
(@GUID + 1, 11, 424.226, 12.2441, 20.1794), 
(@GUID + 1, 12, 419.86, 33.9231, 20.1794), 
(@GUID + 1, 13, 409.317, 49.3556, 20.1794), 
(@GUID + 1, 14, 395.783, 66.9276, 20.1794), 
(@GUID + 1, 15, 377.102, 82.679, 20.1506), 
(@GUID + 1, 16, 360.352, 87.7346, 19.9312), 
(@GUID + 1, 17, 336.454, 93.1146, 20.2361), 
(@GUID + 1, 18, 319.002, 91.8199, 20.1802), 
(@GUID + 1, 19, 301.067, 86.6563, 20.1802), 
(@GUID + 1, 20, 284.433, 81.2187, 20.1802), 
(@GUID + 1, 21, 266.547, 69.121, 20.1802), 
(@GUID + 1, 22, 254.443, 54.88, 20.1802), 
(@GUID + 1, 23, 244.462, 31.3103, 20.1764), 
(@GUID + 1, 24, 243.233, 24.9691, 20.2542), 
(@GUID + 1, 25, 241.437, 19.7642, 21.97), 
(@GUID + 1, 26, 240.11, 14.0358, 24.5421), 
(@GUID + 1, 27, 238.692, 9.78592, 25.8994), 
(@GUID + 1, 28, 238.362, 5.10757, 26.423), 
(@GUID + 1, 29, 238.254, -1.85693, 27.0071), 
(@GUID + 1, 30, 238.767, -11.1528, 25.9273), 
(@GUID + 1, 31, 239.975, -15.2135, 24.7299), 
(@GUID + 1, 32, 240.793, -18.6167, 23.1162), 
(@GUID + 1, 33, 241.872, -23.1088, 21.0718), 
(@GUID + 1, 34, 243.914, -29.8042, 20.167), 
(@GUID + 1, 35, 247.374, -41.4337, 20.1785), 
(@GUID + 1, 36, 256.339, -56.4563, 20.1785), 
(@GUID + 1, 37, 265.307, -67.2066, 20.1785), 
(@GUID + 1, 38, 274.45, -76.2649, 20.1785), 
(@GUID + 2, 1, 389.337, -75.8404, 20.1683), 
(@GUID + 2, 2, 404.176, -61.3022, 20.1683), 
(@GUID + 2, 3, 418.021, -33.1015, 20.1683), 
(@GUID + 2, 4, 423.755, -11.8971, 20.1683), 
(@GUID + 2, 5, 424.96, 9.97709, 20.1683), 
(@GUID + 2, 6, 419.335, 30.1721, 20.1683), 
(@GUID + 2, 7, 404.125, 59.1031, 20.1684), 
(@GUID + 2, 8, 391.47, 72.8411, 20.1684), 
(@GUID + 2, 9, 371.307, 84.5274, 19.9781), 
(@GUID + 2, 10, 345.544, 91.8127, 20.2399), 
(@GUID + 2, 11, 330.365, 91.4361, 20.2467), 
(@GUID + 2, 12, 346.735, 90.8865, 20.2477), 
(@GUID + 2, 13, 370.522, 85.0187, 19.9586), 
(@GUID + 2, 14, 392.122, 73.4608, 20.1793), 
(@GUID + 2, 15, 405.201, 57.0635, 20.1793), 
(@GUID + 2, 16, 417.604, 30.6458, 20.1793), 
(@GUID + 2, 17, 424.551, 8.6275, 20.1793), 
(@GUID + 2, 18, 423.265, -12.3301, 20.1793), 
(@GUID + 2, 19, 416.108, -35.7611, 20.1793), 
(@GUID + 2, 20, 402.244, -60.1686, 20.1793), 
(@GUID + 2, 21, 389.819, -75.5967, 20.1793), 
(@GUID + 2, 22, 367.507, -85.7191, 19.8401), 
(@GUID + 2, 23, 344.955, -91.3279, 20.2575), 
(@GUID + 2, 24, 329.767, -91.4518, 20.2557), 
(@GUID + 2, 25, 348.381, -91.0114, 20.2548), 
(@GUID + 2, 26, 368.626, -85.7258, 19.8795), 
(@GUID + 3, 1, 395.22, 66.1771, 20.1798), 
(@GUID + 3, 2, 409.18, 46.0547, 20.1798), 
(@GUID + 3, 3, 418.746, 28.4939, 20.1798), 
(@GUID + 3, 4, 423.814, 11.0203, 20.1798), 
(@GUID + 3, 5, 424.375, -11.1248, 20.1798), 
(@GUID + 3, 6, 421.007, -31.5613, 20.1798), 
(@GUID + 3, 7, 405.034, -58.1561, 20.1798), 
(@GUID + 3, 8, 392.126, -74.0624, 20.1798), 
(@GUID + 3, 9, 370.236, -87.2751, 19.9614), 
(@GUID + 3, 10, 346.957, -92.791, 20.2429), 
(@GUID + 3, 11, 334.833, -92.2251, 20.2758), 
(@GUID + 3, 12, 346.489, -92.5946, 20.2452), 
(@GUID + 3, 13, 370.145, -87.231, 19.956), 
(@GUID + 3, 14, 391.888, -74.1137, 20.1794), 
(@GUID + 3, 15, 405.039, -58.3417, 20.1794), 
(@GUID + 3, 16, 420.901, -31.5924, 20.1794), 
(@GUID + 3, 17, 424.127, -11.3419, 20.1794), 
(@GUID + 3, 18, 423.803, 10.8249, 20.1794), 
(@GUID + 3, 19, 418.897, 28.331, 20.1794), 
(@GUID + 3, 20, 409.069, 46.5005, 20.1794), 
(@GUID + 3, 21, 395.265, 66.1463, 20.1794), 
(@GUID + 3, 22, 389.867, 72.4884, 20.1794), 
(@GUID + 3, 23, 370.406, 85.2934, 19.9591), 
(@GUID + 3, 24, 352.065, 89.6128, 20.1942), 
(@GUID + 3, 25, 333.946, 90.0227, 20.2908), 
(@GUID + 3, 26, 352.117, 89.5698, 20.1919), 
(@GUID + 3, 27, 370.577, 85.5679, 19.9696),
(@GUID + 4, 1, 301.649, 86.4782, 20.1799), 
(@GUID + 4, 2, 318.945, 89.1378, 20.1799), 
(@GUID + 4, 3, 342.035, 90.2311, 20.2547), 
(@GUID + 4, 4, 365.084, 86.4511, 19.8884), 
(@GUID + 4, 5, 387.731, 73.3331, 20.1793), 
(@GUID + 4, 6, 404.495, 59.0903, 20.1793), 
(@GUID + 4, 7, 418.94, 28.9737, 20.1793), 
(@GUID + 4, 8, 423.568, 14.5061, 20.1793), 
(@GUID + 4, 9, 424.991, -14.579, 20.1793), 
(@GUID + 4, 10, 410.94, -47.3239, 20.1793), 
(@GUID + 4, 11, 399.208, -64.7411, 20.1793), 
(@GUID + 4, 12, 385.169, -76.6421, 20.1793), 
(@GUID + 4, 13, 362.708, -89.1111, 19.9072), 
(@GUID + 4, 14, 343.883, -92.2662, 20.2516), 
(@GUID + 4, 15, 311.236, -90.579, 20.1794), 
(@GUID + 4, 16, 283.667, -80.9228, 20.1794), 
(@GUID + 4, 17, 258.072, -63.6248, 20.1794), 
(@GUID + 4, 18, 245.504, -30.1716, 20.1672), 
(@GUID + 4, 19, 242.559, -18.931, 22.8468), 
(@GUID + 4, 20, 241.086, -13.3107, 25.5138), 
(@GUID + 4, 21, 239.614, -7.69035, 26.301), 
(@GUID + 4, 22, 239.272, -0.698719, 27.1481), 
(@GUID + 4, 23, 239.655, 6.29078, 26.2744), 
(@GUID + 4, 24, 241.127, 13.1343, 24.857), 
(@GUID + 4, 25, 242.599, 19.9778, 21.8025), 
(@GUID + 4, 26, 244.071, 26.8213, 20.1592), 
(@GUID + 4, 27, 246.779, 39.4133, 20.1788), 
(@GUID + 4, 28, 257.81, 55.7626, 20.1788), 
(@GUID + 4, 29, 267.628, 68.6614, 20.1788), 
(@GUID + 4, 30, 286.794, 79.5145, 20.1788); 

DELETE FROM creature_path WHERE guid IN (SELECT guid FROM creature WHERE map = 550 AND id = 20039);
INSERT INTO creature_path VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3),
(@GUID + 4, @GUID + 4);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Crystalcore Devastator
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20040, 550, 3845, 3845, 3, 1, 0, 0, 445.381012, 310.653015, 17.681999, 3.40454, 7200, 0, 0, 1, 0, 2, 0, 0, 0),
(@GUID + 2, 20040, 550, 3845, 3845, 3, 1, 0, 0, 459.576996, 337.187012, 15.2522, 2.35619, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20040, 550, 3845, 3845, 3, 1, 0, 0, 423.912994, 327.610992, 15.2007, 1.48353, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20040, 550, 3845, 3845, 3, 1, 0, 0, 507.256989, 127.883003, 20.2719, 4.19492, 7200, 0, 0, 1, 0, 2, 0, 0, 0);

DELETE FROM `creature_template_aura` WHERE `entry` IN (20040);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(20040, 18943);

DELETE FROM `creature_aura` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 4;
INSERT INTO `creature_aura` (`guid`, `aura`) VALUES
(@GUID + 1, 18943),
(@GUID + 2, 18943),
(@GUID + 3, 34937),
(@GUID + 4, 18943);

DELETE FROM waypoint_data WHERE id IN (SELECT guid FROM creature WHERE map = 550 AND id = 20040);
INSERT INTO waypoint_data (id, point, position_x, position_y, position_z) VALUES
(@GUID + 1, 1, 427.166, 307.534, 17.4549), 
(@GUID + 1, 2, 414.547, 309.738, 17.8014), 
(@GUID + 1, 3, 399.927, 316.956, 18.078), 
(@GUID + 1, 4, 387.63, 329.406, 17.7501), 
(@GUID + 1, 5, 379.056, 343.28, 17.5704), 
(@GUID + 1, 6, 373.514, 359.877, 17.4739), 
(@GUID + 1, 7, 371.394, 378.243, 17.6299), 
(@GUID + 1, 8, 375.957, 395.283, 17.5789), 
(@GUID + 1, 9, 386.561, 413.287, 17.6278), 
(@GUID + 1, 10, 401.155, 424.964, 17.6782), 
(@GUID + 1, 11, 420.236, 430.255, 17.3702), 
(@GUID + 1, 12, 438.645, 431.591, 17.4946), 
(@GUID + 1, 13, 458.288, 428.616, 17.6763), 
(@GUID + 1, 14, 480.367, 413.606, 17.3779), 
(@GUID + 1, 15, 491.39, 391.77, 17.5713), 
(@GUID + 1, 16, 494.802, 373.669, 17.5658), 
(@GUID + 1, 17, 491.154, 350.434, 17.5239), 
(@GUID + 1, 18, 476.999, 329.017, 17.4823), 
(@GUID + 1, 19, 463.716, 319.432, 17.4504), 
(@GUID + 1, 20, 447.044, 311.165, 17.6703), 
(@GUID + 4, 1, 498.951, 112.128, 20.2886), 
(@GUID + 4, 2, 490.134, 100.801, 20.2886), 
(@GUID + 4, 3, 479.145, 89.8549, 20.2886), 
(@GUID + 4, 4, 469.881, 81.445, 20.2488), 
(@GUID + 4, 5, 478.988, 89.4568, 20.2883), 
(@GUID + 4, 6, 489.7, 100.302, 20.2883), 
(@GUID + 4, 7, 498.655, 111.634, 20.2883), 
(@GUID + 4, 8, 507.303, 126.211, 20.2638), 
(@GUID + 4, 9, 510.724, 138.563, 20.241), 
(@GUID + 4, 10, 514.1, 149.973, 20.2366), 
(@GUID + 4, 11, 516.849, 160.583, 20.2367), 
(@GUID + 4, 12, 518.818, 171.368, 20.2552), 
(@GUID + 4, 13, 520.56, 181.481, 20.2812), 
(@GUID + 4, 14, 520.894, 185.781, 20.2885), 
(@GUID + 4, 15, 520.322, 191.464, 20.2885), 
(@GUID + 4, 16, 519.701, 197.621, 20.2885), 
(@GUID + 4, 17, 517.853, 206.049, 20.2885), 
(@GUID + 4, 18, 515.544, 217.008, 20.2885), 
(@GUID + 4, 19, 512.538, 229.599, 20.2628), 
(@GUID + 4, 20, 508.3, 238.302, 20.2262), 
(@GUID + 4, 21, 506.819, 241.426, 20.2123), 
(@GUID + 4, 22, 512.112, 230.001, 20.259), 
(@GUID + 4, 23, 515.351, 217.378, 20.2888), 
(@GUID + 4, 24, 517.301, 207.061, 20.2888), 
(@GUID + 4, 25, 518.602, 200.183, 20.2888), 
(@GUID + 4, 26, 519.846, 193.295, 20.2888), 
(@GUID + 4, 27, 520.435, 186.323, 20.2888), 
(@GUID + 4, 28, 520.336, 182.824, 20.2872), 
(@GUID + 4, 29, 518.875, 172.427, 20.26), 
(@GUID + 4, 30, 517.006, 162.098, 20.24), 
(@GUID + 4, 31, 514.486, 151.915, 20.2371), 
(@GUID + 4, 32, 511.512, 141.845, 20.2371), 
(@GUID + 4, 33, 507.316, 128.49, 20.2581);

DELETE FROM creature_path WHERE guid IN (SELECT guid FROM creature WHERE map = 550 AND id = 20040);
INSERT INTO creature_path VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 4, @GUID + 4);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Crystalcore Sentinel
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20041, 550, 3845, 3845, 3, 1, 0, 0, 473.639008, 388.32901, 15.3246, 3.49066, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20041, 550, 3845, 3845, 3, 1, 0, 0, 476.322998, 378.243988, 15.319, 3.35103, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20041, 550, 3845, 3845, 3, 1, 0, 0, 389.993011, 363.854004, 15.3363, 0.279253, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20041, 550, 3845, 3845, 3, 1, 0, 0, 393.282013, 353.825989, 15.3139, 0.349066, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 20041, 550, 3845, 3845, 3, 1, 0, 0, 516.177002, 243.244995, 20.316799, 4.69494, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 20041, 550, 3845, 3845, 3, 1, 0, 0, 530.070984, -158.822006, 20.3428, 3.59538, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 20041, 550, 3845, 3845, 3, 1, 0, 0, 499.912994, 234.990997, 20.329399, 5.91667, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 20041, 550, 3845, 3845, 3, 1, 0, 0, 528.336975, 159.210007, 20.3332, 3.07178, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 9, 20041, 550, 3845, 3845, 3, 1, 0, 0, 522.523987, 136.294998, 20.336, 2.94961, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 10, 20041, 550, 3845, 3845, 3, 1, 0, 0, 523.205994, -137.925003, 20.3386, 3.47321, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20041);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20041, 0, 0, 1, 0, 0, 85, 0, 25000, 25000, 45000, 45000, 11, 37106, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Crystalcore Sentinel - Cast Charged Arcane Explosion"),
(20041, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Crystalcore Sentinel - Emote Text"),
(20041, 0, 2, 0, 0, 0, 85, 0, 30000, 30000, 30000, 30000, 11, 37104, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Crystalcore Sentinel - Cast Overcharge"),
(20041, 0, 3, 0, 2, 0, 100, 1, 0, 15, 0, 0, 11, 34937, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Crystalcore Sentinel - Cast Powered Down");

DELETE FROM `creature_text` WHERE `entry` = 20041;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(20041, 0, 0, "%s's hand begins to glow with Arcane energy!", 16, 0, 100, 0, 0, 0, 0, 0, "Crystalcore Sentinel emote");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Tempest-Smith
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20042, 550, 3845, 3845, 3, 1, 0, 0, 469.981842, 376.430786, 14.9176, 0.280712, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20042, 550, 3845, 3845, 3, 1, 0, 0, 400.082031, 355.388916, 14.8942, 3.300987, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20042, 550, 3845, 3845, 3, 1, 0, 0, 466.530731, 386.327301, 14.8943, 0.222091, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20042, 550, 3845, 3845, 3, 1, 0, 0, 457.151001, 344.334015, 14.9878, 4.99164, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 20042, 550, 3845, 3845, 3, 1, 0, 0, 396.879547, 365.559753, 14.8937, 3.372941, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 20042, 550, 3845, 3845, 3, 1, 0, 0, 426.618011, 334.850006, 14.6985, 4.29351, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20042);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20042, 0, 0, 0, 1, 0, 100, 0, 5000, 5000, 20000, 40000, 11, 34946, 0, 0, 0, 0, 0, 19, 20040, 10, 0, 0, 0, 0, 0, "Tempest-Smith - Out of Combat - Cast 'Golem Repair' (Phase 1) (No Repeat)"),
(20042, 0, 1, 0, 0, 0, 100, 0, 10000, 10000, 20000, 40000, 11, 37120, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Tempest-Smith - In Combat - Cast 'Fragmentation Bomb' (Phase 1) (No Repeat)"),
(20042, 0, 2, 0, 0, 0, 100, 0, 25000, 25000, 45000, 65000, 11, 37112, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Tempest-Smith - In Combat - Cast 'Power Up' (Phase 1) (No Repeat)"),
(20042, 0, 3, 0, 0, 0, 75, 0, 35000, 35000, 35000, 75000, 11, 37118, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tempest-Smith - In Combat - Cast 'Shell Shock' (Phase 1) (No Repeat)"),
(20042, 0, 4, 0, 1, 0, 100, 0, 5000, 5000, 20000, 40000, 11, 34946, 0, 0, 0, 0, 0, 19, 20041, 10, 0, 0, 0, 0, 0, "Tempest-Smith - Out of Combat - Cast 'Golem Repair' (Phase 1) (No Repeat)");

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`=13 AND `SourceGroup`=1 AND `SourceEntry`=34946);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(13, 1, 34946, 0, 0, 31, 0, 3, 20040, 0, 0, 0, "", ""),
(13, 1, 34946, 0, 1, 31, 0, 3, 20041, 0, 0, 0, "", "");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Apprentice Star Scryer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20043, 550, 3845, 3845, 3, 1, 0, 0, 438.087006, -471.080994, 22.1003, 1.39626, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20043, 550, 3845, 3845, 3, 1, 0, 0, 435.639008, -466.82901, 22.1003, 5.02655, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20043, 550, 3845, 3845, 3, 1, 0, 0, 425.113007, -471.938995, 22.1003, 0.261799, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20043, 550, 3845, 3845, 3, 1, 0, 0, 513.288025, -421.953003, 22.1003, 5.11381, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 20043, 550, 3845, 3845, 3, 1, 0, 0, 375.265015, -452.355988, 22.1003, 4.59022, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 20043, 550, 3845, 3845, 3, 1, 0, 0, 391.798004, -459.901001, 22.1003, 3.94444, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 20043, 550, 3845, 3845, 3, 1, 0, 0, 519.810974, -413.351013, 22.1003, 5.2709, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 20043, 550, 3845, 3845, 3, 1, 0, 0, 527.879028, -381.096008, 22.1001, 0.575959, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 9, 20043, 550, 3845, 3845, 3, 1, 0, 0, 531.523987, -379.076996, 22.100201, 2.67035, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 10, 20043, 550, 3845, 3845, 3, 1, 0, 0, 528.726013, -364.972992, 22.100201, 5.41052, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 11, 20043, 550, 3845, 3845, 3, 1, 0, 0, 337.739014, -380.531006, 22.1003, 2.89725, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 12, 20043, 550, 3845, 3845, 3, 1, 0, 0, 516.494995, -247.968002, 20.343201, 1.53589, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 13, 20043, 550, 3845, 3845, 3, 1, 0, 0, 512.656982, -244.061005, 20.315701, 5.65487, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 14, 20043, 550, 3845, 3845, 3, 1, 0, 0, 513.877014, -247.938004, 20.295601, 1.62316, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 15, 20043, 550, 3845, 3845, 3, 1, 0, 0, 330.858002, -377.786011, 22.1003, 5.91667, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 16, 20043, 550, 3845, 3845, 3, 1, 0, 0, 504.087006, -237.533997, 20.306299, 3.82227, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 17, 20043, 550, 3845, 3845, 3, 1, 0, 0, 335.096985, -368.078003, 22.1003, 6.05629, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 18, 20043, 550, 3845, 3845, 3, 1, 0, 0, 500.876007, -238.636002, 20.300699, 4.74729, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 19, 20043, 550, 3845, 3845, 3, 1, 0, 0, 506.165985, -154.225998, 20.356701, 3.9619, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 20, 20043, 550, 3845, 3845, 3, 1, 0, 0, 508.96701, -158.539001, 20.348801, 2.74017, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 21, 20043, 550, 3845, 3845, 3, 1, 0, 0, 506.687988, -157.552002, 20.3571, 3.94444, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 22, 20043, 550, 3845, 3845, 3, 1, 0, 0, 505.605988, -151.263, 20.3535, 2.56563, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 23, 20043, 550, 3845, 3845, 3, 1, 0, 0, 502.494995, -149.417999, 20.3666, 4.90438, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 24, 20043, 550, 3845, 3845, 3, 1, 0, 0, 354.351013, -317.713013, 22.1003, 3.29867, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 25, 20043, 550, 3845, 3845, 3, 1, 0, 0, 352.458008, -319.709015, 22.1003, 1.81514, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20043);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20043, 0, 0, 0, 0, 0, 100, 0, 15000, 15000, 250000, 250000, 11, 37129, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Apprentice Star Scryer - In Combat - Cast 'Arcane Volley' (Phase 1) (No Repeat)"),
(20043, 0, 1, 0, 0, 0, 100, 0, 17000, 17000, 19000, 19000, 11, 38725, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Apprentice Star Scryer - In Combat - Cast 'Arcane Explosion' (Phase 1) (No Repeat)"),
(20043, 0, 2, 0, 0, 0, 100, 0, 15000, 15000, 35000, 65000, 11, 37133, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Apprentice Star Scryer - In Combat - Cast 'Arcane Buffet' (Phase 1) (No Repeat)"),
(20043, 0, 3, 0, 0, 0, 100, 0, 40000, 40000, 40000, 65000, 11, 37132, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Apprentice Star Scryer - In Combat - Cast 'Arcane Shock' (Phase 1) (No Repeat)");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Novice Astromancer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20044, 550, 3845, 3845, 3, 1, 0, 0, 428.962006, -474.042999, 22.1003, 1.90241, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20044, 550, 3845, 3845, 3, 1, 0, 0, 427.989014, -468.894989, 22.1003, 4.62512, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20044, 550, 3845, 3845, 3, 1, 0, 0, 380.024994, -451.002991, 22.1003, 3.47321, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20044, 550, 3845, 3845, 3, 1, 0, 0, 388.877014, -462.480988, 22.1003, 1.62316, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 20044, 550, 3845, 3845, 3, 1, 0, 0, 376.944, -455.144989, 22.1003, 5.60251, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 20044, 550, 3845, 3845, 3, 1, 0, 0, 515.80603, -426.441986, 22.1003, 2.56563, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 20044, 550, 3845, 3845, 3, 1, 0, 0, 521.401978, -415.550995, 22.1003, 2.84489, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 20044, 550, 3845, 3845, 3, 1, 0, 0, 518.083984, -415.480011, 22.1003, 0.331613, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 9, 20044, 550, 3845, 3845, 3, 1, 0, 0, 527.223022, -368.721985, 22.100201, 0.680678, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 10, 20044, 550, 3845, 3845, 3, 1, 0, 0, 526.948975, -375.875, 22.1001, 4.90438, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 11, 20044, 550, 3845, 3845, 3, 1, 0, 0, 335.747009, -376.817993, 22.1003, 4.64258, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 12, 20044, 550, 3845, 3845, 3, 1, 0, 0, 510.536987, -246.791, 20.297199, 6.17846, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 13, 20044, 550, 3845, 3845, 3, 1, 0, 0, 516.322021, -245.612, 20.313, 3.22886, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 14, 20044, 550, 3845, 3845, 3, 1, 0, 0, 502.845001, -244.156006, 20.3911, 1.23918, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 15, 20044, 550, 3845, 3845, 3, 1, 0, 0, 498.681, -241.203003, 20.3193, 1.69297, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 16, 20044, 550, 3845, 3845, 3, 1, 0, 0, 501.312988, -241.167007, 20.2896, 0.541052, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 17, 20044, 550, 3845, 3845, 3, 1, 0, 0, 338.579987, -366.390015, 22.1003, 4.99164, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 18, 20044, 550, 3845, 3845, 3, 1, 0, 0, 505.014008, -159.059006, 20.453501, 6.19592, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 19, 20044, 550, 3845, 3845, 3, 1, 0, 0, 507.289001, -160.423996, 20.359501, 2.32129, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 20, 20044, 550, 3845, 3845, 3, 1, 0, 0, 505.812988, -148.401993, 20.3507, 3.92699, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 21, 20044, 550, 3845, 3845, 3, 1, 0, 0, 503.467987, -153.307007, 20.507299, 5.5676, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 22, 20044, 550, 3845, 3845, 3, 1, 0, 0, 503.184998, -146.248993, 20.3612, 5.5676, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 23, 20044, 550, 3845, 3845, 3, 1, 0, 0, 343.001007, -330.820007, 22.1003, 5.55015, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 24, 20044, 550, 3845, 3845, 3, 1, 0, 0, 346.987, -331.115997, 22.1003, 2.47837, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 25, 20044, 550, 3845, 3845, 3, 1, 0, 0, 351.417999, -316.259003, 22.1003, 5.14872, 7200, 0, 0, 1, 0, 0, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Crimson Hand Battle Mage
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20047, 550, 3845, 3845, 3, 1, 0, 0, 651.703979, -86.652702, 46.9888, 3.82227, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20047, 550, 3845, 3845, 3, 1, 0, 0, 641.15802, -80.689903, 46.888, 4.18879, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20047, 550, 3845, 3845, 3, 1, 0, 0, 651.426025, 87.758102, 46.895802, 2.32129, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20047, 550, 3845, 3845, 3, 1, 0, 0, 642.403015, 80.528801, 46.890999, 2.14675, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 20047, 550, 3845, 3845, 3, 1, 0, 0, 603.494995, 125.061996, 39.5998, 2.9147, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 20047, 550, 3845, 3845, 3, 1, 0, 0, 595.45697, -133.020996, 36.7663, 2.98451, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 20047, 550, 3845, 3845, 3, 1, 0, 0, 597.978027, 114.958, 39.382999, 2.79253, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 20047, 550, 3845, 3845, 3, 1, 0, 0, 587.317993, -118.038002, 37.487701, 3.76991, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20047);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20047, 0, 0, 0, 0, 0, 100, 0, 25000, 25000, 35000, 45000, 11, 37263, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Battle Mage - In Combat - Cast 'Blizzard' (Phase 1) (No Repeat)"),
(20047, 0, 1, 0, 0, 0, 60, 0, 5000, 5000, 15000, 75000, 11, 37265, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Battle Mage - In Combat - Cast 'Cone of Cold' (Phase 1) (No Repeat)"),
(20047, 0, 2, 0, 0, 0, 100, 0, 35000, 35000, 25000, 55000, 11, 37262, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Battle Mage - In Combat - Cast 'Frostbolt Volley' (Phase 1) (No Repeat)");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20047;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20047, 1, 29446, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Crimson Hand Centurion
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20048, 550, 3845, 3845, 3, 1, 0, 0, 723.421997, -42.6315, 46.862202, 5.34071, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20048, 550, 3845, 3845, 3, 1, 0, 0, 723.401001, 42.638302, 46.862202, 0.436332, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20048, 550, 3845, 3845, 3, 1, 0, 0, 644.955017, 78.4049, 46.924999, 2.18166, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20048, 550, 3845, 3845, 3, 1, 0, 0, 651.807007, -89.197098, 46.8866, 3.76991, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 20048, 550, 3845, 3845, 3, 1, 0, 0, 651.478027, 85.361603, 46.985298, 2.46091, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 20048, 550, 3845, 3845, 3, 1, 0, 0, 645.018005, -81.172897, 46.9552, 4.08407, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 20048, 550, 3845, 3845, 3, 1, 0, 0, 605.398987, 113.712997, 41.305901, 2.61765, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 20048, 550, 3845, 3845, 3, 1, 0, 0, 596.609009, -116.181999, 39.084499, 3.56047, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 9, 20048, 550, 3845, 3845, 3, 1, 0, 0, 598.221008, 130.281998, 37.621399, 3.21141, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 10, 20048, 550, 3845, 3845, 3, 1, 0, 0, 607.934021, 119.151001, 41.3022, 2.61856, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 11, 20048, 550, 3845, 3845, 3, 1, 0, 0, 592.643005, -126.735001, 36.768398, 3.57159, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 12, 20048, 550, 3845, 3845, 3, 1, 0, 0, 601.666992, -127.030998, 39.080002, 3.19395, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 13, 20048, 550, 3845, 3845, 3, 1, 0, 0, 642.19397, -5.84332, 46.862202, 0.122173, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 14, 20048, 550, 3845, 3845, 3, 1, 0, 0, 591.137024, -123.029999, 36.825802, 3.57207, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 15, 20048, 550, 3845, 3845, 3, 1, 0, 0, 590.499023, 115.313004, 37.528301, 2.47837, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20048);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20048, 0, 0, 0, 0, 0, 100, 0, 5000, 5000, 30000, 50000, 11, 37268, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Centurion - In Combat - Cast 'Arcane Flurry' (Phase 1) (No Repeat)");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20048;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20048, 1, 25758, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Crimson Hand Blood Knight
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20049, 550, 3845, 3845, 3, 1, 0, 0, 728.14801, 39.560501, 46.862202, 1.69297, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20049, 550, 3845, 3845, 3, 1, 0, 0, 722.734985, -47.1292, 46.862202, 0.471239, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20049, 550, 3845, 3845, 3, 1, 0, 0, 654.185974, -91.095497, 46.825901, 3.68265, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20049, 550, 3845, 3845, 3, 1, 0, 0, 654.737, 88.481796, 46.828899, 2.58309, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 20049, 550, 3845, 3845, 3, 1, 0, 0, 643.370972, -78.528, 46.877701, 4.15388, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 20049, 550, 3845, 3845, 3, 1, 0, 0, 641.161011, 77.830399, 46.884102, 2.07694, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 20049, 550, 3845, 3845, 3, 1, 0, 0, 642.27301, 4.88217, 46.862202, 6.16101, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 20049, 550, 3845, 3845, 3, 1, 0, 0, 601.036987, 127.575996, 38.669498, 3.05433, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 9, 20049, 550, 3845, 3845, 3, 1, 0, 0, 598.754028, -130.386993, 37.9272, 3.08923, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 10, 20049, 550, 3845, 3845, 3, 1, 0, 0, 592.640015, -116.013, 38.144798, 3.66519, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 11, 20049, 550, 3845, 3845, 3, 1, 0, 0, 594.700989, 114.735001, 38.617802, 2.67035, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20049);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20049, 0, 0, 0, 0, 0, 100, 0, 5000, 5000, 25000, 50000, 11, 39077, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Blood Knight - In Combat - Cast 'Hammer of Justice' (Phase 1) (No Repeat)"),
(20049, 0, 1, 0, 12, 0, 100, 0, 20, 20, 15000, 15000, 11, 37259, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Blood Knight - Target Between 20-20% Health - Cast 'Hammer of Wrath' (Phase 1) (No Repeat)"),
(20049, 0, 2, 0, 14, 0, 100, 0, 100, 30, 35000, 35000, 11, 37257, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Blood Knight - Friendly At 100 Health - Cast 'Flash of Light' (Phase 1) (No Repeat)"),
(20049, 0, 3, 0, 0, 0, 100, 0, 60000, 60000, 120000, 160000, 11, 37257, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Blood Knight - In Combat - Cast 'Flash of Light' (Phase 1) (No Repeat)"),
(20049, 0, 4, 0, 74, 0, 100, 0, 0, 50, 40000, 40000, 11, 37260, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Blood Knight - On Friendly Between 0-50% Health - Cast 'Renew' (Phase 1) (No Repeat)"),
(20049, 0, 5, 0, 15, 0, 100, 0, 0, 0, 15, 0, 11, 39078, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Blood Knight - Friendly Crowd Controlled - Cast 'Cleanse' (Phase 1) (No Repeat)");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20049;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20049, 1, 30670, 0, 27406, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Crimson Hand Inquisitor
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20050, 550, 3845, 3845, 3, 1, 0, 0, 730.171021, 45.347698, 46.862202, 3.4383, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20050, 550, 3845, 3845, 3, 1, 0, 0, 727.479004, -46.945, 46.862099, 2.11185, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20050, 550, 3845, 3845, 3, 1, 0, 0, 601.125, 119.014999, 39.590599, 2.70536, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20050, 550, 3845, 3845, 3, 1, 0, 0, 585.398987, -127.764999, 36.050499, 3.51448, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 20050, 550, 3845, 3845, 3, 1, 0, 0, 639.661987, -3.34107, 46.862202, 0.05236, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20050);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20050, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 11, 37274, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Inquisitor - On Aggro - Cast 'Power Infusion' (Phase 1) (No Repeat)"),
(20050, 0, 1, 0, 0, 0, 100, 0, 35000, 35000, 40000, 65000, 11, 37274, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Inquisitor - In Combat - Cast 'Power Infusion' (Phase 1) (No Repeat)"),
(20050, 0, 2, 0, 0, 0, 100, 0, 25000, 25000, 50000, 60000, 11, 37276, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Inquisitor - In Combat - Cast 'Mind Flay' (Phase 1) (No Repeat)"),
(20050, 0, 3, 0, 0, 0, 100, 0, 5000, 5000, 20000, 40000, 11, 37275, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Crimson Hand Inquisitor - In Combat - Cast 'Shadow Word: Pain' (Phase 1) (No Repeat)");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20050;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20050, 1, 28739, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Crystalcore Mechanic
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20052, 550, 3845, 3845, 3, 1, 0, 0, 469.932007, 393.256989, 15.0503, 5.06145, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 20052, 550, 3845, 3845, 3, 1, 0, 0, 481.118988, 376.113007, 15.8953, 2.37365, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 20052, 550, 3845, 3845, 3, 1, 0, 0, 465.414001, 336.679993, 15.8237, 2.58309, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 20052, 550, 3845, 3845, 3, 1, 0, 0, 390.006989, 370.393005, 15.2625, 4.27606, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 20052, 550, 3845, 3845, 3, 1, 0, 0, 454.040009, 334.519989, 15.2268, 0.279253, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 20052, 550, 3845, 3845, 3, 1, 0, 0, 388.994995, 355.609009, 15.7319, 5.68977, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 20052, 550, 3845, 3845, 3, 1, 0, 0, 425.733002, 323.265015, 15.5336, 1.8675, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 20052, 550, 3845, 3845, 3, 1, 0, 0, 418.131012, 328.526001, 15.5518, 6.12611, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (20052);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(20052, 0, 0, 0, 0, 0, 75, 0, 15000, 15000, 35000, 35000, 11, 37123, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Crystalcore Mechanic - In Combat - Cast 'Saw Blade' (Phase 1) (No Repeat)"),
(20052, 0, 1, 0, 1, 0, 100, 0, 5000, 5000, 20000, 40000, 11, 37121, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Crystalcore Mechanic - Out of Combat - Cast 'Recharge' (Phase 1) (No Repeat)");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Lord Sanguinar
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20060, 550, 3845, 3845, 3, 1, 0, 0, 785.781982, -20.3995, 48.811798, 2.30383, 608400, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 20060;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(20060, 0, 0, "Blood for blood!", 14, 0, 100, 0, 0, 11152, 20859, 0, "sanguinar SAY_SANGUINAR_AGGRO"),
(20060, 1, 0, "NO! I... will... not...", 14, 0, 100, 0, 0, 11153, 20858, 0, "sanguinar SAY_SANGUINAR_DEATH");

DELETE FROM `creature_template_aura` WHERE `entry` IN (20060);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(20060, 8876);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20060;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20060, 1, 29424, 0, 30391, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Grand Astromancer Capernian
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20062, 550, 3845, 3845, 3, 1, 0, 0, 792.40802, -13.2415, 48.811798, 2.68781, 608400, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 20062;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(20062, 0, 0, "The sin\'dorei reign supreme!", 14, 0, 100, 0, 0, 11117, 20847, 0, "capernian SAY_CAPERNIAN_AGGRO"),
(20062, 1, 0, "This is not over!", 14, 0, 100, 0, 0, 11118, 20848, 0, "capernian SAY_CAPERNIAN_DEATH");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20062;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20062, 1, 30392, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Master Engineer Telonicus
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20063, 550, 3845, 3845, 3, 1, 0, 0, 792.724976, 12.7754, 48.811798, 3.59538, 608400, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 20063;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(20063, 0, 0, "Anar\'alah belore!", 14, 0, 100, 0, 0, 11157, 21705, 0, "telonicus SAY_TELONICUS_AGGRO"),
(20063, 1, 0, "More perils... await...", 14, 0, 100, 0, 0, 11158, 20861, 0, "telonicus SAY_TELONICUS_DEATH");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20063;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20063, 1, 30389, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Thaladred the Darkener
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 20064, 550, 3845, 3845, 3, 1, 0, 0, 785.807007, 19.4862, 48.811798, 3.97935, 608400, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 20064;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(20064, 0, 0, "Prepare yourselves!", 14, 0, 100, 0, 0, 11203, 35758, 0, "thaladred SAY_THALADRED_AGGRO"),
(20064, 1, 0, "Forgive me, my prince! I have... failed.", 14, 0, 100, 0, 0, 11204, 20904, 0, "thaladred SAY_THALADRED_DEATH"),
(20064, 2, 0, "%s sets eyes on $n!", 16, 0, 100, 0, 0, 0, 11074, 0, "thaladred EMOTE_THALADRED_GAZE");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 20064;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(20064, 1, 30388, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  World Trigger
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 22515, 550, 3845, 3845, 3, 1, 0, 0, 810.192993, -0.727374, 50.1339, 3.14159, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 22515;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(22515, 1, 0, "The Gate of the Blue Sapphire is under attack!", 41, 0, 100, 0, 0, 0, 29296, 3, "World Trigger - SOA - The Gate of the Blue Sapphire is under attack"),
(22515, 2, 0, "The Gate of the Green Emerald is under attack!", 41, 0, 100, 0, 0, 0, 29297, 3, "World Trigger - SOA - The Gate of the Green Emerald is under attack"),
(22515, 3, 0, "The Gate of the Red Sun is under attack!", 41, 0, 100, 0, 0, 0, 29298, 3, "World Trigger - SOA - The Gate of the Red Sun is under attack"),
(22515, 4, 0, "The Gate of the Purple Amethyst is under attack!", 41, 0, 100, 0, 0, 0, 29299, 3, "World Trigger - SOA - The Gate of the Purple Amethyst is under attack"),
(22515, 5, 0, "The Gate of the Yellow Moon is under attack!", 41, 0, 100, 0, 0, 0, 29300, 3, "World Trigger - SOA - The Gate of the Yellow Moon is under attack"),
(22515, 6, 0, "The Gate of the Yellow Moon was destroyed!", 41, 0, 100, 0, 0, 0, 29304, 3, "World Trigger - SOA - The Gate of the Yellow Moon was destroyed"),
(22515, 7, 0, "The Gate of the Purple Amethyst was destroyed!", 41, 0, 100, 0, 0, 0, 29305, 3, "World Trigger - SOA - The Gate of the Purple Amethyst was destroyed"),
(22515, 8, 0, "The Gate of the Red Sun was destroyed!", 41, 0, 100, 0, 0, 0, 29306, 3, "World Trigger - SOA - The Gate of the Red Sun was destroyed"),
(22515, 9, 0, "The Gate of the Green Emerald was destroyed!", 41, 0, 100, 0, 0, 0, 29307, 3, "World Trigger - SOA - The Gate of the Green Emerald was destroyed"),
(22515, 10, 0, "The Gate of the Blue Sapphire was destroyed!", 41, 0, 100, 0, 0, 0, 29308, 3, "World Trigger - SOA - The Gate of the Blue Sapphire was destroyed"),
(22515, 11, 0, "The Eastern Graveyard has been captured by the Alliance!", 41, 0, 100, 0, 0, 8212, 29925, 3, "World Trigger - SOA - The Eastern Graveyard has been captured by the Alliance"),
(22515, 12, 0, "The Western Graveyard has been captured by the Alliance!", 41, 0, 100, 0, 0, 8212, 29926, 3, "World Trigger - SOA - The Western Graveyard has been captured by the Alliance"),
(22515, 13, 0, "The Southern Graveyard has been captured by the Alliance!", 41, 0, 100, 0, 0, 8212, 29927, 3, "World Trigger - SOA - The Southern Graveyard has been captured by the Alliance"),
(22515, 14, 0, "The Eastern Graveyard has been captured by the Horde!", 41, 0, 100, 0, 0, 8174, 29928, 3, "World Trigger - SOA - The Eastern Graveyard has been captured by the Horde"),
(22515, 15, 0, "The Western Graveyard has been captured by the Horde!", 41, 0, 100, 0, 0, 8174, 29929, 3, "World Trigger - SOA - The Western Graveyard has been captured by the Horde"),
(22515, 16, 0, "The Southern Graveyard has been captured by the Horde!", 41, 0, 100, 0, 0, 8174, 29930, 3, "World Trigger - SOA - The Southern Graveyard has been captured by the Horde"),
(22515, 17, 0, "The relic chamber is under attack!", 41, 0, 100, 0, 0, 0, 33072, 3, "World Trigger - SOA - The relic chamber is under attack"),
(22515, 18, 0, "The chamber has been breached! The titan relic is vulnerable!", 41, 0, 100, 0, 0, 0, 33073, 3, "World Trigger - SOA - The chamber has been breached");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  World Trigger (Large AOI)
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 22517, 550, 3845, 3845, 3, 1, 0, 0, 855.75, -1.33504, 112.825996, 3.83972, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 2, 22517, 550, 3845, 3845, 3, 1, 0, 0, 849.408997, 37.112701, 77.683998, 4.92183, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 22517, 550, 3845, 3845, 3, 1, 0, 0, 851.596985, 17.912901, 109.899002, 1.27409, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 22517, 550, 3845, 3845, 3, 1, 0, 0, 847.911987, -16.2705, 64.802299, 4.66003, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 5, 22517, 550, 3845, 3845, 3, 1, 0, 0, 848.437012, 30.2841, 92.795097, 4.81711, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 6, 22517, 550, 3845, 3845, 3, 1, 0, 0, 844.856018, 6.18553, 65.862099, 0.244346, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 7, 22517, 550, 3845, 3845, 3, 1, 0, 0, 846.630005, -37.764, 84.406097, 2.61799, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 8, 22517, 550, 3845, 3845, 3, 1, 0, 0, 847.203003, -31.359699, 99.579697, 0.820305, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 9, 22517, 550, 3845, 3845, 3, 1, 0, 0, 847.840027, 14.6727, 64.725098, 3.78736, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 10, 22517, 550, 3845, 3845, 3, 1, 0, 0, 844.888, -7.43957, 66.139801, 0.244346, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 11, 22517, 550, 3845, 3845, 3, 1, 0, 0, 852.716003, -17.1614, 111.899002, 5.60251, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 12, 22517, 550, 3845, 3845, 3, 1, 0, 0, 800.02002, -62.717201, 109.616997, 1.6057, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 13, 22517, 550, 3845, 3845, 3, 1, 0, 0, 785.424011, -52.299801, 134.914993, 4.71239, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 14, 22517, 550, 3845, 3845, 3, 1, 0, 0, 799.481995, 38.383999, 84.188599, 3.83972, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 15, 22517, 550, 3845, 3845, 3, 1, 0, 0, 775.731995, -61.3694, 119.499001, 5.8294, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 16, 22517, 550, 3845, 3845, 3, 1, 0, 0, 798.812012, 61.567001, 115.344002, 3.76991, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 17, 22517, 550, 3845, 3845, 3, 1, 0, 0, 799.882996, -39.7906, 86.040901, 3.31613, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 18, 22517, 550, 3845, 3845, 3, 1, 0, 0, 778.817993, 56.698502, 126.989998, 2.51327, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 19, 22517, 550, 3845, 3845, 3, 1, 0, 0, 786.060974, 65.858299, 100.425003, 3.26377, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 20, 22517, 550, 3845, 3845, 3, 1, 0, 0, 766.724976, -0.726238, 50.1339, 0.191986, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 21, 22517, 550, 3845, 3845, 3, 1, 0, 0, 732.947021, -0.566178, 46.862099, 3.61283, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 22, 22517, 550, 3845, 3845, 3, 1, 0, 0, 701.935974, 66.050697, 46.862202, 3.12414, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 23, 22517, 550, 3845, 3845, 3, 1, 0, 0, 708.809021, -0.769152, 46.862202, 5.14872, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 24, 22517, 550, 3845, 3845, 3, 1, 0, 0, 699.30603, -67.627502, 46.862202, 1.51844, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 25, 22517, 550, 3845, 3845, 3, 1, 0, 0, 665.109009, -0.950598, 46.862202, 4.41568, 7200, 0, 0, 1, 0, 0, 0, 0, 0);

/* Nether Vapor (npcID: 21002) will now "float" correctly */
UPDATE `creature_template` SET `unit_flags` = 32768, `InhabitType` = 4 WHERE `entry` = 21002;

/* Damage Buff */
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20031;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20032;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20033;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20034;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20035;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20036;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20037;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20038;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20039;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20040;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20041;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20042;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20043;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20044;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20045;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20046;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20047;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20048;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20049;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20050;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20052;

/* Bossess Health and Damage Buff */
-- Al'ar
UPDATE `creature_template` SET `DamageModifier` = 45.5 WHERE `entry` = 19514;
-- Void Reaver
UPDATE `creature_template` SET `DamageModifier` = 45.5 WHERE `entry` = 19516;
-- High Astromancer Solarian
UPDATE `creature_template` SET `DamageModifier` = 45.5 WHERE `entry` = 18805;
-- Kael'thas Sunstrider
UPDATE `creature_template` SET `DamageModifier` = 45.5 WHERE `entry` = 19622;
-- Kael'thas Sunstrider's Adds
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20060;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20062;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20063;
UPDATE `creature_template` SET `DamageModifier` = 9.75 WHERE `entry` = 20064;

