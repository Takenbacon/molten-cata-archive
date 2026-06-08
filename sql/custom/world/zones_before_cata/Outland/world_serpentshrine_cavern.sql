/*---------------------------------------------------------------------------------------------------------------*/
/*                                             SERPENTSHRINE CAVERN                                              */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `gameobject_template` WHERE `entry` IN
(
    183407,183490,184203,184204,184205,184568,184956,185051,185052,185053,185054,185114,185115,185117,185118
);
INSERT INTO `gameobject_template` (`entry`,`type`,`displayId`,`name`,`IconName`,`castBarCaption`,`unk1`,`faction`,`flags`,`size`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`data0`,`data1`,`data2`,`data3`,`data4`,`data5`,`data6`,`data7`,`data8`,`data9`,`data10`,`data11`,`data12`,`data13`,`data14`,`data15`,`data16`,`data17`,`data18`,`data19`,`data20`,`data21`,`data22`,`data23`,`AIName`,`ScriptName`,`VerifiedBuild`) VALUES
(185118,1,7147,"Serpentshrine Console","","","",0,16,0.42,0,0,0,0,0,0,0,86,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(183407,11,7043,"Doodad_CF_elevatorPlatform01","","","",0,40,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340),
(185115,1,7147,"Serpentshrine Console","","","",0,16,0.458642,0,0,0,0,0,0,0,86,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",0),
(185052,0,7265,"Shield Generator","","","",0,0,2.1,0,0,0,0,0,0,0,1718,2000,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(184956,25,6527,"Strange Pool","","","",0,0,3,0,0,0,0,0,0,20,17519,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","go_strange_pool",11723),
(183490,11,7060,"Doodad_CF_elevatorPlatform_small01","","","",0,40,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340),
(184203,0,7155,"Doodad_Coilfang_Raid_Bridge_Part01","","","",1375,32,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340),
(184204,0,7156,"Doodad_Coilfang_Raid_Bridge_Part02","","","",1375,32,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340),
(184568,0,7190,"Lady Vashj Bridge Console","","","",0,32,1,0,0,0,0,0,0,0,86,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","go_bridge_console",11723),
(184205,0,7157,"Doodad_Coilfang_Raid_Bridge_Part03","","","",1375,32,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340),
(185051,0,7265,"Shield Generator","","","",0,0,2.1,0,0,0,0,0,0,0,1718,2000,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(185053,0,7265,"Shield Generator","","","",0,0,2.1,0,0,0,0,0,0,0,1718,2000,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(185054,0,7265,"Shield Generator","","","",0,0,2.1,0,0,0,0,0,0,0,1718,2000,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723),
(185114,1,7147,"Serpentshrine Console","","","",0,16,0.458642,0,0,0,0,0,0,0,86,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",0),
(185117,1,7147,"Serpentshrine Console","","","",0,16,0.46,0,0,0,0,0,0,0,86,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",11723);

DELETE FROM `gameobject` WHERE `map` = 548;
SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
--  Doodad_CF_elevatorPlatform01
(@GUID + 1, 183407, 548, 3607, 3607, 1, 1, 50, -0.0071, 820.200012, 3.15, 0, 0, 1, 0.001, 500, 100, 1),
--  Doodad_CF_elevatorPlatform_small01
(@GUID + 2, 183490, 548, 3607, 3607, 1, 1, -58.900002, -98.699997, -52.790001, 3.13366, 0, 0, 0.999992, 0.003968, 500, 100, 1),
--  Doodad_Coilfang_Raid_Bridge_Part01
(@GUID + 3, 184203, 548, 3607, 3607, 1, 1, 26.328501, -654.494995, 15.4742, 3.14159, 0, 0, 1, -0, 7200, 255, 1),
--  Doodad_Coilfang_Raid_Bridge_Part02
(@GUID + 4, 184204, 548, 3607, 3607, 1, 1, 26.328501, -654.494995, 15.4742, 3.14159, 0, 0, 1, -0, 7200, 255, 1),
--  Doodad_Coilfang_Raid_Bridge_Part03
(@GUID + 5, 184205, 548, 3607, 3607, 1, 1, 26.328501, -654.494995, 15.4742, 3.14159, 0, 0, 1, -0, 7200, 255, 1),
--  Lady Vashj Bridge Console
(@GUID + 6, 184568, 548, 3607, 3607, 1, 1, 47.756699, -581.828979, 4.65559, 3.14159, 0, 0, 1, -0, 7200, 255, 1),
--  Strange Pool
(@GUID + 7, 184956, 548, 3607, 3607, 1, 1, 38.68837, -418.0894, -19.8813, 5.532695, 0, 0, 0, 1, 10, 0, 1),
--  Serpentshrine Console
(@GUID + 8, 185114, 548, 3607, 3607, 1, 1, 457.411011, -555.27002, -6.99645, 1.83259, 0, 0, 1, -0, 7200, 255, 0),
--  Serpentshrine Console
(@GUID + 9, 185115, 548, 3607, 3607, 1, 1, 373.139008, -465.105988, 30.7164, 3.22886, 0, 0, 1, -0, 7200, 255, 0),
--  Serpentshrine Console
(@GUID + 10, 185117, 548, 3607, 3607, 1, 1, -245.729004, -381.393005, -0.187039, 2.87979, 0, 0, 1, -0, 7200, 255, 0),
--  Serpentshrine Console
(@GUID + 11, 185118, 548, 3607, 3607, 1, 1, 123.258003, -432.356995, -1.19655, 4.79966, 0, 0, 1, -0, 7200, 255, 0);

DELETE FROM `creature_template_mount` WHERE `entry` IN
(
    21212,21213,21214,21215,21216,21217,21218,21220,21221,21224,21226,21227,21228,21229,
    21230,21231,21232,21246,21251,21253,21260,21263,21301,21339,21806,21863,21873,21964,
    21965,21966,21918,21933,21934,21865,21857,21875,21913,22207,22140,22055,22056,22009,
    21958,21987,21508,22104
);

DELETE FROM `creature_template_aura` WHERE `entry` IN
(
    21212,21213,21214,21215,21216,21217,21218,21220,21221,21224,21226,21227,21228,21229,
    21230,21231,21232,21246,21251,21253,21260,21263,21301,21339,21806,21863,21873,21964,
    21965,21966,21918,21933,21934,21865,21857,21875,21913,22207,22140,22055,22056,22009,
    21958,21987,21508,22104
);

DELETE FROM `creature_template_path` WHERE `entry` IN
(
    21212,21213,21214,21215,21216,21217,21218,21220,21221,21224,21226,21227,21228,21229,
    21230,21231,21232,21246,21251,21253,21260,21263,21301,21339,21806,21863,21873,21964,
    21965,21966,21918,21933,21934,21865,21857,21875,21913,22207,22140,22055,22056,22009,
    21958,21987,21508,22104
);

DELETE FROM `creature_template_emote` WHERE `entry` IN
(
    21212,21213,21214,21215,21216,21217,21218,21220,21221,21224,21226,21227,21228,21229,
    21230,21231,21232,21246,21251,21253,21260,21263,21301,21339,21806,21863,21873,21964,
    21965,21966,21918,21933,21934,21865,21857,21875,21913,22207,22140,22055,22056,22009,
    21958,21987,21508,22104
);

DELETE FROM `creature_template_bytes` WHERE `entry` IN
(
    21212,21213,21214,21215,21216,21217,21218,21220,21221,21224,21226,21227,21228,21229,
    21230,21231,21232,21246,21251,21253,21260,21263,21301,21339,21806,21863,21873,21964,
    21965,21966,21918,21933,21934,21865,21857,21875,21913,22207,22140,22055,22056,22009,
    21958,21987,21508,22104
);

DELETE FROM `creature_text` WHERE `entry` IN
(
    21212,21213,21214,21215,21216,21217,21218,21220,21221,21224,21226,21227,21228,21229,
    21230,21231,21232,21246,21251,21253,21260,21263,21301,21339,21806,21863,21873,21964,
    21965,21966,21918,21933,21934,21865,21857,21875,21913,22207,22140,22055,22056,22009,
    21958,21987,21508,22104
);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN
(
    21212,21213,21214,21215,21216,21217,21218,21220,21221,21224,21226,21227,21228,21229,
    21230,21231,21232,21246,21251,21253,21260,21263,21301,21339,21806,21863,21873,21964,
    21965,21966,21918,21933,21934,21865,21857,21875,21913,22207,22140,22055,22056,22009,
    21958,21987,21508,22104
);
/*

DELETE FROM `creature_loot_template` WHERE `entry` IN
(
    21212,21213,21214,21215,21216,21217,21218,21220,21221,21224,21226,21227,21228,21229,
    21230,21231,21232,21246,21251,21253,21260,21263,21301,21339,21806,21863,21873,21964,
    21965,21966,21918,21933,21934,21865,21857,21875,21913,22207,22140,22055,22056,22009,
    21958,21987,21508,22104
);
*/

DELETE FROM `creature_template` WHERE `entry` IN
(
    21212,21213,21214,21215,21216,21217,21218,21220,21221,21224,21226,21227,21228,21229,
    21230,21231,21232,21246,21251,21253,21260,21263,21301,21339,21806,21863,21873,21964,
    21965,21966,21918,21933,21934,21865,21857,21875,21913,22207,22140,22055,22056,22009,
    21958,21987,21508,22104
);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `modelid1`, `modelid2`, `modelid3`, `modelid4`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `rank`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `trainer_type`, `trainer_spell`, `trainer_class`, `trainer_race`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `resistance1`, `resistance2`, `resistance3`, `resistance4`, `resistance5`, `resistance6`, `spell1`, `spell2`, `spell3`, `spell4`, `spell5`, `spell6`, `spell7`, `spell8`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `InhabitType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `ExperienceModifier`, `RacialLeader`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `movementId`, `RegenHealth`, `mechanic_immune_mask`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(21212,0,0,0,0,0,20748,0,0,0,"Lady Vashj","Coilfang Matron","",0,73,73,1,16,0,1,1.14286,1,3,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,76,21212,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1384586,1692271,"",0,1,1,560,500,1,35,1,0,29906,0,0,0,0,0,188,1,650854239,0x00000001,"boss_lady_vashj",12340),
(21213,0,0,0,0,0,20739,0,0,0,"Morogrim Tidewalker","","",0,73,73,1,16,0,1,1.14286,1,3,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,5,76,21213,0,0,0,0,0,0,0,0,37730,37764,38028,37854,0,0,0,0,0,0,1344276,1659600,"",0,3,1,525,1,1,35,1,0,0,0,0,0,0,0,188,1,650854239,0x00000001,"boss_morogrim_tidewalker",12340),
(21214,0,0,0,0,0,20662,0,0,0,"Fathom-Lord Karathress","","",0,73,73,1,16,0,1,1.14286,1,3,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,76,21214,0,0,0,0,0,0,0,0,38441,38445,0,0,0,0,0,0,0,0,1311403,1619016,"",0,3,1,210,75,1,35,1,0,0,0,0,0,0,0,188,1,650854239,0x00000001,"boss_fathomlord_karathress",12340),
(21215,0,0,0,0,0,20514,0,0,0,"Leotheras the Blind","","",0,73,73,1,16,0,1,1.14286,1,3,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,76,21215,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1293164,1596498,"",0,3,1,350,1,1,35,1,0,0,0,0,0,0,0,188,1,650854239,0x00000101,"boss_leotheras_the_blind",12340),
(21216,0,0,0,0,0,20162,0,0,0,"Hydross the Unstable","Duke of Currents","",0,73,73,1,16,0,1,1.14286,1,3,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,4,108,21216,0,0,0,0,0,0,0,0,38235,38218,38230,38246,0,0,0,0,0,0,1348394,1664684,"",0,3,1,315,40,1,35,1,0,0,0,0,0,0,0,164,1,650854239,0x00000001,"boss_hydross_the_unstable",12340),
(21217,0,0,0,0,0,20216,0,0,0,"The Lurker Below","","",0,73,73,1,14,0,1,1.14286,1,3,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,1,76,21217,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1340096,1654440,"",0,7,1,350,1,1,35,1,0,0,0,0,0,0,0,0,1,650854239,0x00000001,"boss_the_lurker_below",12340),
(21218,0,0,0,0,0,20200,0,0,0,"Vashj'ir Honor Guard","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,21218,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,3538,17905,"SmartAI",0,3,1,24.5,1,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21220,0,0,0,0,0,20212,0,0,0,"Coilfang Priestess","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,21220,0,0,0,0,0,0,0,0,38580,38582,38585,0,0,0,0,0,0,0,3590,18171,"SmartAI",0,3,1,17.5,15,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21221,0,0,0,0,0,20201,0,0,0,"Coilfang Beast-Tamer","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,21221,0,0,0,0,0,0,0,0,38904,38474,38484,0,0,0,0,0,0,0,3665,18552,"SmartAI",0,3,1,24.5,1,1,7.5,1,0,0,0,0,0,0,0,167,1,618872831,0x00000000,"",12340),
(21224,0,0,0,0,0,5293,0,0,0,"Tidewalker Depth-Seer","","",0,71,71,1,16,0,2,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,21224,0,0,0,0,0,0,0,0,38657,38658,38659,0,0,0,0,0,0,0,3716,18807,"SmartAI",0,3,1,17.5,15,1,7.5,1,0,0,0,0,0,0,0,167,1,619397115,0x00000000,"",12340),
(21226,0,0,0,0,0,1773,0,0,0,"Tidewalker Shaman","","",0,71,71,1,16,0,2,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,21226,0,0,0,0,0,0,0,0,39065,39066,39067,0,0,0,0,0,0,0,3627,18356,"SmartAI",0,3,1,17.5,15,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21227,0,0,0,0,0,391,0,0,0,"Tidewalker Harpooner","","",0,71,71,1,16,0,2,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,21227,0,0,0,0,0,0,0,0,38661,39060,39061,0,0,0,0,0,0,0,3606,18253,"SmartAI",0,3,1,17.5,1,1,7.5,1,0,0,0,0,0,0,0,167,1,619397115,0x00000000,"",12340),
(21228,0,0,0,0,0,5286,0,0,0,"Tidewalker Hydromancer","","",0,71,71,1,16,0,2,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,21228,0,0,0,0,0,0,0,0,39062,39063,39064,0,0,0,0,0,0,0,3630,18370,"SmartAI",0,3,1,17.5,15,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21229,0,0,0,0,0,20640,0,0,0,"Greyheart Tidecaller","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,21229,0,0,0,0,0,0,0,0,39027,0,0,0,0,0,0,0,0,0,3629,18364,"SmartAI",0,3,1,17.5,15,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21230,0,0,0,0,0,20635,0,0,0,"Greyheart Nether-Mage","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,21230,0,0,0,0,0,0,0,0,38647,38634,38633,38642,38647,38648,38641,38635,0,0,3573,18084,"SmartAI",0,3,1,17.5,15,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21231,0,0,0,0,0,20636,0,0,0,"Greyheart Shield-Bearer","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,21231,0,0,0,0,0,0,0,0,38631,38630,0,0,0,0,0,0,0,0,3693,18688,"SmartAI",0,3,1,17.5,1,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21232,0,0,0,0,0,20637,0,0,0,"Greyheart Skulker","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,21232,0,0,0,0,0,0,0,0,38625,30798,0,0,0,0,0,0,0,0,3659,18518,"SmartAI",0,3,1,17.5,1,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21246,0,0,0,0,0,18030,0,0,0,"Serpentshrine Sporebat","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,33,0,0,0,0,1,73,21246,0,0,0,0,0,0,0,0,38461,5100,0,0,0,0,0,0,0,0,0,0,"SmartAI",0,3,1,10.5,1,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21251,0,0,0,0,0,20812,0,0,0,"Underbog Colossus","","",0,72,72,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,5,328,21251,0,80002,0,0,0,0,0,0,38971,39031,39032,39044,39044,38971,38718,0,0,0,3590,18169,"SmartAI",0,3,1,52.5,1,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21253,0,0,0,0,0,11172,0,0,0,"Tainted Water Elemental","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,4,72,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1.05,1,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21260,0,0,0,0,0,5564,0,0,0,"Purified Water Elemental","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,4,72,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1.05,1,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21263,0,0,0,0,0,20639,0,0,0,"Greyheart Technician","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,21263,0,0,0,0,0,0,0,0,38995,0,0,0,0,0,0,0,0,0,3558,18009,"SmartAI",0,3,1,1.4,1,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"",12340),
(21301,0,0,0,0,0,20205,0,0,0,"Coilfang Shatterer","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,21301,0,0,0,0,0,0,0,0,38591,0,0,0,0,0,0,0,0,0,3668,18567,"SmartAI",0,3,1,17.5,1,1,7.5,1,0,0,0,0,0,0,0,167,1,618872831,0x00000000,"",12340),
(21339,0,0,0,0,0,20642,0,0,0,"Coilfang Hate-Screamer","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,21339,0,0,0,0,0,0,0,0,38491,38496,0,0,0,0,0,0,0,0,3629,18366,"SmartAI",0,3,1,17.5,15,1,7.5,1,0,0,0,0,0,0,0,167,1,618872831,0x00000000,"",12340),
(21508,0,0,0,0,0,1004,0,0,0,"Coilfang Frenzy","","",0,70,70,0,14,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,1,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,2,1,20,1,1,7.5,1,0,0,0,0,0,0,0,188,1,618872831,0x00000000,"",12340),
(21806,0,0,0,0,0,20638,0,0,0,"Greyheart Spellbinder","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,0,0,0,0,0,0,0,0,0,37531,39076,0,0,0,0,0,0,0,0,0,0,"",0,3,1,14,25,1,7.5,1,0,0,0,0,0,0,0,167,1,0,0x00000000,"npc_leotheras_greyheart_spellbinder",12340),
(21857,0,0,0,0,0,20607,0,0,0,"Inner Demon","","",0,70,70,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,3,8,0,0,0,0,0,0,0,0,0,39309,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1.04125,1,1,7.5,1,0,0,0,0,0,0,0,121,1,1,0x00000000,"npc_leotheras_inner_demon",12340),
(21863,0,0,0,0,0,20560,0,0,0,"Serpentshrine Lurker","","",0,70,70,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,4,328,21863,0,80001,0,0,0,0,0,0,38655,38650,0,0,0,0,0,0,0,0,0,0,"SmartAI",0,3,1,10.5,1,1,7.5,1,0,0,0,0,0,0,0,52,1,0,0x00000000,"",12340),
(21865,21919,0,0,0,0,19365,0,0,0,"Coilfang Ambusher","","",0,70,70,1,14,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,0,0,37770,37790,0,0,0,0,0,0,0,0,0,0,"",0,3,1,3.5,1,1,7.5,1,0,0,0,0,0,0,0,144,1,0,0x00000000,"npc_lurker_coilfang_ambusher",12340),
(21873,21918,0,0,0,0,18384,0,0,0,"Coilfang Guardian","","",0,70,70,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,0,0,28168,9080,0,0,0,0,0,0,0,0,0,0,"",0,3,1,7,1,1,7.5,1,0,0,0,0,0,0,0,144,1,0,0x00000000,"npc_lurker_coilfang_guardian",12340),
(21875,0,0,0,0,0,20568,0,0,0,"Shadow of Leotheras","","",0,73,73,1,16,0,1.2,1.14286,1,3,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,3,76,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,350,1,1,35,1,0,0,0,0,0,0,0,188,1,650854239,0x00000001,"boss_shadow_of_leotheras",12340),
(21913,0,0,0,0,0,20782,0,0,0,"Water Globule","","",0,73,73,1,16,0,0.5,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,9.8,1,1,7.5,1,0,0,0,0,0,0,0,69,1,0,0x00000000,"npc_morogrim_water_globule",12340),
(21918,0,0,0,0,0,18384,0,0,0,"Coilfang Guardian (1\)","","",0,70,70,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,0,0,28168,9080,0,0,0,0,0,0,0,0,0,0,"",0,3,1,13.5,1,1,13,1,0,0,0,0,0,0,0,144,1,0,0x00000000,"",12340),
(21933,0,0,0,0,0,19725,15880,0,0,"Hydross Beam Helper","","",0,70,70,0,35,0,1,1.14286,1,0,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,0.7,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0x00000080,"",12340),
(21934,0,0,0,0,0,19725,15880,0,0,"Hydross Cleansing Field Helper","","",0,70,70,0,14,0,1,1.14286,1,0,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,0.7,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0x00000080,"",12340),
(21958,0,0,0,0,0,20076,0,0,0,"Enchanted Elemental","","",0,70,70,1,16,0,1,1.14286,1,0,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,4,72,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1.1022,1,1,1,1,0,0,0,0,0,0,0,188,1,619397115,0x00000000,"npc_vashj_enchanted_elemental",12340),
(21964,0,0,0,0,0,20672,0,0,0,"Fathom-Guard Caribdis","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,0,0,0,0,0,0,0,0,0,38330,38335,38337,38358,0,0,0,0,0,0,0,0,"",0,3,1,105,50,1,7.5,1,0,0,0,0,0,0,0,167,1,619397119,0x00000000,"boss_fathomguard_caribdis",12340),
(21965,0,0,0,0,0,20670,0,0,0,"Fathom-Guard Tidalvess","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,0,0,0,0,0,0,0,0,0,38234,38236,38304,38306,0,0,0,0,0,0,0,0,"",0,3,1,105,50,1,7.5,1,0,0,0,0,0,0,0,167,1,614940671,0x00000000,"boss_fathomguard_tidalvess",12340),
(21966,0,0,0,0,0,20671,0,0,0,"Fathom-Guard Sharkkis","","",0,71,71,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,7,72,0,0,0,0,0,0,0,0,0,38374,38366,38373,29436,0,0,0,0,0,0,0,0,"",0,3,1,105,50,1,7.5,1,0,0,0,0,0,0,0,167,1,614940671,0x00000000,"boss_fathomguard_sharkkis",12340),
(21987,0,0,0,0,0,18783,13069,0,0,"World Trigger (Tiny\)","","",0,60,60,0,114,0,1,1.14286,1,0,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1.35,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0x00000080,"",12340),
(22009,0,0,0,0,0,11172,0,0,0,"Tainted Elemental","","",0,70,70,1,16,0,1,1.14286,1,0,0,1400,1900,1,1,1,0,2048,0,0,0,0,0,0,4,72,22009,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1.1022,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"npc_vashj_tainted_elemental",12340),
(22055,0,0,0,0,0,20772,0,0,0,"Coilfang Elite","","",0,70,70,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,7,72,0,0,0,0,0,0,0,0,0,38260,38262,0,0,0,0,0,0,0,0,0,0,"SmartAI",0,3,1,25.0501,1,1,7.5,1,0,0,0,0,0,0,0,144,1,618872831,0x00000000,"",12340),
(22056,0,0,0,0,0,18194,0,0,0,"Coilfang Strider","","",0,70,70,1,16,0,1,1.14286,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,1,72,0,0,0,0,0,0,0,0,0,38259,0,0,0,0,0,0,0,0,0,0,0,"SmartAI",0,3,1,25.0501,1,1,7.5,1,0,0,0,0,0,0,0,113,1,0,0x00000000,"",12340),
(22104,0,0,0,0,0,11686,11686,0,0,"Cyclone (Karathress\)","","",0,73,73,1,14,0,1,1.14286,1,0,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,10,1088,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,0.7,1,1,1,1,0,0,0,0,0,0,0,102,1,0,0x00000080,"",12340),
(22140,0,0,0,0,0,20828,0,0,0,"Toxic Sporebat","","",0,70,70,1,16,0,1,1.14286,1,0,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,1,72,0,0,0,0,0,0,0,0,0,38571,0,0,0,0,0,0,0,0,0,0,0,"",0,7,1,0.7,1,1,1,1,0,0,0,0,0,0,0,144,1,0,0x00000000,"npc_vashj_toxic_sporebat",12340),
(22207,0,0,0,0,0,169,11686,0,0,"Spore Drop Trigger","","",0,80,80,0,114,0,1,1.14286,1,0,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,10,1024,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1.35,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0x00000080,"",12340);

DELETE FROM `creature` WHERE `map` = 548;
DELETE FROM `creature_formations` WHERE `leaderGUID` NOT IN(SELECT `guid` FROM `creature`);
DELETE FROM `waypoint_data` WHERE `id` NOT IN
(SELECT `path` FROM `creature_path` UNION SELECT `path` FROM `creature_template_path`);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` < 0 AND
-entryorguid NOT IN(SELECT guid FROM creature);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Lady Vashj
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21212, 548, 3607, 3607, 1, 1, 0, 1, 29.415501, -924.127991, 42.901901, 1.58012, 604800, 0, 0, 3399200, 1693500, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21212;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21212, 0, 0, "Water... is life. It has become a rare commodity here in Outland; a commodity that we alone shall control. We are the Highborne, and the time has come at last for us to retake our rightful place in the world!", 14, 0, 100, 0, 0, 11531, 20085, 0, "vashj SAY_INTRO"),
(21212, 1, 0, "I\'ll split you from stem to stern!", 14, 0, 100, 0, 0, 11532, 20088, 0, "vashj SAY_AGGRO1"),
(21212, 1, 1, "Victory to Lord Illidan! ", 14, 0, 100, 0, 0, 11533, 20089, 0, "vashj SAY_AGGRO2"),
(21212, 1, 2, "I spit on you, surface filth!", 14, 0, 100, 0, 0, 11534, 20091, 0, "vashj SAY_AGGRO3"),
(21212, 1, 3, "Death to the outsiders!", 14, 0, 100, 0, 0, 11535, 20090, 0, "vashj SAY_AGGRO4"),
(21212, 2, 0, "I did not wish to lower myself by engaging your kind, but you leave me little choice...", 14, 0, 100, 0, 0, 11538, 19679, 0, "vashj SAY_PHASE1"),
(21212, 3, 0, "The time is now! Leave none standing! ", 14, 0, 100, 0, 0, 11539, 20092, 0, "vashj SAY_PHASE2"),
(21212, 4, 0, "You may want to take cover. ", 14, 0, 100, 0, 0, 11540, 20210, 0, "vashj SAY_PHASE3"),
(21212, 5, 0, "Straight to the heart!", 14, 0, 100, 0, 0, 11536, 20086, 0, "vashj SAY_BOWSHOT1"),
(21212, 5, 1, "Seek your mark!", 14, 0, 100, 0, 0, 11537, 20087, 0, "vashj SAY_BOWSHOT2"),
(21212, 6, 0, "Your time ends now!", 14, 0, 100, 0, 0, 11541, 49785, 0, "vashj SAY_SLAY1"),
(21212, 6, 1, "You have failed!", 14, 0, 100, 0, 0, 11542, 20094, 0, "vashj SAY_SLAY2"),
(21212, 6, 2, "Be\'lemer an-delei!", 14, 0, 100, 0, 0, 11543, 20095, 0, "vashj SAY_SLAY3"),
(21212, 7, 0, "Lord Illidan, I... I am... sorry.", 14, 0, 100, 0, 0, 11544, 20096, 0, "vashj SAY_DEATH");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21212;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21212, 1, 23481, 0, 31325, 18019);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN
(38112);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 38112, 0, 31, 3, 21212, 0, 0, '', '');
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Morogrim Tidewalker
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21213, 548, 3607, 3607, 1, 1, 0, 0, 369.691, -725.064, -13.8815, 3.01592, 604800, 0, 0, 3979500, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21213;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21213, 0, 0, "Flood of the deep, take you!", 14, 0, 100, 0, 0, 11321, 20931, 0, "morogrim SAY_AGGRO"),
(21213, 1, 0, "By the tides!", 14, 0, 100, 0, 0, 11322, 20933, 0, "morogrim SAY_SUMMON1"),
(21213, 1, 1, "Destroy them, my subjects!", 14, 0, 100, 0, 0, 11323, 20934, 0, "morogrim SAY_SUMMON2"),
(21213, 2, 0, "There is nowhere to hide!", 14, 0, 100, 0, 0, 11324, 20935, 0, "morogrim SAY_SUMMON_BUBL1"),
(21213, 2, 1, "Soon it will be finished!", 14, 0, 100, 0, 0, 11325, 20936, 0, "morogrim SAY_SUMMON_BUBL2"),
(21213, 3, 0, "It is done!", 14, 0, 100, 0, 0, 11326, 20937, 0, "morogrim SAY_SLAY1"),
(21213, 3, 1, "Struggling only makes it worse.", 14, 0, 100, 0, 0, 11327, 20938, 0, "morogrim SAY_SLAY2"),
(21213, 3, 2, "Only the strong will survive.", 14, 0, 100, 0, 0, 11328, 20939, 0, "morogrim SAY_SLAY3"),
(21213, 4, 0, "Great currents of... Ageon...", 14, 0, 100, 0, 0, 11329, 20940, 0, "morogrim SAY_DEATH"),
(21213, 5, 0, "%s sends his enemies to their watery graves!", 16, 0, 100, 0, 0, 0, 20701, 0, "morogrim EMOTE_WATERY_GRAVE"),
(21213, 6, 0, "The violent earthquake has alerted nearby Murlocs!", 41, 0, 100, 0, 0, 0, 20700, 0, "morogrim EMOTE_EARTHQUAKE"),
(21213, 7, 0, "%s summons watery globules!", 16, 0, 100, 0, 0, 0, 20703, 0, "morogrim EMOTE_WATERY_GLOBULES");

DELETE FROM `spell_script_names` WHERE `spell_id` IN (38028);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(38028, "spell_morogrim_watery_grave_selector");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Fathom-Lord Karathress
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21214, 548, 3607, 3607, 1, 1, 0, 1, 456.8687, -539.7411, -7.463729, 6.108652, 604800, 0, 0, 1274700, 254025, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21214;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21214, 0, 0, "Guards, attention! We have visitors....", 14, 0, 100, 0, 0, 11277, 20000, 0, "karathress SAY_AGGRO"),
(21214, 1, 0, "Your overconfidence will be your undoing! Guards, lend me your strength!", 14, 0, 100, 0, 0, 11278, 19854, 0, "karathress SAY_GAIN_BLESSING"),
(21214, 2, 0, "Go on, kill them! I\'ll be the better for it!", 14, 0, 100, 0, 0, 11279, 19643, 0, "karathress SAY_GAIN_ABILITY1"),
(21214, 2, 1, "I am more powerful than ever!", 14, 0, 100, 0, 0, 11280, 19645, 0, "karathress SAY_GAIN_ABILITY2"),
(21214, 2, 2, "More knowledge, more power!", 14, 0, 100, 0, 0, 11281, 19644, 0, "karathress SAY_GAIN_ABILITY3"),
(21214, 3, 0, "Land-dwelling scum!", 14, 0, 100, 0, 0, 11282, 20001, 0, "karathress SAY_SLAY1"),
(21214, 3, 1, "Alana be\'lendor!", 14, 0, 100, 0, 0, 11283, 20002, 0, "karathress SAY_SLAY2"),
(21214, 3, 2, "I am rid of you.", 14, 0, 100, 0, 0, 11284, 20003, 0, "karathress SAY_SLAY3"),
(21214, 4, 0, "Her... excellency... awaits.", 14, 0, 100, 0, 0, 11285, 20004, 0, "karathress SAY_DEATH");

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (21214,21965,21966);
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21214, 1, 31082, 0, 0, 18019),
(21965, 1, 27852, 0, 0, 18019),
(21966, 1, 12063, 0, 31497, 18019);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (38353,38358);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(38358, "spell_karathress_tidal_surge");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Leotheras the Blind
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21215, 548, 3607, 3607, 1, 1, 0, 1, 376.5428, -438.6309, 29.6083, 2.670354, 604800, 0, 0, 2653000, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21215;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21215, 0, 0, "Finally, my banishment ends!", 14, 0, 100, 0, 0, 11312, 19596, 0, "leotheras SAY_AGGRO"),
(21215, 1, 0, "Be gone, trifling elf.  I am in control now!", 14, 0, 100, 0, 0, 11304, 19595, 0, "leotheras SAY_SWITCH_TO_DEMON"),
(21215, 2, 0, "We all have our demons....", 14, 0, 100, 0, 0, 11305, 19597, 0, "leotheras SAY_INNER_DEMONS"),
(21215, 3, 0, "I have no equal!", 14, 0, 100, 0, 0, 11306, 19993, 0, "leotheras SAY_DEMON_SLAY1"),
(21215, 3, 1, "Perish, mortal!", 14, 0, 100, 0, 0, 11307, 19994, 0, "leotheras SAY_DEMON_SLAY2"),
(21215, 3, 2, "Yes... yes!", 14, 0, 100, 0, 0, 11308, 19995, 0, "leotheras SAY_DEMON_SLAY3"),
(21215, 4, 0, "Kill, kill!", 14, 0, 100, 0, 0, 11314, 19996, 0, "leotheras SAY_NIGHTELF_SLAY1"),
(21215, 4, 1, "That\'s right, yes!", 14, 0, 100, 0, 0, 11315, 19997, 0, "leotheras SAY_NIGHTELF_SLAY2"),
(21215, 4, 2, "Who\'s the master now?", 14, 0, 100, 0, 0, 11316, 19998, 0, "leotheras SAY_NIGHTELF_SLAY3"),
(21215, 5, 0, "No... no! What have you done? I am the master! Do you hear me? I am... aaggh! Can\'t... contain him.", 14, 0, 100, 0, 0, 11313, 19501, 0, "leotheras SAY_FINAL_FORM"),
(21215, 6, 0, "At last I am liberated. It has been too long since I have tasted true freedom!", 14, 0, 100, 0, 0, 11309, 19502, 0, "leotheras SAY_FREE"),
(21215, 7, 0, "You cannot kill me, fools! I\'ll be back, I\'ll....", 14, 0, 100, 0, 0, 11317, 19999, 0, "leotheras SAY_DEATH");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21215;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21215, 1, 30208, 30209, 0, 18019);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (37674,37676,37716,37750);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(37674, "spell_leotheras_chaos_blast"),
(37676, "spell_leotheras_insidious_whisper"),
(37716, "spell_leotheras_demon_link"),
(37750, "spell_leotheras_clear_consuming_madness");

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN
(37626);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 37626, 0, 31, 3, 21215, 0, 0, '', '');
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Hydross the Unstable
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21216, 548, 3607, 3607, 1, 1, 0, 0, -239.8427, -366.4942, -0.7445897, 1.22173, 604800, 0, 0, 2387700, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21216;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21216, 0, 0, "I cannot allow you to interfere!", 14, 0, 100, 0, 0, 11289, 20231, 0, "hydross SAY_AGGRO"),
(21216, 1, 0, "Better, much better.", 14, 0, 100, 0, 0, 11290, 19607, 0, "hydross SAY_SWITCH_TO_CLEAN"),
(21216, 2, 0, "They have forced me to this....", 14, 0, 100, 0, 0, 11291, 20235, 0, "hydross SAY_CLEAN_SLAY1"),
(21216, 2, 1, "I had no choice.", 14, 0, 100, 0, 0, 11292, 20236, 0, "hydross SAY_CLEAN_SLAY2"),
(21216, 3, 0, "I am... released.", 14, 0, 100, 0, 0, 11293, 20238, 0, "hydross SAY_CLEAN_DEATH"),
(21216, 4, 0, "Aaghh, the poison...", 14, 0, 100, 0, 0, 11297, 19606, 0, "hydross SAY_SWITCH_TO_CORRUPT"),
(21216, 5, 0, "I will purge you from this place!", 14, 0, 100, 0, 0, 11298, 20233, 0, "hydross SAY_CORRUPT_SLAY1"),
(21216, 5, 1, "You are no better than they!", 14, 0, 100, 0, 0, 11299, 20234, 0, "hydross SAY_CORRUPT_SLAY2"),
(21216, 6, 0, "You... are the disease... not I...", 14, 0, 100, 0, 0, 11300, 20239, 0, "hydross SAY_CORRUPT_DEATH");

