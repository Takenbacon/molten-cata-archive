/*---------------------------------------------------------------------------------------------------------------*/
/*                                              THE EYE OF ETERNITY                                              */
/*---------------------------------------------------------------------------------------------------------------*/
DELETE FROM `gameobject_template` WHERE `entry` IN
(
    193070,193908,193958,193960,194158,193905,193967
);
INSERT INTO `gameobject_template` (`entry`,`type`,`displayId`,`name`,`IconName`,`castBarCaption`,`unk1`,`faction`,`flags`,`size`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`data0`,`data1`,`data2`,`data3`,`data4`,`data5`,`data6`,`data7`,`data8`,`data9`,`data10`,`data11`,`data12`,`data13`,`data14`,`data15`,`data16`,`data17`,`data18`,`data19`,`data20`,`data21`,`data22`,`data23`,`AIName`,`ScriptName`,`VerifiedBuild`) VALUES
(193070,33,8387,"Nexus Raid Platform","","","",35,52,1,0,0,0,0,0,0,100,0,0,0,8387,0,0,0,0,0,8386,1,0,0,0,0,0,0,50,0,0,0,0,1,"","",12340),
(193905,3,8513,"Alexstrasza's Gift","","","",0,16,15,0,0,0,0,0,0,1818,26094,0,1,0,0,0,0,0,0,0,1,0,1,0,1,0,0,0,0,0,0,0,0,"","",12340),
(193967,3,8513,"Alexstrasza's Gift","","","",0,16,15,0,0,0,0,0,0,1818,26097,0,1,0,0,0,0,0,0,0,1,0,1,0,1,0,0,0,0,0,0,0,0,"","",12340),
(193908,10,1327,"Exit Portal","","","",35,0,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,60474,0,0,0,0,0,0,1,0,0,0,0,0,0,"","",12340),
(193958,10,7800,"The Focusing Iris","","","",0,0,5,0,0,0,0,0,0,1817,0,20711,3000,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340),
(193960,10,7800,"The Focusing Iris","","","",0,0,5,0,0,0,0,0,0,1816,0,20711,3000,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"","",12340),
(194158,3,8555,"Heart of Magic","","","",0,20,7,44650,0,0,0,0,0,1818,26859,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,0,0,0,0,0,0,0,"","",12340);

DELETE FROM `gameobject_template_addon` WHERE `entry` IN
(
    193905,193967
);

INSERT INTO `gameobject_template_addon` (`entry`,`mingold`,`maxgold`) VALUES
(193905,1305000,1595000),
(193967,2610000,3190000);

DELETE FROM `gameobject` WHERE `map` = 616;

DELETE FROM `creature_template_mount` WHERE `entry` IN
(
    22517,28859,30090,30118,30334,31253,32448,30084,32187,30161,31752,30234,31748,30245,
    31750,30248,31749,30249,31751,30282,30592,32295,31734
);

DELETE FROM `creature_template_aura` WHERE `entry` IN
(
    22517,28859,30090,30118,30334,31253,32448,30084,32187,30161,31752,30234,31748,30245,
    31750,30248,31749,30249,31751,30282,30592,32295,31734
);

DELETE FROM `creature_template_path` WHERE `entry` IN
(
    22517,28859,30090,30118,30334,31253,32448,30084,32187,30161,31752,30234,31748,30245,
    31750,30248,31749,30249,31751,30282,30592,32295,31734
);

DELETE FROM `creature_template_emote` WHERE `entry` IN
(
    22517,28859,30090,30118,30334,31253,32448,30084,32187,30161,31752,30234,31748,30245,
    31750,30248,31749,30249,31751,30282,30592,32295,31734
);

DELETE FROM `creature_template_bytes` WHERE `entry` IN
(
    22517,28859,30090,30118,30334,31253,32448,30084,32187,30161,31752,30234,31748,30245,
    31750,30248,31749,30249,31751,30282,30592,32295,31734
);

