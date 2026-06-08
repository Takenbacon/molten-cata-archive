/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: The Abyssal Ride
DELETE FROM `gameobject` WHERE `id` = 202766;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@GUID + 1, 202766, 0, 4815, 5030, 1, 1, -4889.92, 3799.13, -149.063, 3.80482, 0, 0, 0, 1, 120, 255, 1);

DELETE FROM `creature` WHERE `id` = 41248;
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 41248, 0, 4815, 5030, 1, 1, 0, 0, -4896.041, 3781.476, -147.7739, 0.82351, 120, 0, 0, 6986, 0, 2, 0, 0, 0);

DELETE FROM `spell_target_position` WHERE `ID` = 74609;
INSERT INTO `spell_target_position` VALUES
(74609, 0, 0, -4843.3, 3858.31, -166.8707, 3.662021, 1);

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 39996;
INSERT INTO `waypoint_spline_data` VALUES
(39996, 1, 1, -4868.41, 3839.2, -156.492),
(39996, 1, 2, -4885.43, 3827.78, -147.827),
(39996, 2, 1, -4910.79, 3813.66, -145.731),
(39996, 2, 2, -4957.04, 3791.92, -162.729),
(39996, 2, 3, -5021.14, 3767.01, -209.613),
(39996, 2, 4, -5095.95, 3729.51, -237.638),
(39996, 2, 5, -5189.5, 3665.64, -246.904),
(39996, 2, 6, -5265.73, 3627.17, -248.731),
(39996, 2, 7, -5337.72, 3607.53, -248.731),
(39996, 2, 8, -5412.73, 3604.8, -237.595),
(39996, 2, 9, -5475.72, 3608.45, -231.477),
(39996, 2, 10, -5544.22, 3614.71, -231.477),
(39996, 2, 11, -5603.17, 3619.84, -232.698),
(39996, 2, 12, -5638.92, 3613.88, -242.54),
(39996, 2, 13, -5666.98, 3605.17, -278.47),
(39996, 2, 14, -5690.24, 3600.68, -328.269),
(39996, 2, 15, -5730.52, 3581.36, -417.586);

UPDATE `gameobject_template` SET`castBarCaption` = "Using", `type` = 10, `flags` = 0, `data0` = 43, `data1` = 25371, `data2` = 0, `data3` = 3000, `data4` = 0, `data5` = 0, `data6` = 12, `data9` = 0, `data10` = 74704, `data13` = 1, `data14` = 19700, `ScriptName` = '' WHERE `entry` = 202766;

DELETE FROM `creature_text` WHERE `entry` = 39996;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`, `BroadcastTextId`, `TextRange`) VALUES
(39996, 0, 0, "The Abyssal Seahorse seems very displeased.", 16, 0, 100, 0, 0, 0, "Abyssal Seahorse - EMOTE_START", 0, 0),
(39996, 1, 0, "Grab the Seahorse while it's distracted!", 42, 0, 100, 0, 0, 0, "Abyssal Seahorse - EMOTE_DISTRACTED", 0, 0),
(39996, 2, 0, "Hold on tight!$B$B|TInterface\Icons\misc_arrowlup.blp:32|t", 42, 0, 100, 0, 0, 0, "Abyssal Seahorse - EMOTE_HOLD", 0, 0),
(39996, 3, 0, "$B", 42, 0, 100, 0, 0, 0, "Abyssal Seahorse", 0, 0),
(39996, 4, 0, "Lean right!$B$B|TInterface\Icons\misc_arrowright.blp:32|t", 42, 0, 100, 0, 0, 0, "Abyssal Seahorse - EMOTE_RIGHT", 0, 0),
(39996, 5, 0, "Lean left!$B$B|TInterface\Icons\misc_arrowleft.blp:32|t", 42, 0, 100, 0, 0, 0, "Abyssal Seahorse - EMOTE_LEFT", 0, 0),
(39996, 6, 0, "You're losing Grip. Be careful!", 42, 0, 100, 0, 0, 0, "Abyssal Seahorse - EMOTE_GRIP", 0, 0),
(39996, 7, 0, "Well done!", 42, 0, 100, 0, 0, 0, "Abyssal Seahorse - EMOTE_GOOD", 0, 0),
(39996, 7, 1, "Good!", 42, 0, 100, 0, 0, 0, "Abyssal Seahorse - EMOTE_GOOD", 0, 0),
(39996, 7, 2, "Smooth moves!", 42, 0, 100, 0, 0, 0, "Abyssal Seahorse - EMOTE_GOOD", 0, 0),
(39996, 7, 3, "Excellent!", 42, 0, 100, 0, 0, 0, "Abyssal Seahorse - EMOTE_GOOD", 0, 0),
(39996, 7, 4, "Unshakable!", 42, 0, 100, 0, 0, 0, "Abyssal Seahorse - EMOTE_GOOD", 0, 0),
(39996, 7, 5, "Good work!", 42, 0, 100, 0, 0, 0, "Abyssal Seahorse - EMOTE_GOOD", 0, 0);
