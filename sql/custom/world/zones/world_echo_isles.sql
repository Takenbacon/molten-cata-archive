/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Young and Vicious
UPDATE `creature_template` SET `AIName`= '' WHERE `entry` = 37969;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 37969 AND `source_type` = 0;

DELETE FROM `areatrigger_scripts` WHERE entry = 5675;
INSERT INTO `areatrigger_scripts` VALUES
(5675, "at_echo_isles_raptor_end");

UPDATE `creature_template` SET `speed_run` = 2, `MovementType` = 2 WHERE `entry` = 37989;
DELETE FROM `creature` WHERE `id` = 37989;
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 37989, 1, 14, 4863, 1, 1, 0, 0, -1632.25, -5281.22, 3.226, 4.634, 40, 0, 0, 6986, 0, 2, 0, 0, 0);

DELETE FROM `waypoint_data` WHERE `id` = 3798900;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_type`, `action`, `action_chance`, `wpguid`) VALUES
(3798900, 1, -1630.314, -5316.499, 3.923, 0, 0, 1, 0, 0, 0),
(3798900, 2, -1618.826, -5323.968, 5.184, 0, 0, 1, 0, 0, 0),
(3798900, 3, -1590.029, -5328.795, 6.827, 0, 0, 1, 0, 0, 0),
(3798900, 4, -1582.501, -5332.180, 7.045, 0, 0, 1, 0, 0, 0),
(3798900, 5, -1570.140, -5349.433, 6.081, 0, 0, 1, 0, 0, 0),
(3798900, 6, -1528.856, -5371.176, 3.700, 0, 0, 1, 0, 0, 0),
(3798900, 7, -1512.326, -5354.631, 5.448, 0, 0, 1, 0, 0, 0),
(3798900, 8, -1508.539, -5335.819, 5.038, 0, 0, 1, 0, 0, 0),
(3798900, 9, -1523.926, -5308.601, 6.845, 0, 0, 1, 0, 0, 0),
(3798900, 10, -1537.019, -5296.979, 7.580, 0, 0, 1, 0, 0, 0),
(3798900, 11, -1547.054, -5266.953, 7.162, 0, 0, 1, 0, 0, 0),
(3798900, 12, -1556.055, -5264.469, 7.210, 0, 0, 1, 0, 0, 0),
(3798900, 13, -1622.484, -5262.486, 5.018, 0, 0, 1, 0, 0, 0),
(3798900, 14, -1632.250, -5281.220, 3.226, 0, 0, 1, 0, 0, 0);

DELETE FROM `creature_template_path` WHERE `entry` = 23616;
DELETE FROM `creature_path` WHERE `guid` = @GUID + 1;
INSERT INTO `creature_path` VALUES
(@GUID + 1, 3798900);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (70925, 70927);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 70925, 0, 31, 3, 38002, 0, 0, '', "Ride Named Raptor"),
(13, 2, 70927, 0, 31, 3, 37989, 0, 0, '', "Raptor Rope");

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_raptor_rope_bunny" WHERE `entry` = 37995;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '', `faction` = 35 WHERE `entry` = 38002;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (37995, 38002) AND `source_type` = 0;

DELETE FROM `spell_script_names` WHERE `spell_id` = 73945;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(70925 , "spell_ride_named_raptor");

/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: An Ancient Enemy
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 38225, `RequiredNpcOrGo2` = 38306, `RequiredNpcOrGoCount1` = 1, `RequiredNpcOrGoCount2` = 1 WHERE `Id` = 24814;

DELETE FROM `creature_queststarter` WHERE `quest` = 24814;
INSERT INTO `creature_queststarter` VALUES
(38442, 24814);

UPDATE `creature_template` SET `unit_flags` = 512, `ScriptName` = "npc_voljin_ancient_enemy", `DamageModifier` = 250 WHERE `entry` = 38225;
UPDATE `creature_template` SET `npcflag` = 0, `unit_flags` = 512, `ScriptName` = "npc_vanira_ancient_enemy", `DamageModifier` = 250 WHERE `entry` = 38437;
UPDATE `creature_template` SET `ScriptName` = "npc_zarjira" WHERE `entry` = 38306;
UPDATE `creature_template` SET `ScriptName` = "npc_fire_of_the_seas" WHERE `entry` = 38542;
UPDATE `creature_template` SET `unit_flags` = 512, `ScriptName` = "npc_zuni_ancient_enemy", `DamageModifier` = 250 WHERE `entry` = 38423;

DELETE FROM `creature` WHERE `id` IN (38225, 38437, 38423, 38302, 38306);
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 38225, 1, 14, 4867, 1, 1, 0, 0, -740.775, -5618.000, 24.839, 1.146209, 10, 0, 0, 6986, 0, 2, 0, 0, 0);

DELETE FROM `creature_template_aura` WHERE `entry` = 38306;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(38306, 22650);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (72044, 73294, 73014, 73297, 73004);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 1, 72044, 0, 31, 3, 38306, 0, 0, '', "Deluge of Shadow"),
(13, 1, 73294, 0, 31, 3, 38306, 0, 0, '', "Fire of the Seas Energy Beam"),
(13, 1, 73014, 0, 31, 3, 38423, 0, 0, '', "Frost Surge"),
(13, 1, 73297, 1, 31, 3, 38437, 0, 0, '', "Freezing Burst"),
(13, 1, 73297, 2, 31, 3, 38423, 0, 0, '', "Freezing Burst"),
(13, 3, 73004, 1, 31, 3, 38437, 0, 0, '', "Freezing Touch"),
(13, 3, 73004, 2, 31, 3, 38423, 0, 0, '', "Freezing Touch");

DELETE FROM `creature_text` WHERE `entry` IN (38225, 38306, 38423, 38437);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(38225, 0, 0, "Ya were foolish to come 'ere, Sea Witch. Ya escaped our vengeance once, but the Darkspear Tribe will not abide ya trespassin' again.", 14, 0, 100, 0, 0, 20119, 0, 0, "Vol'jin"),
(38225, 1, 0, "She's drawing power from the fires! Stamp out the braziers, quickly!", 16, 0, 100, 0, 0, 0, 0, 0, "Vol'jin"),
(38225, 2, 0, "It be done. Our ancient enemy is defeated.", 12, 0, 100, 0, 0, 20121, 0, 0, "Vol'jin"),
(38225, 3, 0, "I been waitin' a long time for a chance to avenge my father. A great weight has been lifted from my shoulders.", 12, 0, 100, 0, 0, 20122, 0, 0, "Vol'jin"),
(38225, 4, 0, "I must be returnin' ta Darkspear Hold. Please meet me there once Vanira is done with her healin' of the boy.", 12, 0, 100, 0, 0, 20123, 0, 0, "Vol'jin"),

(38306, 0, 0, "You are weak Vol'jin, like your father was weak. Today I will finish what I started long ago - the Darkspear shall be wiped from existence!", 14, 0, 100, 0, 0, 21810, 0, 0, "Zar'jira"),
(38306, 1, 0, "You were a fool to touch my fires! When Vol'jin falls, you know who dies next!", 14, 0, 100, 0, 0, 21814, 0, 0, "Zar'jira"),

(38423, 0, 0, "I'll get the fires dis time!", 14, 0, 100, 0, 0, 21388, 0, 0, "Zuni"),

(38437, 0, 0, "Take care of her spirits! We be handlin' Zar'jira", 14, 0, 100, 0, 0, 21388, 0, 0, "Vanira"),
(38437, 1, 0, "ZUNI! NOOOO!", 14, 0, 100, 0, 0, 21945, 0, 0, "Vanira"),
(38437, 2, 0, "I'm afraid there's nothin' I can do for our brother... her power tore away at his soul.", 12, 0, 100, 0, 0, 21946, 0, 0, "Vanira"),
(38437, 3, 0, "I'll send some watchers ta get his body so we can offer a proper farewell... I wish I could do more.", 12, 0, 100, 0, 0, 21947, 0, 0, "Vanira"),
(38437, 4, 0, "Vol'jin rushed off in eagerness, but I can take us back to safety. Just give me the word when ya ready, mon.", 12, 0, 100, 0, 0, 21948, 0, 0, "Vanira");

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 38542;
INSERT INTO `npc_spellclick_spells` VALUES
(38542, 73296, 1, 0, -1);

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 38225;
INSERT INTO `waypoint_spline_data` VALUES
(38225, 1, 1, -740.343, -5613.700, 25.232),
(38225, 1, 2, -759.706, -5630.685, 19.916);

DELETE FROM `spell_target_position` WHERE `ID` = 73949;
INSERT INTO `spell_target_position` VALUES
(73949 , 0, 1, -1281.140, -5560.348, 20.929, 3.985112, 1);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Breaking the Line
DELETE FROM `creature_aura` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` IN (38966, 38440, 38931));
DELETE FROM `creature_emote` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` IN (38966, 38440, 38931));
DELETE FROM `creature_template_emote` WHERE `entry` = 38440;
DELETE FROM `creature` WHERE `id` IN (38966, 38440, 38931);

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 38966, 1, 14, 4866, 1, 1, 0, 0, -1318.085, -5603.771, 23.80273, 3.979351, 60, 0, 0, 6986, 0, 2, 0, 0, 0),
(@GUID + 2, 38440, 1, 14, 4866, 1, 1, 0, 0, -1313.459, -5609.680, 23.802, 1.379, 60, 0, 0, 6986, 0, 2, 0, 0, 0),
(@GUID + 3, 38440, 1, 14, 4867, 1, 1, 0, 0, -776.398, -5636.850, 14.965, 2.478, 60, 0, 0, 6986, 0, 2, 0, 0, 0),
(@GUID + 4, 38440, 1, 14, 4866, 1, 1, 0, 0, -1328.275, -5553.855, 21.516, 4.309162, 60, 0, 0, 6986, 0, 2, 0, 0, 0),
(@GUID + 5, 38931, 1, 14, 4866, 1, 1, 0, 0, -1326.669, -5557.611, 21.473, 2.87826, 60, 0, 0, 6986, 0, 2, 0, 0, 0);

INSERT INTO `creature_emote` VALUES
(@GUID + 3, 375);

INSERT INTO `creature_aura` VALUES
(@GUID + 1, 73169),
(@GUID + 2, 49415),
(@GUID + 4, 60921),
(@GUID + 5, 60921);

DELETE FROM `spell_area` WHERE `area` = 4866;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(49417, 4866, 0, 24626, 0, 0, 2, 1, 0, 64),
(60922, 4866, 24626, 0, 0, 0, 2, 1, 64, 0);

UPDATE `creature_template` SET `ScriptName` = "npc_jornun" WHERE `entry` = 38989;

DELETE FROM `creature_text` WHERE `entry` IN (38989, 38931);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(38989, 0, 0, "Just let me know when ya ready, mon.", 12, 0, 100, 1, 0, 0, 39243, 0, "Jornun"),
(38931, 0, 0, "Not so fast! Save some for me, mon!", 12, 0, 100, 5, 0, 21374, 39064, 0, "Zuni");

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 38991;
INSERT INTO `waypoint_spline_data` VALUES
(38991, 1, 1, -1320.562, -5559.576, 21.158),
(38991, 1, 2, -1289.422, -5559.888, 21.171),
(38991, 1, 3, -1282.267, -5565.876, 20.921),
(38991, 1, 4, -1270.149, -5582.467, 20.973),
(38991, 1, 5, -1263.883, -5586.266, 20.615),
(38991, 1, 6, -1247.930, -5587.296, 20.737),
(38991, 2, 1, -1181.752, -5617.766, 14.546),
(38991, 2, 2, -1126.119, -5619.046, 14.433),
(38991, 2, 3, -1087.941, -5618.881, 14.519),
(38991, 2, 4, -1078.390, -5623.983, 14.539),
(38991, 2, 5, -1058.675, -5639.889, 15.401),
(38991, 2, 6, -1048.033, -5642.598, 14.479),
(38991, 2, 7, -1036.956, -5642.182, 14.254),
(38991, 2, 8, -1029.818, -5633.709, 14.319),
(38991, 2, 9, -1008.050, -5592.059, 14.533),
(38991, 2, 10, -996.626, -5583.376, 14.697),
(38991, 2, 11, -966.493, -5571.858, 14.150),
(38991, 3, 1, -923.653, -5538.251, -1.396),
(38991, 3, 2, -826.093, -5544.566, 0.022),
(38991, 3, 3, -816.055, -5550.925, 1.139),
(38991, 3, 4, -813.931, -5552.547, 3.278),
(38991, 3, 5, -807.141, -5554.656, 4.752),
(38991, 4, 1, -813.931, -5552.547, 3.278),
(38991, 4, 2, -816.055, -5550.925, 1.139),
(38991, 4, 3, -826.093, -5544.566, 0.022);

UPDATE `creature_template` SET `vehicleId` = 664, `ScriptName` = "npc_bloodtalon_thrasher" WHERE `entry` = 38991;