DELETE FROM `spell_script_names` WHERE `spell_id` IN (37935);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(37935, "spell_hydross_cleansing_field");

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN
(38015);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 38015, 0, 31, 3, 21216, 0, 0, '', '');
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  The Lurker Below
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21217, 548, 3607, 3607, 1, 1, 0, 0, 38.4567, -417.324, -18.91667, 5.144606, 604800, 0, 0, 2653000, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21217;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextID`, `comment`) VALUES
(21217, 1, 0, '%s takes a deep breath!', 41, 0, 100, 0, 0, 0, 0, 'The Lurker Below to 0');

DELETE FROM `spell_script_names` WHERE `spell_id`
IN (37431,37429,37433);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(37431, "spell_lurker_spout"),
(37429, "spell_lurker_spout_periodic"),
(37433, "spell_lurker_spout_damage");

-- The Lurker Below Spout spam hit protection aura
DELETE FROM `spell_dbc` WHERE `Id` = 1037433;
INSERT INTO `spell_dbc`(`Id`, `castingTimeIndex`, `rangeIndex`,`durationIndex`,`attributesEx`, `attributesEx2`, `attributesEx3`,`attributesEx4`, `attributesEx6`) VALUES
(1037433, 1, 13, 27, 0x00000088, 0x00000005, 0x00040000, 0x00000080, 0x01001000);

DELETE FROM `spelleffect_dbc` WHERE `Id` = 103743300;
INSERT INTO `spelleffect_dbc`(`Id`, `effectIndex`, `effectSpellId`, `effect`, `effectImplicitTargetA`,`effectImplicitTargetB`, `effectRadiusIndex`,`effectApplyAuraName`) VALUES
(103743300, 1, 1037433, 6, 25, 0, 0, 4);

DELETE FROM `waypoint_spline_data` WHERE `c_entry` IN (21865,21873);
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(21865, 0, 1, 76.2628, -341.825, -22.575),
(21865, 0, 2, 73.188, -350.33, -22.575),
(21865, 0, 3, 70.5157, -357.532, -22.575),
(21865, 0, 4, 69.5799, -362.364, -22.575),
(21865, 1, 1, 100.3, -352.949, -22.575),
(21865, 1, 2, 96.3722, -355.506, -22.575),
(21865, 1, 3, 89.9237, -360.24, -22.575),
(21865, 1, 4, 84.0713, -365.544, -22.575),
(21865, 1, 5, 81.4495, -368.38, -22.575),
(21865, 2, 1, 98.7225, -464.707, -22.575),
(21865, 2, 2, 94.044, -462.044, -22.575),
(21865, 2, 3, 88.7164, -461.324, -22.575),
(21865, 2, 4, 81.8058, -462.608, -22.575),
(21865, 2, 5, 75.1204, -463.954, -22.575),
(21865, 3, 1, 77.9809, -495.032, -22.575),
(21865, 3, 2, 73.9026, -492.651, -22.575),
(21865, 3, 3, 69.4113, -488.919, -22.575),
(21865, 3, 4, 64.6504, -484.84, -22.575),
(21865, 3, 5, 61.2131, -478.244, -21.1304),
(21865, 4, 1, 26.8835, -510.383, -22.575),
(21865, 4, 2, 23.8926, -504.747, -22.575),
(21865, 4, 3, 20.423, -498.129, -22.575),
(21865, 4, 4, 18.3119, -491.116, -22.575),
(21865, 4, 5, 16.8379, -486.218, -22.575),
(21865, 4, 6, 13.5095, -478.299, -22.575),
(21865, 5, 1, -32.2693, -490.388, -22.575),
(21865, 5, 2, -26.1927, -486.071, -22.575),
(21865, 5, 3, -20.7951, -482.733, -22.575),
(21865, 5, 4, -15.2745, -479.128, -22.575),
(21865, 5, 5, -10.2827, -474.102, -22.575),
(21865, 5, 6, -7.98825, -471.519, -22.575),
(21865, 6, 1, 67.3994, -371.65, -19.7839),
(21865, 6, 2, 63.7944, -380.205, -19.7215),
(21865, 7, 1, 78.9742, -373.576, -19.7216),
(21865, 7, 2, 78.6908, -378.571, -19.7912),
(21865, 7, 3, 78.8197, -381.016, -19.722),
(21865, 7, 4, 77.6225, -384.797, -19.722),
(21865, 8, 1, 69.5943, -464.174, -19.7934),
(21865, 8, 2, 66.3722, -462.114, -19.7934),
(21865, 8, 3, 64.0168, -459.525, -19.7934),
(21865, 8, 4, 61.6623, -455.52, -19.7934),
(21865, 9, 1, 57.548, -470.897, -19.7934),
(21865, 9, 2, 54.7473, -466.186, -19.7934),
(21865, 9, 3, 52.4052, -462.558, -19.7934),
(21865, 9, 4, 49.4639, -458.074, -19.7934),
(21865, 10, 1, 13.056, -472.08, -19.7934),
(21865, 10, 2, 14.1119, -464.217, -19.7934),
(21865, 10, 3, 17.4601, -458.062, -19.7934),
(21865, 11, 1, -2.88981, -466.875, -19.7934),
(21865, 11, 2, -0.109176, -462.857, -19.7934),
(21865, 11, 3, 2.19881, -457.681, -19.7934),
(21873, 0, 1, 97.6487, -432.572, -22.575),
(21873, 0, 2, 91.1186, -432.372, -22.575),
(21873, 0, 3, 82.9791, -430.039, -22.575),
(21873, 0, 4, 77.1283, -427.001, -22.575),
(21873, 0, 5, 73.3354, -424.62, -22.575),
(21873, 0, 6, 68.9781, -422.917, -22.575),
(21873, 1, 1, 26.366, -356.936, -22.575),
(21873, 1, 2, 23.9404, -361.525, -22.575),
(21873, 1, 3, 23.5084, -366.086, -22.575),
(21873, 1, 4, 25.7726, -372.797, -22.575),
(21873, 1, 5, 28.0369, -379.509, -22.575),
(21873, 1, 6, 30.2754, -384.587, -22.575),
(21873, 2, 1, -23.7949, -417.148, -22.575),
(21873, 2, 2, -16.0437, -420.006, -22.575),
(21873, 2, 3, -11.3836, -420.77, -22.575),
(21873, 2, 4, -4.39339, -421.915, -22.575),
(21873, 2, 5, 2.03352, -423.229, -22.575),
(21873, 2, 6, 6.91664, -423.387, -22.575);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Coilfang Guardian
DELETE FROM `creature_text` WHERE `entry` = 21873;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21873, 0, 0, "By Nazjatar\'s Depths! ", 12, 0, 0, 0, 0, 0, 16711, 0, "Coilfang Guardian"),
(21873, 0, 1, "Die, warmblood!", 12, 0, 0, 0, 0, 0, 16710, 0, "Coilfang Guardian"),
(21873, 0, 2, "For the Master!", 12, 0, 0, 0, 0, 0, 16708, 0, "Coilfang Guardian"),
(21873, 0, 3, "Illidan reigns! ", 12, 0, 0, 0, 0, 0, 16709, 0, "Coilfang Guardian"),
(21873, 0, 4, "My blood is like venom!", 12, 0, 0, 0, 0, 0, 16712, 0, "Coilfang Guardian");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21873;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21873, 1, 15910, 0, 0, 18019);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (21873,21918);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(21873, 1, 0),
(21918, 1, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Coilfang Ambusher
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21865;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21865, 1, 1897, 0, 5260, 18019);

DELETE FROM `creature_template_bytes` WHERE `entry` IN (21865,21919);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(21865, 1, 2),
(21919, 1, 2);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Vashj'ir Honor Guard
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21218, 548, 3607, 3607, 1, 1, 0, 1, 210.035995, -255.578995, -2.02761, 4.88271, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 2, 21218, 548, 3607, 3607, 1, 1, 0, 1, 228.126999, -432.901001, -4.43266, 2.47421, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 3, 21218, 548, 3607, 3607, 1, 1, 0, 1, 225.188995, -436.682007, -4.43271, 2.69696, 7200, 0, 0, 175934, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 21218;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(21218, 0, 0, "%s becomes enraged!", 16, 0, 100, 0, 0, 0, 24144, 0, "Vashj'ir Honor Guard");

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21218);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21218,0,0,0,0,0,100,2,8500,8500,12700,12700,11,38572,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vashj'ir Honor Guard - In Combat - Cast 'Mortal Cleave' (Phase 1) (No Repeat)"),
(21218,0,1,0,0,0,100,2,13600,13600,8700,14000,11,38576,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vashj'ir Honor Guard - In Combat - Cast 'Knockback' (Phase 1) (No Repeat)"),
(21218,0,2,3,2,0,100,3,0,50,0,0,11,38947,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Vashj'ir Honor Guard - Between 0-50% Health - Cast 'Frenzy' (No Repeat) (Normal Dungeon)"),
(21218,0,3,0,61,0,100,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Vashj'ir Honor Guard - Between 0-50% Health - Say Line 0 (No Repeat) (Normal Dungeon)"),
(21218,0,4,0,12,0,100,2,0,20,5000,5000,11,38959,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vashj'ir Honor Guard - Target Health 0-20% - Cast 'Execute'");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21218;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21218, 1, 13708, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Coilfang Priestess
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21220, 548, 3607, 3607, 1, 1, 0, 1, 37.291199, -299.593994, 1.58652, 3.76626, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 2, 21220, 548, 3607, 3607, 1, 1, 0, 1, 149.076004, -510.076996, 1.58652, 1.51687, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 3, 21220, 548, 3607, 3607, 1, 1, 0, 1, 134.229004, -509.274994, 1.58652, 1.51687, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 4, 21220, 548, 3607, 3607, 1, 1, 0, 1, 139.371994, -359.033997, 1.58651, 2.88425, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 5, 21220, 548, 3607, 3607, 1, 1, 0, 1, -63.0672, -375.108002, 1.58787, 3.34571, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 6, 21220, 548, 3607, 3607, 1, 1, 0, 1, -53.576, -485.277008, 1.58657, 5.64492, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 7, 21220, 548, 3607, 3607, 1, 1, 0, 1, 142.651001, -348.354004, 1.58651, 2.84498, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 8, 21220, 548, 3607, 3607, 1, 1, 0, 1, -62.637501, -479.013, 1.58657, 5.71953, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 9, 21220, 548, 3607, 3607, 1, 1, 0, 1, 42.818699, -308.679993, 1.58652, 3.66808, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 10, 21220, 548, 3607, 3607, 1, 1, 0, 1, -58.861698, -363.325012, 1.58787, 2.42522, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 11, 21220, 548, 3607, 3607, 1, 1, 0, 1, 37.178902, -553.627991, 1.58654, 0.520203, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 12, 21220, 548, 3607, 3607, 1, 1, 0, 1, 35.34, -557.921021, 1.58654, 0.543765, 604800, 0, 0, 0, 0, 2, 0, 0, 0);

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 12;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 20.291, -301.371002, 0.760882, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 14.7836, -293.903015, 0.745901, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 31.4443, -298.097992, 1.27367, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 33.4981, -299.40799, 1.5865, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 154.436005, -491.091003, 0.758657, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 168.328003, -498.114014, 0.744285, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 167.076996, -505.924011, 0.749924, 0, 0, 0, 0, 100),
(@GUID + 2, 4, 151.570007, -509.493988, 1.58649, 0, 0, 0, 0, 100),
(@GUID + 3, 1, 140.382004, -511.075989, 1.58651, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 119.406998, -518.929016, 0.751796, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 118.228996, -502.294006, 0.749702, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 136.195007, -509.661987, 1.5866, 0, 0, 0, 0, 100),
(@GUID + 4, 1, 120.049004, -361.490997, 0.753952, 0, 0, 0, 0, 100),
(@GUID + 4, 2, 118.710999, -367.983002, 0.745736, 0, 0, 0, 0, 100),
(@GUID + 4, 3, 135.481995, -357.799988, 1.5865, 0, 0, 0, 0, 100),
(@GUID + 5, 1, -71.488503, -379.330994, 0.7692, 0, 0, 0, 0, 100),
(@GUID + 5, 2, -66.768799, -374.006989, 1.58653, 0, 0, 0, 0, 100),
(@GUID + 5, 3, -64.261803, -373.037994, 1.58653, 0, 0, 0, 0, 100),
(@GUID + 5, 4, -63.158901, -377.664001, 1.58653, 0, 0, 0, 0, 100),
(@GUID + 5, 5, -76.898102, -378.824005, 0.758483, 0, 0, 0, 0, 100),
(@GUID + 6, 1, -28.0005, -500.669006, 0.737392, 0, 0, 0, 0, 100),
(@GUID + 6, 2, -27.326099, -488.411011, 0.742908, 0, 0, 0, 0, 100),
(@GUID + 6, 3, -47.650902, -485.179993, 1.58652, 0, 0, 0, 0, 100),
(@GUID + 6, 4, -42.120499, -503.294006, 0.753484, 0, 0, 0, 0, 100),
(@GUID + 7, 1, 143.748001, -332.497009, 0.757941, 0, 0, 0, 0, 100),
(@GUID + 7, 2, 139.572006, -328.144012, 0.747515, 0, 0, 0, 0, 100),
(@GUID + 7, 3, 146.776993, -326.377014, 0.746103, 0, 0, 0, 0, 100),
(@GUID + 7, 4, 143.490997, -346.164001, 1.58653, 0, 0, 0, 0, 100),
(@GUID + 8, 1, -75.2267, -462.688995, 0.750325, 0, 0, 0, 0, 100),
(@GUID + 8, 2, -64.839203, -455.545013, 0.747117, 0, 0, 0, 0, 100),
(@GUID + 8, 3, -59.4123, -477.036011, 1.58655, 0, 0, 0, 0, 100),
(@GUID + 9, 1, 38.852901, -327.101013, 0.753278, 0, 0, 0, 0, 100),
(@GUID + 9, 2, 45.687698, -328.980988, 0.747928, 0, 0, 0, 0, 100),
(@GUID + 9, 3, 41.505798, -311.67099, 1.58653, 0, 0, 0, 0, 100),
(@GUID + 10, 1, -65.854301, -357.714996, 0.771869, 0, 0, 0, 0, 100),
(@GUID + 10, 2, -58.110199, -363.595001, 1.58656, 0, 0, 0, 0, 100),
(@GUID + 10, 3, -67.741898, -361.89801, 0.774791, 0, 0, 0, 0, 100),
(@GUID + 10, 4, -62.769501, -365.345001, 1.58651, 0, 0, 0, 0, 100),
(@GUID + 10, 5, -59.211102, -363.115997, 1.58651, 0, 0, 0, 0, 100),
(@GUID + 11, 1, 21.7925, -542.250977, 0.754089, 0, 0, 0, 0, 100),
(@GUID + 11, 2, 37.2617, -580.539978, 0.746996, 0, 0, 0, 0, 100),
(@GUID + 11, 3, 27.577101, -559.869019, 0.772278, 0, 0, 0, 0, 100),
(@GUID + 11, 4, 38.662102, -552.901001, 1.58652, 0, 0, 0, 0, 100),
(@GUID + 12, 1, 40.976799, -578.27301, 0.74767, 0, 0, 0, 0, 100),
(@GUID + 12, 2, 27.0555, -576.007019, 0.749471, 0, 0, 0, 0, 100),
(@GUID + 12, 3, 35.4487, -560.130005, 1.58652, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 12;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3),
(@GUID + 4, @GUID + 4),
(@GUID + 5, @GUID + 5),
(@GUID + 6, @GUID + 6),
(@GUID + 7, @GUID + 7),
(@GUID + 8, @GUID + 8),
(@GUID + 9, @GUID + 9),
(@GUID + 10, @GUID + 10),
(@GUID + 11, @GUID + 11),
(@GUID + 12, @GUID + 12);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21220;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21220, 1, 31801, 0, 0, 18019);

SET @ENTRY := 21220;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY, @SOURCETYPE, 0, 0, 0, 0, 100, 0, 8000, 9000, 8000, 9000, 11, 38582, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Coilfang Priestess - Cast Holy Smite"),
(@ENTRY, @SOURCETYPE, 1, 0, 0, 0, 100, 0, 4000, 5000, 10000, 11000, 11, 38585, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Coilfang Priestess - Cast Holy Fire"),
(@ENTRY, @SOURCETYPE, 2, 0, 14, 0, 100, 0, 50000, 40, 15000, 20000, 11, 38580, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Coilfang Priestess - Cast Greater Heal");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Coilfang Shatterer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21301, 548, 3607, 3607, 1, 1, 0, 1, 38.472401, -549.526978, 1.58654, 0.389827, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 2, 21301, 548, 3607, 3607, 1, 1, 0, 1, -61.669899, -487.894989, 1.58657, 5.72346, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 3, 21301, 548, 3607, 3607, 1, 1, 0, 1, -50.9487, -371.895996, 1.58652, 3.05867, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 4, 21301, 548, 3607, 3607, 1, 1, 0, 1, 145.612, -359.57901, 1.58651, 2.69576, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 5, 21301, 548, 3607, 3607, 1, 1, 0, 1, 35.578602, -307.191986, 1.58652, 3.66023, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 6, 21301, 548, 3607, 3607, 1, 1, 0, 1, 138.005005, -516.307983, 1.58652, 1.88994, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 7, 21301, 548, 3607, 3607, 1, 1, 0, 1, 144.862, -515.966003, 1.58652, 1.53651, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 8, 21301, 548, 3607, 3607, 1, 1, 0, 1, 48.7995, -301.712006, 1.58652, 3.63038, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 9, 21301, 548, 3607, 3607, 1, 1, 0, 1, -58.250599, -482.437988, 1.58657, 5.72346, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 10, 21301, 548, 3607, 3607, 1, 1, 0, 1, 44.869202, -298.992004, 1.58652, 3.66808, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 11, 21301, 548, 3607, 3607, 1, 1, 0, 1, 148.811996, -352.88501, 1.58651, 2.62507, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 12, 21301, 548, 3607, 3607, 1, 1, 0, 1, -54.058201, -475.747009, 1.58657, 5.72346, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 13, 21301, 548, 3607, 3607, 1, 1, 0, 1, -50.625702, -366.299011, 1.58652, 2.93772, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 14, 21301, 548, 3607, 3607, 1, 1, 0, 1, 141.376007, -503.618988, 1.58652, 1.53651, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 15, 21301, 548, 3607, 3607, 1, 1, 0, 1, 136.871994, -352.259003, 1.58651, 2.63293, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 16, 21301, 548, 3607, 3607, 1, 1, 0, 1, -54.6712, -377.789001, 1.58652, 2.45705, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 17, 21301, 548, 3607, 3607, 1, 1, 0, 1, 42.718102, -559.861023, 1.58654, 0.389827, 604800, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 18, 21301, 548, 3607, 3607, 1, 1, 0, 1, 44.871601, -553.234985, 1.58654, 0.378046, 604800, 0, 0, 0, 0, 2, 0, 0, 0);

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 18;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 55.313999, -532.585022, 0.750914, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 42.722698, -527.872986, 0.747105, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 34.664501, -531.853027, 0.75565, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 42.739201, -549.107971, 1.58653, 0, 0, 0, 0, 100),
(@GUID + 2, 1, -76.900803, -499.122986, 0.753186, 0, 0, 0, 0, 100),
(@GUID + 2, 2, -83.211502, -483.962006, 0.751149, 0, 0, 0, 0, 100),
(@GUID + 2, 3, -82.520798, -475.009003, 0.750422, 0, 0, 0, 0, 100),
(@GUID + 2, 4, -63.230598, -484.998993, 1.58653, 0, 0, 0, 0, 100),
(@GUID + 3, 1, -64.992401, -368.134003, 1.5865, 0, 0, 0, 0, 100),
(@GUID + 3, 2, -58.835098, -363.954987, 1.5865, 0, 0, 0, 0, 100),
(@GUID + 3, 3, -48.979301, -373.03299, 1.5865, 0, 0, 0, 0, 100),
(@GUID + 3, 4, -58.6008, -371.083008, 1.5865, 0, 0, 0, 0, 100),
(@GUID + 4, 1, 142.035004, -352.996002, 1.58655, 0, 0, 0, 0, 100),
(@GUID + 4, 2, 148.024002, -377.686005, 0.751275, 0, 0, 0, 0, 100),
(@GUID + 4, 3, 138.246994, -384.223999, 0.741522, 0, 0, 0, 0, 100),
(@GUID + 4, 4, 130.529007, -377.61499, 0.749701, 0, 0, 0, 0, 100),
(@GUID + 4, 5, 141.544998, -360.291992, 1.58653, 0, 0, 0, 0, 100),
(@GUID + 5, 1, 17.2852, -319.809998, 0.743549, 0, 0, 0, 0, 100),
(@GUID + 5, 2, 12.9709, -315.368011, 0.742392, 0, 0, 0, 0, 100),
(@GUID + 5, 3, 18.4091, -325.424988, 0.739685, 0, 0, 0, 0, 100),
(@GUID + 5, 4, 38.215401, -305.824005, 1.58651, 0, 0, 0, 0, 100),
(@GUID + 5, 5, 32.390701, -309.321014, 1.58651, 0, 0, 0, 0, 100),
(@GUID + 6, 1, 142.552002, -542.33197, 0.741658, 0, 0, 0, 0, 100),
(@GUID + 6, 2, 128.697006, -534.538025, 0.749694, 0, 0, 0, 0, 100),
(@GUID + 6, 3, 121.989998, -524.179016, 0.749318, 0, 0, 0, 0, 100),
(@GUID + 6, 4, 139.100998, -514.078003, 1.58651, 0, 0, 0, 0, 100),
(@GUID + 7, 1, 167.248001, -516.289001, 0.74899, 0, 0, 0, 0, 100),
(@GUID + 7, 2, 163.873993, -529.270996, 0.744499, 0, 0, 0, 0, 100),
(@GUID + 7, 3, 146.354004, -517.79303, 1.58653, 0, 0, 0, 0, 100),
(@GUID + 8, 1, 46.642101, -307.049988, 1.58651, 0, 0, 0, 0, 100),
(@GUID + 8, 2, 58.449402, -324.213989, 0.750272, 0, 0, 0, 0, 100),
(@GUID + 8, 3, 62.826401, -319.240997, 0.74716, 0, 0, 0, 0, 100),
(@GUID + 8, 4, 49.729301, -308.144989, 1.58654, 0, 0, 0, 0, 100),
(@GUID + 9, 1, -54.3433, -491.714996, 1.58651, 0, 0, 0, 0, 100),
(@GUID + 9, 2, -49.0597, -487.230011, 1.58651, 0, 0, 0, 0, 100),
(@GUID + 9, 3, -58.2458, -473.247009, 1.58659, 0, 0, 0, 0, 100),
(@GUID + 9, 4, -65.298599, -481.337006, 1.58659, 0, 0, 0, 0, 100),
(@GUID + 9, 5, -57.0816, -481.825012, 1.58659, 0, 0, 0, 0, 100),
(@GUID + 10, 1, 39.566399, -278.339996, 0.747767, 0, 0, 0, 0, 100),
(@GUID + 10, 2, 56.7253, -285.062012, 0.753762, 0, 0, 0, 0, 100),
(@GUID + 10, 3, 59.138901, -291.317993, 0.756433, 0, 0, 0, 0, 100),
(@GUID + 10, 4, 45.4669, -301.063995, 1.58688, 0, 0, 0, 0, 100),
(@GUID + 11, 1, 146.880005, -349.083008, 1.58652, 0, 0, 0, 0, 100),
(@GUID + 11, 2, 155.197998, -334.316986, 0.757457, 0, 0, 0, 0, 100),
(@GUID + 11, 3, 167.621002, -340.286987, 0.744849, 0, 0, 0, 0, 100),
(@GUID + 11, 4, 165.660995, -353.773987, 0.757277, 0, 0, 0, 0, 100),
(@GUID + 11, 5, 147.388, -353.938995, 1.58651, 0, 0, 0, 0, 100),
(@GUID + 12, 1, -43.1833, -464.153992, 0.757921, 0, 0, 0, 0, 100),
(@GUID + 12, 2, -49.082901, -457.476013, 0.750911, 0, 0, 0, 0, 100),
(@GUID + 12, 3, -49.528801, -474.781006, 1.37611, 0, 0, 0, 0, 100),
(@GUID + 13, 1, -57.125099, -350.380005, 0.759225, 0, 0, 0, 0, 100),
(@GUID + 13, 2, -36.8475, -351.083008, 0.744724, 0, 0, 0, 0, 100),
(@GUID + 13, 3, -33.356701, -359.487, 0.746143, 0, 0, 0, 0, 100),
(@GUID + 13, 4, -39.353298, -368.338989, 0.767702, 0, 0, 0, 0, 100),
(@GUID + 14, 1, 146.561996, -477.117004, 0.73752, 0, 0, 0, 0, 100),
(@GUID + 14, 2, 141.227005, -473.86499, 0.699088, 0, 0, 0, 0, 100),
(@GUID + 14, 3, 132.606995, -479.63501, 0.738974, 0, 0, 0, 0, 100),
(@GUID + 14, 4, 143.095993, -505.326996, 1.58651, 0, 0, 0, 0, 100),
(@GUID + 15, 1, 109.516998, -335.891998, 0.585199, 0, 0, 0, 0, 100),
(@GUID + 15, 2, 109.695999, -342.863007, 0.73717, 0, 0, 0, 0, 100),
(@GUID + 15, 3, 134.787003, -348.21701, 1.58656, 0, 0, 0, 0, 100),
(@GUID + 15, 4, 124.564003, -332.225006, 0.747359, 0, 0, 0, 0, 100),
(@GUID + 15, 5, 111.414001, -336.46701, 0.736118, 0, 0, 0, 0, 100),
(@GUID + 16, 1, -50.8587, -393.580994, 0.753728, 0, 0, 0, 0, 100),
(@GUID + 16, 2, -39.695099, -389.972992, 0.752204, 0, 0, 0, 0, 100),
(@GUID + 16, 3, -34.728199, -382.688995, 0.748503, 0, 0, 0, 0, 100),
(@GUID + 16, 4, -53.709099, -377.919006, 1.58653, 0, 0, 0, 0, 100),
(@GUID + 17, 1, 62.882599, -560.455994, 0.759231, 0, 0, 0, 0, 100),
(@GUID + 17, 2, 66.211304, -570.059998, 0.744939, 0, 0, 0, 0, 100),
(@GUID + 17, 3, 54.415901, -577.669006, 0.750761, 0, 0, 0, 0, 100),
(@GUID + 17, 4, 44.5434, -559.856995, 1.58652, 0, 0, 0, 0, 100),
(@GUID + 18, 1, 67.3386, -545.43103, 0.744891, 0, 0, 0, 0, 100),
(@GUID + 18, 2, 75.074501, -547.51001, 0.735523, 0, 0, 0, 0, 100),
(@GUID + 18, 3, 71.057198, -538.127991, 0.734741, 0, 0, 0, 0, 100),
(@GUID + 18, 4, 65.709198, -538.145996, 0.742255, 0, 0, 0, 0, 100),
(@GUID + 18, 5, 48.522499, -553.197021, 1.58651, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 18;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3),
(@GUID + 4, @GUID + 4),
(@GUID + 5, @GUID + 5),
(@GUID + 6, @GUID + 6),
(@GUID + 7, @GUID + 7),
(@GUID + 8, @GUID + 8),
(@GUID + 9, @GUID + 9),
(@GUID + 10, @GUID + 10),
(@GUID + 11, @GUID + 11),
(@GUID + 12, @GUID + 12),
(@GUID + 13, @GUID + 13),
(@GUID + 14, @GUID + 14),
(@GUID + 15, @GUID + 15),
(@GUID + 16, @GUID + 16),
(@GUID + 17, @GUID + 17),
(@GUID + 18, @GUID + 18);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21301;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21301, 1, 31802, 31803, 0, 18019);

SET @ENTRY := 21301;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,4000,6000,5000,10000,11,38591,32,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Coilfang Shatterer - In Combat - Cast 'Shatter Armor'");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Coilfang Beast-Tamer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21221, 548, 3607, 3607, 1, 1, 0, 1, 453.595001, -723.177002, -7.14426, 6.23274, 7200, 0, 0, 125668, 0, 2, 0, 0, 0),
(@GUID + 2, 21221, 548, 3607, 3607, 1, 1, 0, 1, 516.843994, -734.692017, -7.1441, 1.98846, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 3, 21221, 548, 3607, 3607, 1, 1, 0, 1, -144.503006, -133.347, -5.40739, 0.047703, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 4, 21221, 548, 3607, 3607, 1, 1, 0, 1, 428.72699, -770.684998, -7.1437, 1.8502, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 5, 21221, 548, 3607, 3607, 1, 1, 0, 1, 71.144302, -886.26001, 41.097099, 0.814024, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 6, 21221, 548, 3607, 3607, 1, 1, 0, 1, 55.82, -871.809021, 41.097099, 1.40072, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 7, 21221, 548, 3607, 3607, 1, 1, 0, 1, 221.820007, -511.32901, -11.5372, 4.08399, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 8, 21221, 548, 3607, 3607, 1, 1, 0, 1, 421.364014, -671.406006, -7.14447, 4.73736, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 9, 21221, 548, 3607, 3607, 1, 1, 0, 1, 545.351013, -674.606018, -7.14429, 3.13121, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 10, 21221, 548, 3607, 3607, 1, 1, 0, 1, 81.0131, -953.26001, 41.0979, 5.75095, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 11, 21221, 548, 3607, 3607, 1, 1, 0, 1, 393.386993, -671.794006, -7.41727, 5.0036, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 12, 21221, 548, 3607, 3607, 1, 1, 0, 1, -45.170601, -66.1577, -69.374298, 0.150992, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 13, 21221, 548, 3607, 3607, 1, 1, 0, 1, 337.937012, -773.218018, -13.1581, 1.63031, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 14, 21221, 548, 3607, 3607, 1, 1, 0, 1, 361.67099, -676.215027, -13.1581, 4.92112, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 15, 21221, 548, 3607, 3607, 1, 1, 0, 1, 336.997986, -675.672974, -13.1582, 4.85829, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 16, 21221, 548, 3607, 3607, 1, 1, 0, 1, 198.960999, -621.698975, -11.8213, 5.74511, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 17, 21221, 548, 3607, 3607, 1, 1, 0, 1, 29.6513, -983.166992, 41.097, 4.68674, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 18, 21221, 548, 3607, 3607, 1, 1, 0, 1, 367.937012, -774.690002, -13.1581, 1.72456, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 19, 21221, 548, 3607, 3607, 1, 1, 0, 1, 547.846008, -703.08197, -7.14424, 2.76992, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 20, 21221, 548, 3607, 3607, 1, 1, 0, 1, 492.101013, -652.357971, -7.10498, 6.19425, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 21, 21221, 548, 3607, 3607, 1, 1, 0, 1, 329.393005, -675.510986, -13.1582, 4.73263, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 22, 21221, 548, 3607, 3607, 1, 1, 0, 1, 393.278015, -771.494019, -7.33017, 1.10881, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 23, 21221, 548, 3607, 3607, 1, 1, 0, 1, 443.622986, -682.262024, -7.14395, 3.74696, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 24, 21221, 548, 3607, 3607, 1, 1, 0, 1, -215.466003, -235.237, -5.40735, 0.016286, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 25, 21221, 548, 3607, 3607, 1, 1, 0, 1, -137.210999, -223.917007, 1.58923, 1.33733, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 26, 21221, 548, 3607, 3607, 1, 1, 0, 1, 3.58905, -871.570984, 41.097, 1.91506, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 27, 21221, 548, 3607, 3607, 1, 1, 0, 1, -20.4009, -893.622986, 41.097099, 2.28734, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 28, 21221, 548, 3607, 3607, 1, 1, 0, 1, 215.149994, -256.480988, -2.0276, 4.86073, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 29, 21221, 548, 3607, 3607, 1, 1, 0, 1, -29.6784, -922.414978, 41.097099, 2.77821, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 30, 21221, 548, 3607, 3607, 1, 1, 0, 1, 30.861601, -864.497986, 41.097198, 1.82719, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 31, 21221, 548, 3607, 3607, 1, 1, 0, 1, -21.631701, -952.987976, 41.097099, 3.56283, 7200, 0, 0, 175934, 0, 0, 0, 0, 0),
(@GUID + 32, 21221, 548, 3607, 3607, 1, 1, 0, 1, -0.602932, -975.228027, 40.895599, 4.17544, 7200, 0, 0, 175934, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21221);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21221, 0, 0, 0, 0, 0, 100, 0, 1400, 1400, 3100, 9100, 11, 38904, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Coilfang Beast-Tamer - In Combat - Cast 'Throw' (No Repeat) (Normal Dungeon)"),
(21221, 0, 1, 0, 0, 0, 100, 0, 300, 300, 9900, 10900, 11, 38474, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Coilfang Beast-Tamer - In Combat - Cast 'Cleave' (No Repeat) (Normal Dungeon)"),
(21221, 0, 2, 0, 0, 0, 100, 0, 2000, 2000, 19300, 19300, 11, 38484, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Coilfang Beast-Tamer - In Combat - Cast 'Bestial Wrath' (No Repeat) (Normal Dungeon)");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 32;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 511.274994, -722.758972, -7.14426, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 534.124023, -695.703003, -7.11667, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 510.933014, -651.911011, -7.14428, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 501.987, -600.830994, -7.14428, 0, 0, 0, 0, 100),
(@GUID + 1, 5, 503.743988, -642.60199, -7.14428, 0, 0, 0, 0, 100),
(@GUID + 1, 6, 532.468994, -680.307983, -7.14015, 0, 0, 0, 0, 100),
(@GUID + 1, 7, 522.372009, -716.856018, -7.13443, 0, 0, 0, 0, 100),
(@GUID + 1, 8, 453.362, -723.872986, -7.14427, 0, 0, 0, 0, 100),
(@GUID + 5, 1, 479.816986, -430.695007, -9.94836, 0, 0, 0, 0, 100),
(@GUID + 5, 2, 467.481995, -418.343994, -4.58669, 0, 0, 0, 0, 100),
(@GUID + 5, 3, 457.118011, -411.828003, 0.255348, 0, 0, 0, 0, 100),
(@GUID + 5, 4, 444.503998, -408.924988, 4.83082, 0, 0, 0, 0, 100),
(@GUID + 5, 5, 432.480988, -416.872009, 8.60497, 0, 0, 0, 0, 100),
(@GUID + 5, 6, 440.598999, -408.959991, 5.54363, 0, 0, 0, 0, 100),
(@GUID + 5, 7, 454.295013, -410.32901, 1.48978, 0, 0, 0, 0, 100),
(@GUID + 5, 8, 461.520996, -414.681, -1.5083, 0, 0, 0, 0, 100),
(@GUID + 5, 9, 470.606995, -421.463989, -5.94462, 0, 0, 0, 0, 100),
(@GUID + 5, 10, 492.235992, -452.390991, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 6, 1, 420.678009, -439.971008, 9.97413, 0, 0, 0, 0, 100),
(@GUID + 6, 2, 425.515991, -454.309998, 9.0221, 0, 0, 0, 0, 100),
(@GUID + 6, 3, 427.054993, -468.786011, 15.3659, 0, 0, 0, 0, 100),
(@GUID + 6, 4, 418.30899, -482.898987, 18.401501, 0, 0, 0, 0, 100),
(@GUID + 6, 5, 400.38501, -497.618988, 27.001801, 0, 0, 0, 0, 100),
(@GUID + 6, 6, 416.382996, -484.859985, 19.0144, 0, 0, 0, 0, 100),
(@GUID + 6, 7, 422.835999, -473.040985, 17.4228, 0, 0, 0, 0, 100),
(@GUID + 6, 8, 426.47699, -462.820007, 12.3548, 0, 0, 0, 0, 100),
(@GUID + 6, 9, 424.768005, -452.851013, 9.17274, 0, 0, 0, 0, 100),
(@GUID + 6, 10, 418.536011, -435.415985, 10.4667, 0, 0, 0, 0, 100),
(@GUID + 6, 11, 420.053986, -423.434998, 10.159, 0, 0, 0, 0, 100),
(@GUID + 6, 12, 428.816986, -408.276001, 7.49537, 0, 0, 0, 0, 100),
(@GUID + 6, 13, 445.808014, -399.196991, 3.73858, 0, 0, 0, 0, 100),
(@GUID + 7, 1, 428.415009, -431.516998, 10.2654, 0, 0, 0, 0, 100),
(@GUID + 7, 2, 430.140015, -444.552002, 9.84065, 0, 0, 0, 0, 100),
(@GUID + 7, 3, 436.799011, -460.92099, 11.7382, 0, 0, 0, 0, 100),
(@GUID + 7, 4, 434.505005, -478.761993, 16.405001, 0, 0, 0, 0, 100),
(@GUID + 7, 5, 419.639008, -498.330994, 20.518, 0, 0, 0, 0, 100),
(@GUID + 7, 6, 404, -509.145996, 27.2488, 0, 0, 0, 0, 100),
(@GUID + 7, 7, 424.690002, -490.751007, 17.905199, 0, 0, 0, 0, 100),
(@GUID + 7, 8, 434.700989, -478.697998, 16.4484, 0, 0, 0, 0, 100),
(@GUID + 7, 9, 433.679993, -455.821014, 10.2436, 0, 0, 0, 0, 100),
(@GUID + 7, 10, 429.023987, -423.127014, 10.1461, 0, 0, 0, 0, 100),
(@GUID + 16, 1, 338.786011, -409.471008, 28.3277, 0, 0, 0, 0, 100),
(@GUID + 16, 2, 379.036011, -396.841003, 28.205601, 0, 0, 0, 0, 100),
(@GUID + 16, 3, 359.757996, -387.968994, 23.716499, 0, 0, 0, 0, 100),
(@GUID + 16, 4, 323.07901, -385.927002, 23.0982, 0, 0, 0, 0, 100),
(@GUID + 17, 1, 497.203003, -438.389008, -12.7305, 0, 0, 0, 0, 100),
(@GUID + 17, 2, 491.63501, -432.300995, -12.0839, 0, 0, 0, 0, 100),
(@GUID + 17, 3, 488.338013, -428.677002, -10.8659, 0, 0, 0, 0, 100),
(@GUID + 17, 4, 482.214996, -414.661011, -6.30728, 0, 0, 0, 0, 100),
(@GUID + 17, 5, 451.893005, -398.713989, 3.01358, 0, 0, 0, 0, 100),
(@GUID + 17, 6, 436.09201, -402.888, 5.71146, 0, 0, 0, 0, 100),
(@GUID + 17, 7, 428.049011, -408.28299, 7.69319, 0, 0, 0, 0, 100),
(@GUID + 17, 8, 423.942993, -414.76001, 9.08245, 0, 0, 0, 0, 100),
(@GUID + 17, 9, 428.34201, -407.527008, 7.65625, 0, 0, 0, 0, 100),
(@GUID + 17, 10, 434.963013, -403.328003, 6.06402, 0, 0, 0, 0, 100),
(@GUID + 17, 11, 446.587006, -397.390015, 3.97055, 0, 0, 0, 0, 100),
(@GUID + 17, 12, 459.522003, -401.652008, 0.956457, 0, 0, 0, 0, 100),
(@GUID + 17, 13, 475.72699, -410.604004, -4.73493, 0, 0, 0, 0, 100),
(@GUID + 17, 14, 484.920013, -420.781006, -8.17161, 0, 0, 0, 0, 100),
(@GUID + 17, 15, 506.588989, -454.653015, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 32, 1, 439.526001, -753.861023, -7.14375, 0, 0, 0, 0, 100),
(@GUID + 32, 2, 440.811005, -744.929993, -7.14375, 0, 0, 0, 0, 100),
(@GUID + 32, 3, 431.444, -764.820007, -7.14375, 0, 0, 0, 0, 100),
(@GUID + 32, 4, 443.040009, -764.909973, -7.14375, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 32;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 5, @GUID + 5),
(@GUID + 6, @GUID + 6),
(@GUID + 7, @GUID + 7),
(@GUID + 16, @GUID + 16),
(@GUID + 17, @GUID + 17),
(@GUID + 32, @GUID + 32);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21221;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21221, 1, 28914, 0, 5870, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Tidewalker Depth-Seer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21224, 548, 3607, 3607, 1, 1, 0, 0, 394.924988, -754.111023, -7.90117, 1.34677, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 2, 21224, 548, 3607, 3607, 1, 1, 0, 0, 316.522003, -685.734985, -13.1581, 5.52901, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 3, 21224, 548, 3607, 3607, 1, 1, 0, 0, 442.695007, -752.677979, -7.1443, 2.90578, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 4, 21224, 548, 3607, 3607, 1, 1, 0, 0, 323.796997, -763.388977, -13.1581, 0.722376, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 5, 21224, 548, 3607, 3607, 1, 1, 0, 0, 395.561005, -694.343018, -7.89872, 5.33659, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21224);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21224, 0, 0, 0, 0, 0, 75, 0, 13300, 13300, 14500, 17500, 11, 38657, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Tidewalker Depth-Seer - In Combat - Cast 'Rejuvenation' (No Repeat) (Normal Dungeon)"),
(21224, 0, 1, 0, 0, 0, 75, 0, 17700, 17700, 26500, 29500, 11, 38658, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Tidewalker Depth-Seer - In Combat - Cast 'Healing Touch' (No Repeat) (Normal Dungeon)"),
(21224, 0, 2, 0, 0, 0, 100, 0, 19300, 19300, 10000, 11000, 11, 38659, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Tidewalker Depth-Seer - In Combat - Cast 'Tranquility' (No Repeat) (Normal Dungeon)");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 5;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 400.606995, -743.817993, -7.55941, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 416.186005, -757.825989, -7.15387, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 437.360992, -754.815002, -7.14422, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 402.186005, -766.768982, -7.27626, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 325.296997, -698.64502, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 335.036987, -681.611023, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 315.161011, -684.754028, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 3, 1, 432.533997, -747.260986, -7.14375, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 439.759003, -757.424011, -7.14375, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 442.768005, -763.276978, -7.1443, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 396.588989, -695.96698, -7.83192, 0, 0, 0, 0, 100),
(@GUID + 4, 1, 370.031006, -760.697998, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 4, 2, 375.825012, -687.69397, -13.4441, 0, 0, 0, 0, 100),
(@GUID + 4, 3, 328.632996, -694.117004, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 4, 4, 317.809998, -760.947021, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 4, 5, 350.182007, -758.361023, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 4, 6, 322.381989, -757.48999, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 4, 7, 326.545013, -732.223999, -13.9666, 0, 0, 0, 0, 100),
(@GUID + 5, 1, 407.717987, -690.460999, -7.1624, 0, 0, 0, 0, 100),
(@GUID + 5, 2, 430.932007, -685.086975, -7.14455, 0, 0, 0, 0, 100),
(@GUID + 5, 3, 435.799011, -727.132996, -7.14455, 0, 0, 0, 0, 100),
(@GUID + 5, 4, 434.247986, -686.922974, -7.14455, 0, 0, 0, 0, 100),
(@GUID + 5, 5, 400.009003, -691.991028, -7.51971, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 5;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3),
(@GUID + 4, @GUID + 4),
(@GUID + 5, @GUID + 5);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Tidewalker Shaman
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21226, 548, 3607, 3607, 1, 1, 0, 0, 315.683014, -691.921021, -13.1581, 6.0246, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 2, 21226, 548, 3607, 3607, 1, 1, 0, 0, 393.455994, -750.551025, -8.03558, 1.17083, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 3, 21226, 548, 3607, 3607, 1, 1, 0, 0, 375.397003, -759.971985, -13.1582, 4.75411, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21226);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21226, 0, 0, 0, 0, 0, 80, 0, 1200, 1200, 7600, 9900, 11, 39065, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tidewalker Shaman - In Combat - Cast 'Lightning Bolt' (No Repeat) (Normal Dungeon)"),
(21226, 0, 1, 0, 0, 0, 100, 1, 0, 0, 5900, 5900, 11, 39066, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tidewalker Shaman - In Combat - Cast 'Chain Lightning' (No Repeat) (Normal Dungeon)"),
(21226, 0, 2, 0, 4, 0, 100, 1, 0, 0, 0, 0, 11, 39067, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Tidewalker Shaman - On Aggro - Cast 'Lightning Shield' (No Repeat) (Normal Dungeon)");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 3;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 327.112, -691.328979, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 315.592987, -687.296997, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 330.980988, -710.33197, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 317.886993, -687.802002, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 1, 5, 324.761993, -752.596985, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 410.178986, -732.174988, -7.14576, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 428.411011, -730.020996, -7.14576, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 403.140015, -705.422974, -7.40183, 0, 0, 0, 0, 100),
(@GUID + 2, 4, 399.35199, -690.122009, -7.56391, 0, 0, 0, 0, 100),
(@GUID + 2, 5, 429.914001, -687.320984, -7.14433, 0, 0, 0, 0, 100),
(@GUID + 2, 6, 432.459015, -725.369019, -7.14433, 0, 0, 0, 0, 100),
(@GUID + 2, 7, 396.242004, -750.969971, -7.83137, 0, 0, 0, 0, 100),
(@GUID + 3, 1, 376.740997, -742.257996, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 359.778992, -737.315979, -14.0079, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 367.307007, -755.565979, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 353.022003, -758.594971, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 3, 5, 367.036987, -757.801025, -13.1581, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 3;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Tidewalker Harpooner
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21227, 548, 3607, 3607, 1, 1, 0, 1, 442.583008, -760.414978, -7.14433, 1.85335, 7200, 0, 0, 125668, 0, 2, 0, 0, 0),
(@GUID + 2, 21227, 548, 3607, 3607, 1, 1, 0, 1, 316.873993, -756.786987, -13.1581, 0.039081, 7200, 0, 0, 125668, 0, 2, 0, 0, 0),
(@GUID + 3, 21227, 548, 3607, 3607, 1, 1, 0, 1, 402.643005, -680.609009, -7.24187, 5.96098, 7200, 0, 0, 125668, 0, 2, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21227);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21227, 0, 0, 1, 0, 0, 100, 0, 11600, 11600, 16800, 25300, 11, 38661, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tidewalker Harpooner - In Combat - Cast 'Net'"),
(21227, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 13, 0, 99, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tidewalker Harpooner - In Combat - Set Single Threat 0-99"),
(21227, 0, 2, 0, 0, 0, 80, 2, 3100, 3100, 12000, 17000, 11, 39060, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tidewalker Harpooner - In Combat - Cast 'Throw'");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 3;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 428.651001, -758.060974, -7.14427, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 420.343994, -766.284973, -7.14427, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 412.397003, -756.512024, -7.15677, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 440.524994, -757.500977, -7.14375, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 331.606995, -694.026001, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 366.263, -684.164978, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 319.609009, -760.255005, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 3, 1, 436.153992, -715.702026, -7.14375, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 436.332001, -749.684998, -7.14375, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 413.921997, -762.856018, -7.16236, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 405.992004, -758.341003, -7.16609, 0, 0, 0, 0, 100),
(@GUID + 3, 5, 399.789001, -687.869019, -7.51582, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 3;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21227;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21227, 1, 6680, 0, 5870, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Tidewalker Hydromancer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21228, 548, 3607, 3607, 1, 1, 0, 0, 395.713013, -761.140991, -7.72376, 0.506397, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 2, 21228, 548, 3607, 3607, 1, 1, 0, 0, 324.026001, -688.421997, -13.1581, 4.92426, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 3, 21228, 548, 3607, 3607, 1, 1, 0, 0, 393.079987, -682.572998, -7.48923, 5.4544, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 4, 21228, 548, 3607, 3607, 1, 1, 0, 0, 315.104004, -761.947998, -13.1581, 0.577081, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 5, 21228, 548, 3607, 3607, 1, 1, 0, 0, 441.468994, -763.935974, -7.14424, 2.16359, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21228);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21228, 0, 0, 0, 0, 0, 100, 0, 6600, 6600, 21000, 25700, 11, 39062, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tidewalker Hydromancer - In Combat - Cast 'Frost Shock'"),
(21228, 0, 1, 0, 0, 0, 100, 0, 5400, 5400, 37000, 37000, 11, 39063, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Tidewalker Hydromancer - In Combat - Cast 'Frost Nova'"),
(21228, 0, 2, 0, 0, 0, 100, 0, 15000, 15000, 17300, 21300, 11, 39064, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tidewalker Hydromancer - In Combat - Cast 'Frostbolt'");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 5;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 396.184998, -747.872986, -7.85335, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 407.291992, -733.429993, -7.15038, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 387.29599, -719.356018, -12.0553, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 397.747009, -701.512024, -7.7705, 0, 0, 0, 0, 100),
(@GUID + 1, 5, 407.468994, -701.333008, -7.14701, 0, 0, 0, 0, 100),
(@GUID + 1, 6, 396.529999, -760.062988, -7.74769, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 350.212006, -688.645996, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 324.052002, -691.828003, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 3, 1, 401.687012, -693.659973, -7.39039, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 409.819, -713.453979, -7.14756, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 396.207001, -723.208984, -9.6505, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 393.713989, -738.213013, -9.30332, 0, 0, 0, 0, 100),
(@GUID + 3, 5, 403.010986, -759.065002, -7.24963, 0, 0, 0, 0, 100),
(@GUID + 3, 6, 408.110992, -731.057007, -7.15045, 0, 0, 0, 0, 100),
(@GUID + 3, 7, 395.550995, -688.018982, -7.80066, 0, 0, 0, 0, 100),
(@GUID + 4, 1, 330.459015, -731.197021, -13.6755, 0, 0, 0, 0, 100),
(@GUID + 4, 2, 333.700012, -718.333008, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 4, 3, 358.618988, -703.947021, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 4, 4, 346.519989, -686.677979, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 4, 5, 327.877991, -696.484009, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 4, 6, 324.457001, -752.325989, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 5, 1, 439.526001, -753.861023, -7.14375, 0, 0, 0, 0, 100),
(@GUID + 5, 2, 440.811005, -744.929993, -7.14375, 0, 0, 0, 0, 100),
(@GUID + 5, 3, 431.444, -764.820007, -7.14375, 0, 0, 0, 0, 100),
(@GUID + 5, 4, 443.040009, -764.909973, -7.14375, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 5;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3),
(@GUID + 4, @GUID + 4),
(@GUID + 5, @GUID + 5);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Greyheart Tidecaller
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21229, 548, 3607, 3607, 1, 1, 0, 1, 507.135986, -452.777008, -13.1582, 1.86512, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 2, 21229, 548, 3607, 3607, 1, 1, 0, 1, 330.572998, -424.161011, 29.6462, 0.68634, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 3, 21229, 548, 3607, 3607, 1, 1, 0, 1, 430.60199, -422.303009, 10.1528, 4.27236, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 4, 21229, 548, 3607, 3607, 1, 1, 0, 1, 420.953003, -422.089996, 9.95454, 4.39803, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 5, 21229, 548, 3607, 3607, 1, 1, 0, 1, 492.089996, -451.507996, -13.1582, 1.60594, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 6, 21229, 548, 3607, 3607, 1, 1, 0, 1, 562.242004, -481.268005, -13.1582, 3.86789, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 7, 21229, 548, 3607, 3607, 1, 1, 0, 1, 555.794006, -569.489014, -7.14426, 3.24349, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 8, 21229, 548, 3607, 3607, 1, 1, 0, 1, 441.063995, -512.791016, -13.1582, 0.129391, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 9, 21229, 548, 3607, 3607, 1, 1, 0, 1, 330.809998, -350.955994, 21.382099, 2.61292, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 10, 21229, 548, 3607, 3607, 1, 1, 0, 1, 553.778015, -545.20697, -7.23891, 2.79189, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 11, 21229, 548, 3607, 3607, 1, 1, 0, 1, 314.319, -329.828003, 19.6541, 0.443651, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 12, 21229, 548, 3607, 3607, 1, 1, 0, 1, 358.322998, -317.660004, 18.4688, 1.61074, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 13, 21229, 548, 3607, 3607, 1, 1, 0, 1, 395.807007, -354.966003, 23.408899, 2.34588, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 14, 21229, 548, 3607, 3607, 1, 1, 0, 1, 561.643982, -507.313995, -13.1582, 3.055, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 15, 21229, 548, 3607, 3607, 1, 1, 0, 1, 308.571991, -367.721008, 22.312901, 1.02799, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 16, 21229, 548, 3607, 3607, 1, 1, 0, 1, 446.678009, -571.849976, -7.32441, 6.04344, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 17, 21229, 548, 3607, 3607, 1, 1, 0, 1, 437.532013, -481.710999, -13.1582, 6.23586, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21229);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21229, 0, 0, 0, 0, 0, 70, 0, 2300, 2300, 35700, 35700, 12, 22236, 7, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Greyheart Tidecaller - In Combat - Summon Water Elemental Totem"),
(21229, 0, 1, 0, 23, 0, 100, 0, 39027, 0, 1000, 1000, 11, 39027, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Greyheart Tidecaller - In Combat - Cast 'Poison Shield'");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 17;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 497.203003, -438.389008, -12.7305, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 491.63501, -432.300995, -12.0839, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 488.338013, -428.677002, -10.8659, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 482.214996, -414.661011, -6.30728, 0, 0, 0, 0, 100),
(@GUID + 1, 5, 451.893005, -398.713989, 3.01358, 0, 0, 0, 0, 100),
(@GUID + 1, 6, 436.09201, -402.888, 5.71146, 0, 0, 0, 0, 100),
(@GUID + 1, 7, 428.049011, -408.28299, 7.69319, 0, 0, 0, 0, 100),
(@GUID + 1, 8, 423.942993, -414.76001, 9.08245, 0, 0, 0, 0, 100),
(@GUID + 1, 9, 428.34201, -407.527008, 7.65625, 0, 0, 0, 0, 100),
(@GUID + 1, 10, 434.963013, -403.328003, 6.06402, 0, 0, 0, 0, 100),
(@GUID + 1, 11, 446.587006, -397.390015, 3.97055, 0, 0, 0, 0, 100),
(@GUID + 1, 12, 459.522003, -401.652008, 0.956457, 0, 0, 0, 0, 100),
(@GUID + 1, 13, 475.72699, -410.604004, -4.73493, 0, 0, 0, 0, 100),
(@GUID + 1, 14, 484.920013, -420.781006, -8.17161, 0, 0, 0, 0, 100),
(@GUID + 1, 15, 506.588989, -454.653015, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 338.786011, -409.471008, 28.3277, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 379.036011, -396.841003, 28.205601, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 359.757996, -387.968994, 23.716499, 0, 0, 0, 0, 100),
(@GUID + 2, 4, 323.07901, -385.927002, 23.0982, 0, 0, 0, 0, 100),
(@GUID + 3, 1, 428.415009, -431.516998, 10.2654, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 430.140015, -444.552002, 9.84065, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 436.799011, -460.92099, 11.7382, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 434.505005, -478.761993, 16.405001, 0, 0, 0, 0, 100),
(@GUID + 3, 5, 419.639008, -498.330994, 20.518, 0, 0, 0, 0, 100),
(@GUID + 3, 6, 404, -509.145996, 27.2488, 0, 0, 0, 0, 100),
(@GUID + 3, 7, 424.690002, -490.751007, 17.905199, 0, 0, 0, 0, 100),
(@GUID + 3, 8, 434.700989, -478.697998, 16.4484, 0, 0, 0, 0, 100),
(@GUID + 3, 9, 433.679993, -455.821014, 10.2436, 0, 0, 0, 0, 100),
(@GUID + 3, 10, 429.023987, -423.127014, 10.1461, 0, 0, 0, 0, 100),
(@GUID + 4, 1, 420.678009, -439.971008, 9.97413, 0, 0, 0, 0, 100),
(@GUID + 4, 2, 425.515991, -454.309998, 9.0221, 0, 0, 0, 0, 100),
(@GUID + 4, 3, 427.054993, -468.786011, 15.3659, 0, 0, 0, 0, 100),
(@GUID + 4, 4, 418.30899, -482.898987, 18.401501, 0, 0, 0, 0, 100),
(@GUID + 4, 5, 400.38501, -497.618988, 27.001801, 0, 0, 0, 0, 100),
(@GUID + 4, 6, 416.382996, -484.859985, 19.0144, 0, 0, 0, 0, 100),
(@GUID + 4, 7, 422.835999, -473.040985, 17.4228, 0, 0, 0, 0, 100),
(@GUID + 4, 8, 426.47699, -462.820007, 12.3548, 0, 0, 0, 0, 100),
(@GUID + 4, 9, 424.768005, -452.851013, 9.17274, 0, 0, 0, 0, 100),
(@GUID + 4, 10, 418.536011, -435.415985, 10.4667, 0, 0, 0, 0, 100),
(@GUID + 4, 11, 420.053986, -423.434998, 10.159, 0, 0, 0, 0, 100),
(@GUID + 4, 12, 428.816986, -408.276001, 7.49537, 0, 0, 0, 0, 100),
(@GUID + 4, 13, 445.808014, -399.196991, 3.73858, 0, 0, 0, 0, 100),
(@GUID + 5, 1, 479.816986, -430.695007, -9.94836, 0, 0, 0, 0, 100),
(@GUID + 5, 2, 467.481995, -418.343994, -4.58669, 0, 0, 0, 0, 100),
(@GUID + 5, 3, 457.118011, -411.828003, 0.255348, 0, 0, 0, 0, 100),
(@GUID + 5, 4, 444.503998, -408.924988, 4.83082, 0, 0, 0, 0, 100),
(@GUID + 5, 5, 432.480988, -416.872009, 8.60497, 0, 0, 0, 0, 100),
(@GUID + 5, 6, 440.598999, -408.959991, 5.54363, 0, 0, 0, 0, 100),
(@GUID + 5, 7, 454.295013, -410.32901, 1.48978, 0, 0, 0, 0, 100),
(@GUID + 5, 8, 461.520996, -414.681, -1.5083, 0, 0, 0, 0, 100),
(@GUID + 5, 9, 470.606995, -421.463989, -5.94462, 0, 0, 0, 0, 100),
(@GUID + 5, 10, 492.235992, -452.390991, -13.1582, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 17;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3),
(@GUID + 4, @GUID + 4),
(@GUID + 5, @GUID + 5);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21229;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21229, 1, 29683, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Greyheart Nether-Mage
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21230, 548, 3607, 3607, 1, 1, 0, 1, 392.799988, -507.631012, 28.3207, 3.4313, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 2, 21230, 548, 3607, 3607, 1, 1, 0, 1, 398.971008, -353.772003, 24.503401, 2.1189, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 3, 21230, 548, 3607, 3607, 1, 1, 0, 1, 309.365997, -371.81601, 22.3256, 0.790794, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 4, 21230, 548, 3607, 3607, 1, 1, 0, 1, 392.106995, -497.182007, 28.4324, 3.21532, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 5, 21230, 548, 3607, 3607, 1, 1, 0, 1, 369.046997, -316.757996, 18.5364, 2.30504, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 6, 21230, 548, 3607, 3607, 1, 1, 0, 1, 338.73999, -314.708008, 18.318399, 0.969861, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 7, 21230, 548, 3607, 3607, 1, 1, 0, 1, 329.481995, -346.313995, 21.302299, 2.87367, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 8, 21230, 548, 3607, 3607, 1, 1, 0, 1, 436.507996, -504.473999, -13.1582, 6.15967, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 9, 21230, 548, 3607, 3607, 1, 1, 0, 1, 442.200012, -472.304993, -13.1582, 5.83766, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 10, 21230, 548, 3607, 3607, 1, 1, 0, 1, 334.325989, -427.819, 28.871799, 0.694979, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 11, 21230, 548, 3607, 3607, 1, 1, 0, 1, 334.691986, -431.240997, 28.871799, 0.989504, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 12, 21230, 548, 3607, 3607, 1, 1, 0, 1, 395.954987, -359.420013, 23.4242, 2.47233, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 13, 21230, 548, 3607, 3607, 1, 1, 0, 1, 564.497986, -514.544006, -13.1581, 2.93169, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 14, 21230, 548, 3607, 3607, 1, 1, 0, 1, 557.687988, -472.984009, -13.1581, 3.70923, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21230);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21230, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 30, 1, 2, 3, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Greyheart Nether-Mage - In Combat - Set Random Phase(1, 2, 3)"),
(21230, 0, 1, 0, 0, 0, 100, 0, 0, 0, 1200, 6400, 11, 38645, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Greyheart Nether-Mage - In Combat - Cast 'Frostbolt'"),
(21230, 0, 2, 0, 0, 0, 100, 1, 0, 0, 8000, 8000, 11, 38644, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Greyheart Nether-Mage - In Combat - Cast 'Cone of Cold'"),
(21230, 0, 3, 0, 0, 0, 100, 1, 0, 0, 8100, 8100, 11, 38649, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Greyheart Nether-Mage - In Combat - Cast 'Frost Destruction'"),
(21230, 0, 4, 0, 0, 0, 100, 0, 2100, 2100, 12600, 15600, 11, 38634, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Greyheart Nether-Mage - In Combat - Cast 'Arcane Lightning'"),
(21230, 0, 5, 0, 0, 0, 100, 1, 0, 0, 2700, 2700, 11, 38647, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Greyheart Nether-Mage - In Combat - Cast 'Arcane Destruction'"),
(21230, 0, 6, 0, 0, 0, 50, 0, 500, 500, 20000, 20000, 11, 38642, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Greyheart Nether-Mage - In Combat - Cast 'Blink'"),
(21230, 0, 7, 0, 0, 0, 100, 0, 8800, 8800, 9600, 9600, 11, 38642, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Greyheart Nether-Mage - In Combat - Cast 'Blink'"),
(21230, 0, 8, 0, 0, 0, 100, 0, 4700, 4700, 116600, 116600, 11, 38641, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Greyheart Nether-Mage - In Combat - Cast 'Fireball'"),
(21230, 0, 9, 0, 0, 0, 100, 0, 8400, 8400, 104400, 104400, 11, 38635, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Greyheart Nether-Mage - In Combat - Cast 'Rain of Fire'"),
(21230, 0, 10, 0, 0, 0, 100, 1, 0, 0, 1000, 1000, 11, 38648, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Greyheart Nether-Mage - In Combat - Cast 'Fire Destruction'"),
(21230, 0, 11, 0, 0, 0, 100, 1, 700, 700, 10100, 10100, 11, 38636, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Greyheart Nether-Mage - In Combat - Cast 'Scorch'");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 14;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 362.737, -511.421997, 28.8645, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 335.554993, -510.493011, 28.849001, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 328.23999, -495.345001, 28.3619, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 327.015015, -461.901001, 28.871799, 0, 0, 0, 0, 100),
(@GUID + 1, 5, 348.894989, -443.593994, 27.9499, 0, 0, 0, 0, 100),
(@GUID + 1, 6, 334.076996, -404.744995, 28.324699, 0, 0, 0, 0, 100),
(@GUID + 1, 7, 342.970001, -413.618011, 28.440901, 0, 0, 0, 0, 100),
(@GUID + 1, 8, 338.835999, -433.359985, 28.871799, 0, 0, 0, 0, 100),
(@GUID + 1, 9, 325.996002, -449.880005, 28.871799, 0, 0, 0, 0, 100),
(@GUID + 1, 10, 332.445007, -511.244995, 28.871799, 0, 0, 0, 0, 100),
(@GUID + 1, 11, 392.924988, -507.666992, 28.340401, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 392.886993, -329.589996, 20.805599, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 387.976013, -320.924988, 20.171301, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 373.389008, -331.221008, 19.812401, 0, 0, 0, 0, 100),
(@GUID + 2, 4, 378.266998, -350.125, 22.226299, 0, 0, 0, 0, 100),
(@GUID + 2, 5, 388.240997, -344.161987, 22.856001, 0, 0, 0, 0, 100),
(@GUID + 3, 1, 335.053986, -500.516998, 27.8057, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 329.970001, -461.80899, 28.871799, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 340.265015, -455.304993, 28.5874, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 363.06601, -404.174988, 27.282801, 0, 0, 0, 0, 100),
(@GUID + 3, 5, 377.619995, -366.286987, 22.4606, 0, 0, 0, 0, 100),
(@GUID + 3, 6, 344.51001, -364.056, 21.7262, 0, 0, 0, 0, 100),
(@GUID + 3, 7, 343.748993, -425.712006, 28.7533, 0, 0, 0, 0, 100),
(@GUID + 3, 8, 328.872986, -483.333008, 28.870399, 0, 0, 0, 0, 100),
(@GUID + 3, 9, 333.436005, -494.25, 27.752501, 0, 0, 0, 0, 100),
(@GUID + 3, 10, 393.778992, -503.174011, 27.205, 0, 0, 0, 0, 100),
(@GUID + 4, 1, 345.003998, -495.756989, 27.4974, 0, 0, 0, 0, 100),
(@GUID + 4, 2, 332.75, -484.522003, 28.871799, 0, 0, 0, 0, 100),
(@GUID + 4, 3, 342.738007, -459.076996, 28.357, 0, 0, 0, 0, 100),
(@GUID + 4, 4, 359.283997, -371.830994, 22.9121, 0, 0, 0, 0, 100),
(@GUID + 4, 5, 371.079987, -355.19101, 21.8825, 0, 0, 0, 0, 100),
(@GUID + 4, 6, 380.074005, -343.367004, 21.9524, 0, 0, 0, 0, 100),
(@GUID + 4, 7, 385.721008, -357.798004, 22.8594, 0, 0, 0, 0, 100),
(@GUID + 4, 8, 378.990997, -384.532013, 22.851999, 0, 0, 0, 0, 100),
(@GUID + 4, 9, 325.217987, -461.153015, 28.934401, 0, 0, 0, 0, 100),
(@GUID + 4, 10, 328.264008, -497.084015, 28.324499, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 14;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3),
(@GUID + 4, @GUID + 4);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21230;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21230, 1, 30310, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Greyheart Shield-Bearer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21231, 548, 3607, 3607, 1, 1, 0, 1, 499.553986, -452.32901, -13.1583, 1.72766, 7200, 0, 0, 125668, 0, 2, 0, 0, 0),
(@GUID + 2, 21231, 548, 3607, 3607, 1, 1, 0, 1, 399.131012, -502.009003, 26.6054, 3.26705, 7200, 0, 0, 125668, 0, 2, 0, 0, 0),
(@GUID + 3, 21231, 548, 3607, 3607, 1, 1, 0, 1, 388.118988, -503.084015, 27.3857, 3.27422, 7200, 0, 0, 125668, 0, 2, 0, 0, 0),
(@GUID + 4, 21231, 548, 3607, 3607, 1, 1, 0, 1, 313.665985, -262.427002, 14.0867, 2.89016, 7200, 0, 0, 125668, 0, 2, 0, 0, 0),
(@GUID + 5, 21231, 548, 3607, 3607, 1, 1, 0, 1, 315.597992, -255.440994, 13.6739, 2.89959, 7200, 0, 0, 125668, 0, 2, 0, 0, 0),
(@GUID + 6, 21231, 548, 3607, 3607, 1, 1, 0, 1, 304.690002, -367.877991, 22.4158, 0.591305, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 7, 21231, 548, 3607, 3607, 1, 1, 0, 1, 549.973999, -569.879028, -7.14429, 2.91756, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 8, 21231, 548, 3607, 3607, 1, 1, 0, 1, 451.278992, -570.086975, -7.36974, 6.24372, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 9, 21231, 548, 3607, 3607, 1, 1, 0, 1, 372.980988, -350.217987, 21.8563, 5.19217, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 10, 21231, 548, 3607, 3607, 1, 1, 0, 1, 394.402008, -373.300995, 23.372299, 2.44877, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 11, 21231, 548, 3607, 3607, 1, 1, 0, 1, 551.494019, -541.765991, -7.30326, 2.6034, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 12, 21231, 548, 3607, 3607, 1, 1, 0, 1, 444.585999, -507.828003, -13.1582, 0.196145, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 13, 21231, 548, 3607, 3607, 1, 1, 0, 1, 557.703003, -509.528015, -13.1582, 2.90577, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 14, 21231, 548, 3607, 3607, 1, 1, 0, 1, 443.200989, -477.605011, -13.1582, 5.98846, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 15, 21231, 548, 3607, 3607, 1, 1, 0, 1, 315.756012, -324.118011, 19.059799, 6.01055, 7200, 0, 0, 125668, 0, 0, 0, 0, 0),
(@GUID + 16, 21231, 548, 3607, 3607, 1, 1, 0, 1, 556.90802, -478.109009, -13.1582, 3.15946, 7200, 0, 0, 125668, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21231);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21231,0,0,0,0,0,100,2,4000,4000,7600,12600,11,38631,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Greyheart Shield-Bearer - In Combat - Cast 'Avenger's Shield'"),
(21231,0,1,0,0,0,80,3,1000,1000,10800,12800,11,38630,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Greyheart Shield-Bearer - In Combat - Cast 'Shield Charge'");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 16;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 478.19101, -422.274994, -8.39317, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 459.84201, -407.005005, -0.701125, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 446.815002, -401.779999, 2.97254, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 428.536011, -412.428009, 7.5665, 0, 0, 0, 0, 100),
(@GUID + 1, 5, 422.001007, -427.158997, 9.72616, 0, 0, 0, 0, 100),
(@GUID + 1, 6, 422.73999, -439.738007, 9.51674, 0, 0, 0, 0, 100),
(@GUID + 1, 7, 428.088989, -452.932007, 8.42201, 0, 0, 0, 0, 100),
(@GUID + 1, 8, 433.997986, -474.234009, 15.9878, 0, 0, 0, 0, 100),
(@GUID + 1, 9, 412.644012, -496.696014, 21.748501, 0, 0, 0, 0, 100),
(@GUID + 1, 10, 400.381989, -505.769012, 27.1793, 0, 0, 0, 0, 100),
(@GUID + 1, 11, 424.286011, -486.98999, 16.8811, 0, 0, 0, 0, 100),
(@GUID + 1, 12, 430.391998, -465.453003, 12.9444, 0, 0, 0, 0, 100),
(@GUID + 1, 13, 423.945007, -424.536011, 9.27429, 0, 0, 0, 0, 100),
(@GUID + 1, 14, 439.10199, -405.112, 4.89688, 0, 0, 0, 0, 100),
(@GUID + 1, 15, 452.789001, -406.045013, 1.86005, 0, 0, 0, 0, 100),
(@GUID + 1, 16, 470.665009, -417.199005, -5.43146, 0, 0, 0, 0, 100),
(@GUID + 1, 17, 502.220001, -457.040009, -13.1583, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 418.151001, -492.679993, 19.233999, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 431.960999, -476.402008, 15.9398, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 432.859009, -467.662994, 13.094, 0, 0, 0, 0, 100),
(@GUID + 2, 4, 428.117004, -453.053009, 8.41685, 0, 0, 0, 0, 100),
(@GUID + 2, 5, 423.205994, -434.878998, 9.42365, 0, 0, 0, 0, 100),
(@GUID + 2, 6, 423.653992, -423.832001, 9.3416, 0, 0, 0, 0, 100),
(@GUID + 2, 7, 432.910004, -410.647003, 6.62641, 0, 0, 0, 0, 100),
(@GUID + 2, 8, 443.589996, -403.304993, 3.86637, 0, 0, 0, 0, 100),
(@GUID + 2, 9, 464.493988, -411.688995, -2.68074, 0, 0, 0, 0, 100),
(@GUID + 2, 10, 476.075989, -419.613007, -7.41009, 0, 0, 0, 0, 100),
(@GUID + 2, 11, 493.605011, -455.412994, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 2, 12, 505.679993, -458.550995, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 2, 13, 501.894012, -448.756989, -13.0323, 0, 0, 0, 0, 100),
(@GUID + 2, 14, 483.582001, -423.996002, -9.28664, 0, 0, 0, 0, 100),
(@GUID + 2, 15, 460.885986, -404.88501, -0.204774, 0, 0, 0, 0, 100),
(@GUID + 2, 16, 439.05899, -401.635986, 4.79337, 0, 0, 0, 0, 100),
(@GUID + 2, 17, 428.908997, -415.372009, 7.77925, 0, 0, 0, 0, 100),
(@GUID + 2, 18, 424.002991, -426.005005, 9.26058, 0, 0, 0, 0, 100),
(@GUID + 2, 19, 430.61499, -456.420013, 9.43861, 0, 0, 0, 0, 100),
(@GUID + 2, 20, 428.975006, -472.480988, 16.077801, 0, 0, 0, 0, 100),
(@GUID + 2, 21, 421.234009, -489.674988, 18.006399, 0, 0, 0, 0, 100),
(@GUID + 2, 22, 400.188995, -498.158997, 26.9625, 0, 0, 0, 0, 100),
(@GUID + 3, 1, 336.208008, -497.990997, 27.3416, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 330.388, -461.459015, 28.871799, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 365.608002, -361.803009, 21.7054, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 346.953003, -370.5, 22.058399, 0, 0, 0, 0, 100),
(@GUID + 3, 5, 329.156006, -478.031006, 28.871799, 0, 0, 0, 0, 100),
(@GUID + 3, 6, 340.708008, -498.17099, 27.1378, 0, 0, 0, 0, 100),
(@GUID + 3, 7, 394.889008, -503.037994, 27.162201, 0, 0, 0, 0, 100),
(@GUID + 4, 1, 298.950989, -260.997986, 10.4081, 0, 0, 0, 0, 100),
(@GUID + 4, 2, 269.561005, -271.397003, 3.26348, 0, 0, 0, 0, 100),
(@GUID + 4, 3, 269.056, -261.877014, 2.37802, 0, 0, 0, 0, 100),
(@GUID + 4, 4, 288.753998, -255.800995, 6.66075, 0, 0, 0, 0, 100),
(@GUID + 4, 5, 310.424011, -251.022995, 12.8665, 0, 0, 0, 0, 100),
(@GUID + 4, 6, 327.813995, -259.182007, 15.5848, 0, 0, 0, 0, 100),
(@GUID + 4, 7, 345.080994, -273.031006, 19.1859, 0, 0, 0, 0, 100),
(@GUID + 4, 8, 356.092987, -295.665009, 18.1984, 0, 0, 0, 0, 100),
(@GUID + 4, 9, 349.627991, -296.658997, 18.058599, 0, 0, 0, 0, 100),
(@GUID + 4, 10, 341.533997, -279.993011, 19.8701, 0, 0, 0, 0, 100),
(@GUID + 4, 11, 321.368011, -265.040009, 15.0829, 0, 0, 0, 0, 100),
(@GUID + 4, 12, 308.583008, -261.226013, 13.8711, 0, 0, 0, 0, 100),
(@GUID + 5, 1, 306.914001, -249.783997, 12.2709, 0, 0, 0, 0, 100),
(@GUID + 5, 2, 281.221008, -255.037994, 4.76622, 0, 0, 0, 0, 100),
(@GUID + 5, 3, 285.078003, -265.816986, 6.12303, 0, 0, 0, 0, 100),
(@GUID + 5, 4, 302.64801, -261.480988, 12.0397, 0, 0, 0, 0, 100),
(@GUID + 5, 5, 326.381012, -264.509003, 15.8327, 0, 0, 0, 0, 100),
(@GUID + 5, 6, 337.345001, -273.29599, 19.197001, 0, 0, 0, 0, 100),
(@GUID + 5, 7, 346.514008, -286.286987, 19.444, 0, 0, 0, 0, 100),
(@GUID + 5, 8, 349.703003, -301.514008, 17.6894, 0, 0, 0, 0, 100),
(@GUID + 5, 9, 354.968994, -308.014008, 17.995899, 0, 0, 0, 0, 100),
(@GUID + 5, 10, 351.25, -288.992004, 18.9921, 0, 0, 0, 0, 100),
(@GUID + 5, 11, 341.17099, -271.10199, 18.9692, 0, 0, 0, 0, 100),
(@GUID + 5, 12, 316.350006, -254.225998, 13.7572, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 16;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3),
(@GUID + 4, @GUID + 4),
(@GUID + 5, @GUID + 5);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21231;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21231, 1, 28736, 31466, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Greyheart Skulker
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21232, 548, 3607, 3607, 1, 1, 0, 1, 353.108002, -317.779999, 18.5355, 1.37513, 7200, 0, 0, 125668, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21232);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21232, 0, 0, 0, 0, 0, 100, 0, 1900, 1900, 4800, 5500, 11, 38625, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Greyheart Skulker - In Combat - Cast 'Kick'");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21232;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21232, 1, 31805, 31805, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Serpentshrine Sporebat
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21246, 548, 3607, 3607, 1, 1, 0, 0, -141.514008, -130.891006, -5.4074, 0.106349, 7200, 0, 0, 75400, 0, 0, 0, 0, 0),
(@GUID + 2, 21246, 548, 3607, 3607, 1, 1, 0, 0, -144.822006, -138.235001, -5.40741, 6.23245, 7200, 0, 0, 75400, 0, 0, 0, 0, 0),
(@GUID + 3, 21246, 548, 3607, 3607, 1, 1, 0, 0, -132.255005, -207.503006, 1.58924, 0.944377, 7200, 0, 0, 75400, 0, 0, 0, 0, 0),
(@GUID + 4, 21246, 548, 3607, 3607, 1, 1, 0, 0, -219.350006, -243.341003, -5.40741, 6.05418, 7200, 0, 0, 75400, 0, 0, 0, 0, 0),
(@GUID + 5, 21246, 548, 3607, 3607, 1, 1, 0, 0, -127.015999, -223.906998, 1.58925, 1.60097, 7200, 0, 0, 75400, 0, 0, 0, 0, 0),
(@GUID + 6, 21246, 548, 3607, 3607, 1, 1, 0, 0, -215.608994, -232.179001, -5.4074, 0.109746, 7200, 0, 0, 75400, 0, 0, 0, 0, 0),
(@GUID + 7, 21246, 548, 3607, 3607, 1, 1, 0, 0, 195.903, -616.15802, -11.836, 0.003848, 7200, 0, 0, 75400, 0, 0, 0, 0, 0),
(@GUID + 8, 21246, 548, 3607, 3607, 1, 1, 0, 0, 217.908005, -255.354004, -1.45572, 4.83167, 7200, 0, 0, 75400, 0, 0, 0, 0, 0),
(@GUID + 9, 21246, 548, 3607, 3607, 1, 1, 0, 0, 212.462006, -254.723999, -2.0276, 4.84345, 7200, 0, 0, 75400, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21246);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21246, 0, 0, 0, 0, 0, 100, 0, 0, 0, 13600, 17600, 11, 22120, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Serpentshrine Sporebat - In Combat - Cast 'Charge' (No Repeat)"),
(21246, 0, 1, 0, 0, 0, 100, 0, 2000, 2000, 36800, 36800, 11, 38924, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Serpentshrine Sporebat - In Combat - Cast 'Spore Burst' (No Repeat)");
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Underbog Colossus
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21251, 548, 3607, 3607, 1, 1, 0, 0, 529.846008, -578.541992, -7.14435, 0.754563, 7200, 0, 0, 387450, 0, 2, 0, 0, 0),
(@GUID + 2, 21251, 548, 3607, 3607, 1, 1, 0, 0, 465.174988, -578.372986, -7.39521, 6.13061, 7200, 0, 0, 387450, 0, 2, 0, 0, 0),
(@GUID + 3, 21251, 548, 3607, 3607, 1, 1, 0, 0, 210.727005, -476.588989, -7.96688, 4.7448, 7200, 0, 0, 387450, 0, 2, 0, 0, 0),
(@GUID + 4, 21251, 548, 3607, 3607, 1, 1, 0, 0, 538.599976, -503.713989, -13.1583, 1.68134, 7200, 0, 0, 387450, 0, 2, 0, 0, 0),
(@GUID + 5, 21251, 548, 3607, 3607, 1, 1, 0, 0, 254.304001, -687.700012, -6.23133, 5.01312, 7200, 0, 0, 387450, 0, 2, 0, 0, 0),
(@GUID + 6, 21251, 548, 3607, 3607, 1, 1, 0, 0, 491.127991, -526.023987, -13.1583, 1.39467, 7200, 0, 0, 387450, 0, 2, 0, 0, 0),
(@GUID + 7, 21251, 548, 3607, 3607, 1, 1, 0, 0, 465.175995, -502.166992, -13.1583, 6.26413, 7200, 0, 0, 387450, 0, 2, 0, 0, 0),
(@GUID + 8, 21251, 548, 3607, 3607, 1, 1, 0, 0, 226.817001, -419.062988, -4.43266, 0.992942, 7200, 0, 0, 387450, 0, 2, 0, 0, 0),
(@GUID + 9, 21251, 548, 3607, 3607, 1, 1, 0, 0, 232.578995, -263.235992, -2.01759, 3.40574, 7200, 0, 0, 387450, 0, 2, 0, 0, 0),
(@GUID + 10, 21251, 548, 3607, 3607, 1, 1, 0, 0, -89.871002, -114.080002, 7.4833, 0.359943, 7200, 0, 0, 387450, 0, 2, 0, 0, 0),
(@GUID + 11, 21251, 548, 3607, 3607, 1, 1, 0, 0, -219.567001, -304.264008, -3.68182, 1.3574, 7200, 0, 0, 387450, 0, 2, 0, 0, 0),
(@GUID + 12, 21251, 548, 3607, 3607, 1, 1, 0, 0, -6.8355, -68.960403, -71.286598, 0.146053, 7200, 0, 0, 387450, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21251);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21251, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 30, 1, 2, 3, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Underbog Colossus - In Combat - Set Random Phase(1, 2, 3) (No Repeat)"),
(21251, 0, 1, 0, 0, 0, 100, 0, 16000, 16000, 22100, 33100, 11, 38976, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Underbog Colossus - In Combat - Cast 'Spore Quake' (No Repeat)"),
(21251, 0, 2, 0, 0, 0, 100, 0, 11400, 11400, 14400, 24900, 11, 39032, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Underbog Colossus - In Combat - Cast 'Initial Infection' (No Repeat)"),
(21251, 0, 3, 0, 0, 0, 100, 0, 2800, 2800, 2400, 6800, 11, 39015, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Underbog Colossus - In Combat - Cast 'Atrophic Blow' (No Repeat)"),
(21251, 0, 4, 0, 0, 0, 60, 0, 10900, 10900, 16100, 16900, 11, 39031, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Underbog Colossus - In Combat - Cast 'Enrage' (No Repeat)"),
(21251, 0, 5, 0, 0, 0, 100, 0, 14500, 14500, 20000, 30000, 11, 39044, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Underbog Colossus - In Combat - Cast 'Serpentshrine Parasite' (No Repeat)"),
(21251, 0, 6, 0, 0, 0, 70, 0, 16800, 16800, 27700, 29700, 11, 38971, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Underbog Colossus - In Combat - Cast 'Acid Geyser' (No Repeat)"),
(21251, 0, 7, 0, 6, 0, 100, 1, 0, 0, 0, 0, 11, 38718, 3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Underbog Colossus - On Just Died - Cast 'Toxic Pool' (No Repeat)");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 12;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 541.307983, -561.776978, -7.15176, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 541.588989, -541.742004, -7.53076, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 531.130981, -541.966003, -7.53454, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 509.130005, -561.241028, -7.14633, 0, 0, 0, 0, 100),
(@GUID + 1, 5, 507.463013, -575.036011, -7.14633, 0, 0, 0, 0, 100),
(@GUID + 1, 6, 530.65802, -582.70697, -7.14633, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 461.266998, -562.661987, -7.54643, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 466.987, -578.981995, -7.39521, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 494.136993, -577.708008, -7.14435, 0, 0, 0, 0, 100),
(@GUID + 2, 4, 493.587006, -566.487976, -7.14435, 0, 0, 0, 0, 100),
(@GUID + 2, 5, 493.001007, -578.604004, -7.14435, 0, 0, 0, 0, 100),
(@GUID + 2, 6, 467.270996, -578.161987, -7.41184, 0, 0, 0, 0, 100),
(@GUID + 3, 1, 213.651993, -438.18399, -4.43272, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 211.580994, -513.638977, -11.5389, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 225.037994, -573.497009, -12.2743, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 212.716995, -612.453979, -11.8698, 0, 0, 0, 0, 100),
(@GUID + 3, 5, 247.524994, -671.41803, -7.36389, 0, 0, 0, 0, 100),
(@GUID + 3, 6, 210.098007, -613.619995, -11.8236, 0, 0, 0, 0, 100),
(@GUID + 3, 7, 225.707993, -574.151978, -12.2755, 0, 0, 0, 0, 100),
(@GUID + 3, 8, 212.531006, -513.513, -11.5372, 0, 0, 0, 0, 100),
(@GUID + 4, 1, 540.140015, -473.360992, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 4, 2, 507.584991, -473.325012, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 4, 3, 508.721008, -485.484985, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 4, 4, 483.44101, -501.589996, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 4, 5, 538.132996, -507.549011, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 5, 1, 265.562012, -720.359009, -3.27232, 0, 0, 0, 0, 100),
(@GUID + 5, 2, 297.05899, -729.106995, -10.899, 0, 0, 0, 0, 100),
(@GUID + 5, 3, 328.542999, -720.843018, -13.159, 0, 0, 0, 0, 100),
(@GUID + 5, 4, 324.634003, -690.715027, -13.159, 0, 0, 0, 0, 100),
(@GUID + 5, 5, 361.015015, -690.47998, -13.159, 0, 0, 0, 0, 100),
(@GUID + 5, 6, 381.221008, -719.682983, -13.159, 0, 0, 0, 0, 100),
(@GUID + 5, 7, 442.854004, -723.913025, -7.14484, 0, 0, 0, 0, 100),
(@GUID + 5, 8, 496.664001, -723.096985, -7.14484, 0, 0, 0, 0, 100),
(@GUID + 5, 9, 530.132996, -702.978027, -7.11511, 0, 0, 0, 0, 100),
(@GUID + 5, 10, 529.416016, -674.135986, -7.14318, 0, 0, 0, 0, 100),
(@GUID + 5, 11, 504.173004, -650.494995, -7.13762, 0, 0, 0, 0, 100),
(@GUID + 5, 12, 501.174011, -583.745972, -7.14429, 0, 0, 0, 0, 100),
(@GUID + 5, 13, 498.040009, -470.479004, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 5, 14, 504.855011, -648.875977, -7.1428, 0, 0, 0, 0, 100),
(@GUID + 5, 15, 538.64502, -691.469971, -7.12525, 0, 0, 0, 0, 100),
(@GUID + 5, 16, 517.435974, -719.28302, -7.14421, 0, 0, 0, 0, 100),
(@GUID + 5, 17, 414.316986, -725.820007, -7.14421, 0, 0, 0, 0, 100),
(@GUID + 5, 18, 376.636993, -731.263977, -13.1927, 0, 0, 0, 0, 100),
(@GUID + 5, 19, 368.175995, -753.661011, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 5, 20, 329.641998, -757.963989, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 5, 21, 322.613007, -724.890015, -13.1581, 0, 0, 0, 0, 100),
(@GUID + 5, 22, 277.44101, -729.786011, -6.59003, 0, 0, 0, 0, 100),
(@GUID + 5, 23, 249.850998, -684.380005, -7.06003, 0, 0, 0, 0, 100),
(@GUID + 6, 1, 501.688995, -488.029999, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 6, 2, 487.867004, -530.051025, -12.7894, 0, 0, 0, 0, 100),
(@GUID + 7, 1, 463.157013, -470.950012, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 7, 2, 535.622986, -469.446991, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 7, 3, 464.247009, -473.755005, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 7, 4, 462.333008, -505.682007, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 8, 1, 210.945007, -432.354004, -4.43267, 0, 0, 0, 0, 100),
(@GUID + 8, 2, 159, -435.569, 0.254424, 0, 0, 0, 0, 100),
(@GUID + 8, 3, 225.617004, -426.033997, -4.43269, 0, 0, 0, 0, 100),
(@GUID + 8, 4, 230.643997, -407.127991, 0.566588, 0, 0, 0, 0, 100),
(@GUID + 8, 5, 193.936005, -382.429993, 9.87179, 0, 0, 0, 0, 100),
(@GUID + 8, 6, 189.035004, -357.747986, 12.6069, 0, 0, 0, 0, 100),
(@GUID + 8, 7, 195.179001, -344.583008, 13.6141, 0, 0, 0, 0, 100),
(@GUID + 8, 8, 213.184006, -313.535004, 8.96859, 0, 0, 0, 0, 100),
(@GUID + 8, 9, 220.634995, -268.705994, -2.02758, 0, 0, 0, 0, 100),
(@GUID + 8, 10, 209.561996, -318.580994, 10.4597, 0, 0, 0, 0, 100),
(@GUID + 8, 11, 187.567993, -356.578003, 12.6551, 0, 0, 0, 0, 100),
(@GUID + 8, 12, 198.919006, -387.768005, 8.76732, 0, 0, 0, 0, 100),
(@GUID + 8, 13, 224.798004, -403.71701, 1.24264, 0, 0, 0, 0, 100),
(@GUID + 8, 14, 223.399002, -426.700989, -4.43273, 0, 0, 0, 0, 100),
(@GUID + 8, 15, 170.807007, -435.898987, -0.719681, 0, 0, 0, 0, 100),
(@GUID + 9, 1, 271.670013, -266.511993, 3.38898, 0, 0, 0, 0, 100),
(@GUID + 9, 2, 308.838989, -257.113007, 12.6374, 0, 0, 0, 0, 100),
(@GUID + 9, 3, 339.812012, -273.139008, 19.416599, 0, 0, 0, 0, 100),
(@GUID + 9, 4, 358.800995, -305.796997, 17.8232, 0, 0, 0, 0, 100),
(@GUID + 9, 5, 382.85199, -337.796997, 21.531, 0, 0, 0, 0, 100),
(@GUID + 9, 6, 382.052002, -363.109985, 22.6828, 0, 0, 0, 0, 100),
(@GUID + 9, 7, 355.210999, -387.239014, 23.431101, 0, 0, 0, 0, 100),
(@GUID + 9, 8, 350.365997, -419.657013, 28.6113, 0, 0, 0, 0, 100),
(@GUID + 9, 9, 329.066986, -469.459015, 28.871799, 0, 0, 0, 0, 100),
(@GUID + 9, 10, 331.654999, -495.661011, 27.940901, 0, 0, 0, 0, 100),
(@GUID + 9, 11, 395.312012, -503.584991, 27.298901, 0, 0, 0, 0, 100),
(@GUID + 9, 12, 416.618011, -491.997986, 19.4678, 0, 0, 0, 0, 100),
(@GUID + 9, 13, 432.149994, -475.506989, 16.007401, 0, 0, 0, 0, 100),
(@GUID + 9, 14, 424.042999, -427.55899, 9.27214, 0, 0, 0, 0, 100),
(@GUID + 9, 15, 428.007996, -416.075989, 7.84588, 0, 0, 0, 0, 100),
(@GUID + 9, 16, 444.298004, -404.152008, 3.85516, 0, 0, 0, 0, 100),
(@GUID + 9, 17, 466.481995, -411.625, -3.43982, 0, 0, 0, 0, 100),
(@GUID + 9, 18, 496.269012, -449.181, -13.2409, 0, 0, 0, 0, 100),
(@GUID + 9, 19, 498.769012, -485.998993, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 9, 20, 467.184998, -502.678009, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 9, 21, 538.200012, -506.390991, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 9, 22, 535.981995, -475.85199, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 9, 23, 509.112, -473.498993, -13.1582, 0, 0, 0, 0, 100),
(@GUID + 9, 24, 489.276001, -434.401001, -12.7702, 0, 0, 0, 0, 100),
(@GUID + 9, 25, 449.740997, -402.264008, 2.41689, 0, 0, 0, 0, 100),
(@GUID + 9, 26, 427.444, -419.153015, 8.68593, 0, 0, 0, 0, 100),
(@GUID + 9, 27, 425.325989, -443.89801, 9.0642, 0, 0, 0, 0, 100),
(@GUID + 9, 28, 433.80899, -475.410004, 16.357599, 0, 0, 0, 0, 100),
(@GUID + 9, 29, 401.390991, -502.125, 26.223101, 0, 0, 0, 0, 100),
(@GUID + 9, 30, 334.114014, -501.321014, 28.048401, 0, 0, 0, 0, 100),
(@GUID + 9, 31, 329.670013, -458.347992, 28.871799, 0, 0, 0, 0, 100),
(@GUID + 9, 32, 338.296997, -454.804993, 28.752399, 0, 0, 0, 0, 100),
(@GUID + 9, 33, 346.162994, -405.673004, 27.662399, 0, 0, 0, 0, 100),
(@GUID + 9, 34, 318.807007, -378.841003, 22.5735, 0, 0, 0, 0, 100),
(@GUID + 9, 35, 317.989014, -335.466003, 20.384501, 0, 0, 0, 0, 100),
(@GUID + 9, 36, 347.747009, -313.527008, 18.3223, 0, 0, 0, 0, 100),
(@GUID + 9, 37, 352.108002, -285.520996, 18.840599, 0, 0, 0, 0, 100),
(@GUID + 9, 38, 329.506989, -263.065002, 16.224199, 0, 0, 0, 0, 100),
(@GUID + 9, 39, 300.570007, -257.416992, 10.5493, 0, 0, 0, 0, 100),
(@GUID + 9, 40, 238.587997, -266.066986, -2.00685, 0, 0, 0, 0, 100),
(@GUID + 10, 1, -118.294998, -126.412003, -5.4074, 0, 0, 0, 0, 100),
(@GUID + 10, 2, -126.137001, -135.593994, -5.4074, 0, 0, 0, 0, 100),
(@GUID + 10, 3, -122.697998, -184.427002, 1.06688, 0, 0, 0, 0, 100),
(@GUID + 10, 4, -132.175003, -207.414001, 1.58925, 0, 0, 0, 0, 100),
(@GUID + 10, 5, -185.901993, -223.084, -2.79026, 0, 0, 0, 0, 100),
(@GUID + 10, 6, -209.526993, -248.125, -5.4074, 0, 0, 0, 0, 100),
(@GUID + 10, 7, -168.863998, -214.477005, 0.97579, 0, 0, 0, 0, 100),
(@GUID + 10, 8, -128.024002, -203.535004, 1.58926, 0, 0, 0, 0, 100),
(@GUID + 10, 9, -122.112999, -170.830002, -1.28123, 0, 0, 0, 0, 100),
(@GUID + 10, 10, -128.173996, -137.113007, -5.40741, 0, 0, 0, 0, 100),
(@GUID + 10, 11, -90.507698, -119.449997, 6.34558, 0, 0, 0, 0, 100),
(@GUID + 10, 12, -89.244904, -115.212997, 7.53237, 0, 0, 0, 0, 100),
(@GUID + 11, 1, -210.796997, -248.949005, -5.40737, 0, 0, 0, 0, 100),
(@GUID + 11, 2, -184.132004, -224.634995, -2.79941, 0, 0, 0, 0, 100),
(@GUID + 11, 3, -131.087006, -201.914001, 1.58926, 0, 0, 0, 0, 100),
(@GUID + 11, 4, -134.798004, -212.134003, 1.58926, 0, 0, 0, 0, 100),
(@GUID + 11, 5, -178.882996, -223.623001, -1.64249, 0, 0, 0, 0, 100),
(@GUID + 11, 6, -203.248993, -247.300995, -5.40742, 0, 0, 0, 0, 100),
(@GUID + 11, 7, -227.903, -293.144989, -3.82949, 0, 0, 0, 0, 100),
(@GUID + 11, 8, -219.878006, -297.502991, -3.68185, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 12;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3),
(@GUID + 4, @GUID + 4),
(@GUID + 5, @GUID + 5),
(@GUID + 6, @GUID + 6),
(@GUID + 7, @GUID + 7),
(@GUID + 8, @GUID + 8),
(@GUID + 9, @GUID + 9),
(@GUID + 10, @GUID + 10),
(@GUID + 11, @GUID + 11);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Tainted Water Elemental
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21253, 548, 3607, 3607, 1, 1, 0, 0, -216.828995, -351.851013, -1.62314, 1.4171, 7200, 0, 0, 7540, 0, 2, 0, 0, 0),
(@GUID + 2, 21253, 548, 3607, 3607, 1, 1, 0, 0, -249.266006, -340.785004, -1.62312, 0.927012, 7200, 0, 0, 7540, 0, 2, 0, 0, 0);

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 2;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, -225.145004, -365.183014, -0.81925, 0, 0, 0, 0, 100),
(@GUID + 1, 2, -237.673996, -377.770996, -0.822555, 0, 0, 0, 0, 100),
(@GUID + 1, 3, -245.569, -377.69101, -0.826946, 0, 0, 0, 0, 100),
(@GUID + 1, 4, -252.404007, -367.247986, -0.819947, 0, 0, 0, 0, 100),
(@GUID + 1, 5, -250.468994, -354.144989, -0.819864, 0, 0, 0, 0, 100),
(@GUID + 1, 6, -237.919006, -347.970001, -0.825221, 0, 0, 0, 0, 100),
(@GUID + 1, 7, -217.449005, -353.983002, -1.62315, 0, 0, 0, 0, 100),
(@GUID + 2, 1, -232.253006, -345.040009, -0.873408, 0, 0, 0, 0, 100),
(@GUID + 2, 2, -227.783997, -354.850006, -0.825552, 0, 0, 0, 0, 100),
(@GUID + 2, 3, -227.783997, -354.850006, -0.825552, 0, 0, 0, 0, 100),
(@GUID + 2, 4, -243.070999, -352.162994, -0.823645, 0, 0, 0, 0, 100),
(@GUID + 2, 5, -243.070999, -352.162994, -0.823645, 0, 0, 0, 0, 100),
(@GUID + 2, 6, -248.660004, -341.438995, -1.62314, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 2;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Purified Water Elemental
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21260, 548, 3607, 3607, 1, 1, 0, 0, -146.703003, -383.951996, -1.61637, 2.13968, 7200, 0, 0, 7540, 0, 2, 0, 0, 0),
(@GUID + 2, 21260, 548, 3607, 3607, 1, 1, 0, 0, -156.658997, -396.432007, -1.60243, 2.44678, 7200, 0, 0, 7540, 0, 2, 0, 0, 0);

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 2;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, -165.345993, -352.050995, -2.01555, 0, 0, 0, 0, 100),
(@GUID + 1, 2, -187.132004, -337.859985, -1.65708, 0, 0, 0, 0, 100),
(@GUID + 1, 3, -214.384003, -329.583008, -3.5797, 0, 0, 0, 0, 100),
(@GUID + 1, 4, -258.467987, -313.326996, -1.62311, 0, 0, 0, 0, 100),
(@GUID + 1, 5, -306.026001, -315.69101, -1.62041, 0, 0, 0, 0, 100),
(@GUID + 1, 6, -319.566986, -321.460999, -1.61841, 0, 0, 0, 0, 100),
(@GUID + 1, 7, -286.455994, -310.431, -1.62303, 0, 0, 0, 0, 100),
(@GUID + 1, 8, -257.431, -309.944, -2.14065, 0, 0, 0, 0, 100),
(@GUID + 1, 9, -234.673004, -320.678009, -3.68181, 0, 0, 0, 0, 100),
(@GUID + 1, 10, -201.001007, -331.667999, -2.57541, 0, 0, 0, 0, 100),
(@GUID + 1, 11, -170.395004, -353.295013, -1.62319, 0, 0, 0, 0, 100),
(@GUID + 1, 12, -150.229996, -383.855011, -1.61898, 0, 0, 0, 0, 100),
(@GUID + 2, 1, -176.546997, -370.903992, -1.62269, 0, 0, 0, 0, 100),
(@GUID + 2, 2, -188.341003, -356.618988, -1.62318, 0, 0, 0, 0, 100),
(@GUID + 2, 3, -195.264008, -352.013, -1.62318, 0, 0, 0, 0, 100),
(@GUID + 2, 4, -214.460999, -345.799988, -1.62318, 0, 0, 0, 0, 100),
(@GUID + 2, 5, -229.167999, -340.074005, -2.14507, 0, 0, 0, 0, 100),
(@GUID + 2, 6, -266.946991, -327.414001, -1.62316, 0, 0, 0, 0, 100),
(@GUID + 2, 7, -291.188995, -329.041992, -1.62316, 0, 0, 0, 0, 100),
(@GUID + 2, 8, -279.105011, -325.710999, -1.62289, 0, 0, 0, 0, 100),
(@GUID + 2, 9, -249.589005, -332.847992, -1.62289, 0, 0, 0, 0, 100),
(@GUID + 2, 10, -208.093994, -346.549011, -1.62311, 0, 0, 0, 0, 100),
(@GUID + 2, 11, -177.707001, -367.940002, -1.62311, 0, 0, 0, 0, 100),
(@GUID + 2, 12, -142.748001, -413.332001, 1.07459, 0, 0, 0, 0, 100),
(@GUID + 2, 13, -144.097, -425.160004, 1.07459, 0, 0, 0, 0, 100),
(@GUID + 2, 14, -144.108002, -420.988007, 1.07459, 0, 0, 0, 0, 100),
(@GUID + 2, 15, -146.309006, -408.466003, 0.955022, 0, 0, 0, 0, 100),
(@GUID + 2, 16, -157.513, -396.365997, -1.60605, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 2;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Greyheart Technician
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21263, 548, 3607, 3607, 1, 1, 0, 1, 17.398001, -282.570007, 0.74176, 5.48314, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 2, 21263, 548, 3607, 3607, 1, 1, 0, 1, -87.489899, -473.897003, 0.740551, 5.91196, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 3, 21263, 548, 3607, 3607, 1, 1, 0, 1, -49.066399, -513.448975, 0.741579, 1.74935, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 4, 21263, 548, 3607, 3607, 1, 1, 0, 1, 150.425995, -322.979004, 0.740624, 4.5493, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 5, 21263, 548, 3607, 3607, 1, 1, 0, 1, -34.118999, -460.644989, 0.741022, 3.93276, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 6, 21263, 548, 3607, 3607, 1, 1, 0, 1, -64.957703, -451.841003, 0.740188, 4.79277, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 7, 21263, 548, 3607, 3607, 1, 1, 0, 1, -77.326897, -395.156006, 0.74211, 0.742473, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 8, 21263, 548, 3607, 3607, 1, 1, 0, 1, 150.087006, -541.062988, 0.740644, 1.89858, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 9, 21263, 548, 3607, 3607, 1, 1, 0, 1, 172.595001, -502.338989, 0.740698, 3.32015, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 10, 21263, 548, 3607, 3607, 1, 1, 0, 1, 230.389999, -428.92099, -4.4327, 2.56218, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 11, 21263, 548, 3607, 3607, 1, 1, 0, 1, 119.644997, -376.397003, 0.740561, 0.932543, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 12, 21263, 548, 3607, 3607, 1, 1, 0, 1, 222.789993, -441.063995, -4.4327, 2.37918, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 13, 21263, 548, 3607, 3607, 1, 1, 0, 1, 55.027199, -525.643005, 0.740886, 4.15267, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 14, 21263, 548, 3607, 3607, 1, 1, 0, 1, 9.88017, -557.135986, 0.742559, 0.135355, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 15, 21263, 548, 3607, 3607, 1, 1, 0, 1, -51.02, -339.559998, 0.740151, 4.61841, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 16, 21263, 548, 3607, 3607, 1, 1, 0, 1, 59.730099, -580.275024, 0.74102, 1.96141, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 17, 21263, 548, 3607, 3607, 1, 1, 0, 1, 52.0541, -333.556, 0.741577, 1.93707, 7200, 0, 0, 10053, 0, 0, 0, 0, 0),
(@GUID + 18, 21263, 548, 3607, 3607, 1, 1, 0, 1, 111.276001, -501.506012, 0.740839, 5.8727, 7200, 0, 0, 10053, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21263);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21263, 0, 0, 0, 0, 0, 100, 0, 2100, 2100, 7300, 13300, 11, 38995, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Greyheart Technician - In Combat - Cast 'Hamstring' (No Repeat)");

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21263;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21263, 1, 1901, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Coilfang Hate-Screamer
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21339, 548, 3607, 3607, 1, 1, 0, 1, 452.398987, -727.263, -7.14426, 0.055578, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 2, 21339, 548, 3607, 3607, 1, 1, 0, 1, 452.351013, -718.409973, -7.14426, 6.13063, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 3, 21339, 548, 3607, 3607, 1, 1, 0, 1, 249.354004, -264.946991, -0.801366, 3.273, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 4, 21339, 548, 3607, 3607, 1, 1, 0, 1, 250.266006, -272.502991, -0.19831, 3.32797, 7200, 0, 0, 100520, 48465, 2, 0, 0, 0),
(@GUID + 5, 21339, 548, 3607, 3607, 1, 1, 0, 1, 538.25, -719.588013, -7.1441, 2.16517, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 6, 21339, 548, 3607, 3607, 1, 1, 0, 1, 430.30899, -672.379028, -7.14447, 4.61954, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 7, 21339, 548, 3607, 3607, 1, 1, 0, 1, 545.695007, -681.689026, -7.14424, 2.55002, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 8, 21339, 548, 3607, 3607, 1, 1, 0, 1, -132.447006, -225.106995, 1.58923, 1.21166, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 9, 21339, 548, 3607, 3607, 1, 1, 0, 1, -143.440994, -128.985992, -5.07545, 0.110535, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 10, 21339, 548, 3607, 3607, 1, 1, 0, 1, 368.359009, -669.698975, -13.1582, 4.6266, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 11, 21339, 548, 3607, 3607, 1, 1, 0, 1, 333.927002, -669.786987, -13.1582, 4.43418, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 12, 21339, 548, 3607, 3607, 1, 1, 0, 1, 328.888, -773.171021, -13.1582, 1.16692, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 13, 21339, 548, 3607, 3607, 1, 1, 0, 1, 358.351013, -773.124023, -12.2892, 1.08838, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 14, 21339, 548, 3607, 3607, 1, 1, 0, 1, 226.216995, -512.607971, -11.5372, 4.08713, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 15, 21339, 548, 3607, 3607, 1, 1, 0, 1, -142.059006, -123.700996, -5.40738, 6.0992, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 16, 21339, 548, 3607, 3607, 1, 1, 0, 1, 491.878998, -716.06897, -7.14424, 4.85909, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 17, 21339, 548, 3607, 3607, 1, 1, 0, 1, 220.903, -252.723999, -2.02758, 4.90235, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 18, 21339, 548, 3607, 3607, 1, 1, 0, 1, 399.476013, -671.047974, -7.23582, 4.82295, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 19, 21339, 548, 3607, 3607, 1, 1, 0, 1, -46.566299, -56.080002, -69.3078, 0.093245, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 20, 21339, 548, 3607, 3607, 1, 1, 0, 1, -43.605801, -75.201401, -68.545898, 0.165687, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 21, 21339, 548, 3607, 3607, 1, 1, 0, 1, -220.628006, -240.130005, -5.40741, 5.71646, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 22, 21339, 548, 3607, 3607, 1, 1, 0, 1, 509.128998, -736.18103, -7.1441, 1.28552, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 23, 21339, 548, 3607, 3607, 1, 1, 0, 1, 220.235001, -506.329987, -11.5372, 3.32137, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 24, 21339, 548, 3607, 3607, 1, 1, 0, 1, 401.817993, -771.828003, -7.21648, 0.837849, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 25, 21339, 548, 3607, 3607, 1, 1, 0, 1, -129.449005, -225.514008, 1.58925, 1.34807, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 26, 21339, 548, 3607, 3607, 1, 1, 0, 1, 440.527008, -694.833984, -7.14395, 2.88302, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 27, 21339, 548, 3607, 3607, 1, 1, 0, 1, -219.175995, -238.306, -5.40735, 5.82431, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 28, 21339, 548, 3607, 3607, 1, 1, 0, 1, 199.690994, -625.077026, -11.8164, 6.13074, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0),
(@GUID + 29, 21339, 548, 3607, 3607, 1, 1, 0, 1, 423.768005, -772.958984, -7.1437, 1.94524, 7200, 0, 0, 100520, 48465, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21339);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21339, 0, 0, 0, 0, 0, 100, 1, 0, 0, 38600, 38600, 11, 38491, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Coilfang Hate-Screamer - In Combat - Cast 'Silence' (No Repeat) (Dungeon)"),
(21339, 0, 1, 0, 0, 0, 100, 0, 6100, 6100, 4800, 12800, 11, 38496, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Coilfang Hate-Screamer - In Combat - Cast 'Sonic Scream' (No Repeat) (Dungeon)");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 29;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 491.362, -729.531006, -7.14427, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 523.018005, -727.916992, -7.14427, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 537.635986, -700.528992, -7.13022, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 535.289978, -670.994995, -7.14426, 0, 0, 0, 0, 100),
(@GUID + 1, 5, 512.116028, -647.030029, -7.14426, 0, 0, 0, 0, 100),
(@GUID + 1, 6, 507.894012, -605.34198, -7.14426, 0, 0, 0, 0, 100),
(@GUID + 1, 7, 510.497986, -638.049011, -7.14426, 0, 0, 0, 0, 100),
(@GUID + 1, 8, 519.620972, -651.56897, -7.14426, 0, 0, 0, 0, 100),
(@GUID + 1, 9, 534.947998, -663.036987, -7.14426, 0, 0, 0, 0, 100),
(@GUID + 1, 10, 542.721008, -698.176025, -7.14179, 0, 0, 0, 0, 100),
(@GUID + 1, 11, 527.893005, -719.010986, -7.1436, 0, 0, 0, 0, 100),
(@GUID + 1, 12, 504.653992, -731.669006, -7.1436, 0, 0, 0, 0, 100),
(@GUID + 1, 13, 453.893005, -730.767029, -7.1436, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 480.588989, -716.47699, -7.1436, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 499.729004, -717.625, -7.1436, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 513.986023, -711.708984, -7.1436, 0, 0, 0, 0, 100),
(@GUID + 2, 4, 525.239014, -695.065979, -7.09202, 0, 0, 0, 0, 100),
(@GUID + 2, 5, 521.932983, -682.093994, -7.09767, 0, 0, 0, 0, 100),
(@GUID + 2, 6, 510.757996, -671.106995, -7.09044, 0, 0, 0, 0, 100),
(@GUID + 2, 7, 491.789001, -638.190979, -7.10806, 0, 0, 0, 0, 100),
(@GUID + 2, 8, 492.434998, -600.453003, -7.1443, 0, 0, 0, 0, 100),
(@GUID + 2, 9, 494.901001, -648.40802, -7.11803, 0, 0, 0, 0, 100),
(@GUID + 2, 10, 522.270996, -683.651978, -7.0972, 0, 0, 0, 0, 100),
(@GUID + 2, 11, 526.677002, -697.786011, -7.09768, 0, 0, 0, 0, 100),
(@GUID + 2, 12, 517.554016, -708.530029, -7.09627, 0, 0, 0, 0, 100),
(@GUID + 2, 13, 506.769012, -717.867981, -7.14414, 0, 0, 0, 0, 100),
(@GUID + 2, 14, 482.372986, -718.422974, -7.14414, 0, 0, 0, 0, 100),
(@GUID + 2, 15, 453.191986, -716.507996, -7.14414, 0, 0, 0, 0, 100),
(@GUID + 3, 1, 247.389008, -258.747009, -1.16741, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 255.572998, -264.463013, -0.309547, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 249.511002, -265.985992, -0.782152, 0, 0, 0, 0, 100),
(@GUID + 4, 1, 251.819, -275.787994, 0.369896, 0, 0, 0, 0, 100),
(@GUID + 4, 2, 247.996002, -272.334015, -0.454356, 0, 0, 0, 0, 100),
(@GUID + 4, 3, 254.498993, -269.345001, -0.115554, 0, 0, 0, 0, 100),
(@GUID + 4, 4, 248.559998, -267.924011, -0.888104, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 29;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3),
(@GUID + 4, @GUID + 4);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21339;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21339, 1, 28678, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Greyheart Spellbinder
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 21806;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(21806, 1, 13705, 0, 0, 18019);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Serpentshrine Lurker
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 21863, 548, 3607, 3607, 1, 1, 0, 0, 378.195007, -331.22699, 20.3529, 2.12711, 7200, 0, 0, 73353, 0, 2, 0, 0, 0),
(@GUID + 2, 21863, 548, 3607, 3607, 1, 1, 0, 0, 314.687988, -258.80899, 13.6322, 2.91328, 7200, 0, 0, 73353, 0, 2, 0, 0, 0),
(@GUID + 3, 21863, 548, 3607, 3607, 1, 1, 0, 0, 332.411011, -365.209991, 21.902, 3.10493, 7200, 0, 0, 73353, 0, 2, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (21863);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(21863,0,0,0,0,0,100,3,4000,4000,32900,32900,11,38655,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Serpentshrine Lurker - In Combat - Cast 'Poison Bolt Volley' (No Repeat)"),
(21863,0,1,0,0,0,100,2,1000,1000,16800,18800,11,38650,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Serpentshrine Lurker - In Combat - Cast 'Rancid Mushroom' (No Repeat)");

DELETE FROM `waypoint_data` WHERE `id` BETWEEN @GUID + 1 AND @GUID + 3;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 364.177002, -317.167999, 18.3748, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 334.062988, -320.588013, 18.677401, 0, 0, 0, 0, 100),
(@GUID + 1, 3, 322.622009, -348.977997, 21.6507, 0, 0, 0, 0, 100),
(@GUID + 1, 4, 326.463013, -368.179993, 22.0487, 0, 0, 0, 0, 100),
(@GUID + 1, 5, 380.639008, -362.415985, 22.6063, 0, 0, 0, 0, 100),
(@GUID + 1, 6, 382.79599, -325.989014, 19.923201, 0, 0, 0, 0, 100),
(@GUID + 2, 1, 305.279999, -254.873001, 11.9441, 0, 0, 0, 0, 100),
(@GUID + 2, 2, 266.618011, -264.946991, 2.10118, 0, 0, 0, 0, 100),
(@GUID + 2, 3, 305.389008, -256.201996, 12.1508, 0, 0, 0, 0, 100),
(@GUID + 2, 4, 334.821014, -265.181, 17.3269, 0, 0, 0, 0, 100),
(@GUID + 2, 5, 342.359985, -269.774994, 18.966999, 0, 0, 0, 0, 100),
(@GUID + 2, 6, 355.32901, -305.131989, 17.8388, 0, 0, 0, 0, 100),
(@GUID + 2, 7, 347.578003, -312.261993, 18.260799, 0, 0, 0, 0, 100),
(@GUID + 2, 8, 362.195007, -311.346008, 18.0816, 0, 0, 0, 0, 100),
(@GUID + 2, 9, 342.726013, -271.723999, 19.3162, 0, 0, 0, 0, 100),
(@GUID + 2, 10, 314.451996, -258.881012, 13.5965, 0, 0, 0, 0, 100),
(@GUID + 3, 1, 318.951996, -348.733002, 21.7848, 0, 0, 0, 0, 100),
(@GUID + 3, 2, 324.898987, -330.21701, 19.3694, 0, 0, 0, 0, 100),
(@GUID + 3, 3, 344.098999, -317.39801, 18.4855, 0, 0, 0, 0, 100),
(@GUID + 3, 4, 368.48999, -321.713989, 18.7407, 0, 0, 0, 0, 100),
(@GUID + 3, 5, 386.507996, -338.243011, 21.7414, 0, 0, 0, 0, 100),
(@GUID + 3, 6, 388.786987, -366.315002, 23.0501, 0, 0, 0, 0, 100),
(@GUID + 3, 7, 348.347992, -375.937012, 22.367201, 0, 0, 0, 0, 100),
(@GUID + 3, 8, 322.214996, -373.856995, 22.328199, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` BETWEEN @GUID + 1 AND @GUID + 3;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1),
(@GUID + 2, @GUID + 2),
(@GUID + 3, @GUID + 3);