DELETE FROM `creature_text` WHERE `entry` IN
(
    22517,28859,30090,30118,30334,31253,32448,30084,32187,30161,31752,30234,31748,30245,
    31750,30248,31749,30249,31751,30282,30592,32295,31734
);
/*

DELETE FROM `creature_equip_template` WHERE `entry` IN
(
    22517,28859,30090,30118,30334,31253,32448,30084,32187,30161,31752,30234,31748,30245,
    31750,30248,31749,30249,31751,30282,30592,32295,31734
);

DELETE FROM `creature_loot_template` WHERE `entry` IN
(
    22517,28859,30090,30118,30334,31253,32448,30084,32187,30161,31752,30234,31748,30245,
    31750,30248,31749,30249,31751,30282,30592,32295,31734
);
*/

DELETE FROM `creature_template` WHERE `entry` IN
(
    22517,28859,30090,30118,30334,31253,32448,30084,32187,30161,31752,30234,31748,30245,
    31750,30248,31749,30249,31751,30282,30592,32295,31734
);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `modelid1`, `modelid2`, `modelid3`, `modelid4`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `rank`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `trainer_type`, `trainer_spell`, `trainer_class`, `trainer_race`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `resistance1`, `resistance2`, `resistance3`, `resistance4`, `resistance5`, `resistance6`, `spell1`, `spell2`, `spell3`, `spell4`, `spell5`, `spell6`, `spell7`, `spell8`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `InhabitType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `ExperienceModifier`, `RacialLeader`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `movementId`, `RegenHealth`, `mechanic_immune_mask`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(22517,0,0,0,0,0,18783,16925,0,0,"World Trigger (Large AOI\)","","",0,60,60,0,114,0,1,0.99206,1,0,0,2000,2000,1,1,1,33555200,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1.35,1,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000082,"",12340),
(28859,31734,0,0,0,0,26752,0,0,0,"Malygos","","",0,83,83,2,16,0,4,2.85714,1,3,0,2000,2000,1,1,2,320,2048,0,0,0,0,0,0,2,108,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,500,50,1,70,1,0,44650,0,0,0,0,0,227,1,617299839,0x20400001,"boss_malygos",12340),
(30084,32187,0,0,0,0,26753,0,0,0,"Power Spark","","",0,79,79,2,14,0,2.4,0.857143,1,0,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1,1,1,1,1,0,0,0,0,0,0,0,106,1,0,0x08000000,"npc_malygos_power_spark",12340),
(30090,0,0,0,0,0,169,11686,0,0,"Vortex","","",0,80,80,2,14,0,1.2,0.428571,1,0,0,2000,2000,1,1,1,33554432,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,214,0,0,"",0,4,1,1,1,1,7.5,1,0,0,0,0,0,0,0,76,1,0,0x00000080,"npc_malygos_vortex",12340),
(30118,0,0,0,0,0,169,14501,0,0,"Portal (Malygos\)","","",0,80,80,2,114,0,1,1.14286,1,0,0,2000,2000,1,1,1,33555200,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1.35,1,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000080,"",12340),
(30161,31752,0,0,0,0,25835,0,0,0,"Wyrmrest Skytalon","","",0,80,80,2,35,0,8,2.85714,1,0,0,2000,2000,1,1,4,8,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,56091,56092,57090,57143,57108,57092,0,0,0,220,0,0,"",0,4,1,7.93651,1,1,1,1,0,0,0,0,0,0,0,231,1,0,0x00000000,"npc_malygos_wyrmrest_skytalon",12340),
(30234,31748,0,0,0,0,26876,0,0,0,"Hover Disk","","vehichleCursor",0,80,80,2,14,16777216,1,1,1,0,0,2000,2000,1,1,1,33554688,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,224,0,0,"",0,4,1,1,1,1,1,1,0,0,0,0,0,0,0,0,1,617299839,0x00400000,"npc_malygos_hover_disk_melee",12340),
(30245,31750,0,0,0,0,24316,24317,24318,24319,"Nexus Lord","","",0,80,80,2,14,0,1,1.14286,1,1,0,2000,2000,1,1,2,32832,2048,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,30,25,1,7.5,1,0,0,0,0,0,0,0,0,1,617299839,0x00400000,"npc_malygos_nexus_lord",12340),
(30248,31749,0,0,0,0,26876,0,0,0,"Hover Disk","","vehichleCursor",0,80,80,2,14,0,1,1,1,0,0,2000,2000,1,1,1,33554432,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,223,0,0,"",0,4,1,1,1,1,1,1,0,0,0,0,0,0,0,0,1,617299839,0x00400000,"npc_malygos_hover_disk_caster",12340),
(30249,31751,0,0,0,0,24316,24317,24318,24319,"Scion of Eternity","","",0,79,79,2,14,0,1,1.14286,1,1,0,2000,2000,1,1,8,32832,2048,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,20,25,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"npc_malygos_scion_of_eternity",12340),
(30282,0,0,0,0,0,14501,0,0,0,"Arcane Overload","","",0,80,80,2,14,0,1.2,0.428571,1,0,0,2000,2000,1,1,1,33554432,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,1,1,0,0,0,0,0,0,0,76,1,0,0x00000000,"npc_malygos_arcane_overload",12340),
(30334,0,0,0,0,0,169,11686,0,0,"Surge of Power","","",0,80,80,2,14,0,1,1.14286,1,0,0,2000,2000,1,1,1,33554432,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000080,"",12340),
(30592,0,0,0,0,0,169,11686,0,0,"Static Field","","",0,80,80,2,14,0,1,1.14286,1,0,0,2000,2000,1,1,1,33554432,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0x00000080,"",12340),
(31253,0,0,0,0,0,27904,27401,0,0,"Alexstrasza the Life-Binder","","",0,60,60,0,35,0,1,1.14286,1,0,0,2000,2000,1,1,1,33554944,2048,0,0,0,0,0,0,10,32,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000080,"",12340),
(31734,0,0,0,0,0,26752,0,0,0,"Malygos","","",0,83,83,2,16,0,4,2.85714,1,3,0,2000,2000,1,1,2,0,2048,0,0,0,0,0,0,2,108,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1400,50,1,100,1,0,44651,0,0,0,0,0,227,1,617299839,0x20400001,"",12340),
(31748,0,0,0,0,0,26876,0,0,0,"Hover Disk (1\)","","vehichleCursor",0,80,80,2,14,16777216,1,1,1,0,0,2000,2000,1,1,1,33554688,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"",12340),
(31749,0,0,0,0,0,26876,0,0,0,"Hover Disk (1\)","","vehichleCursor",0,80,80,2,14,0,1,1,1,0,0,2000,2000,1,1,1,33554432,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"",12340),
(31750,0,0,0,0,0,24316,24317,24318,24319,"Nexus Lord (1\)","","",0,80,80,2,14,0,1,1.14286,1,1,0,2000,2000,1,1,2,32832,2048,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,45,25,1,13,1,0,0,0,0,0,0,0,0,1,617299839,0x00000000,"",12340),
(31751,0,0,0,0,0,24316,24317,24318,24319,"Scion of Eternity (1\)","","",0,80,80,2,14,0,1,1.14286,1,1,0,2000,2000,1,1,8,32832,2048,0,0,0,0,0,0,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,30,25,1,13,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"",12340),
(31752,0,0,0,0,0,25835,0,0,0,"Wyrmrest Skytalon (1\)","","",0,80,80,2,35,0,8,2.85714,1,0,0,2000,2000,1,1,4,8,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,56091,56092,57090,57143,57108,57092,0,0,0,220,0,0,"",0,4,1,7.93651,1,1,1,1,0,0,0,0,0,0,0,231,1,0,0x00000000,"",12340),
(32187,0,0,0,0,0,26753,0,0,0,"Power Spark (1\)","","",0,80,80,2,14,0,2.4,0.857143,1,1,0,2000,2000,1,1,1,0,2048,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,3,1,1,13,1,0,0,0,0,0,0,0,106,1,0,0x08000000,"",12340),
(32295,0,0,0,0,0,27569,0,0,0,"Alexstrasza the Life-Binder","Queen of the Dragons","",0,83,83,2,35,0,1,2.85714,1,3,0,2000,2000,1,1,2,768,2048,0,0,0,0,0,0,2,36,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,10000,1000,1,35,1,0,0,0,0,0,0,0,220,1,0,0x00000000,"npc_malygos_alexstrasza",12340),
(32448,0,0,0,0,0,27904,27401,0,0,"Alexstrasza's Gift","","",0,60,60,0,35,0,1,1.14286,1,0,0,2000,2000,1,1,1,33554944,2048,0,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1,1,1,7.5,1,0,0,0,0,0,0,0,0,1,0,0x00000080,"",12340);

DELETE FROM `creature` WHERE `map` = 616;
DELETE FROM `creature_formations` WHERE `leaderGUID` NOT IN(SELECT `guid` FROM `creature`);
DELETE FROM `waypoint_data` WHERE `id` NOT IN
(SELECT `path` FROM `creature_path` UNION SELECT `path` FROM `creature_template_path`);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` < 0 AND
-entryorguid NOT IN(SELECT guid FROM creature);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Malygos
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 28859, 616, 4500, 4500, 3, 1, 26752, 0, 747.609985, 1393.430054, 295.971985, 3.03832, 604800, 0, 0, 6972500, 212900, 0, 0, 320, 8);