/* Water Elemental Totem (npcID: 22236) will now use its abilities */
UPDATE `creature_template` SET `speed_walk` = 0.00001, `speed_run` = 0.00001, `unit_flags` = 163844, `AIName` = 'SmartAI' WHERE `entry` = 22236;
DELETE FROM `smart_scripts` WHERE `entryorguid`=22236 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(22236, 0, 0, 0, 60, 0, 100, 1, 1, 1, 0, 0, 11, 38622, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Water Elemental Totem - Cast Summon Water Elemental"),
(22236, 0, 1, 0, 60, 0, 100, 1, 30000, 30000, 0, 0, 11, 38622, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Water Elemental Totem - Cast Summon Water Elemental"),
(22236, 0, 2, 0, 60, 0, 100, 1, 60000, 60000, 0, 0, 11, 38622, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Water Elemental Totem - Cast Summon Water Elemental"),
(22236, 0, 3, 0, 60, 0, 100, 1, 90000, 90000, 0, 0, 11, 38622, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Water Elemental Totem - Cast Summon Water Elemental"),
(22236, 0, 4, 5, 38, 0, 100, 0, 1, 1, 1000, 1000, 11, 38622, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Water Elemental Totem - Cast Summon Water Elemental"),
(22236, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Water Elemental Totem - Set Data 0 to 0");

/* Serpentshrine Tidecaller (npcID: 22238) will now use its abilities */
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 22238;
DELETE FROM `smart_scripts` WHERE `entryorguid`=22238 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(22238, 0, 0, 0, 1, 0, 100, 0, 1000, 1000, 1000, 1000, 49, 0, 0, 0, 0, 0, 0, 21, 40, 0, 0, 0, 0, 0, 0, "Serpentshrine Tidecaller - Out of Combat - Looking for enemies"),
(22238, 0, 1, 0, 0, 0, 100, 0, 2400, 2400, 17000, 22000, 11, 38623, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Serpentshrine Tidecaller - In Combat - Cast Water Bolt Volley"),
(22238, 0, 2, 0, 0, 0, 100, 0, 7300, 7300, 20000, 30000, 11, 39035, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Serpentshrine Tidecaller - In Combat - Cast Frost Nova"),
(22238, 0, 3, 0, 60, 0, 100, 0, 298000, 298000, 298000, 298000, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Serpentshrine Tidecaller - Update - Despawn after 5 minutes"),
(22238, 0, 4, 0, 6, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, "Serpentshrine Tidecaller - On Death - Set Data 1 to 1");

/* Greater Earthbind Totem (npcID: 22486) will now work correctly */
UPDATE `creature_template` SET `speed_walk` = 0.0001, `speed_run` = 0.0001, `unit_flags` = 163844, `AIName` = 'SmartAI', `mechanic_immune_mask` = 551763967 WHERE `entry` IN (22091,22486);
UPDATE `creature_template` SET `speed_walk` = 0.0001, `speed_run` = 0.0001, `unit_flags` = 163844, `mechanic_immune_mask` = 551763967 WHERE `entry` = 22487;
DELETE FROM `creature_template_aura` WHERE `entry` = 22487;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (22091,22486) AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(22091, 0, 0, 0, 60, 0, 100, 0, 3000, 6000, 9000, 12000, 11, 38296, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spitfire Totem - Cast Scorch"),
(22486, 0, 0, 0, 60, 0, 100, 0, 2000, 6000, 7000, 9000, 11, 3600, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Greater Earthbind Totem -  Cast Earthbind");
INSERT IGNORE INTO `dbc_spell` (`id`, `name`) VALUES (8172, 'Random totem in SSC');
INSERT INTO `creature_template_aura` VALUES
(22487,  8172);

/* Coilfang Strider (npcID: 22056) will now use its abilities */
DELETE FROM `smart_scripts` WHERE `entryorguid`=22056 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(22056, 0, 0, 0, 0, 0, 100, 0, 4000, 7000, 12000, 15000, 11, 38259, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Coilfang Strider - Cast Mind Blast"),
(22056, 0, 1, 0, 60, 0, 100, 1, 1, 1, 0, 0, 11, 38258, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Coilfang Strider - Cast Panic Periodic");

/* Damage Buff */
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21218;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21220;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21221;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21224;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21226;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21227;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21228;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21229;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21230;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21231;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21232;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21246;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21251;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21253;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21260;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21263;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21339;
UPDATE `creature_template` SET `DamageModifier` = 10 WHERE `entry` = 21863;
UPDATE `creature_template` SET `DamageModifier` = 80 WHERE `entry` = 22056;
UPDATE `creature_template` SET `DamageModifier` = 100 WHERE `entry` = 22056;
UPDATE `creature_template` SET `DamageModifier` = 60 WHERE `entry` = 21301;

/* Bossess Health and Damage Buff */
-- Hydross the Unstable
UPDATE `creature_template` SET `DamageModifier` = 45.5 WHERE `entry` = 21216;
-- The Lurker Below
UPDATE `creature_template` SET `DamageModifier` = 45.5 WHERE `entry` = 21217;
-- Leotheras the Blind
UPDATE `creature_template` SET `DamageModifier` = 45.5 WHERE `entry` = 21215;
-- Fathom-Lord Karathress
UPDATE `creature_template` SET `DamageModifier` = 45.5 WHERE `entry` = 21214;
-- Morogrim Tidewalker
UPDATE `creature_template` SET `DamageModifier` = 45.5 WHERE `entry` = 21213;
-- Lady Vashj
UPDATE `creature_template` SET `DamageModifier` = 45.5, `HealthModifier` = 1260 WHERE `entry` = 21212;