DELETE FROM `creature_text` WHERE `entry` IN (28859,30084,32295);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(28859, 0, 0, "Lesser beings, intruding here! A shame that your excess courage does not compensate for your stupidity!", 14, 0, 100, 0, 10000, 14512, 31759, 0, "Malygos - Intro"),
(28859, 0, 1, "None but the blue dragonflight are welcome here. Perhaps this is the work of Alexstrasza? Well, then, she has sent you to your deaths!", 14, 0, 100, 0, 11000, 14513, 31760, 0, "Malygos - Intro"),
(28859, 0, 2, "What could you hope to accomplish? To storm brazenly into my domain... to employ magic... against ME?", 14, 0, 100, 0, 13000, 14514, 31761, 0, "Malygos - Intro"),
(28859, 0, 3, "I am without limits here. The rules of your cherished reality do not apply. In this realm, I am in control!", 14, 0, 100, 0, 10000, 14515, 31762, 0, "Malygos - Intro"),
(28859, 0, 4, "I give you one chance. Pledge fealty to me, and perhaps I will not slaughter you for your insolence.", 14, 0, 100, 0, 7000, 14516, 31763, 0, "Malygos - Intro"),
(28859, 1, 0, "My patience has reached its limit. I will be rid of you!", 14, 0, 100, 0, 4000, 14517, 31764, 0, "Malygos - Start phase 1"),
(28859, 2, 0, "You will not succeed while I draw breath!", 14, 0, 100, 0, 3000, 14518, 31781, 0, "Malygos - Begin to cast Deep Breath"),
(28859, 3, 0, "Your stupidity has finally caught up with you!", 14, 0, 100, 0, 3250, 14519, 31767, 0, "Malygos - Killed Player (Phase 1)"),
(28859, 3, 1, "More artifacts to confiscate.", 14, 0, 100, 0, 2800, 14520, 31768, 0, "Malygos - Killed Player (Phase 1)"),
(28859, 3, 2, "How very naive.", 14, 0, 100, 0, 4800, 14521, 31769, 0, "Malygos - Killed Player (Phase 1)"),
(28859, 4, 0, "I had hoped to end your lives quickly, but you have proven more... resilient than I anticipated. Nonetheless, your efforts are in vain. It is you reckless, careless mortals who are to blame for this war. I do what I must, and if it means your extinction.... then SO BE IT!!", 14, 0, 100, 0, 22900, 14522, 31772, 0, "Malygos - End Phase One"),
(28859, 5, 0, "Few have experienced the pain I will now inflict upon you!", 14, 0, 100, 0, 5500, 14523, 31765, 0, "Malygos - Start phase 2"),
(28859, 6, 0, "I will teach you ignorant children just how little you know of magic.", 14, 0, 100, 0, 7000, 14524, 31773, 0, "Malygos - Anti-Magic Shell"),
(28859, 7, 0, "Watch helplessly as your hopes are swept away!", 14, 0, 100, 0, 4000, 14525, 31774, 0, "Malygos - Magic Blast"),
(28859, 8, 0, "Your energy will be put to good use.", 14, 0, 100, 0, 2000, 14526, 31775, 0, "Malygos - Killed Player (Phase 2)"),
(28859, 8, 1, "I am the Spell-Weaver! My power is infinite!", 14, 0, 100, 0, 5200, 14527, 31776, 0, "Malygos - Killed Player (Phase 2)"),
(28859, 8, 2, "Your spirit will linger here forever!", 14, 0, 100, 0, 3800, 14528, 31777, 0, "Malygos - Killed Player (Phase 2)"),
(28859, 9, 0, "ENOUGH! If you intend to reclaim Azeroth\'s magic, then you shall have it!", 14, 0, 100, 0, 7000, 14529, 31778, 0, "Malygos - End Phase 2"),
(28859, 10, 0, "Now your benefactors make their appearance, but they are too late! The powers contained here are sufficient to destroy the world ten times over. What do you think they will do to you?", 14, 0, 100, 0, 13000, 14530, 31779, 0, "Intro Phase 3"),
(28859, 11, 0, "Submit!", 14, 0, 100, 0, 1000, 14531, 31780, 0, "Malygos - Start phase 3"),
(28859, 12, 0, "%s takes a deep breath...", 41, 0, 100, 0, 10000, 0, 33657, 0, "Malygos - Surge of Power warning (Phase 2)"),
(28859, 13, 0, "The powers at work here exceed anything you could possibly imagine!", 14, 0, 100, 0, 5000, 14532, 31782, 0, "Malygos - Surge of Power"),
(28859, 14, 0, "I am unstoppable!", 14, 0, 100, 0, 2000, 14533, 31783, 0, "Malygos - Buffed by a spark"),
(28859, 15, 0, "Alexstrasza, another of your brood falls!", 14, 0, 100, 0, 3600, 14534, 31784, 0, "Malygos - Killed Player (Phase 3)"),
(28859, 15, 1, "Little more than gnats!", 14, 0, 100, 0, 2650, 14535, 31785, 0, "Malygos - Killed Player (Phase 3)"),
(28859, 15, 2, "Your red allies will share your fate!", 14, 0, 100, 0, 3000, 14536, 31786, 0, "Malygos - Killed Player (Phase 3)"),
(28859, 16, 0, "Still standing? Not for long.", 14, 0, 100, 0, 3600, 14537, 31787, 0, "Malygos - Spell Casting 1(Phase 3)"),
(28859, 16, 1, "Your cause is lost!", 14, 0, 100, 0, 2000, 14538, 31788, 0, "Malygos - Spell Casting 2 (Phase 3)"),
(28859, 16, 2, "Your fragile mind will be shattered!", 14, 0, 100, 0, 4000, 14539, 31789, 0, "Malygos - Spell Casting 3 (Phase 3)"),
(28859, 17, 0, "Unthinkable! The mortals will destroy... everything! My sister, what have you...", 14, 0, 100, 0, 8500, 14540, 31790, 0, "Malygos - Death"),
(28859, 18, 0, "%s fixes his eyes on you!", 42, 0, 100, 0, 3000, 0, 31321, 0, "Malygos - Surge of Power warning (Phase 3)"),
(28859, 19, 0, "%s goes into a berserker rage!", 41, 0, 100, 0, 10000, 0, 34057, 0, "Malygos - Hit berserk timer (Any phase)"),
(30084, 0, 0, "A Power Spark forms from a nearby rift!", 41, 0, 100, 0, 10000, 0, 32957, 3, "Power spark to portal"),
(32295, 0, 0, "I did what I had to, brother. You gave me no alternative.", 14, 0, 100, 0, 4000, 14406, 32626, 0, "Alexstrasza - Yell text 1"),
(32295, 1, 0, "And so ends the Nexus War.", 14, 0, 100, 0, 4000, 14407, 32627, 0, "Alexstrasza - Yell text 2"),
(32295, 2, 0, "This resolution pains me deeply, but the destruction, the monumental loss of life had to end. Regardless of Malygos' recent transgressions, I will mourn his loss. He was once a guardian, a protector. This day, one of the world's mightiest has fallen.", 14, 0, 100, 0, 24000, 14408, 32628, 0, "Alexstrasza - Yell text 3"),
(32295, 3, 0, "The red dragonflight will take on the burden of mending the devastation wrought on Azeroth. Return home to your people and rest. Tomorrow will bring you new challenges, and you must be ready to face them. Life... goes on.", 14, 0, 100, 0, 22000, 14409, 32629, 0, "Alexstrasza - Yell text 4");

DELETE FROM `creature_template_bytes` WHERE `entry`
IN (28859,31734,30084,32187,30161,31752,30234,30248,30592,31748,31749,30118,32295);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(28859, 0, 50331648),
(31734, 0, 50331648),
(30084, 0, 50331648),
(32187, 0, 50331648),
(30161, 0, 50463744),
(31752, 0, 50331648),
(30161, 1, 1),
(31752, 1, 1),
(30234, 0, 50331648),
(30248, 0, 50331648),
(30592, 0, 50331648),
(31748, 0, 50331648),
(31749, 0, 50331648),
(30118, 0, 50331648),
(32295, 0, 50331648);

DELETE FROM `creature_template_aura` WHERE `entry`
IN (30084,32187,30161,31752,30234,30248,30592,31748,31749,30118);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(30084, 55845),
(32187, 55845),
(30161, 60534),
(31752, 60534),
(30234, 43775),
(30248, 43775),
(30592, 57428),
(31748, 43775),
(31749, 43775),
(30118, 55949);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (30234,30248);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`, `required_seat`) VALUES
(30234, 61421, 0, 0, -1),
(30248, 61421, 0, 0, -1);

DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (30234,30248);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry`
IN (56047,56140,55853,56263,56505,61028);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTarget`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 56047, 0, 0, 35, 1, 35, 1, 0, 0, '', 'Random Portal can implicitly hit only target that is not in 30 yards near Malygos'),
(13, 1, 56047, 0, 0, 31, 3, 30118, 0, 0, 0, '', 'Random Portal can implicitly hit only Portal (Malygos)'),
(13, 3, 56140, 0, 0, 31, 3, 30118, 0, 0, 0, '', 'Random Portal can implicitly hit only Portal (Malygos)'),
(13, 1, 55853, 0, 0, 31, 3, 30090, 0, 0, 0, 'condition_malygos_vortex_vehicle', ''),
(13, 1, 56263, 0, 0, 31, 3, 30090, 0, 0, 0, 'condition_malygos_vortex_vehicle', ''),
(13, 1, 56505, 0, 0, 31, 3, 30334, 0, 0, 0, '', ''),
(13, 1, 61028, 0, 0, 31, 3, 32448, 0, 0, 0, '', '');

DELETE FROM `spell_target_position` WHERE `id` IN (73040);
INSERT INTO `spell_target_position` (`id`,`EffectIndex`,`MapID`,`PositionX`,`PositionY`,`PositionZ`,`Orientation`) VALUES
(73040, 0, 616, 755, 1301, 280, 0);

DELETE FROM `spell_script_names` WHERE `spell_id` IN
(
    55873,56046,56047,56070,56072,56105,56397,56438,57459,58842,
    59084,59099,60936,60939,61023,61028,61210,61693,61694,56430,
    56505,56548,56140,66668
);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(56046, "spell_malygos_portal_beam"),
(56047, "spell_malygos_select_portal"),
(56070, "spell_malygos_summon_red_dragon_buddy"),
(56072, "spell_malygos_ride_red_dragon_buddy_trigger"),
(56105, "spell_malygos_vortex_dummy_trigger"),
(56397, "spell_malygos_arcane_barrage_selector"),
(56438, "spell_malygos_arcane_overload"),
(57459, "spell_malygos_arcane_storm"),
(59099, "spell_malygos_destroy_platform"),
(60936, "spell_malygos_surge_of_power_25"),
(60939, "spell_malygos_surge_of_power_warning_selector_25"),
(61028, "spell_malygos_alexstraszas_gift_beam"),
(61210, "spell_malygos_align_disk_aggro"),
(61693, "spell_malygos_arcane_storm"),
(61694, "spell_malygos_arcane_storm"),
(56430, "spell_malygos_arcane_bomb_dummy_trigger"),
(56505, "spell_malygos_surge_of_power_periodic"),
(56548, "spell_malygos_surge_of_power"),
(56140, "spell_malygos_summon_power_spark"),
(66668, "spell_malygos_vehicle_gear_scaling");

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 30234;
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(30234, 0, 1, 766.2931, 1312.904, 277.0551),
(30234, 0, 2, 754.3397, 1319.759, 274.0536),
(30234, 0, 3, 742.1018, 1312.714, 270.1367),
(30234, 0, 4, 735.6851, 1301.422, 266.7208),
(30234, 1, 1, 742.6257, 1313.471, 275.9713),
(30234, 1, 2, 736.8845, 1301.921, 274.0264),
(30234, 1, 3, 742.6632, 1289.951, 269.8603),
(30234, 1, 4, 754.3682, 1283.942, 266.6098),
(30234, 2, 1, 742.2078, 1290.518, 276.2484),
(30234, 2, 2, 754.5398, 1284.311, 273.5815),
(30234, 2, 3, 766.5588, 1290.345, 269.6655),
(30234, 2, 4, 773.4768, 1301.474, 266.5821),
(30234, 3, 1, 766.1189, 1290.197, 276.9436),
(30234, 3, 2, 771.9507, 1301.602, 273.9712),
(30234, 3, 3, 766.1253, 1313.451, 270.4991),
(30234, 3, 4, 754.5378, 1319.399, 266.6653);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Vortex
DELETE FROM `creature_template_aura` WHERE `entry` = 30090;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(30090, 55883);

DELETE FROM `creature_template_bytes` WHERE `entry` = 30090;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(30090, 0, 50331648),
(30090, 1, 1);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  World Trigger (Large AOI)
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 22517, 616, 4500, 4500, 3, 1, 16925, 0, 754.39502, 1301.27002, 266.253998, 1.0821, 3600, 0, 0, 4120, 0, 0, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Surge of Power
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 30334, 616, 4500, 4500, 3, 1, 11686, 0, 754.294006, 1301.189941, 266.253998, 4.24115, 3600, 0, 0, 12600, 0, 0, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Alexstrasza the Life-Binder
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 31253, 616, 4500, 4500, 3, 1, 27401, 0, 754.362, 1301.609985, 266.17099, 4.24115, 3600, 0, 0, 3052, 0, 0, 0, 0, 0);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Alexstrasza's Gift
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 32448, 616, 4500, 4500, 3, 1, 27401, 0, 754.544006, 1301.709961, 220.082993, 3.9968, 3600, 0, 0, 3052, 0, 0, 0, 0, 0);

DELETE FROM `creature_bytes` WHERE `guid` = @GUID + 1;
INSERT INTO `creature_bytes` (`guid`, `index`, `bytes`) VALUES
(@GUID + 1, 0, 50331648),
(@GUID + 1, 1, 1);

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (26094,26097);
INSERT INTO `gameobject_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(26094,     1, 34174, 100, 0, 1, 0, 2, 2, 'Malygos Loot Normal'),
(26094, 40752,     0, 100, 0, 1, 0, 2, 2, 'Malygos Loot Normal'),
(26094, 44650,     0, 100, 1, 1, 0, 1, 1, 'Malygos Loot Normal'),
(26094, 43953,     0,   1, 0, 1, 0, 1, 1, 'Malygos Loot Normal'),
(26097,     1, 34175, 100, 0, 1, 0, 5, 5, 'Malygos Loot Heroic'),
(26097, 40753,     0, 100, 0, 1, 0, 2, 2, 'Malygos Loot Heroic'),
(26097, 44651,     0, 100, 1, 1, 0, 1, 1, 'Malygos Loot Heroic'),
(26097, 43952,     0,   1, 0, 1, 0, 1, 1, 'Malygos Loot Heroic');

DELETE FROM `reference_loot_template` WHERE `Entry` IN (34174,34175);
INSERT INTO `reference_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(34174, 40474, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Normal'),
(34174, 40475, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Normal'),
(34174, 40486, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Normal'),
(34174, 40488, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Normal'),
(34174, 40489, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Normal'),
(34174, 40491, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Normal'),
(34174, 40497, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Normal'),
(34174, 40511, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Normal'),
(34174, 40519, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Normal'),
(34174, 40526, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Normal'),
(34175, 40194, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40531, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40532, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40539, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40541, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40543, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40549, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40555, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40558, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40560, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40561, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40562, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40564, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40566, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40588, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40589, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40590, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40591, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40592, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic'),
(34175, 40594, 0, 0, 0, 1, 1, 1, 1, 'Malygos Loot Heroic');

