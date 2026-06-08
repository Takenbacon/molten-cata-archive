SET FOREIGN_KEY_CHECKS = 0;



/*-------------------------------------------------------------------*/
/*                         Avengers of Hyjal                         */
/*-------------------------------------------------------------------*/
-- Firelands npcs that should give 5 reps on kill until Friendly
DELETE FROM `creature_onkill_reputation` WHERE `creature_id` IN 
(
53127,54153,53619,
53803,53631,53632
);

INSERT INTO `creature_onkill_reputation` (`creature_id`,`RewOnKillRepFaction1`,`RewOnKillRepFaction2`,`MaxStanding1`,`IsTeamAward1`,`RewOnKillRepValue1`,`MaxStanding2`,`IsTeamAward2`,`RewOnKillRepValue2`,`TeamDependent`) VALUES 
(53127,1204,0,4,0,5,0,0,0,0), -- Fire Scorpion Normal
(54153,1204,0,4,0,5,0,0,0,0), -- Fire Scorpion Heroic
(53619,1204,0,4,0,5,0,0,0,0), -- Druid of the Flame Normal
(53803,1204,0,4,0,5,0,0,0,0), -- Druid of the Flame Heroic
(53631,1204,0,4,0,5,0,0,0,0), -- Cinderweb Spiderling Normal
(53632,1204,0,4,0,5,0,0,0,0); -- Cinderweb Spiderling Heroic

-- Firelands npcs that should give 15 reps on kill until Friendly
DELETE FROM `creature_onkill_reputation` WHERE `creature_id` IN 
(
53635,53642,53096,53119,53141,53094,53116,
53636,53643,54151,54963,54160,54150,54562
);

INSERT INTO `creature_onkill_reputation` (`creature_id`,`RewOnKillRepFaction1`,`RewOnKillRepFaction2`,`MaxStanding1`,`IsTeamAward1`,`RewOnKillRepValue1`,`MaxStanding2`,`IsTeamAward2`,`RewOnKillRepValue2`,`TeamDependent`) VALUES 
(53635,1204,0,4,0,15,0,0,0,0), -- Cinderweb Drone Normal
(53636,1204,0,4,0,15,0,0,0,0), -- Cinderweb Drone Heroic
(53642,1204,0,4,0,15,0,0,0,0), -- Cinderweb Spinner Normal
(53643,1204,0,4,0,15,0,0,0,0), -- Cinderweb Spinner Heroic
(53096,1204,0,4,0,15,0,0,0,0), -- Fire Turtle Hatchling Normal
(54151,1204,0,4,0,15,0,0,0,0), -- Fire Turtle Hatchling Heroic
(53119,1204,0,4,0,15,0,0,0,0), -- Flamewaker Forward Guard Normal
(54963,1204,0,4,0,15,0,0,0,0), -- Flamewaker Forward Guard Heroic
(53141,1204,0,4,0,15,0,0,0,0), -- Molten Surger Normal
(54160,1204,0,4,0,15,0,0,0,0), -- Molten Surger Heroic
(53094,1204,0,4,0,15,0,0,0,0), -- Patriarch Fire Turtle Normal
(54150,1204,0,4,0,15,0,0,0,0), -- Patriarch Fire Turtle Heroic
(53116,1204,0,4,0,15,0,0,0,0), -- Unbound Blazing Elemental Normal
(54562,1204,0,4,0,15,0,0,0,0); -- Unbound Blazing Elemental Heroic

-- Firelands npcs that should give 15 reps on kill until Honored
DELETE FROM `creature_onkill_reputation` WHERE `creature_id` IN 
(
53545,53906
);

INSERT INTO `creature_onkill_reputation` (`creature_id`,`RewOnKillRepFaction1`,`RewOnKillRepFaction2`,`MaxStanding1`,`IsTeamAward1`,`RewOnKillRepValue1`,`MaxStanding2`,`IsTeamAward2`,`RewOnKillRepValue2`,`TeamDependent`) VALUES 
(53545,1204,0,5,0,15,0,0,0,0), -- Molten Spewer Normal
(53906,1204,0,5,0,15,0,0,0,0); -- Molten Spewer Heroic

-- Firelands npcs that should give 50 reps on kill until Honored
DELETE FROM `creature_onkill_reputation` WHERE `creature_id` IN 
(
54161,53187,
54162,54525
);

INSERT INTO `creature_onkill_reputation` (`creature_id`,`RewOnKillRepFaction1`,`RewOnKillRepFaction2`,`MaxStanding1`,`IsTeamAward1`,`RewOnKillRepValue1`,`MaxStanding2`,`IsTeamAward2`,`RewOnKillRepValue2`,`TeamDependent`) VALUES 
(54161,1204,0,5,0,50,0,0,0,0), -- Flame Archon Normal
(54162,1204,0,5,0,50,0,0,0,0), -- Flame Archon Heroic
(53187,1204,0,5,0,50,0,0,0,0), -- Flamewaker Animator Normal
(54525,1204,0,5,0,50,0,0,0,0); -- Flamewaker AnimatorHeroic

-- Firelands boss rep [Ragnaros]
DELETE FROM `creature_onkill_reputation` WHERE `creature_id` IN 
(
52409,53797,53798,53799
);

INSERT INTO `creature_onkill_reputation` (`creature_id`,`RewOnKillRepFaction1`,`RewOnKillRepFaction2`,`MaxStanding1`,`IsTeamAward1`,`RewOnKillRepValue1`,`MaxStanding2`,`IsTeamAward2`,`RewOnKillRepValue2`,`TeamDependent`) VALUES 
(52409,1204,0,7,0,400,0,0,0,0), -- Ragnaros Normal 10 men
(53797,1204,0,7,0,400,0,0,0,0), -- Ragnaros Normal 25 men
(53798,1204,0,7,0,800,0,0,0,0), -- Ragnaros Heroic 10 men
(53799,1204,0,7,0,800,0,0,0,0); -- Ragnaros Heroic 25 men



/*-------------------------------------------------------------------*/
/*                             Tol Barad                             */
/*-------------------------------------------------------------------*/
-- Foreman Wellson [npcID 46648] will now spawn correctly, follow his path and use his abilities
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);

UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `faction` = 14, `unit_flags` = 32832, `mechanic_immune_mask` = 8388624, `AIName` = 'SmartAI' WHERE `entry` = 46648;

DELETE FROM `waypoint_data` WHERE `id` IN (SELECT `guid` FROM `creature` WHERE `id` = 46648);
DELETE FROM `creature_path` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 46648);
DELETE FROM `creature_mount` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 46648);
DELETE FROM `creature` WHERE `id` = 46648;

DELETE FROM `creature` WHERE `id` = 46648;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+1, 46648, 732, 5389, 5535, 1, 1, 35208, 1, -169.518, 1859.12, 2.42843, 5.94706, 120, 0, 0, 0, 0, 2, 0, 0, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` = 46648;
INSERT INTO `creature_equip_template` (`CreatureID`, `id`, `itemID1`, `itemID2`, `itemID3`) VALUES 
(46648, 1, 29408, 0, 52355);


INSERT INTO `creature_mount` (`guid`,`mount`) VALUES 
(@GUID+1, 37259);

INSERT INTO `creature_path` VALUES
(@GUID+1, @GUID+1);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 46648 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(46648, 0, 0, 0, 9, 0, 100, 0, 5, 30, 2000, 2000, 11, 6660, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Foreman Wellson - On Range - Cast Shoot"),
(46648, 0, 1, 0, 9, 0, 100, 0, 5, 30, 12000, 15000, 11, 79721, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Foreman Wellson - On Range - Cast Explosive Shot"),
(46648, 0, 2, 0, 9, 0, 100, 0, 5, 35, 5000, 8000, 11, 80003, 96, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Foreman Wellson - On Range - Cast Black Arrow"),
(46648, 0, 3, 0, 9, 0, 100, 0, 0, 4, 3000, 6000, 11, 80146, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Foreman Wellson - On Range - Cast Bonk");

INSERT INTO `waypoint_data` (id, point, position_x, position_y, position_z) VALUES
(@GUID+1, 1, -169.518, 1859.12, 2.38314), 
(@GUID+1, 2, -156.059, 1861.84, 2.3845), 
(@GUID+1, 3, -146.795, 1868.45, 2.39051), 
(@GUID+1, 4, -142.836, 1872.86, 2.63461), 
(@GUID+1, 5, -139.43, 1878.75, 2.6897), 
(@GUID+1, 6, -140.149, 1886.62, 2.60962), 
(@GUID+1, 7, -137.998, 1894.46, 2.45314), 
(@GUID+1, 8, -134.471, 1901.08, 2.38309), 
(@GUID+1, 9, -128.246, 1918.36, 2.43668), 
(@GUID+1, 10, -134.387, 1901.1, 2.38369), 
(@GUID+1, 11, -137.832, 1894.52, 2.45184), 
(@GUID+1, 12, -140.214, 1886.44, 2.60709), 
(@GUID+1, 13, -139.59, 1878.63, 2.68494), 
(@GUID+1, 14, -142.689, 1873.1, 2.64299), 
(@GUID+1, 15, -146.833, 1868.27, 2.38397), 
(@GUID+1, 16, -156.14, 1861.96, 2.38588), 
(@GUID+1, 17, -169.143, 1859.35, 2.38398), 
(@GUID+1, 18, -177.315, 1861.13, 2.38614), 
(@GUID+1, 19, -189.041, 1871.6, 2.38463), 
(@GUID+1, 20, -194.232, 1878.49, 2.38322), 
(@GUID+1, 21, -196.714, 1885.51, 2.38322), 
(@GUID+1, 22, -196.196, 1894.33, 2.3844), 
(@GUID+1, 23, -201.496, 1909.59, 2.41552), 
(@GUID+1, 24, -196.425, 1894.6, 2.38374), 
(@GUID+1, 25, -196.726, 1885.65, 2.38374), 
(@GUID+1, 26, -194.298, 1878.67, 2.38374), 
(@GUID+1, 27, -189.032, 1871.67, 2.38276), 
(@GUID+1, 28, -183.954, 1866.05, 2.38644), 
(@GUID+1, 29, -177.223, 1860.83, 2.38546);

-- Walk A Mile In Their Shoes [questID 28065] [Alliance] and [questID 28721] [Horde] will now be removed from the game
DELETE FROM `creature_queststarter` WHERE `quest` IN (28065,28721);
DELETE FROM `creature_questender` WHERE `quest` IN (28065,28721);

DELETE FROM `disables` WHERE `sourceType` = 1 AND `entry` IN (28065,28721);
INSERT INTO `disables` (`sourceType`,`entry`,`flags`,`params_0`,`params_1`,`comment`) VALUES
(1, 28065, 0, 0, 0, "Walk A Mile In Their Shoes (Alliance) removed on retail in 4.0.6"),
(1, 28721, 0, 0, 0, "Walk A Mile In Their Shoes (Horde) removed on retail in 4.0.6");

-- Shipwrecked Sailor [npcID 46605] will now spawn correctly, respawn faster, use his abilities and his sentences
UPDATE `creature_model_info` SET `DisplayID_Other_Gender` = 0 WHERE `DisplayID` = 3494;
UPDATE `creature_model_info` SET `BoundingRadius` = 0.383, `CombatReach` = 1.5 WHERE `DisplayID` = 25043;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 46605;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 46605;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`) VALUES
(@GUID+1,46605, 732, 5389, 5534, 1, 1, 0, 2, -85.766, 1448.51, 3.635, 1.93, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0), 
(@GUID+2,46605, 732, 5389, 5534, 1, 1, 0, 2, -48.92, 1486.782, 3.795, 0.95, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0), 
(@GUID+3,46605, 732, 5389, 5534, 1, 1, 0, 2, 15.266, 1487.83, 2.762, 1.713, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0), 
(@GUID+4,46605, 732, 5389, 5534, 1, 1, 0, 2, 29.982, 1517.605, 3.974, 1.295, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0), 
(@GUID+5,46605, 732, 5389, 5534, 1, 1, 0, 2, -13.88, 1539.07, 6.749, 2.986, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0), 
(@GUID+6,46605, 732, 5389, 5534, 1, 1, 0, 2, 22.259, 1552.23, 4.429, 0.482, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0), 
(@GUID+7,46605, 732, 5389, 5534, 1, 1, 0, 2, 64.951, 1552.804, 0.723, 0.482, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0), 
(@GUID+8,46605, 732, 5389, 5534, 1, 1, 0, 2, 82.897, 1604.54, 5.097, 2.896, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0), 
(@GUID+9,46605, 732, 5389, 5534, 1, 1, 0, 2, 114.484, 1622.893, 3.659, 0.882, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0), 
(@GUID+10,46605, 732, 5389, 5534, 1, 1, 0, 2, 57.237, 1536.147, 1.266, 2.385, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0), 
(@GUID+11,46605, 732, 5389, 5534, 1, 1, 0, 2, 52.561, 1504.277, 0.212, 3.334, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0), 
(@GUID+12,46605, 732, 5389, 5534, 1, 1, 0, 2, -51.131, 1449.318, 0.553, 4.257, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0), 
(@GUID+13,46605, 732, 5389, 5534, 1, 1, 0, 2, -66.308, 1515.654, 8.096, 4.506, 60, 3, 0, 77490, 0, 1, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 46605;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES 
(46605, 0, 0, "Brains...", 12, 0, 100, 1, 0, 0, "Shipwrecked Sailor - Say 1"),
(46605, 0, 1, "Nothing warms my bones like this trusty southsea rum!", 12, 0, 100, 5, 0, 0, "Shipwrecked Sailor - Say 2"),
(46605, 0, 2, "Yo ho, Yo ho, a pirates life for me!", 12, 0, 100, 5, 0, 0, "Shipwrecked Sailor - Say 3"),
(46605, 0, 3, "Yarg!", 12, 0, 100, 5, 0, 0, "Shipwrecked Sailor - Say 4"),
(46605, 0, 4, "A living $r... soon to be a dead like me.", 12, 0, 100, 1, 0, 0, "Shipwrecked Sailor - Say 5"),
(46605, 0, 5, "Time to join us, $c.", 12, 0, 100, 1, 0, 0, "Shipwrecked Sailor - Say 6");

DELETE FROM `smart_scripts` WHERE `entryorguid` = 46605 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(46605, 0, 0, 0, 4, 0, 50, 0, 0, 0, 0, 0, 1, 0, 5000, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Shipwrecked Sailor - On Aggro - Say Line 0"),
(46605, 0, 1, 0, 23, 0, 100, 0, 84305, 0, 0, 0, 11, 84305, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Shipwrecked Sailor - On Missing Aura - Cast Soaking Wet"),
(46605, 0, 2, 0, 0, 0, 100, 0, 4000, 8000, 4000, 8000, 11, 75388, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Shipwrecked Sailor - In Combat - Cast Rusty Cut");

-- Tank [npcID 46608] will now spawn correctly, respawn faster, use its abilities and follow its path
UPDATE `creature_template` SET `AIName` = 'SmartAI', `InhabitType` = 2 WHERE `entry` = 46608;

DELETE FROM `waypoint_data` WHERE `id` IN (SELECT `guid` FROM `creature` WHERE `id` = 46608);
DELETE FROM `creature_path` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 46608);
DELETE FROM `creature` WHERE `id` = 46608;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`) VALUES
(@GUID+1, 46608, 732, 5389, 5534, 1, 1, 0, 0, 151.116, 1552.64, -8.584, 2.238, 60, 0, 0, 0, 0, 2, 0, 0, 0, 0);

DELETE FROM `creature_model_info`  WHERE `DisplayID` = 37179;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`) VALUES
(37179, 4, 10, 0, 0);

INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID+1, @GUID+1);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 46608 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(46608, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 5000, 5000, 11, 69203, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tank - In Combat - Cast Vicious Bite"),
(46608, 0, 1, 0, 2, 0, 100, 0, 0, 65, 12000, 12000, 11, 81173, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Tank - On Health % - Cast Frenzy");

INSERT INTO `waypoint_data` (id, point, position_x, position_y, position_z) VALUES
(@GUID+1, 1, 151.342, 1481.05, -4.49726),
(@GUID+1, 2, 153.012, 1508.55, -4.55498),
(@GUID+1, 3, 167.28, 1519.31, -4.29644),
(@GUID+1, 4, 192.538, 1514.18, -5.15682),
(@GUID+1, 5, 227.932, 1523.73, -6.69745),
(@GUID+1, 6, 234.128, 1545.98, -4.29178),
(@GUID+1, 7, 204.747, 1561.06, -5.0631),
(@GUID+1, 8, 191.75, 1582.75, -6.52871),
(@GUID+1, 9, 170.019, 1596.22, -5.7957),
(@GUID+1, 10, 154.573, 1615.19, -4.8024),
(@GUID+1, 11, 151.514, 1647.49, -5.29974),
(@GUID+1, 12, 178.453, 1654.34, -7.46848),
(@GUID+1, 13, 192.4514, 1672.958, -3.79338),
(@GUID+1, 14, 201.9566, 1689.76, -1.833867),
(@GUID+1, 15, 182.3785, 1702.905, -1.58282),
(@GUID+1, 16, 169.7517, 1687.245, -3.798986),
(@GUID+1, 17, 154.0122, 1669.816, -5.29304),
(@GUID+1, 18, 148.271, 1640.38, -4.34031),
(@GUID+1, 19, 146.104, 1604.48, -5.69238),
(@GUID+1, 20, 135.818, 1588.18, -5.93944),
(@GUID+1, 21, 116.207, 1574.73, -6.02102),
(@GUID+1, 22, 112.271, 1558.8, -4.87805),
(@GUID+1, 23, 121.196, 1532.08, -4.99444),
(@GUID+1, 24, 116.335, 1504.89, -4.90486),
(@GUID+1, 25, 102.807, 1473.56, -5.43619),
(@GUID+1, 26, 82.2882, 1445.8, -4.76875),
(@GUID+1, 27, 68.1736, 1433.75, -5.05858),
(@GUID+1, 28, 53.7708, 1422.29, -5.0279),
(@GUID+1, 29, 62.7031, 1386.37, -5.90102),
(@GUID+1, 30, 92.7014, 1365.36, -5.999),
(@GUID+1, 31, 130.984, 1374.11, -4.15483),
(@GUID+1, 32, 147.382, 1427.51, -5.42692),
(@GUID+1, 33, 148.767, 1473.24, -4.83622),
(@GUID+1, 34, 151.342, 1481.05, -4.49726),
(@GUID+1, 35, 153.012, 1508.55, -4.55498),
(@GUID+1, 36, 148.767, 1473.24, -4.83622);

-- Bombs Away! [questID 28275] [Alliance] and [questID 28696] [Horde] fully scripted
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `faction` = 35, `npcflag` = 16777216, `unit_flags` = 16809988, `spell1` = 89786, `VehicleId` = 1314, `speed_walk` = 0.001, `speed_run` = 0.001, `mechanic_immune_mask` = 16384 WHERE `entry` = 48283;
UPDATE `creature_template` SET `modelid1` = 35190, `modelid2` = 35302, `modelid3` = 0, `faction` = 14, `unit_flags` = 33587200 WHERE `entry` = 48285;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `faction` = 190, `unit_flags` = 33587712, `modelid1` = 23258, `modelid2` = 0, `VehicleId` = 1316, `AIName` = 'SmartAI', `InhabitType` = 4 WHERE `entry` = 48286;

DELETE FROM `waypoint_data` WHERE `id` IN (SELECT `guid` FROM `creature` WHERE `id` = 48286);
DELETE FROM `creature_path` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 48286);
DELETE FROM `creature_bytes` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 48286);
DELETE FROM `creature_aura` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 48286);
DELETE FROM `creature` WHERE `id` IN (48283,48285,48286);

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1, 48286, 732, 5389, 5535, 1, 1, 0, 0, -128.199, 2035.454, 0.314, 1.241, 10, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+2, 48286, 732, 5389, 5535, 1, 1, 0, 0, -26.362, 2035.383, 0.051, 5.32, 10, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+3, 48286, 732, 5389, 5535, 1, 1, 0, 0, 63.705, 2015.412, 0.033, 3.522, 10, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+4, 48286, 732, 5389, 5535, 1, 1, 0, 0, -204.868, 2091.948, 0.301, 4.304, 10, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+5, 48286, 732, 5389, 5535, 1, 1, 0, 0, -188.251, 2074.169, 1, 4.41, 10, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+6, 48286, 732, 5389, 5535, 1, 1, 0, 0, -227.729, 2111.197, 0.093, 5.356, 10, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+7, 48286, 732, 5389, 5535, 1, 1, 0, 0, 14.692, 2020.719, 0.288, 3.374, 10, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+8, 48286, 732, 5389, 5535, 1, 1, 0, 0, 30.166, 1952.732, 0.082, 2.311, 10, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+9, 48286, 732, 5389, 5535, 1, 1, 0, 0, -94.547, 2088.807, 0.144, 5.456, 10, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+10, 48286, 732, 5389, 5535, 1, 1, 0, 0, -6.321, 2128.621, 0.145, 3.691, 10, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+11, 48286, 732, 5389, 5535, 1, 1, 0, 0, -225.348, 2106.455, 0.097, 5.087, 10, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+12, 48283, 732, 5389, 5535, 1, 1, 0, 0, -74.233, 2016.61, 7.228, 0.977, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+13, 48283, 732, 5389, 5535, 1, 1, 0, 0, -215.038, 2005.61, 6.946, 2.903, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+14, 48283, 732, 5389, 5535, 1, 1, 0, 0, -213.472, 2015.89, 6.944, 1.833, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+15, 48283, 732, 5389, 5535, 1, 1, 0, 0, -68.823, 2016.24, 7.228, 1.309, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+16, 48283, 732, 5389, 5535, 1, 1, 0, 0, -67.012, 1994.86, 7.238, 0.297, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+17, 48283, 732, 5389, 5535, 1, 1, 0, 0, -66.134, 2005.47, 7.229, 0.227, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+18, 48283, 732, 5389, 5535, 1, 1, 0, 0, -204.722, 2010.73, 7.029, 0.384, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+19, 48283, 732, 5389, 5535, 1, 1, 0, 0, -209.146, 2015.93, 7.028, 1.292, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1); 

INSERT INTO `creature_bytes` (`guid`, `index`, `bytes`) VALUES
(@GUID+1, 0, 50397184),
(@GUID+2, 0, 50397184),
(@GUID+3, 0, 50397184),
(@GUID+4, 0, 50397184),
(@GUID+5, 0, 50397184),
(@GUID+6, 0, 50397184),
(@GUID+7, 0, 50397184),
(@GUID+8, 0, 50397184),
(@GUID+9, 0, 50397184),
(@GUID+10, 0, 50397184),
(@GUID+11, 0, 50397184);

INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID+1, @GUID+1),
(@GUID+2, @GUID+2),
(@GUID+3, @GUID+3),
(@GUID+4, @GUID+4),
(@GUID+5, @GUID+5),
(@GUID+6, @GUID+6),
(@GUID+7, @GUID+7),
(@GUID+8, @GUID+8),
(@GUID+9, @GUID+9),
(@GUID+10, @GUID+10),
(@GUID+11, @GUID+11);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 48283 AND `SourceEntry` = 94354;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(18, 48283, 94354, 0, 0, 9, 0, 28275, 0, 0, 0, 0, "", "Wellson Cannon clickable only during the quest (Alliance)"),
(18, 48283, 94354, 0, 1, 9, 0, 28696, 0, 0, 0, 0, "", "Wellson Cannon clickable only during the quest (Horde)");

DELETE FROM `creature_template_aura` WHERE `entry` = 48285;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(48285, 10848);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (48283,48286);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(48283, 94354, 1, 0),
(48286, 46598, 0, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 48286 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(48286, 0, 0, 0, 23, 0, 100, 0, 72697, 0, 0, 0, 75, 72697, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wellson Supply Boat - On Missing Aura - Add Aura"),
(48286, 0, 1, 0, 23, 0, 100, 0, 84908, 0, 0, 0, 75, 84908, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wellson Supply Boat - On Missing Aura - Add Aura"),
(48286, 0, 2, 3, 8, 0, 100, 1, 72755, 0, 0, 0, 33, 48286, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Wellson Supply Boat - On Spellhit - Kill Credit"),
(48286, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wellson Supply Boat - On Link - Die"),
(48286, 0, 4, 0, 6, 0, 100, 0, 0, 0, 0, 0, 45, 6, 6, 0, 0, 0, 0, 9, 48286, 0, 1000, 0, 0, 0, 0, "Wellson Supply Boat - On Death - Send Data"),
(48286, 0, 5, 0, 38, 0, 100, 0, 6, 6, 10000, 10000, 67, 1, 15000, 15000, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, "Wellson Supply Boat - On Data - Respawn"),
(48286, 0, 6, 0, 59, 0, 100, 0, 1, 0, 0, 0, 70, 0, 0, 0, 0, 0, 0, 19, 48286, 1000, 1, 0, 0, 0, 0, "Wellson Supply Boat - On Data - Respawn"),
(48286, 0, 7, 0, 11, 0, 100, 0, 0, 0, 0, 0, 60, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Wellson Supply Boat - On Respawn - Set Fly: On");

DELETE FROM `vehicle_template_accessory` WHERE `entry` = 48286;
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`) VALUES
(48286, 48285, 0, 1, 'Wellson Supply Boat - Accursed Supplyman', 7, 0),
(48286, 48285, 1, 1, 'Wellson Supply Boat - Accursed Supplyman', 7, 0),
(48286, 48285, 2, 1, 'Wellson Supply Boat - Accursed Supplyman', 7, 0);

INSERT INTO `waypoint_data` (id, point, position_x, position_y, position_z) VALUES
(@GUID+1, 1, -145.41, 2074.61, 0.314129),
(@GUID+1, 2, -167.363, 2036.03, 0.314129),
(@GUID+1, 3, -176.212, 2006.71, 0.314129),
(@GUID+1, 4, -166.74, 1996.3, 0.314129),
(@GUID+1, 5, -142.736, 2007.21, 0.314129),
(@GUID+1, 6, -134.859, 2018.9, 0.314129),
(@GUID+1, 7, -125.476, 2045.01, 0.314129),
(@GUID+1, 8, -124.406, 2069.24, 0.314129),
(@GUID+1, 9, -140.078, 2075.03, 0.314129),

(@GUID+2, 1, 2.85938, 2051.21, 0.0509304),
(@GUID+2, 2, -8.10069, 2062.02, 0.0509304),
(@GUID+2, 3, -23.9722, 2061.44, 0.0509304),
(@GUID+2, 4, -31.2934, 2048.1, 0.0509304),
(@GUID+2, 5, -24.3264, 2032.86, 0.0509304),
(@GUID+2, 6, -13.0833, 2029.4, 0.0509304),
(@GUID+2, 7, 0.147569, 2036.17, 0.0509304),
(@GUID+2, 8, 3.10938, 2046.97, 0.0509304),

(@GUID+3, 1, -28.4531, 2011.13, 0.0326917),
(@GUID+3, 2, 64.3628, 2017.95, 0.0326917),
(@GUID+3, 3, 33.0729, 2008.73, 0.0326917),

(@GUID+4, 1, -175.017, 2113.76, 0.301485),
(@GUID+4, 2, -203.705, 2094.33, 0.301485),
(@GUID+4, 3, -209.533, 2051.48, 0.301485),
(@GUID+4, 4, -194.986, 2031.97, 0.301485),
(@GUID+4, 5, -174.729, 2037.51, 0.301485),
(@GUID+4, 6, -163.128, 2051.37, 0.301485),
(@GUID+4, 7, -154.67, 2080.35, 0.301485),
(@GUID+4, 8, -158.97, 2098.72, 0.301485),
(@GUID+4, 9, -169.944, 2112.21, 0.301485),

(@GUID+5, 1, -186.1624, 2080.874, 1),
(@GUID+5, 2, -190.6194, 2066.565, 1),
(@GUID+5, 3, -185.6067, 2080.042, 1),

(@GUID+6, 1, -220.675, 2100.91, 0.0928226),
(@GUID+6, 2, -212.566, 2081.1, 0.0928226),
(@GUID+6, 3, -217.311, 2043.9, 0.0928226),
(@GUID+6, 4, -238.038, 2024.9, 0.0928226),
(@GUID+6, 5, -271.905, 2023.97, 0.0928226),
(@GUID+6, 6, -309.76, 2033.13, 0.0928226),
(@GUID+6, 7, -347.253, 2086.68, 0.0928226),
(@GUID+6, 8, -323.547, 2114.93, 0.0928226),
(@GUID+6, 9, -304.663, 2127.22, 0.0928226),
(@GUID+6, 10, -249.111, 2129.1, 0.0928226),
(@GUID+6, 11, -221.806, 2103.64, 0.0928226),

(@GUID+7, 1, 15.6806, 2020.94, 0.288222),
(@GUID+7, 2, -7.3559, 2016.04, 0.288222),
(@GUID+7, 3, -30.5052, 2017.76, 0.288222),
(@GUID+7, 4, -49.9774, 2041.7, 0.288222),
(@GUID+7, 5, -47.7969, 2063.09, 0.288222),
(@GUID+7, 6, -11.0139, 2085.31, 0.288222),
(@GUID+7, 7, 21.4861, 2055.27, 0.288222),
(@GUID+7, 8, 18.967, 2024.67, 0.288222),
(@GUID+7, 9, -7.3559, 2016.04, 0.288222),
(@GUID+7, 10, -30.5052, 2017.76, 0.288222),
(@GUID+7, 11, 16.67999, 2020.975, 0.288222),

(@GUID+8, 1, 30.6701, 1952.18, 0.0812912),
(@GUID+8, 2, -94.283, 2088.73, 0.295916),
(@GUID+8, 3, -83.2135, 2070.22, 0.295916),
(@GUID+8, 4, -75.6563, 2048.86, 0.295916),
(@GUID+8, 5, -67.9705, 2041.45, 0.295916),
(@GUID+8, 6, -61.0122, 2053.9, 0.295916),
(@GUID+8, 7, -66.1198, 2077.46, 0.295916),
(@GUID+8, 8, -79.5243, 2091.94, 0.295916),
(@GUID+8, 9, -92.0747, 2091.05, 0.295916),
(@GUID+8, 10, 31.20002, 1951.332, 0.0812912),

(@GUID+9, 1, -94.7708, 2089.05, 0.1439532),
(@GUID+9, 2, 30.9063, 1952.6, 0.239547),
(@GUID+9, 3, 12.4063, 1951.11, 0.239547),
(@GUID+9, 4, 8.33854, 1976.37, 0.239547),
(@GUID+9, 5, -37.4566, 1987.76, 0.239547),
(@GUID+9, 6, -34.9306, 2006.93, 0.239547),
(@GUID+9, 7, 7.28125, 2000.36, 0.239547),
(@GUID+9, 8, 30.4444, 1977.51, 0.239547),
(@GUID+9, 9, 33.8177, 1956.61, 0.239547),
(@GUID+9, 10, -95.24027, 2089.933, 0.1439532),

(@GUID+10, 1, -6.05035, 2128.79, 0.14485),
(@GUID+10, 2, -31.8681, 2111.83, 0.14485),
(@GUID+10, 3, -49.9566, 2081.25, 0.14485),
(@GUID+10, 4, -56.6389, 2045, 0.14485),
(@GUID+10, 5, -5.05096, 2128.825, 0.14485),

(@GUID+11, 1, -270.125, 2146.13, 0.0445227),
(@GUID+11, 2, -233.856, 2123.56, 0.093285),
(@GUID+11, 3, -217.887, 2066.58, 0.093285),
(@GUID+11, 4, -247.714, 2028.42, 0.093285),
(@GUID+11, 5, -284.038, 2029.79, 0.093285),
(@GUID+11, 6, -302.872, 2051.24, 0.093285),
(@GUID+11, 7, -312.802, 2072.18, 0.093285),
(@GUID+11, 8, -317.278, 2101.62, 0.093285),
(@GUID+11, 9, -293.168, 2136.06, 0.093285);



/*-------------------------------------------------------------------*/
/*                             Ramkahen                              */
/*-------------------------------------------------------------------*/
-- Thieving Little Pluckers [questID 28250] fully scripted
UPDATE `creature_template` SET `faction` = 14, `spell1` = 86699, `spell2` = 86695, `VehicleId` = 1297, `AIName` = 'SmartAI' WHERE `entry` = 48040;
UPDATE `creature_template` SET `faction` = 14, `spell1` = 79444, `spell2` = 73864, `VehicleId` = 1298, `AIName` = 'SmartAI' WHERE `entry` = 48041;
UPDATE `creature_template` SET `faction` = 14, `spell1` = 87341, `AIName` = 'SmartAI' WHERE `entry` = 48043;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 89431;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 89445;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(13, 7, 89445, 0, 0, 31, 0, 0, 48040, 0, 0, 0, "", "Mallet! Implicit Target A"),
(13, 7, 89445, 0, 1, 31, 0, 0, 48041, 0, 0, 0, "", "Mallet! Implicit Target B"),
(13, 7, 89445, 0, 2, 31, 0, 0, 48043, 0, 0, 0, "", "Mallet! Implicit Target C");

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` IN (48040,48041,48043);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1,48040, 1, 5034, 5642, 1, 1, 0, 1, -9669.57, -1285.46, 101.259, 3.618, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+2,48040, 1, 5034, 5642, 1, 1, 0, 1, -9663.55, -1297.32, 101.259, 4.882, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+3,48040, 1, 5034, 5642, 1, 1, 0, 1, -9652.47, -1298.22, 101.259, 6.139, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+4,48040, 1, 5034, 5642, 1, 1, 0, 1, -9653.64, -1285.29, 101.259, 0.445, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+5,48040, 1, 5034, 5642, 1, 1, 0, 1, -9670.54, -1270.85, 101.259, 2.801, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+6,48040, 1, 5034, 5642, 1, 1, 0, 1, -9653.53, -1270.25, 101.259, 0.178, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+7,48040, 1, 5034, 5642, 1, 1, 0, 1, -9665.59, -1260.22, 101.259, 2.263, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+8,48040, 1, 5034, 5642, 1, 1, 0, 1, -9649.04, -1254.19, 101.259, 6.198, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+9,48040, 1, 5034, 5642, 1, 1, 0, 1, -9674.51, -1250.37, 101.259, 3.025, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+10,48040, 1, 5034, 5642, 1, 1, 0, 1, -9670.21, -1223.05, 101.259, 3.701, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+11,48040, 1, 5034, 5642, 1, 1, 0, 1, -9651.12, -1217.61, 101.259, 0.716, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+12,48040, 1, 5034, 5642, 1, 1, 0, 1, -9645.64, -1226.34, 101.259, 5.397, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+13,48040, 1, 5034, 5642, 1, 1, 0, 1, -9670.91, -1200.64, 101.258, 3.135, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+14,48040, 1, 5034, 5642, 1, 1, 0, 1, -9667.35, -1191.12, 101.258, 1.784, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+15,48040, 1, 5034, 5642, 1, 1, 0, 1, -9650.68, -1190.04, 101.258, 0.701, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+16,48040, 1, 5034, 5642, 1, 1, 0, 1, -9646.18, -1199.35, 101.258, 4.152, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+17,48040, 1, 5034, 5642, 1, 1, 0, 1, -9622.35, -1214.45, 101.259, 2.797, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+18,48040, 1, 5034, 5642, 1, 1, 0, 1, -9623.56, -1225.56, 101.259, 3.948, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+19,48040, 1, 5034, 5642, 1, 1, 0, 1, -9604.93, -1223.43, 101.259, 5.389, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+20,48040, 1, 5034, 5642, 1, 1, 0, 1, -9594.74, -1214.58, 101.259, 1.721, 120, 0, 0, 16104, 0, 0, 0, 0, 0, 0, 1); 

DELETE FROM `creature_text` WHERE `entry` IN (48040,48041,48043);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES 
(48040, 0, 0, "%s attempts to run away in fear!", 16, 0, 100, 0, 0, 0, "Pygmy Oaf - Emote Text"),
(48041, 0, 0, "%s attempts to run away in fear!", 16, 0, 100, 0, 0, 0, "Pygmy Scout - Emote Text"),
(48043, 0, 0, "%s attempts to run away in fear!", 16, 0, 100, 0, 0, 0, "Pygmy Thief - Emote Text");

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (48040,48041);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(48040,46598,0,0),
(48041,94507,0,0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (48040,48041,48043);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(48040, 0, 0, 0, 0, 0, 100, 0, 15000, 15000, 15000, 15000, 11, 86699, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Pygmy Oaf - In Combat - Cast Shockwave"),
(48040, 0, 1, 0, 0, 0, 100, 0, 5000, 5000, 15000, 15000, 11, 86695, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Pygmy Oaf - In Combat - Cast Whirlwind"),
(48040, 0, 2, 3, 2, 0, 100, 1, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Pygmy Oaf - On Health % - Flee"),
(48040, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 2000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Pygmy Oaf - On Link - Say Line 0"),
(48040, 0, 4, 5, 8, 0, 100, 1, 89445, 0, 0, 0, 33, 48105, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Pygmy Oaf - On Spellhit - Kill Credit"),
(48040, 0, 5, 0, 61, 0, 100, 1, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Pygmy Oaf - On Link - Die"),

(48041, 0, 0, 0, 0, 0, 100, 0, 0, 6000, 4000, 6000, 11, 79444, 96, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Pygmy Scout - In Combat - Cast Impale"),
(48041, 0, 1, 0, 9, 0, 100, 0, 0, 5, 15000, 15000, 11, 73864, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Pygmy Scout - On Range - Cast Sand Trap"),
(48041, 0, 2, 3, 2, 0, 100, 1, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Pygmy Scout - On Health % - Flee"),
(48041, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 2000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Pygmy Scout - On Link - Say Line 0"),
(48041, 0, 4, 5, 8, 0, 100, 1, 89445, 0, 0, 0, 33, 48105, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Pygmy Scout - On Spellhit - Kill Credit"),
(48041, 0, 5, 0, 61, 0, 100, 1, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Pygmy Scout - On Link - Die"),

(48043, 0, 0, 0, 0, 0, 100, 0, 0, 0, 2000, 2000, 11, 87341, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Pygmy Thief - In Combat - Cast Blow Dart"),
(48043, 0, 1, 2, 2, 0, 100, 1, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Pygmy Thief - On Health % - Flee"),
(48043, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 2000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Pygmy Thief - On Link - Say Line 0"),
(48043, 0, 3, 4, 8, 0, 100, 1, 89445, 0, 0, 0, 33, 48105, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Pygmy Thief - On Spellhit - Kill Credit"),
(48043, 0, 4, 0, 61, 0, 100, 1, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Pygmy Thief - On Link - Die");

DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (48040,48041);
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`) VALUES
(48040,48041,0,0,"Pygmy Oaf - Pygmy Scout",6,30000),
(48041,48043,0,0,"Pygmy Scout - Pygmy Thief",6,30000);

-- The Curse of the Tombs [questID 27755] will now have the correct requirements
UPDATE `quest_template` SET `PrevQuestId` = 28501 WHERE `Id` = 27755;

-- Salhet's Gambit [questID 28486] fully scripted
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (49242,49253,49255);
UPDATE `creature_template` SET `npcflag` = 1, `AIName` = 'SmartAI' WHERE `entry` = 49244;
UPDATE `creature_template` SET `faction` = 2334, `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 49281;
UPDATE `creature_template` SET `faction` = 2333, `spell1` = 85232 WHERE `entry` IN (49253,49255);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 49244;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(22, 1, 49244, 0, 0, 9, 0, 28486, 0, 0, 0, 0, "", "SAI available only during the quest");

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` IN (49242,49244,49281);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1, 49244, 1, 5034, 5688, 1, 1, 36426, 0, -10969.3, -907.321, 106.724, 2.182, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1),
(@GUID+2, 49242, 1, 5034, 5665, 1, 1, 35948, 0, -10966.1, -922.068, 107.551, 2.356, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1),
(@GUID+3, 49242, 1, 5034, 5665, 1, 1, 35948, 0, -10962.9, -909.797, 106.183, 2.147, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1),
(@GUID+4, 49242, 1, 5034, 5665, 1, 1, 35948, 0, -10955.4, -912.382, 106.181, 2.164, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1),
(@GUID+5, 49242, 1, 5034, 5688, 1, 1, 35948, 0, -10967.9, -915.566, 106.952, 2.269, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `creature_text` WHERE `entry` = 49253;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES 
(49253, 0, 0, "Rush their positions!  $n is with us -- our victory is assured!", 14, 0, 100, 5, 0, 0, "Ramkahen Ranger Captain");

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (49242,49244,49253,49255,49281);
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (4924200,4924201,4924202,4924203,4925300,4925301,4925302);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(49242, 0, 0, 0, 38, 0, 100, 0, 15, 1, 28000, 28000, 80, 4924200, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Data - Call Timed Actionlist"),
(49242, 0, 1, 0, 38, 0, 100, 0, 15, 2, 28000, 28000, 80, 4924201, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Data - Call Timed Actionlist"),
(49242, 0, 2, 0, 38, 0, 100, 0, 15, 3, 28000, 28000, 80, 4924202, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Data - Call Timed Actionlist"),
(49242, 0, 3, 0, 38, 0, 100, 0, 15, 4, 28000, 28000, 80, 4924203, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Data - Call Timed Actionlist"),

(49253, 0, 0, 0, 0, 0, 100, 0, 0, 0, 1600, 1800, 11, 85232, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - In Combat - Cast Shoot"),
(49253, 0, 1, 2, 54, 0, 100, 0, 0, 0, 0, 0, 67, 1, 2000, 2000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Just Summoned - Create Timed Event"),
(49253, 0, 2, 0, 59, 0, 100, 0, 1, 0, 0, 0, 1, 0, 5000, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Event Triggered - Say Line 0"),
(49253, 0, 3, 0, 52, 0, 100, 0, 0, 49253, 0, 0, 53, 1, 4925300, 0, 28486, 0, 2, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Text Over - Start WP"),
(49253, 0, 4, 0, 40, 0, 100, 0, 13, 4925300, 0, 0, 80, 4925300, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Point Reached - Call Timed Actionlist"),
(49253, 0, 5, 0, 40, 0, 100, 0, 22, 4925300, 0, 0, 80, 4925301, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Point Reached - Call Timed Actionlist"),
(49253, 0, 6, 0, 40, 0, 100, 0, 42, 4925300, 0, 0, 80, 4925302, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Point Reached - Call Timed Actionlist"),
(49253, 0, 7, 8, 40, 0, 100, 0, 43, 4925300, 0, 0, 33, 49250, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Point Reached - Kill Credit"),
(49253, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 41, 0, 0, 0, 0, 9, 0, 0, 100, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Link - Send Data"),
(49253, 0, 9, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 3000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Link - Despawn"),
(49253, 0, 10, 0, 1, 0, 100, 0, 1000, 1000, 1000, 1000, 49, 0, 0, 0, 0, 0, 0, 25, 10, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - Out of Combat - Looking for enemies"),

(49255, 0, 0, 0, 38, 0, 100, 1, 15, 1, 0, 0, 29, 2, 358, 0, 0, 0, 0, 19, 49253, 100, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Data - Follow"),
(49255, 0, 1, 0, 38, 0, 100, 1, 15, 2, 0, 0, 29, 1, 5, 0, 0, 0, 0, 19, 49253, 100, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Data - Follow"),
(49255, 0, 2, 0, 38, 0, 100, 1, 15, 3, 0, 0, 29, 2, 2, 0, 0, 0, 0, 19, 49253, 100, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Data - Follow"),
(49255, 0, 3, 0, 38, 0, 100, 1, 15, 4, 0, 0, 29, 1, 355, 0, 0, 0, 0, 19, 49253, 100, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Data - Follow"),
(49255, 0, 4, 0, 38, 0, 100, 1, 1, 41, 0, 0, 41, 2000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Data - Despawn"),
(49255, 0, 5, 0, 1, 0, 100, 0, 1000, 1000, 1000, 1000, 49, 0, 0, 0, 0, 0, 0, 25, 10, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - Out of Combat - Looking for enemies"),
(49255, 0, 6, 0, 0, 0, 100, 0, 0, 0, 1800, 2200, 11, 85232, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - In Combat - Cast Shoot"),

(49244, 0, 0, 1, 64, 0, 100, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Gossip Hello - Store Target"),
(49244, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Link - Close Gossip"),
(49244, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 75, 86877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Link - Add Aura"),
(49244, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 11, 91877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Link - Cast Summon Ranger Captain"),
(49244, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 19, 49253, 100, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Link - Send Target"),
(49244, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 45, 15, 1, 0, 0, 0, 0, 10, @GUID+2, 49242, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Link - Send Data"),
(49244, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 45, 15, 2, 0, 0, 0, 0, 10, @GUID+3, 49242, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Link - Send Data"),
(49244, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 45, 15, 3, 0, 0, 0, 0, 10, @GUID+4, 49242, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Link - Send Data"),
(49244, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 45, 15, 4, 0, 0, 0, 0, 10, @GUID+5, 49242, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Link - Send Data"),
(49244, 0, 9, 0, 61, 0, 100, 0, 0, 0, 0, 0, 67, 1, 30000, 30000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Link - Create Timed Event"),
(49244, 0, 10, 11, 59, 0, 100, 0, 1, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Event Triggered - Reset Target"),
(49244, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 28, 86877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger Captain - On Link - Remove Aura"),

(49281, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 25, 60, 0, 0, 0, 0, 0, 0, "Neferset Scout - On Just Summoned - Looking for enemies"),

(4924200, 9, 0, 0, 0, 0, 100, 0, 1, 1, 0, 0, 75, 86877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Add Aura"),
(4924200, 9, 1, 0, 0, 0, 100, 0, 5, 5, 0, 0, 11, 91878, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Cast Summon Rangers"),
(4924200, 9, 2, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 45, 15, 1, 0, 0, 0, 0, 19, 49255, 5, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Send Data"),
(4924200, 9, 3, 0, 0, 0, 100, 0, 28000, 28000, 0, 0, 28, 86877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Remove Aura"),

(4924201, 9, 0, 0, 0, 0, 100, 0, 1, 1, 0, 0, 75, 86877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Add Aura"),
(4924201, 9, 1, 0, 0, 0, 100, 0, 5, 5, 0, 0, 11, 91878, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Cast Summon Rangers"),
(4924201, 9, 2, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 45, 15, 2, 0, 0, 0, 0, 19, 49255, 5, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Send Data"),
(4924201, 9, 3, 0, 0, 0, 100, 0, 28000, 28000, 0, 0, 28, 86877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Remove Aura"),

(4924202, 9, 0, 0, 0, 0, 100, 0, 1, 1, 0, 0, 75, 86877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Add Aura"),
(4924202, 9, 1, 0, 0, 0, 100, 0, 5, 5, 0, 0, 11, 91878, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Cast Summon Rangers"),
(4924202, 9, 2, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 45, 15, 3, 0, 0, 0, 0, 19, 49255, 5, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Send Data"),
(4924202, 9, 3, 0, 0, 0, 100, 0, 28000, 28000, 0, 0, 28, 86877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Remove Aura"),

(4924203, 9, 0, 0, 0, 0, 100, 0, 1, 1, 0, 0, 75, 86877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Add Aura"),
(4924203, 9, 1, 0, 0, 0, 100, 0, 5, 5, 0, 0, 11, 91878, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Cast Summon Rangers"),
(4924203, 9, 2, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 45, 15, 4, 0, 0, 0, 0, 19, 49255, 5, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Send Data"),
(4924203, 9, 3, 0, 0, 0, 100, 0, 28000, 28000, 0, 0, 28, 86877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Ranger - On Script - Remove Aura"),

(4925300, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11046.031, -805.51, 188.55, 5.7651, "Ramkahen Ranger Captain - On Script - Summon Creature 1"),
(4925300, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11034.021, -830.81, 178.79, 1.3382, "Ramkahen Ranger Captain - On Script - Summon Creature 2"),
(4925300, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11035.798, -846.65, 186.26, 1.5101, "Ramkahen Ranger Captain - On Script - Summon Creature 3"),
(4925300, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11029.411, -848.37, 183.87, 1.9261, "Ramkahen Ranger Captain - On Script - Summon Creature 4"),

(4925301, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11071.459, -889.02, 203.05, 0.1546, "Ramkahen Ranger Captain - On Script - Summon Creature 1"),
(4925301, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11059.947, -903.76, 194.53, 1.3679, "Ramkahen Ranger Captain - On Script - Summon Creature 2"),
(4925301, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11049.398, -897.61, 190.64, 2.0788, "Ramkahen Ranger Captain - On Script - Summon Creature 3"),
(4925301, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11033.451, -894.36, 186.39, 2.5657, "Ramkahen Ranger Captain - On Script - Summon Creature 4"),

(4925302, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11144.923, -878.87, 262.41, 6.0914, "Ramkahen Ranger Captain - On Script - Summon Creature 1"),
(4925302, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11148.934, -885.16, 262.63, 0.4224, "Ramkahen Ranger Captain - On Script - Summon Creature 2"),
(4925302, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11148.355, -890.61, 262.61, 0.7617, "Ramkahen Ranger Captain - On Script - Summon Creature 3"),
(4925302, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11137.833, -872.12, 261.39, 4.5826, "Ramkahen Ranger Captain - On Script - Summon Creature 4"),
(4925302, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11115.219, -871.27, 259.97, 3.9818, "Ramkahen Ranger Captain - On Script - Summon Creature 5"),
(4925302, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11120.141, -860.11, 260.77, 4.3981, "Ramkahen Ranger Captain - On Script - Summon Creature 6"),
(4925302, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 49281, 1, 150000, 0, 1, 0, 8, 0, 0, 0, -11127.255, -858.44, 260.84, 4.5198, "Ramkahen Ranger Captain - On Script - Summon Creature 7");

DELETE FROM `waypoints` WHERE `entry` = 4925300;
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(4925300, 1, -10980.626, -891.239, 111.445, "Ramkahen Ranger Captain"),
(4925300, 2, -10984.516, -879.199, 116.669, "Ramkahen Ranger Captain"),
(4925300, 3, -10988.787, -873.695, 121.917, "Ramkahen Ranger Captain"),
(4925300, 4, -10994.466, -868.901, 127.147, "Ramkahen Ranger Captain"),
(4925300, 5, -10996.522, -867.31, 129.614, "Ramkahen Ranger Captain"),
(4925300, 6, -10996.053, -859.734, 133.113, "Ramkahen Ranger Captain"),
(4925300, 7, -11000.128, -850.63, 138.889, "Ramkahen Ranger Captain"),
(4925300, 8, -11000.556, -839.096, 144.956, "Ramkahen Ranger Captain"),
(4925300, 9, -11002.88, -832.405, 149.902, "Ramkahen Ranger Captain"),
(4925300, 10, -11012.118, -822.318, 159.679, "Ramkahen Ranger Captain"),
(4925300, 11, -11020.751, -815.48, 167.155, "Ramkahen Ranger Captain"),
(4925300, 12, -11027.817, -814.016, 172.28, "Ramkahen Ranger Captain"),
(4925300, 13, -11032.887, -814.667, 175.956, "Ramkahen Ranger Captain"),
(4925300, 14, -11033.366, -824.524, 176.718, "Ramkahen Ranger Captain"),
(4925300, 15, -11033.154, -833.443, 180.204, "Ramkahen Ranger Captain"),
(4925300, 16, -11033.938, -840.967, 184.317, "Ramkahen Ranger Captain"),
(4925300, 17, -11032.925, -846.863, 185.135, "Ramkahen Ranger Captain"),
(4925300, 18, -11031.469, -855.94, 185.188, "Ramkahen Ranger Captain"),
(4925300, 19, -11033.766, -864.131, 186.038, "Ramkahen Ranger Captain"),
(4925300, 20, -11040.054, -872.095, 188.045, "Ramkahen Ranger Captain"),
(4925300, 21, -11044.221, -878.156, 189.381, "Ramkahen Ranger Captain"),
(4925300, 22, -11049.896, -890.14, 191.244, "Ramkahen Ranger Captain"),
(4925300, 23, -11058.144, -887.636, 195.626, "Ramkahen Ranger Captain"),
(4925300, 24, -11068.296, -887.154, 200.737, "Ramkahen Ranger Captain"),
(4925300, 25, -11075.08, -889.202, 205.206, "Ramkahen Ranger Captain"),
(4925300, 26, -11082.808, -897.729, 211.368, "Ramkahen Ranger Captain"),
(4925300, 27, -11083.908, -902.156, 212.977, "Ramkahen Ranger Captain"),
(4925300, 28, -11081.71, -906.752, 213.881, "Ramkahen Ranger Captain"),
(4925300, 29, -11079.2, -910.813, 215.296, "Ramkahen Ranger Captain"),
(4925300, 30, -11075.232, -918.759, 220.406, "Ramkahen Ranger Captain"),
(4925300, 31, -11075.104, -927.803, 229.245, "Ramkahen Ranger Captain"),
(4925300, 32, -11075.983, -936.678, 237.38, "Ramkahen Ranger Captain"),
(4925300, 33, -11079.066, -938.472, 239.616, "Ramkahen Ranger Captain"),
(4925300, 34, -11082.159, -934.511, 237.902, "Ramkahen Ranger Captain"),
(4925300, 35, -11087.457, -927.74, 239.186, "Ramkahen Ranger Captain"),
(4925300, 36, -11089.917, -922.077, 240.295, "Ramkahen Ranger Captain"),
(4925300, 37, -11094.1, -916.756, 241.854, "Ramkahen Ranger Captain"),
(4925300, 38, -11102.64, -910.078, 244.79, "Ramkahen Ranger Captain"),
(4925300, 39, -11113.572, -901.93, 251.445, "Ramkahen Ranger Captain"),
(4925300, 40, -11123.143, -894.856, 257.98, "Ramkahen Ranger Captain"),
(4925300, 41, -11130.682, -888.262, 261.161, "Ramkahen Ranger Captain"),
(4925300, 42, -11136.065, -880.586, 261.807, "Ramkahen Ranger Captain"),
(4925300, 43, -11160.28, -879.649, 262.718, "Ramkahen Ranger Captain");

-- Neferset Prison [questID 27707] fully scripted
UPDATE `creature_template` SET `AIName` = 'SmartAI', `mingold` = 0, `maxgold` = 0, `lootid` = 0, `flags_extra` = `flags_extra` | 64 WHERE `entry` IN (46432,46441);
UPDATE `creature_template` SET `faction` = 2333, `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 46425;
UPDATE `creature_template` SET `minlevel` = 60, `maxlevel` = 60, `unit_flags` = 33554688, `AIName` = 'SmartAI', `InhabitType` = 4 WHERE `entry` = 46462;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12121;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(15, 12121, 0, 0, 0, 9, 0, 27707, 0, 0, 0, 0, "", "Ramkahen Prisoner - Gossip Appear on Quest: Neferset Prison");

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` IN (46425,46432,46441,46462);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1, 46425, 1, 0, 0, 1, 1, 0, 0, -11072.41, -1972.381, 9.7931, 2.374, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14333),
(@GUID+2, 46462, 1, 0, 0, 1, 1, 0, 0, -11067.26, -1973.854, 11.931, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14333),
(@GUID+3, 46462, 1, 0, 0, 1, 1, 0, 0, -11071.01, -1977.615, 12.075, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14333);

DELETE FROM `creature_text` WHERE `entry` = 46425;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES 
(46425, 0, 0, "Wait!  Here come the Neferset guards!  Fight near me so I can beat their skulls in!", 14, 0, 100, 0, 0, 0, "Ramkahen Prisoner"),
(46425, 1, 0, "Freedom at last.  I thank you, stranger.  Tahet is no longer here.  A cruel Neferset warlord called Caimas took him.", 12, 0, 100, 1, 0, 0, "Ramkahen Prisoner"),
(46425, 2, 0, "I must warn you.  Caimas does horrible things to prisoners... he forces them to fight his pet beasts.  Prepare for the worst, friend.", 12, 0, 100, 1, 0, 0, "Ramkahen Prisoner"),
(46425, 3, 0, "%s picks up a key from Neferset Enforcer.", 16, 0, 100, 0, 0, 0, "Ramkahen Prisoner");

DELETE FROM `gossip_menu_option` WHERE `menu_id` = 12121;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(12121, 0, 0, "I'm looking for Tahet.  Let's get you out of these chains.", 1, 1, 0, 0, 0, 0, "");

DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` = 4642500;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (46425,46432,46441);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `comment` = "Ramkahen Prisoner";
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(46425, 0, 0, 0, 9, 0, 100, 0, 0, 5, 22000, 25000, 11, 13730, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Range - Cast Demoralizing Shout"),
(46425, 0, 1, 0, 0, 0, 100, 0, 5000, 5000, 9000, 12000, 11, 74720, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - In Combat - Cast Pound"),
(46425, 0, 2, 3, 11, 0, 100, 0, 0, 0, 0, 0, 67, 1, 1500, 1500, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Respawn - Create Timed Event"),
(46425, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 81, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Link - Set Npc Flag"),
(46425, 0, 4, 5, 62, 0, 100, 0, 12121, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Gossip Select - Remove Npc Flag"),
(46425, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 3000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Link - Say Line 0"),
(46425, 0, 6, 0, 52, 0, 100, 0, 0, 46425, 0, 0, 80, 4642500, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Text Over - Call Timed Actionlist"),
(46425, 0, 7, 8, 38, 0, 100, 1, 5, 5, 0, 0, 1, 3, 5000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Data - Say Line 4"),
(46425, 0, 8, 9, 52, 0, 100, 0, 3, 46425, 0, 0, 45, 2, 2, 0, 0, 0, 0, 9, 46462, 0, 100, 0, 0, 0, 0, "Ramkahen Prisoner - On Text Over - Send Data"),
(46425, 0, 9, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 6000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Link - Say Line 1"),
(46425, 0, 10, 0, 52, 0, 100, 0, 1, 46425, 0, 0, 1, 2, 5000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Text Over - Say Line 2"),
(46425, 0, 11, 12, 52, 0, 100, 0, 2, 46425, 0, 0, 33, 46461, 0, 0, 0, 0, 0, 17, 0, 30, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Text Over - Kill Credit"),
(46425, 0, 12, 13, 61, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Link - Set Run: On"),
(46425, 0, 13, 14, 61, 0, 100, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, -11095.8, -1949.84, 3.15, 5.49, "Ramkahen Prisoner - On Link - Move"),
(46425, 0, 14, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 3000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Link - Move"),
(46425, 0, 15, 0, 7, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, 46462, 0, 100, 0, 0, 0, 0, "Ramkahen Prisoner - On Evade - Send Data"),
(46425, 0, 16, 0, 4, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Aggro - Disable Movements"),
(46425, 0, 17, 0, 59, 0, 100, 0, 1, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, 46462, 0, 100, 0, 0, 0, 0, "Ramkahen Prisoner - On Event Triggered - Send Data"),

(46432, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 19, 46425, 100, 0, 0, 0, 0, 0, "Neferset Enforcer - On Just Summoned - Start Attack"),
(46432, 0, 1, 0, 38, 0, 100, 0, 5, 5, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Neferset Enforcer - On Data - Die"),

(46441, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 19, 46425, 100, 0, 0, 0, 0, 0, "Neferset Overlord - On Just Summoned - Start Attack"),
(46441, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 45, 5, 5, 0, 0, 0, 0, 9, 0, 0, 100, 0, 0, 0, 0, "Neferset Overlord - On Death - Send Data"),

(4642500, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 48, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Script - Set Active: On"),
(4642500, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 46432, 4, 60000, 0, 1, 0, 8, 0, 0, 0, -11088.1, -1942.75, 3.73, 5.24, "Ramkahen Prisoner - On Script - Summon Creature 1"),
(4642500, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 46432, 4, 60000, 0, 1, 0, 8, 0, 0, 0, -11095.8, -1949.84, 3.15, 5.49, "Ramkahen Prisoner - On Script - Summon Creature 2"),
(4642500, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 46432, 4, 60000, 0, 1, 0, 8, 0, 0, 0, -11102.1, -1951.05, 3.38, 5.76, "Ramkahen Prisoner - On Script - Summon Creature 3"),
(4642500, 9, 4, 0, 0, 0, 100, 0, 35000, 35000, 0, 0, 12, 46432, 4, 60000, 0, 1, 0, 8, 0, 0, 0, -11088.1, -1942.75, 3.73, 5.24, "Ramkahen Prisoner - On Script - Summon Creature 1"),
(4642500, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 46432, 4, 60000, 0, 1, 0, 8, 0, 0, 0, -11095.8, -1949.84, 3.15, 5.49, "Ramkahen Prisoner - On Script - Summon Creature 2"),
(4642500, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 46432, 4, 60000, 0, 1, 0, 8, 0, 0, 0, -11102.1, -1951.05, 3.38, 5.76, "Ramkahen Prisoner - On Script - Summon Creature 3"),
(4642500, 9, 7, 0, 0, 0, 100, 0, 35000, 35000, 0, 0, 12, 46432, 4, 60000, 0, 1, 0, 8, 0, 0, 0, -11088.1, -1942.75, 3.73, 5.24, "Ramkahen Prisoner - On Script - Summon Creature 1"),
(4642500, 9, 8, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 46441, 4, 60000, 0, 1, 0, 8, 0, 0, 0, -11095.8, -1949.84, 3.15, 5.49, "Ramkahen Prisoner - On Script - Summon Creature 2"),
(4642500, 9, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, 46432, 4, 60000, 0, 1, 0, 8, 0, 0, 0, -11102.1, -1951.05, 3.38, 5.76, "Ramkahen Prisoner - On Script - Summon Creature 3"),
(4642500, 9, 10, 0, 0, 0, 100, 0, 120000, 120000, 0, 0, 81, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Script - Set Npc Flag"),
(4642500, 9, 11, 0, 0, 0, 100, 0, 0, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner - On Script - Set Active: Off"),

(-(@GUID+2), 0, 0, 0, 38, 0, 100, 0, 1, 1, 1000, 1000, 11, 84991, 6, 0, 0, 0, 0, 10, @GUID+1, 46425, 0, 0, 0, 0, 0, "Ramkahen Prisoner"),
(-(@GUID+2), 0, 1, 0, 38, 0, 100, 0, 2, 2, 0, 0, 92, 0, 84991, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner"),
(-(@GUID+3), 0, 0, 0, 38, 0, 100, 0, 1, 1, 1000, 1000, 11, 84990, 6, 0, 0, 0, 0, 10, @GUID+1, 46425, 0, 0, 0, 0, 0, "Ramkahen Prisoner"),
(-(@GUID+3), 0, 1, 0, 38, 0, 100, 0, 2, 2, 0, 0, 92, 0, 84990, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ramkahen Prisoner");



/*-------------------------------------------------------------------*/
/*                          Dragonmaw Clan                           */
/*-------------------------------------------------------------------*/
-- Twilight Skies [questID 26388] will now have the correct requirements
UPDATE `quest_template` SET `PrevQuestId` = 28849 WHERE `Id` = 26388;
UPDATE `quest_template` SET `NextQuestId` = 0 WHERE `Id` IN (26372,28849);

-- Scouting the Shore [questID 27610] will now work correctly
UPDATE `creature_template` SET `unit_flags` = 33587968, `AIName` = 'SmartAI', `flags_extra` = `flags_extra` | 128 WHERE `entry` = 20212;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 20212;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1, 20212, 0, 4922, 5425, 1, 1, 0, 0, -4448.18, -6519.12, 4.635, 0.122, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14333);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `comment` = "Scouting the Shore";
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(-(@GUID+1), 0, 0, 0, 60, 0, 100, 0, 0, 0, 0, 0, 15, 27610, 0, 0, 0, 0, 0, 17, 0, 10, 0, 0, 0, 0, 0, "Scouting the Shore");

-- Crushing the Wildhammer [questID 27751] and [questID 28871] will now work correctly
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` IN (46320,46376,46377,46378,46885);
UPDATE `creature_template` SET `faction` = 2336 WHERE `entry` IN (46320,46376,46377,46378,46885);

-- Untamed Gryphon [npcID 46158] will now spawn correctly
UPDATE `creature_template` SET `faction` = 15, `unit_flags` = 32768, `InhabitType` = 1 WHERE `entry` = 46158;

DELETE FROM `creature_template_bytes` WHERE `entry` = 46158;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(46158, 0, 50331648);

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 46158;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1,46158, 0, 4922, 4922, 1, 1, 0, 0, -3836.423, -5168.698, 41.843, 3.092, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+2,46158, 0, 4922, 4922, 1, 1, 0, 0, -3935.164, -5137.375, 49.473, 4.779, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+3,46158, 0, 4922, 4922, 1, 1, 0, 0, -4026.848, -5039.149, 80.724, 4.854, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+4,46158, 0, 4922, 4922, 1, 1, 0, 0, -3913.668, -5221.383, 25.412, 6.254, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+5,46158, 0, 4922, 4922, 1, 1, 0, 0, -3863.155, -5273.169, 27.254, 4.519, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+6,46158, 0, 4922, 4922, 1, 1, 0, 0, -3982.851, -5264.336, 13.743, 4.305, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+7,46158, 0, 4922, 4922, 1, 1, 0, 0, -3709.586, -5495.186, 38.875, 3.168, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+8,46158, 0, 4922, 4922, 1, 1, 0, 0, -3625.296, -5535.817, 33.391, 4.816, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+9,46158, 0, 4922, 4922, 1, 1, 0, 0, -3611.461, -5632.463, 29.439, 3.217, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+10,46158, 0, 4922, 4922, 1, 1, 0, 0, -3408.731, -5672.999, 36.501, 3.027, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+11,46158, 0, 4922, 4922, 1, 1, 0, 0, -3365.613, -5732.897, 49.497, 5.572, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+12,46158, 0, 4922, 4922, 1, 1, 0, 0, -3456.352, -5767.201, 33.338, 4.819, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+13,46158, 0, 4922, 4922, 1, 1, 0, 0, -3393.141, -5801.771, 53.034, 4.687, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+14,46158, 0, 4922, 4922, 1, 1, 0, 0, -3527.738, -5844.463, 20.391, 1.965, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+15,46158, 0, 4922, 4922, 1, 1, 0, 0, -3489.302, -5914.459, 33.678, 5.307, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+16,46158, 0, 4922, 4922, 1, 1, 0, 0, -3583.493, -5949.616, 17.751, 3.179, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+17,46158, 0, 4922, 4922, 1, 1, 0, 0, -3479.446, -5981.289, 38.013, 3.143, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+18,46158, 0, 4922, 4922, 1, 1, 0, 0, -3294.822, -5927.261, 114.97, 5.017, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+19,46158, 0, 4922, 4922, 1, 1, 0, 0, -3233.154, -5864.738, 113.53, 5.057, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+20,46158, 0, 4922, 4922, 1, 1, 0, 0, -3216.308, -6108.336, 96.491, 3.341, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1), 
(@GUID+21,46158, 0, 4922, 4922, 1, 1, 0, 0, -3176.732, -6227.234, 91.183, 5.466, 120, 10, 0, 0, 0, 1, 0, 0, 0, 0, 1); 

-- War Forage [questID 27750] and Another Maw to Feed [questID 28873] will now work correctly
UPDATE `gameobject_template` SET `data1` = 206289 WHERE `entry` IN (206289,206290,206291);

DELETE FROM `gameobject_loot_template` WHERE `entry` = 206289;
INSERT INTO `gameobject_loot_template` (`entry`,`item`,`reference`,`chance`,`questrequired`,`lootmode`,`groupid`,`mincount`,`maxcount`,`comment`) VALUES
(206289, 62324, 0, 100, 1, 1, 0, 1, 1, "Wildhammer Food Stores");

SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
DELETE FROM `gameobject` WHERE `id` IN (206289,206290,206291);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`) VALUES
(@GUID+1,206289, 0, 4922, 5502, 1, 1, -3486.84, -5020.13, 73.327, 0, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+2,206289, 0, 4922, 5502, 1, 1, -3438.21, -5033.19, 70.538, 0, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+3,206289, 0, 4922, 5502, 1, 1, -3318.36, -4881.84, 114.69, 0, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+4,206289, 0, 4922, 5502, 1, 1, -3311.7, -4850.23, 117.153, 4.032, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+5,206289, 0, 4922, 5502, 1, 1, -3343.77, -4836.41, 113.725, 0, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+6,206289, 0, 4922, 5502, 1, 1, -3302.51, -5131.45, 72.035, 5.271, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+7,206290, 0, 4922, 5502, 1, 1, -3465.08, -4989.73, 66.766, 0, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+8,206290, 0, 4922, 5502, 1, 1, -3489.96, -5014.7, 69.314, 0, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+9,206290, 0, 4922, 5502, 1, 1, -3472.78, -5035.45, 67.359, 2.199, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+10,206290, 0, 4922, 5502, 1, 1, -3317.95, -4866.21, 111.581, 3.473, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+11,206290, 0, 4922, 5502, 1, 1, -3300.23, -4866.09, 111.098, 0.663, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+12,206290, 0, 4922, 5502, 1, 1, -3351.65, -5120.29, 81.428, 3.595, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+13,206291, 0, 4922, 5502, 1, 1, -3468.07, -4990.96, 68.31, 5.027, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+14,206291, 0, 4922, 5502, 1, 1, -3452.68, -5010.44, 68.294, 5.027, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+15,206291, 0, 4922, 5502, 1, 1, -3484.4, -5029.44, 69.314, 5.69, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+16,206291, 0, 4922, 5502, 1, 1, -3333.64, -4849.23, 110.577, 3.543, 0, 0, 0, 1, 120, 255, 1, 15595), 
(@GUID+17,206291, 0, 4922, 5502, 1, 1, -3318.76, -4842.62, 112.58, 5.027, 0, 0, 0, 1, 120, 255, 1, 15595); 

-- Zaela [npcID 47671] will now spawn correctly
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` IN (47671,47691);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+1, 47671, 0, 4922, 5139, 1, 1, 33263, 0, -3496.03, -4357.03, 212.103, 4.32842, 120, 0, 0, 0, 0, 0, 0, 0, 0);

-- Precious Goods [questID 28090] [Horde] and Precious Goods [questID 28104] [Alliance] will work both correctly
UPDATE `gameobject_template` SET `flags` = 4, `data1` = 206674, `data8` = 28090 WHERE `entry` = 206674;
UPDATE `gameobject_template` SET `flags` = 4, `data1` = 206675, `data8` = 28104 WHERE `entry` = 206675;

DELETE FROM `gameobject_loot_template` WHERE `entry` IN (206674,206675);
INSERT INTO `gameobject_loot_template` (`entry`,`item`,`reference`,`chance`,`questrequired`,`lootmode`,`groupid`,`mincount`,`maxcount`,`comment`) VALUES
(206674, 62927, 0, 100, 1, 1, 0, 1, 1, "Twilight's Hammer Gatestone"),
(206675, 62927, 0, 100, 1, 1, 0, 1, 1, "Twilight's Hammer Gatestone");

SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
DELETE FROM `gameobject` WHERE `id` IN (206674,206675);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`) VALUES
(@GUID+1, 206674, 0, 4922, 5472, 1, 1, -3486.4, -3736.05, 67.305, -1.804, 0.0842528, 0.010684, -0.784454, 0.614344, 60, 100, 1, 0),
(@GUID+2, 206675, 0, 4922, 5472, 1, 1, -3489.69, -3783.72, 73.7, -0.61, -0.00291729, 0.0987902, -0.300435, 0.948668, 60, 100, 1, 0);

-- Signal the Attack [questID 27499] will work correctly
SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
DELETE FROM `gameobject` WHERE `id` = 301081;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`) VALUES
(@GUID+1, 301081, 0, 4922, 5472, 1, 1, -4343.76, -4578.34, 216.95, 2.662, 0, 0, 0.971406, 0.237427, 120, 0, 1, 0),
(@GUID+2, 301081, 0, 4922, 5472, 1, 1, -4574.96, -4669.19, 209.831, 3.549, 0, 0, 0.979337, -0.202237, 120, 0, 1, 0);

-- Dragonmaw Strangler [npcID 46851] will now use its abilities and work correctly
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 46851;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 46851 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(46851, 0, 0, 0, 23, 0, 100, 0, 32064, 0, 1000, 1000, 11, 32064, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dragonmaw Straggler - On Missing Aura - Cast Battle Shout"),
(46851, 0, 1, 0, 9, 0, 100, 0, 5, 30, 8000, 12000, 11, 22120, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Dragonmaw Straggler - On Range - Cast Charge");

-- Twilight Stormbender [npcID 47199] will now use its abilities and spawn correctly
UPDATE `creature_template` SET `faction` = 2326, `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 47199;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 47199;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1,47199, 0, 4922, 5493, 1, 1, 0, 1, -4020.06, -5559.62, 96.101, 0.327, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+2,47199, 0, 4922, 5493, 1, 1, 0, 1, -4027.58, -5512.51, 127.061, 0.614, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+3,47199, 0, 4922, 5493, 1, 1, 0, 1, -3941.27, -5564.2, 129.229, 5.578, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+4,47199, 0, 4922, 5493, 1, 1, 0, 1, -4018.78, -5611.67, 116.389, 3.536, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+5,47199, 0, 4922, 5493, 1, 1, 0, 1, -4081.295, -5475.64, 89.612, 5.976, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+6,47199, 0, 4922, 5493, 1, 1, 0, 1, -4057.602, -5672.853, 87.67, 0.151, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+7,47199, 0, 4922, 5493, 1, 1, 0, 1, -4082.668, -5686.851, 32.222, 0.583, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+8,47199, 0, 4922, 5493, 1, 1, 0, 1, -4010.998, -5495.051, 81.887, 3.466, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+9,47199, 0, 4922, 5493, 1, 1, 0, 1, -3985.011, -5487.026, 82.056, 5.825, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+10,47199, 0, 4922, 5493, 1, 1, 0, 1, -3931.167, -5495.024, 89.081, 2.134, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+11,47199, 0, 4922, 5493, 1, 1, 0, 1, -3929.622, -5531.443, 98.605, 5.399, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+12,47199, 0, 4922, 5493, 1, 1, 0, 1, -3894.3, -5549.005, 81.857, 4.543, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+13,47199, 0, 4922, 5493, 1, 1, 0, 1, -3882.991, -5609.149, 62.903, 1.087, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+14,47199, 0, 4922, 5493, 1, 1, 0, 1, -3919.609, -5592.626, 73.719, 1.45, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+15,47199, 0, 4922, 5493, 1, 1, 0, 1, -3943.34, -5577.063, 82.698, 1.399, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+16,47199, 0, 4922, 5493, 1, 1, 0, 1, -3994.967, -5618.998, 64.832, 1.619, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+17,47199, 0, 4922, 5493, 1, 1, 0, 1, -4012.477, -5649.305, 51.883, 3.58, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+18,47199, 0, 4922, 5493, 1, 1, 0, 1, -3960.43, -5644.678, 113.496, 2.395, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+19,47199, 0, 4922, 5493, 1, 1, 0, 1, -3994.864, -5684.368, 89.185, 1.696, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+20,47199, 0, 4922, 5493, 1, 1, 0, 1, -3957.213, -5709.823, 90.352, 2.296, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1); 

DELETE FROM `smart_scripts` WHERE `entryorguid` = 47199 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(47199, 0, 0, 0, 0, 0, 100, 0, 0, 0, 1500, 1500, 11, 88209, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Twilight Stormbender - In Combat - Cast Twilight Lightning Bolt"),
(47199, 0, 1, 0, 0, 0, 100, 0, 5000, 9000, 9000, 12000, 11, 88043, 96, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Twilight Stormbender - In Combat - Cast Static Charge"),
(47199, 0, 2, 0, 0, 0, 100, 0, 15000, 15000, 15000, 15000, 11, 53071, 64, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Twilight Stormbender - In Combat - Cast Thunderstorm");



/*-------------------------------------------------------------------*/
/*                          Wildhammer Clan                          */
/*-------------------------------------------------------------------*/
-- The Fighting Spirit [questID 27810] fully scripted
UPDATE `creature_template` SET `faction` = 2337, `unit_flags` = 33536 WHERE `entry` IN (46811,46812,46977);
UPDATE `creature_template` SET `faction` = 2339, `unit_flags` = 164610, `AIName` = 'SmartAI' WHERE `entry` = 46813;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12247;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(15, 12247, 0, 0, 0, 9, 0, 27810, 0, 0, 0, 0, "", "Mullan Gryphon Rider - Gossip Appear on Quest: The Fighting Spirit");

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature_emote` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` IN (46811,46813,46977));
DELETE FROM `creature` WHERE `id` IN (46811,46812,46813,46977);

INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1,46811, 0, 4922, 5489, 1, 1, 35283, 1, -4274.08, -5114.25, 26.436, 5.131, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+2,46812, 0, 4922, 5489, 1, 1, 35281, 1, -4273.38, -5116.18, 26.521, 1.902, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+3,46813, 0, 4922, 5489, 1, 1, 35284, 1, -4258.09, -5131.06, 26.561, 0.297, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+4,46813, 0, 4922, 5489, 1, 1, 35284, 1, -4262.77, -5081.77, 41.873, 4.398, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+5,46813, 0, 4922, 5489, 1, 1, 35285, 1, -4264.24, -5082.87, 41.862, 6.248, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+6,46813, 0, 4922, 5489, 1, 1, 35286, 1, -4274.51, -5130.25, 26.922, 5.358, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+7,46813, 0, 4922, 5489, 1, 1, 35282, 1, -4283.37, -5106.05, 27.171, 0.314, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+8,46813, 0, 4922, 5489, 1, 1, 35285, 1, -4273.58, -5131.28, 26.735, 2.356, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+9,46813, 0, 4922, 5489, 1, 1, 35284, 1, -4253.59, -5105.95, 19.949, 5.725, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+10,46813, 0, 4922, 5489, 1, 1, 35286, 1, -4276.197, -5140.465, 29.191, 1.272, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+11,46813, 0, 4922, 5489, 1, 1, 35284, 1, -4268.583, -5145.624, 27.034, 0.751, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+12,46813, 0, 4922, 5489, 1, 1, 35286, 1, -4293.072, -5125.793, 32.642, 0.144, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+13,46813, 0, 4922, 5489, 1, 1, 35286, 1, -4268.712, -5157.663, 26.572, 4.276, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+14,46813, 0, 4922, 5489, 1, 1, 35285, 1, -4254.239, -5162.807, 24.704, 6.059, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+15,46813, 0, 4922, 5489, 1, 1, 35285, 1, -4251.549, -5161.146, 24.472, 4.979, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+16,46813, 0, 4922, 5489, 1, 1, 35282, 1, -4261.433, -5145.625, 26.668, 1.179, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+17,46813, 0, 4922, 5489, 1, 1, 35285, 1, -4260.976, -5144.258, 26.592, 4.356, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+18,46813, 0, 4922, 5489, 1, 1, 35282, 1, -4255.474, -5148.753, 26.592, 1.575, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+19,46813, 0, 4922, 5489, 1, 1, 35286, 1, -4255.725, -5147.439, 26.593, 4.821, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+20,46977, 0, 4922, 5489, 1, 1, 35520, 0, -4278.909, -5139.652, 29.474, 1.203, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+21,46977, 0, 4922, 5489, 1, 1, 17697, 0, -4293.563, -5122.578, 33.061, 6.166, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595),
(@GUID+22,46977, 0, 4922, 5489, 1, 1, 35520, 0, -4257.001, -5137.051, 27.066, 4.712, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595), 
(@GUID+23,46977, 0, 4922, 5489, 1, 1, 35521, 0, -4276.681, -5115.571, 26.741, 5.428, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15595); 

INSERT INTO `creature_emote` ( `guid`, `emote`) VALUES
(@GUID+1, 1), 
(@GUID+2, 1), 
(@GUID+4, 37), 
(@GUID+5, 37), 
(@GUID+6, 37), 
(@GUID+8, 37), 
(@GUID+9, 333), 
(@GUID+13, 37), 
(@GUID+14, 37), 
(@GUID+15, 37), 
(@GUID+16, 37), 
(@GUID+17, 37), 
(@GUID+18, 37), 
(@GUID+19, 37);

DELETE FROM `creature_text` WHERE `entry` = 46813;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES 
(46813, 0, 0, "Them's DEFINITELY fightin' words!", 12, 0, 100, 5, 0, 0, "Mullan Gryphon Rider"),
(46813, 1, 0, "Fine! Fine. You win this one.", 12, 0, 100, 274, 0, 0, "Mullan Gryphon Rider"),
(46813, 2, 0, "The duel will begin in...", 41, 0, 100, 0, 0, 0, "Mullan Gryphon Rider"),
(46813, 3, 0, "3...", 41, 0, 100, 0, 0, 0, "Mullan Gryphon Rider"),
(46813, 4, 0, "2...", 41, 0, 100, 0, 0, 0, "Mullan Gryphon Rider"),
(46813, 5, 0, "1...", 41, 0, 100, 0, 0, 0, "Mullan Gryphon Rider");

DELETE FROM `gossip_menu` WHERE `entry` = 12247;
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(12247,122470);

DELETE FROM `gossip_menu_option` WHERE `menu_id` = 12247;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(12247, 0, 0, "Not backing out, are you?", 1, 1, 0, 0, 0, 0, "");

DELETE FROM `npc_text` WHERE `ID` = 122470;
INSERT INTO `npc_text` (`id`,`text0_0`,`text0_1`,`Probability0`,`text1_0`,`text1_1`,`Probability1`) VALUES
(122470,"Duglas send you over to get roughed up?","You look like you want a piece of me...",50,"Lookin' to scrap?","Lookin' for some punishment?",50);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 46813;
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` = 4681300;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(46813, 0, 0, 1, 62, 0, 100, 0, 12247, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Gossip Select - Close Gossip"),
(46813, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 48, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Link - Set Active"),
(46813, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Link - Remove Npc Flag"),
(46813, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Link - Store Target"),
(46813, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 3000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Link - Say Line 0"),
(46813, 0, 5, 0, 52, 0, 100, 0, 0, 46813, 0, 0, 1, 2, 2000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Text Over - Say Line 2"),
(46813, 0, 6, 0, 52, 0, 100, 0, 2, 46813, 0, 0, 1, 3, 1000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Text Over - Say Line 3"),
(46813, 0, 7, 0, 52, 0, 100, 0, 3, 46813, 0, 0, 1, 4, 1000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Text Over - Say Line 4"),
(46813, 0, 8, 0, 52, 0, 100, 0, 4, 46813, 0, 0, 1, 5, 1000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Text Over - Say Line 5"),
(46813, 0, 9, 10, 52, 0, 100, 0, 5, 46813, 0, 0, 42, 1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Text Over - Set Invincibility"),
(46813, 0, 10, 11, 61, 0, 100, 0, 0, 0, 0, 0, 19, 131842, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Link - Remove Unit Flag"),
(46813, 0, 11, 12, 61, 0, 100, 0, 0, 0, 0, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Link - Set Faction"),
(46813, 0, 12, 0, 61, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 40, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Link - Looking for Enemies"),
(46813, 0, 13, 0, 9, 0, 100, 0, 3, 5, 7000, 7000, 11, 9080, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Range - Cast Hamstring"),
(46813, 0, 14, 0, 0, 0, 100, 0, 5000, 9000, 5000, 9000, 11, 57846, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - In Combat - Cast Heroic Strike"),
(46813, 0, 15, 0, 0, 0, 100, 0, 12000, 12000, 12000, 12000, 11, 32736, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - In Combat - Cast Mortal Strike"),
(46813, 0, 16, 0, 0, 0, 100, 0, 15000, 15000, 15000, 15000, 11, 13730, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - In Combat - Cast Demoralizing Shout"),
(46813, 0, 17, 18, 2, 0, 100, 1, 0, 5, 0, 0, 33, 46813, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Health % - Kill Credit"),
(46813, 0, 18, 0, 61, 0, 100, 0, 0, 0, 0, 0, 80, 4681300, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Link - Call Timed Actionlist"),

(4681300, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 2, 2339, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Script - Set Faction"),
(4681300, 9, 1, 0, 0, 0, 100, 0, 2, 2, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Script - Evade"),
(4681300, 9, 2, 0, 0, 0, 100, 0, 1, 1, 0, 0, 18, 164610, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Script - Set Unit Flags"),
(4681300, 9, 3, 0, 0, 0, 100, 0, 3, 3, 0, 0, 1, 1, 5500, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Script - Say Line 1"),
(4681300, 9, 4, 0, 0, 0, 100, 0, 5500, 5500, 0, 0, 81, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mullan Gryphon Rider - On Script - Set Npc Flag");

-- Tear Them From the Sky! [questID 28280] fully scripted
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` = 48014;
UPDATE `creature_template` SET `faction` = 2305, `speed_walk` = 2.8, `speed_run` = 2, `VehicleId` = 1310, `InhabitType` = 4, `AIName` = 'SmartAI' WHERE `entry` = 48197;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17  AND `SourceEntry` = 89557;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(17, 0, 89557, 0, 0, 31, 1, 3, 48197, 0, 0, 0, "", "Shoulder-Mounted Drake-Dropper - Can be casted only on Dragonmaw Black Drake");

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature_path` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 48197);
DELETE FROM `waypoint_data` WHERE `id` IN (SELECT `guid` FROM `creature` WHERE `id` = 48197);
DELETE FROM `creature` WHERE `id` IN (48174,48197);

INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3210.841, -5093.277, 159.9793, 5.911845, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+2,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3215.729, -5000.645, 153.6233, 0.126991, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+3,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3235.743, -4971.396, 150.0003, 4.166745, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+4,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3077.857, -4983.717, 152.5273, 1.880125, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+5,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3163.417, -4958.326, 157.5263, 1.331281, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+6,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3115.376, -5048.923, 145.6833, 4.228531, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+7,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3137.751, -5020.279, 151.9863, 1.252043, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+8,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3133.401, -5043.071, 181.0913, 2.640271, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+9,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3159.783, -4988.899, 149.8513, 5.450016, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+10,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3177.129, -5059.774, 163.9543, 0.396585, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+11,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3136.372, -5006.629, 151.9863, 1.807435, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+12,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3165.917, -5051.865, 163.9543, 0.952389, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+13,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3199.491, -5095.844, 159.9793, 0.243946, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+14,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3204.097, -5000.901, 153.6233, 5.794881, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+15,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3153.411, -4997.751, 149.8513, 4.808385, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+16,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3121.521, -5057.951, 145.6833, 3.586654, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1), 
(@GUID+17,48197, 0, 4922, 5142, 1, 1, 30274, 0, -3142.321, -5036.771, 181.0913, 1.998402, 120, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1),
(@GUID+18,48174, 0, 4922, 5142, 1, 1, 0, 0, -3186.381, -5027.651, 120.6023, 2.373648, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1); 

INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID+1, @GUID+1),
(@GUID+2, @GUID+2),
(@GUID+3, @GUID+3),
(@GUID+4, @GUID+4),
(@GUID+5, @GUID+5),
(@GUID+6, @GUID+6),
(@GUID+7, @GUID+7),
(@GUID+8, @GUID+8),
(@GUID+9, @GUID+9),
(@GUID+10, @GUID+10),
(@GUID+11, @GUID+11),
(@GUID+12, @GUID+12),
(@GUID+13, @GUID+13),
(@GUID+14, @GUID+14),
(@GUID+15, @GUID+15),
(@GUID+16, @GUID+16),
(@GUID+17, @GUID+17);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 48197 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(48197, 0, 0, 0, 23, 0, 100, 0, 89643, 0, 0, 0, 75, 89643, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dragonmaw Black Drake - On Missing Aura - Add Aura"),
(48197, 0, 1, 0, 23, 0, 100, 0, 89645, 0, 10000, 10000, 75, 89645, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dragonmaw Black Drake - On Missing Aura - Add Aura"),
(48197, 0, 2, 0, 23, 0, 100, 0, 89643, 1, 0, 0, 2, 2305, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dragonmaw Black Drake - On Aura - Set Faction");

INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`) VALUES
(@GUID+1, 1, -3163.404, -5085.833, 159.9793),
(@GUID+1, 2, -3144.559, -5052.526, 159.9793),
(@GUID+1, 3, -3154.786, -5015.651, 159.9793),
(@GUID+1, 4, -3188.093, -4996.806, 159.9793),
(@GUID+1, 5, -3224.971, -5007.032, 159.9793),
(@GUID+1, 6, -3243.814, -5040.339, 159.9793),
(@GUID+1, 7, -3233.587, -5077.216, 159.9793),
(@GUID+1, 8, -3200.281, -5096.061, 159.9793),

(@GUID+2, 1, -3171.503, -5019.344, 153.6233),
(@GUID+2, 2, -3161.276, -5056.221, 153.6233),
(@GUID+2, 3, -3180.121, -5089.528, 153.6233),
(@GUID+2, 4, -3216.997, -5099.754, 153.6233),
(@GUID+2, 5, -3250.304, -5080.911, 153.6233),
(@GUID+2, 6, -3260.531, -5044.034, 153.6233),
(@GUID+2, 7, -3241.687, -5010.727, 153.6233),
(@GUID+2, 8, -3204.811, -5000.501, 153.6233),

(@GUID+3, 1, -3236.642, -5019.392, 150.0003),
(@GUID+3, 2, -3207.113, -5043.733, 150.0003),
(@GUID+3, 3, -3169.021, -5040.066, 150.0003),
(@GUID+3, 4, -3144.681, -5010.537, 150.0003),
(@GUID+3, 5, -3148.347, -4972.445, 150.0003),
(@GUID+3, 6, -3177.876, -4948.103, 150.0003),
(@GUID+3, 7, -3215.969, -4951.771, 150.0003),
(@GUID+3, 8, -3240.311, -4981.301, 150.0003),

(@GUID+4, 1, -3113.495, -4951.537, 152.5273),
(@GUID+4, 2, -3151.239, -4957.854, 152.5273),
(@GUID+4, 3, -3173.461, -4989.008, 152.5273),
(@GUID+4, 4, -3167.145, -5026.751, 152.5273),
(@GUID+4, 5, -3135.991, -5048.974, 152.5273),
(@GUID+4, 6, -3098.247, -5042.658, 152.5273),
(@GUID+4, 7, -3076.024, -5011.503, 152.5273),
(@GUID+4, 8, -3082.341, -4973.761, 152.5273),

(@GUID+5, 1, -3130.111, -4923.738, 157.5263),
(@GUID+5, 2, -3092.019, -4927.406, 157.5263),
(@GUID+5, 3, -3067.677, -4956.935, 157.5263),
(@GUID+5, 4, -3071.345, -4995.027, 157.5263),
(@GUID+5, 5, -3100.874, -5019.369, 157.5263),
(@GUID+5, 6, -3138.966, -5015.701, 157.5263),
(@GUID+5, 7, -3163.308, -4986.172, 157.5263),
(@GUID+5, 8, -3159.641, -4948.081, 157.5263),

(@GUID+6, 1, -3156.061, -5074.425, 145.6833),
(@GUID+6, 2, -3192.134, -5061.651, 145.6833),
(@GUID+6, 3, -3208.609, -5027.111, 145.6833),
(@GUID+6, 4, -3195.834, -4991.037, 145.6833),
(@GUID+6, 5, -3161.294, -4974.562, 145.6833),
(@GUID+6, 6, -3125.221, -4987.336, 145.6833),
(@GUID+6, 7, -3108.746, -5021.877, 145.6833),
(@GUID+6, 8, -3121.521, -5057.951, 145.6833),

(@GUID+7, 1, -3147.673, -4973.311, 151.9863),
(@GUID+7, 2, -3181.921, -4956.234, 151.9863),
(@GUID+7, 3, -3218.211, -4968.377, 151.9863),
(@GUID+7, 4, -3235.286, -5002.625, 151.9863),
(@GUID+7, 5, -3223.144, -5038.915, 151.9863),
(@GUID+7, 6, -3188.896, -5055.991, 151.9863),
(@GUID+7, 7, -3152.605, -5043.848, 151.9863),
(@GUID+7, 8, -3135.531, -5009.601, 151.9863),

(@GUID+8, 1, -3158.191, -5001.947, 181.0913),
(@GUID+8, 2, -3144.788, -4966.103, 181.0913),
(@GUID+8, 3, -3109.965, -4950.233, 181.0913),
(@GUID+8, 4, -3074.121, -4963.635, 181.0913),
(@GUID+8, 5, -3058.251, -4998.458, 181.0913),
(@GUID+8, 6, -3071.653, -5034.302, 181.0913),
(@GUID+8, 7, -3106.475, -5050.172, 181.0913),
(@GUID+8, 8, -3142.321, -5036.771, 181.0913),

(@GUID+9, 1, -3149.742, -5035.842, 149.8513),
(@GUID+9, 2, -3174.084, -5065.371, 149.8513),
(@GUID+9, 3, -3212.176, -5069.039, 149.8513),
(@GUID+9, 4, -3241.705, -5044.697, 149.8513),
(@GUID+9, 5, -3245.373, -5006.605, 149.8513),
(@GUID+9, 6, -3221.031, -4977.076, 149.8513),
(@GUID+9, 7, -3182.939, -4973.408, 149.8513),
(@GUID+9, 8, -3153.411, -4997.751, 149.8513),

(@GUID+10, 1, -3148.177, -5021.467, 163.9543),
(@GUID+10, 2, -3157.759, -4984.417, 163.9543),
(@GUID+10, 3, -3190.732, -4964.995, 163.9543),
(@GUID+10, 4, -3227.781, -4974.576, 163.9543),
(@GUID+10, 5, -3247.204, -5007.549, 163.9543),
(@GUID+10, 6, -3237.623, -5044.599, 163.9543),
(@GUID+10, 7, -3204.649, -5064.021, 163.9543),
(@GUID+10, 8, -3167.601, -5054.441, 163.9543),

(@GUID+11, 1, -3135.531, -5009.601, 151.9863),
(@GUID+11, 2, -3147.673, -4973.311, 151.9863),
(@GUID+11, 3, -3181.921, -4956.234, 151.9863),
(@GUID+11, 4, -3218.211, -4968.377, 151.9863),
(@GUID+11, 5, -3235.286, -5002.625, 151.9863),
(@GUID+11, 6, -3223.144, -5038.915, 151.9863),
(@GUID+11, 7, -3188.896, -5055.991, 151.9863),
(@GUID+11, 8, -3152.605, -5043.848, 151.9863),

(@GUID+12, 1, -3167.601, -5054.441, 163.9543),
(@GUID+12, 2, -3148.177, -5021.467, 163.9543),
(@GUID+12, 3, -3157.759, -4984.417, 163.9543),
(@GUID+12, 4, -3190.732, -4964.995, 163.9543),
(@GUID+12, 5, -3227.781, -4974.576, 163.9543),
(@GUID+12, 6, -3247.204, -5007.549, 163.9543),
(@GUID+12, 7, -3237.623, -5044.599, 163.9543),
(@GUID+12, 8, -3204.649, -5064.021, 163.9543),

(@GUID+13, 1, -3200.281, -5096.061, 159.9793),
(@GUID+13, 2, -3163.404, -5085.833, 159.9793),
(@GUID+13, 3, -3144.559, -5052.526, 159.9793),
(@GUID+13, 4, -3154.786, -5015.651, 159.9793),
(@GUID+13, 5, -3188.093, -4996.806, 159.9793),
(@GUID+13, 6, -3224.971, -5007.032, 159.9793),
(@GUID+13, 7, -3243.814, -5040.339, 159.9793),
(@GUID+13, 8, -3233.587, -5077.216, 159.9793),

(@GUID+14, 1, -3204.811, -5000.501, 153.6233),
(@GUID+14, 2, -3171.503, -5019.344, 153.6233),
(@GUID+14, 3, -3161.276, -5056.221, 153.6233),
(@GUID+14, 4, -3180.121, -5089.528, 153.6233),
(@GUID+14, 5, -3216.997, -5099.754, 153.6233),
(@GUID+14, 6, -3250.304, -5080.911, 153.6233),
(@GUID+14, 7, -3260.531, -5044.034, 153.6233),
(@GUID+14, 8, -3241.687, -5010.727, 153.6233),

(@GUID+15, 1, -3153.411, -4997.751, 149.8513),
(@GUID+15, 2, -3149.742, -5035.842, 149.8513),
(@GUID+15, 3, -3174.084, -5065.371, 149.8513),
(@GUID+15, 4, -3212.176, -5069.039, 149.8513),
(@GUID+15, 5, -3241.705, -5044.697, 149.8513),
(@GUID+15, 6, -3245.373, -5006.605, 149.8513),
(@GUID+15, 7, -3221.031, -4977.076, 149.8513),
(@GUID+15, 8, -3182.939, -4973.408, 149.8513),

(@GUID+16, 1, -3121.521, -5057.951, 145.6833),
(@GUID+16, 2, -3156.061, -5074.425, 145.6833),
(@GUID+16, 3, -3192.134, -5061.651, 145.6833),
(@GUID+16, 4, -3208.609, -5027.111, 145.6833),
(@GUID+16, 5, -3195.834, -4991.037, 145.6833),
(@GUID+16, 6, -3161.294, -4974.562, 145.6833),
(@GUID+16, 7, -3125.221, -4987.336, 145.6833),
(@GUID+16, 8, -3108.746, -5021.877, 145.6833),

(@GUID+17, 1, -3142.321, -5036.771, 181.0913),
(@GUID+17, 2, -3158.191, -5001.947, 181.0913),
(@GUID+17, 3, -3144.788, -4966.103, 181.0913),
(@GUID+17, 4, -3109.965, -4950.233, 181.0913),
(@GUID+17, 5, -3074.121, -4963.635, 181.0913),
(@GUID+17, 6, -3058.251, -4998.458, 181.0913),
(@GUID+17, 7, -3071.653, -5034.302, 181.0913),
(@GUID+17, 8, -3106.475, -5050.172, 181.0913);

DELETE FROM `creature_template_bytes` WHERE `entry` = 48197;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(48197, 0, 50331648);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 48197;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(48197, 65403, 0, 0);

DELETE FROM `vehicle_template_accessory` WHERE `entry` = 48197;
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`) VALUES
(48197, 48194, 0, 1, "Dragonmaw Black Drake", 7, 0);

-- Fight Like a Wildhammer [questID 27752], [questID 28861] and Total War [questID 27747], [questID 28872] will now work correctly
UPDATE `gameobject_template` SET `data0` = 86855, `data1` = 1, `data5` = 0, `AIName` = '' WHERE `entry` = 206195;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 48010;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1,48010, 0, 4922, 5142, 1, 1, 0, 1, -3181.29, -5061.47, 121.0683, 1.675516, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `creature_template_aura` WHERE `entry` = 48010;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(48010, 89279);

SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
DELETE FROM `gameobject` WHERE `id` = 206195;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`) VALUES
(@GUID+1,206195, 0, 4922, 5502, 1, 1, -3656.09, -4799.82, 81.069, -2.025, 0, 0, -0.848047, 0.529921, 120, 255, 1, 0), 
(@GUID+2,206195, 0, 4922, 5502, 1, 1, -3447.23, -5009.53, 66.902, -2.548, 0, 0, -0.956305, 0.292372, 120, 255, 1, 0), 
(@GUID+3,206195, 0, 4922, 5502, 1, 1, -3435.41, -5033.53, 67.191, -2.356, 0, 0, -0.923879, 0.382686, 120, 255, 1, 0), 
(@GUID+4,206195, 0, 4922, 5502, 1, 1, -3469.71, -4996.99, 66.589, -0.367, 0, 0, -0.182235, 0.983255, 120, 255, 1, 0), 
(@GUID+5,206195, 0, 4922, 5502, 1, 1, -3571.89, -4843.73, 86.378, -0.244, 0, 0, -0.121869, 0.992546, 120, 255, 1, 0), 
(@GUID+6,206195, 0, 4922, 5502, 1, 1, -3585.86, -4837.73, 86.891, -1.937, 0, 0, -0.824126, 0.566406, 120, 255, 1, 0), 
(@GUID+7,206195, 0, 4922, 5502, 1, 1, -3684.87, -4814.19, 80.954, -0.942, 0, 0, -0.45399, 0.891007, 120, 255, 1, 0), 
(@GUID+8,206195, 0, 4922, 5502, 1, 1, -3488.62, -5023.32, 69.314, -1.309, 0, 0, -0.608761, 0.793354, 120, 255, 1, 0), 
(@GUID+9,206195, 0, 4922, 5502, 1, 1, -3481.33, -4865.92, 89.927, 0.506, 0, 0, 0.25038, 0.968148, 120, 255, 1, 0), 
(@GUID+10,206195, 0, 4922, 5502, 1, 1, -3477.12, -4842.3, 89.58, 0.035, 0, 0, 0.0174522, 0.999848, 120, 255, 1, 0), 
(@GUID+11,206195, 0, 4922, 5502, 1, 1, -3314.93, -4852.3, 110.581, 2.478, 0, 0, 0.945518, 0.325568, 120, 255, 1, 0), 
(@GUID+12,206195, 0, 4922, 5502, 1, 1, -3286.88, -5174.79, 82.727, -2.391, 0, 0, -0.930417, 0.366502, 120, 255, 1, 0), 
(@GUID+13,206195, 0, 4922, 5502, 1, 1, -3318.56, -4880.59, 110.54, 1.466, 0, 0, 0.66913, 0.743145, 120, 255, 1, 0), 
(@GUID+14,206195, 0, 4922, 5502, 1, 1, -3481.09, -4811.78, 78.497, 0.087, 0, 0, 0.0436192, 0.999048, 120, 255, 1, 0), 
(@GUID+15,206195, 0, 4922, 5502, 1, 1, -3164.58, -5153.25, 110.278, -1.204, 0, 0, -0.566406, 0.824126, 120, 255, 1, 0), 
(@GUID+16,206195, 0, 4922, 5502, 1, 1, -3118.07, -5163.36, 91.273, -2.007, 0, 0, -0.843391, 0.5373, 120, 255, 1, 0), 
(@GUID+17,206195, 0, 4922, 5502, 1, 1, -3185.06, -5196.63, 100.017, -0.942, 0, 0, -0.45399, 0.891007, 120, 255, 1, 0), 
(@GUID+18,206195, 0, 4922, 5502, 1, 1, -3130.22, -5209.64, 101.812, -2.094, 0, 0, -0.866025, 0.500001, 120, 255, 1, 0), 
(@GUID+19,206195, 0, 4922, 5502, 1, 1, -3130.99, -5239.34, 99.462, 2.304, 0, 0, 0.913545, 0.406738, 120, 255, 1, 0), 
(@GUID+20,206195, 0, 4922, 5502, 1, 1, -3322.21, -5147.52, 78.192, -2.426, 0, 0, -0.936671, 0.35021, 120, 255, 1, 0), 
(@GUID+21,206195, 0, 4922, 5502, 1, 1, -3285.76, -5117.83, 67.423, -2.478, 0, 0, -0.945518, 0.325568, 120, 255, 1, 0), 
(@GUID+22,206195, 0, 4922, 5502, 1, 1, -3341.29, -5116.94, 79.727, -1.274, 0, 0, -0.594823, 0.803857, 120, 255, 1, 0), 
(@GUID+23,206195, 0, 4922, 4922, 1, 1, -3259.47, -4850, 99.992, -2.88, 0, 0, -0.991445, 0.130528, 120, 255, 1, 0), 
(@GUID+24,206195, 0, 4922, 5502, 1, 1, -3452.7, -4868.42, 90.854, -2.583, 0, 0, -0.961261, 0.27564, 120, 255, 1, 0), 
(@GUID+25,206195, 0, 4922, 5502, 1, 1, -3295.06, -4859.87, 111.086, -1.344, 0, 0, -0.622514, 0.782609, 120, 255, 1, 0), 
(@GUID+26,206195, 0, 4922, 5502, 1, 1, -3335.92, -4839.79, 110.282, -1.937, 0, 0, -0.824126, 0.566406, 120, 255, 1, 0); 

-- The Only Homes We Have [questID 27804] fully scripted
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `unit_flags` = 33587200, `AIName` = 'SmartAI', `InhabitType` = 4, `flags_extra` = 128 WHERE `entry` = 46849;
UPDATE `gameobject_template` SET `type` = 22, `data0` = 87272, `data1` = 1, `data2` = 0 WHERE `entry` = 206387;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 46849;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1,46849, 0, 4922, 5141, 1, 1, 0, 0, -4171.71, -5554.77, 30.517, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+2,46849, 0, 4922, 5141, 1, 1, 0, 0, -4121.12, -5579.95, 42.525, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+3,46849, 0, 4922, 5141, 1, 1, 0, 0, -4117.51, -5594.42, 37.04, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+4,46849, 0, 4922, 5141, 1, 1, 0, 0, -4159.13, -5559.84, 38.714, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+5,46849, 0, 4922, 5141, 1, 1, 0, 0, -4164.38, -5559.88, 39.424, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+6,46849, 0, 4922, 5141, 1, 1, 0, 0, -4156.72, -5571.65, 39.163, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+7,46849, 0, 4922, 5141, 1, 1, 0, 0, -4135.8, -5557.12, 38.215, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+8,46849, 0, 4922, 5141, 1, 1, 0, 0, -4133.87, -5603.83, 33.45, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+9,46849, 0, 4922, 5141, 1, 1, 0, 0, -4188.79, -5570.82, 28.355, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+10,46849, 0, 4922, 5141, 1, 1, 0, 0, -4127.01, -5568.04, 40.214, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+11,46849, 0, 4922, 5141, 1, 1, 0, 0, -4147.37, -5559.97, 40.538, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+12,46849, 0, 4922, 5141, 1, 1, 0, 0, -4116.71, -5590.77, 37.804, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+13,46849, 0, 4922, 5141, 1, 1, 0, 0, -4170.4, -5555.97, 30.614, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+14,46849, 0, 4922, 5141, 1, 1, 0, 0, -4136.24, -5557.01, 39.548, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+15,46849, 0, 4922, 5141, 1, 1, 0, 0, -4121.79, -5579.5, 40.919, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+16,46849, 0, 4922, 5141, 1, 1, 0, 0, -4185.07, -5574.9, 28.517, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+17,46849, 0, 4922, 5141, 1, 1, 0, 0, -4132.59, -5586.48, 43.505, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+18,46849, 0, 4922, 5141, 1, 1, 0, 0, -4191.89, -5571.44, 29.782, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+19,46849, 0, 4922, 5141, 1, 1, 0, 0, -4141.1, -5592.79, 41.913, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+20,46849, 0, 4922, 5141, 1, 1, 0, 0, -4140.52, -5591.85, 34.53, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+21,46849, 0, 4922, 5141, 1, 1, 0, 0, -4121.66, -5584.45, 38.221, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+22,46849, 0, 4922, 5141, 1, 1, 0, 0, -4166.47, -5562.33, 35.395, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+23,46849, 0, 4922, 5141, 1, 1, 0, 0, -4165.55, -5559.43, 38.739, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+24,46849, 0, 4922, 5141, 1, 1, 0, 0, -4159.84, -5561.58, 35.382, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+25,46849, 0, 4922, 5141, 1, 1, 0, 0, -4166.62, -5563.86, 35.549, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+26,46849, 0, 4922, 5141, 1, 1, 0, 0, -4124.63, -5569.2, 42.135, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+27,46849, 0, 4922, 5141, 1, 1, 0, 0, -4192.43, -5568.64, 28.009, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+28,46849, 0, 4922, 5141, 1, 1, 0, 0, -4185.48, -5573.42, 28.594, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+29,46849, 0, 4922, 5141, 1, 1, 0, 0, -4140.7, -5596.05, 42.066, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+30,46849, 0, 4922, 5141, 1, 1, 0, 0, -4135.48, -5603.99, 33.39, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+31,46849, 0, 4922, 5141, 1, 1, 0, 0, -4120.99, -5580.75, 40.868, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+32,46849, 0, 4922, 5141, 1, 1, 0, 0, -4159.67, -5560.61, 38.331, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+33,46849, 0, 4922, 5141, 1, 1, 0, 0, -4114.37, -5595.82, 39.148, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+34,46849, 0, 4922, 5141, 1, 1, 0, 0, -4157.94, -5570.65, 39.636, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+35,46849, 0, 4922, 5141, 1, 1, 0, 0, -4146.49, -5598.59, 38.431, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+36,46849, 0, 4922, 5141, 1, 1, 0, 0, -4125.56, -5566.13, 41.495, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+37,46849, 0, 4922, 5141, 1, 1, 0, 0, -4158.6, -5573.13, 38.376, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+38,46849, 0, 4922, 5141, 1, 1, 0, 0, -4138.27, -5578.89, 35.588, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+39,46849, 0, 4922, 5141, 1, 1, 0, 0, -4121.87, -5567.61, 44.677, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+40,46849, 0, 4922, 5141, 1, 1, 0, 0, -4169.78, -5555.71, 35.201, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+41,46849, 0, 4922, 5141, 1, 1, 0, 0, -4141.72, -5594.28, 42.096, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+42,46849, 0, 4922, 5141, 1, 1, 0, 0, -4136.65, -5556.8, 41.593, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+43,46849, 0, 4922, 5141, 1, 1, 0, 0, -4135.86, -5583.61, 35.967, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+44,46849, 0, 4922, 5141, 1, 1, 0, 0, -4189.54, -5570.15, 28.226, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+45,46849, 0, 4922, 5141, 1, 1, 0, 0, -4120.64, -5583.47, 38.775, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+46,46849, 0, 4922, 5141, 1, 1, 0, 0, -4138.56, -5584.1, 35.289, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+47,46849, 0, 4922, 5141, 1, 1, 0, 0, -4137.62, -5580.46, 36.785, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+48,46849, 0, 4922, 5141, 1, 1, 0, 0, -4113.55, -5594.53, 39.423, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+49,46849, 0, 4922, 5141, 1, 1, 0, 0, -4114.33, -5590.36, 40.442, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+50,46849, 0, 4922, 5141, 1, 1, 0, 0, -4164.97, -5563.18, 36.869, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+51,46849, 0, 4922, 5141, 1, 1, 0, 0, -4142.12, -5593.24, 34.811, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+52,46849, 0, 4922, 5141, 1, 1, 0, 0, -4146.47, -5559.51, 38.635, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+53,46849, 0, 4922, 5141, 1, 1, 0, 0, -4189.16, -5572.21, 29.376, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+54,46849, 0, 4922, 5141, 1, 1, 0, 0, -4161.39, -5558.9, 41.42, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+55,46849, 0, 4922, 5141, 1, 1, 0, 0, -4147.57, -5598.72, 36.188, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+56,46849, 0, 4922, 5141, 1, 1, 0, 0, -4119.38, -5581.17, 41.057, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+57,46849, 0, 4922, 5141, 1, 1, 0, 0, -4126.67, -5564.79, 40.828, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+58,46849, 0, 4922, 5141, 1, 1, 0, 0, -4118.84, -5593.44, 36.969, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+59,46849, 0, 4922, 5141, 1, 1, 0, 0, -4161.73, -5568.78, 37.067, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+60,46849, 0, 4922, 5141, 1, 1, 0, 0, -4165.5, -5561.99, 37.112, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+61,46849, 0, 4922, 5141, 1, 1, 0, 0, -4148.39, -5560.43, 41.439, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+62,46849, 0, 4922, 5141, 1, 1, 0, 0, -4139.76, -5592.93, 39.383, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+63,46849, 0, 4922, 5141, 1, 1, 0, 0, -4170.11, -5556.16, 34.093, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+64,46849, 0, 4922, 5141, 1, 1, 0, 0, -4194.09, -5572.58, 28.63, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+65,46849, 0, 4922, 5141, 1, 1, 0, 0, -4165.43, -5563.99, 35.936, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+66,46849, 0, 4922, 5141, 1, 1, 0, 0, -4114.14, -5598.09, 38.685, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+67,46849, 0, 4922, 5141, 1, 1, 0, 0, -4139.36, -5580.26, 35.448, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+68,46849, 0, 4922, 5141, 1, 1, 0, 0, -4126.25, -5568.16, 41.729, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+69,46849, 0, 4922, 5141, 1, 1, 0, 0, -4140.49, -5592.62, 36.483, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+70,46849, 0, 4922, 5141, 1, 1, 0, 0, -4146.94, -5598.05, 37.259, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+71,46849, 0, 4922, 5141, 1, 1, 0, 0, -4166.11, -5560.56, 37.431, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+72,46849, 0, 4922, 5141, 1, 1, 0, 0, -4121.38, -5581.99, 39.075, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+73,46849, 0, 4922, 5141, 1, 1, 0, 0, -4148.9, -5598.57, 33.089, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+74,46849, 0, 4922, 5141, 1, 1, 0, 0, -4111.97, -5592.53, 38.104, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+75,46849, 0, 4922, 5141, 1, 1, 0, 0, -4161.85, -5565.82, 37.278, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+76,46849, 0, 4922, 5141, 1, 1, 0, 0, -4141, -5595.47, 41.047, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+77,46849, 0, 4922, 5141, 1, 1, 0, 0, -4131.94, -5601.79, 35.179, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+78,46849, 0, 4922, 5141, 1, 1, 0, 0, -4187.84, -5572.75, 28.576, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+79,46849, 0, 4922, 5141, 1, 1, 0, 0, -4147.28, -5557.86, 38.811, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+80,46849, 0, 4922, 5141, 1, 1, 0, 0, -4124.14, -5564.22, 41.708, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+81,46849, 0, 4922, 5141, 1, 1, 0, 0, -4135.57, -5581.31, 37.993, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+82,46849, 0, 4922, 5141, 1, 1, 0, 0, -4134.17, -5587.72, 43.268, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+83,46849, 0, 4922, 5141, 1, 1, 0, 0, -4155.98, -5571.15, 40.591, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+84,46849, 0, 4922, 5141, 1, 1, 0, 0, -4148.67, -5599.15, 33.896, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+85,46849, 0, 4922, 5141, 1, 1, 0, 0, -4136.37, -5578.81, 37.513, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+86,46849, 0, 4922, 5141, 1, 1, 0, 0, -4141.03, -5593.8, 38.572, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+87,46849, 0, 4922, 5141, 1, 1, 0, 0, -4132.25, -5603.16, 33.659, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+88,46849, 0, 4922, 5141, 1, 1, 0, 0, -4171, -5554.72, 32.444, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+89,46849, 0, 4922, 5141, 1, 1, 0, 0, -4131.32, -5602.28, 33.866, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+90,46849, 0, 4922, 5141, 1, 1, 0, 0, -4159.01, -5571.31, 38.265, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+91,46849, 0, 4922, 5141, 1, 1, 0, 0, -4133.08, -5602.81, 34.751, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+92,46849, 0, 4922, 5141, 1, 1, 0, 0, -4160.25, -5561.73, 37.305, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+93,46849, 0, 4922, 5141, 1, 1, 0, 0, -4117.28, -5592.16, 38.017, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+94,46849, 0, 4922, 5141, 1, 1, 0, 0, -4133.84, -5586.85, 42.437, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+95,46849, 0, 4922, 5141, 1, 1, 0, 0, -4165.1, -5561.07, 38.34, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+96,46849, 0, 4922, 5141, 1, 1, 0, 0, -4135.33, -5602.7, 33.564, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+97,46849, 0, 4922, 5141, 1, 1, 0, 0, -4141.08, -5594.23, 36.274, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+98,46849, 0, 4922, 5141, 1, 1, 0, 0, -4117.78, -5592.61, 37.462, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+99,46849, 0, 4922, 5141, 1, 1, 0, 0, -4140.82, -5594.01, 40.42, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+100,46849, 0, 4922, 5141, 1, 1, 0, 0, -4138.37, -5582.42, 35.959, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+101,46849, 0, 4922, 5141, 1, 1, 0, 0, -4112.82, -5591.51, 38.143, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+102,46849, 0, 4922, 5141, 1, 1, 0, 0, -4121.95, -5580.25, 44.526, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+103,46849, 0, 4922, 5141, 1, 1, 0, 0, -4145.63, -5558.66, 38.429, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+104,46849, 0, 4922, 5141, 1, 1, 0, 0, -4167.08, -5560.77, 36.018, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+105,46849, 0, 4922, 5141, 1, 1, 0, 0, -4164.18, -5558.25, 39.829, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+106,46849, 0, 4922, 5141, 1, 1, 0, 0, -4168.31, -5560.2, 34.611, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+107,46849, 0, 4922, 5141, 1, 1, 0, 0, -4162.67, -5558.13, 40.805, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+108,46849, 0, 4922, 5141, 1, 1, 0, 0, -4190.71, -5573.11, 27.823, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+109,46849, 0, 4922, 5141, 1, 1, 0, 0, -4145.54, -5597.78, 40.311, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+110,46849, 0, 4922, 5141, 1, 1, 0, 0, -4170.42, -5557.09, 32.277, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+111,46849, 0, 4922, 5141, 1, 1, 0, 0, -4114.6, -5593.3, 39.701, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+112,46849, 0, 4922, 5141, 1, 1, 0, 0, -4124, -5566.16, 41.76, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+113,46849, 0, 4922, 5141, 1, 1, 0, 0, -4120.04, -5581.69, 39.541, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+114,46849, 0, 4922, 5141, 1, 1, 0, 0, -4114.26, -5591.97, 40.114, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+115,46849, 0, 4922, 5141, 1, 1, 0, 0, -4134.49, -5556, 36.809, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+116,46849, 0, 4922, 5141, 1, 1, 0, 0, -4159.38, -5562.72, 36.983, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+117,46849, 0, 4922, 5141, 1, 1, 0, 0, -4126.55, -5568.86, 39.142, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+118,46849, 0, 4922, 5141, 1, 1, 0, 0, -4126, -5565.31, 40.043, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+119,46849, 0, 4922, 5141, 1, 1, 0, 0, -4113.18, -5596.8, 38.836, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+120,46849, 0, 4922, 5141, 1, 1, 0, 0, -4165.57, -5562.55, 35.711, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+121,46849, 0, 4922, 5141, 1, 1, 0, 0, -4139.05, -5591.48, 39.673, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+122,46849, 0, 4922, 5141, 1, 1, 0, 0, -4123.16, -5566.85, 43.456, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+123,46849, 0, 4922, 5141, 1, 1, 0, 0, -4157.78, -5572.36, 38.692, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+124,46849, 0, 4922, 5141, 1, 1, 0, 0, -4135.52, -5555.57, 38.322, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+125,46849, 0, 4922, 5141, 1, 1, 0, 0, -4147.92, -5598.26, 35.076, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+126,46849, 0, 4922, 5141, 1, 1, 0, 0, -4160.66, -5570.27, 37.574, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+127,46849, 0, 4922, 5141, 1, 1, 0, 0, -4140.88, -5594.97, 33.771, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+128,46849, 0, 4922, 5141, 1, 1, 0, 0, -4158.55, -5563.54, 37.79, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+129,46849, 0, 4922, 5141, 1, 1, 0, 0, -4131.39, -5587.27, 42.854, 4.555, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1); 

SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
DELETE FROM `gameobject` WHERE `id` = 206387;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`) VALUES
(@GUID+1, 206387, 0, 0, 0, 1, 1, -4184.83, -5606.31, 25.433, 2.618, 0, 0, 0.965925, 0.258821, 10, 100, 1, 0),
(@GUID+2, 206387, 0, 0, 0, 1, 1, -4185.19, -5605.86, 25.418, -1.344, 0, 0, -0.622514, 0.782609, 10, 100, 1, 0),
(@GUID+3, 206387, 0, 0, 0, 1, 1, -4186.19, -5608.65, 25.172, -2.042, 0, 0, -0.85264, 0.522499, 10, 100, 1, 0),
(@GUID+4, 206387, 0, 0, 0, 1, 1, -4187.94, -5607.39, 25.047, -1.344, 0, 0, -0.622514, 0.782609, 10, 100, 1, 0),
(@GUID+5, 206387, 0, 0, 0, 1, 1, -4186.28, -5605.96, 26.186, 2.112, 0, 0, 0.870356, 0.492424, 10, 100, 1, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 46849 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(46849, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 75, 87252, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Firebeard's Patrol Fire Bunny - On Respawn - Add Aura"),
(46849, 0, 1, 2, 8, 0, 100, 1, 87250, 0, 0, 0, 33, 46849, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Firebeard's Patrol Fire Bunny - On Spellhit - Kill Credit"),
(46849, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Firebeard's Patrol Fire Bunny - On Link - Die");

-- Tempered in Elemental Flame [questID 28211] will now work correctly
SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
DELETE FROM `gameobject` WHERE `id` = 206952;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`VerifiedBuild`) VALUES
(@GUID+1,206952, 0, 4922, 5640, 1, 1, -2946.33, -4718.71, 152.168, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+2,206952, 0, 4922, 5640, 1, 1, -2977.06, -4698.91, 140.054, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+3,206952, 0, 4922, 5640, 1, 1, -2985.27, -4580.27, 143.318, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+4,206952, 0, 4922, 5640, 1, 1, -2963.86, -4529.31, 137.831, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+5,206952, 0, 4922, 5640, 1, 1, -2966.02, -4679.31, 137.896, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+6,206952, 0, 4922, 5640, 1, 1, -3003.27, -4699.83, 137.706, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+7,206952, 0, 4922, 5640, 1, 1, -2987.12, -4675.98, 136.224, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+8,206952, 0, 4922, 5640, 1, 1, -2960.74, -4664.19, 136.057, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+9,206952, 0, 4922, 5640, 1, 1, -2981.22, -4704.89, 140.703, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+10,206952, 0, 4922, 5640, 1, 1, -3000.11, -4694.48, 137.535, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+11,206952, 0, 4922, 5640, 1, 1, -2965.69, -4646.62, 137.043, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+12,206952, 0, 4922, 5640, 1, 1, -2970.15, -4654.08, 136.138, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+13,206952, 0, 4922, 4922, 1, 1, -2944.34, -4590.94, 138.774, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+14,206952, 0, 4922, 5640, 1, 1, -2939.69, -4644.34, 138.643, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+15,206952, 0, 4922, 5640, 1, 1, -2930.71, -4612.57, 141.519, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+16,206952, 0, 4922, 5640, 1, 1, -2904.52, -4725.79, 149.098, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+17,206952, 0, 4922, 5640, 1, 1, -2941.55, -4602.95, 138.966, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+18,206952, 0, 4922, 5640, 1, 1, -2922.32, -4650.68, 142.899, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+19,206952, 0, 4922, 5640, 1, 1, -3041.02, -4673.59, 139.484, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+20,206952, 0, 4922, 5640, 1, 1, -3051.41, -4657.17, 139.542, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+21,206952, 0, 4922, 5640, 1, 1, -3024.11, -4679.32, 142.114, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+22,206952, 0, 4922, 5640, 1, 1, -3027.13, -4685.66, 140.718, 0, 0, 0, 0, 1, 120, 100, 1, 0), 
(@GUID+23,206952, 0, 4922, 5640, 1, 1, -3024.74, -4633.19, 148.025, 0, 0, 0, 0, 1, 120, 100, 1, 0); 

DELETE FROM `gameobject_loot_template` WHERE `entry` = 206952;
INSERT INTO `gameobject_loot_template` (`entry`,`item`,`reference`,`chance`,`questrequired`,`lootmode`,`groupid`,`mincount`,`maxcount`,`comment`) VALUES
(206952, 63282, 0, 100, 1, 1, 0, 1, 1, "Tempered Spear");

-- Removing/Setting phasing on Twilight Highlands
UPDATE `creature` SET `phaseMask` = 1 WHERE `zoneId` = 4922;
UPDATE `gameobject` SET `phaseMask` = 1 WHERE `zoneId` = 4922;

UPDATE `creature` SET `phaseMask` = 2 WHERE `id` IN (43187,43190,43191,49567);
UPDATE `creature` SET `phaseMask` = 4 WHERE `id` IN (43189,43387,43394,43575,43576,43577,43941);
UPDATE `creature` SET `phaseMask` = 6 WHERE `id` IN (43193,43482);
UPDATE `creature` SET `phaseMask` = 8 WHERE `id` IN (43943,44024,44042);
UPDATE `creature` SET `phaseMask` = 12 WHERE `id` IN (42978,43580,43581);
UPDATE `creature` SET `phaseMask` = 14 WHERE `id` IN (42978);

UPDATE `gameobject` SET `phaseMask` = 4 WHERE `id` = 204876;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 25 AND `SourceGroup` = 4922;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`,`ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(25, 4922, 1, 0, 0, 16, 0, 946, 0, 0, 0, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 3 available to Horde"),
(25, 4922, 1, 0, 0, 16, 0, 2098253, 0, 0, 1, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 3 don't available to Alliance"),
(25, 4922, 1, 0, 0, 8, 0, 28849, 0, 0, 0, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 3 available on quest rewarded"),
(25, 4922, 1, 0, 0, 8, 0, 26608, 0, 0, 1, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 3 not more available on quest rewarded"),

(25, 4922, 2, 0, 0, 16, 0, 946, 0, 0, 0, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 5 available to Horde"),
(25, 4922, 2, 0, 0, 16, 0, 2098253, 0, 0, 1, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 5 don't available to Alliance"),
(25, 4922, 2, 0, 0, 8, 0, 26608, 0, 0, 0, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 5 available on quest rewarded"),
(25, 4922, 2, 0, 0, 28, 0, 26622, 0, 0, 1, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 5 not more available on quest completed"),
(25, 4922, 2, 0, 0, 8, 0, 26622, 0, 0, 1, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 5 not more available on quest rewarded"),

(25, 4922, 3, 0, 0, 16, 0, 946, 0, 0, 0, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 9 available to Horde"),
(25, 4922, 3, 0, 0, 16, 0, 2098253, 0, 0, 1, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 9 don't available to Alliance"),
(25, 4922, 3, 0, 0, 28, 0, 26622, 0, 0, 0, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 9 available on quest completed"),
(25, 4922, 3, 0, 0, 8, 0, 26830, 0, 0, 1, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 9 not more available on quest rewarded"),
(25, 4922, 3, 0, 1, 16, 0, 946, 0, 0, 0, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 9 available to Horde"),
(25, 4922, 3, 0, 1, 16, 0, 2098253, 0, 0, 1, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 9 don't available to Alliance"),
(25, 4922, 3, 0, 1, 8, 0, 26622, 0, 0, 0, 0, 0, "", "or Twilight Highlands: Dragonmaw Phase 9 available on quest rewarded"),
(25, 4922, 3, 0, 1, 8, 0, 26830, 0, 0, 1, 0, 0, "", "or Twilight Highlands: Dragonmaw Phase 9 not more available on quest rewarded"),

(25, 4922, 4, 0, 0, 16, 0, 946, 0, 0, 0, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 1 available to Horde"),
(25, 4922, 4, 0, 0, 16, 0, 2098253, 0, 0, 1, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 1 don't available to Alliance"),
(25, 4922, 4, 0, 0, 8, 0, 26830, 0, 0, 0, 0, 0, "", "Twilight Highlands: Dragonmaw Phase 1 available on quest rewarded");

DELETE FROM `phase_definitions` WHERE `zoneId` = 4922;
INSERT INTO `phase_definitions` (`zoneId`, `entry`, `phasemask`, `phaseId`, `terrainswapmap`, `flags`, `comment`) VALUES
(4922, 1, 3, 229, 736, 0, "Twilight Highlands: Dragonmaw Phase - Horde (Phase 2+1)"),
(4922, 2, 5, 229, 736, 0, "Twilight Highlands: Dragonmaw Phase - Horde (Phase 4+1)"),
(4922, 3, 9, 238, 736, 0, "Twilight Highlands: Dragonmaw Phase - Horde (Phase 8+1)"),
(4922, 4, 1, 0, 736, 0, "Twilight Highlands: Dragonmaw Phase - Horde (Phase 1)");

DELETE FROM `spell_area` WHERE `spell` IN (81010,84450) AND `area` = 5584;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(81010, 5584, 27784, 27787, 0, 2098253, 2, 1, 74, 1), -- Alliance
(81010, 5584, 27786, 27788, 0, 946, 2, 1, 74, 1); -- Horde

-- Master Mathias Shaw [npcID 47592] will now spawn correctly
UPDATE `creature_template` SET `faction` = 12, `npcflag` = 2, `unit_class` = 4, `unit_flags` = 33536 WHERE `entry` = 47592;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 47592;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1, 47592, 0, 4922, 5462, 1, 1, 0, 1, -3997.547, -3977.297, 177.982, 6.144, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1),
(@GUID+2, 47592, 0, 4922, 5461, 1, 1, 0, 1, -3520.195, -3809.729, 91.3821, 4.894, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);



/*-------------------------------------------------------------------*/
/*                  Earthen Ring - Twilight Highlands                */
/*-------------------------------------------------------------------*/
-- Earthcaller Torunscar [npcID 45332] will now spawn correctly
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `faction` = 2168, `npcflag` = 3, `unit_flags` = 33600, `spell1` = 79949 WHERE `entry` = 45332;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 45332;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1, 45332, 0, 4922, 5437, 1, 1, 0, 1, -2526.97, -4758.58, 180.565, 4.79965, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);

-- Earthcaller Yevaa [npcID 45362] will now spawn correctly
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `faction` = 2167, `unit_flags` = 295680, `spell1` = 79949 WHERE `entry` = 45362;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 45362;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1, 45362, 0, 4922, 5439, 1, 1, 0, 1, -2793.51, -4767.56, 193.692, 1.13628, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);

-- Earthcaller Yevaa [npcID 45386] will now spawn correctly
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `faction` = 2167, `unit_flags` = 33536, `spell1` = 79949 WHERE `entry` = 45386;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 45386;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1, 45386, 0, 4922, 5437, 1, 1, 0, 1, -2554.41, -4747.17, 180.741, 5.11381, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);

-- Earthcaller Yevaa [npcID 48059] will now spawn correctly
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `faction` = 2323, `unit_flags` = 33536, `spell1` = 79949 WHERE `entry` = 48059;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 48059;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1, 48059, 0, 4922, 5437, 1, 1, 0, 1, -2740.83, -5004.54, -127.062, 0.2967, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);

-- Water of Life [questID 27798] [Horde] and [questID 27719] [Alliance ]will now work correctly
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13,17) AND `SourceEntry` = 86499;

-- The Hammer of Twilight [npcID 46717] will now appear as it should
UPDATE `creature_template` SET `modelid1` = 35324, `modelid2` = 0, `minlevel` = 88, `maxlevel` = 88, `faction` = 7, `unit_flags` = 164610, `InhabitType` = 4, `flags_extra` = 0 WHERE `entry` = 46717;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 46717;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1, 46717, 0, 4922, 5584, 1, 1, 0, 1, -5248, -4829.98, 444.471, 1.02974, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `creature_template_aura` WHERE `entry` = 46717;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(46717, 87266);



/*-------------------------------------------------------------------*/
/*                     Earthen Ring - Vashjir                        */
/*-------------------------------------------------------------------*/
-- Captain Taylor [npcID 40690] will now spawn correctly
UPDATE `creature_template` SET `exp` = 3, `unit_flags` = 33280, `InhabitType` = 3 WHERE `entry` = 40690;

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 40690;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1, 40690, 0, 4815, 5051, 1, 1, 0, 1, -4485.43, 3821.93, -103.403, 3.29005, 120, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);

-- Tattered Treasure Map [itemID 53053] drop chance fixed
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `Id` = 25377;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 39918 AND `SourceEntry` = 53053;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(1, 39918, 53053, 0, 0, 2, 0, 53053, 1, 1, 1, 0, "", "Tattered Treasure Map drops only if you don't have it (check in bank as well)"),
(1, 39918, 53053, 0, 0, 9, 0, 25377, 0, 0, 1, 0, "", "Tattered Treasure Map drops only if quest is not taken"),
(1, 39918, 53053, 0, 0, 28, 0, 25377, 0, 0, 1, 0, "", "Tattered Treasure Map drops only if quest is not complete"),
(1, 39918, 53053, 0, 0, 8, 0, 25377, 0, 0, 1, 0, "", "Tattered Treasure Map drops only if quest is not rewarded");

DELETE FROM `creature_loot_template` WHERE `item` = 53053;
INSERT INTO `creature_loot_template` (`entry`,`item`,`reference`,`chance`,`questrequired`,`lootmode`,`groupid`,`mincount`,`maxcount`,`comment`) VALUES
(39918, 53053, 0, 9, 0, 1, 0, 1, 1, "Tattered Treasure Map");

-- Can't Start a Fire Without a Spark [questID 25602] will now have the correct requirements
UPDATE `quest_template` SET `PrevQuestId` = 25598 WHERE `Id` = 25602;
UPDATE `quest_template` SET `NextQuestId` = 0 WHERE `Id` = 25384;

-- Ophidophobia [questID 25459] will now have the correct requirements
UPDATE `quest_template` SET `PrevQuestId` = 25602 WHERE `Id` = 25459;

-- Crumpled Treasure Map [itemID 54345] drop chance fixed
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `Id` = 25467;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 40276 AND `SourceEntry` = 54345;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(1, 40276, 54345, 0, 0, 2, 0, 54345, 1, 1, 1, 0, "", "Crumpled Treasure Map drops only if you don't have it (check in bank as well)"),
(1, 40276, 54345, 0, 0, 9, 0, 25467, 0, 0, 1, 0, "", "Crumpled Treasure Map drops only if quest is not taken"),
(1, 40276, 54345, 0, 0, 28, 0, 25467, 0, 0, 1, 0, "", "Crumpled Treasure Map drops only if quest is not complete"),
(1, 40276, 54345, 0, 0, 8, 0, 25467, 0, 0, 1, 0, "", "Crumpled Treasure Map drops only if quest is not rewarded");

DELETE FROM `creature_loot_template` WHERE `item` = 54345;
INSERT INTO `creature_loot_template` (`entry`,`item`,`reference`,`chance`,`questrequired`,`lootmode`,`groupid`,`mincount`,`maxcount`,`comment`) VALUES
(40276, 54345, 0, 36, 0, 1, 0, 1, 1, "Crumpled Treasure Map");

-- Slippery Threat [questID 25220], Rundown [questID 25221], Crabby Patrons [questID 25360], Vengeful Heart [questID 25439], Fathom-Lord Zin'jatar [questID 25440], A Pearl of Wisdom [questID 25442] will now gives rep correctly on rewarded
UPDATE `quest_template` SET `RewardFactionId1` = 1135, `RewardFactionValue1` = 5 WHERE `Id` IN (25220,25221,25360,25439,25440,25442);

-- Luminescent Pearl [itemID 54614] drop chance fixed
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `Id` = 25442;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 40510 AND `SourceEntry` = 54614;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(1, 40510, 54614, 0, 0, 2, 0, 54614, 1, 1, 1, 0, "", "Luminescent Pearl drops only if you don't have it (check in bank as well)"),
(1, 40510, 54614, 0, 0, 9, 0, 25442, 0, 0, 1, 0, "", "Luminescent Pearl drops only if quest is not taken"),
(1, 40510, 54614, 0, 0, 28, 0, 25442, 0, 0, 1, 0, "", "Luminescent Pearl drops only if quest is not complete"),
(1, 40510, 54614, 0, 0, 8, 0, 25442, 0, 0, 1, 0, "", "Luminescent Pearl drops only if quest is not rewarded");

DELETE FROM `creature_loot_template` WHERE `item` = 54614;
INSERT INTO `creature_loot_template` (`entry`,`item`,`reference`,`chance`,`questrequired`,`lootmode`,`groupid`,`mincount`,`maxcount`,`comment`) VALUES
(40510, 54614, 0, 96, 0, 1, 0, 1, 1, "Luminescent Pearl");

-- Idra'kess Sentinel [npcID 41466] and Idra'kess Enchantress [npcID 41467] will now work correctly and use its abilities
UPDATE `creature_template` SET `minlevel` = 79, `maxlevel` = 81, `exp` = 2, `unit_class` = 1, `unit_flags` = 32768, `unit_flags2` = 2099200, `spell1` = 13730, `spell2` = 11972, `spell3` = 31731, `AIName` = 'SmartAI', `InhabitType` = 3 WHERE `entry` = 41466;
UPDATE `creature_template` SET `minlevel` = 79, `maxlevel` = 81, `exp` = 2, `unit_class` = 2, `unit_flags` = 32768, `unit_flags2` = 2099200, `spell1` = 34812, `spell2` = 11831, `spell3` = 9672, `spell4` = 77626, `AIName` = 'SmartAI', `InhabitType` = 3 WHERE `entry` = 41467;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (41466,41467);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(41466, 0, 0, 0, 0, 0, 100, 0, 7000, 11000, 7000, 11000, 11, 11972, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Idra'kess Sentinel - In Combat - Cast Shield Bash"),
(41466, 0, 1, 0, 0, 0, 100, 0, 0, 15000, 15000, 25000, 11, 13730, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Idra'kess Sentinel - In Combat - Cast Demoralizing Shout"),
(41466, 0, 2, 0, 2, 0, 100, 0, 0, 65, 20000, 25000, 11, 31731, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Idra'kess Sentinel - In Combat - Cast Shield Wall"),

(41467, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3000, 3000, 11, 9672, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Idra'kess Enchantress - In Combat - Cast Frostbolt"),
(41467, 0, 1, 0, 0, 0, 100, 0, 15000, 15000, 15000, 15000, 11, 11831, 64, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Idra'kess Enchantress - In Combat - Cast Frost Nova"),
(41467, 0, 2, 0, 0, 0, 100, 0, 12000, 20000, 12000, 20000, 11, 34812, 96, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Idra'kess Enchantress - In Combat - Cast Curse of Nazjatar");

-- Capture the Crab [questID 25909] [Alliance] and [questID 25989] [Horde] will now work correctly
UPDATE `creature_template` SET `maxlevel` = 81, `spell1` = 2649, `spell2` = 50245, `spell3` = 79175, `spell4` = 63900, `AIName` = 'SmartAI', `InhabitType` = 3 WHERE `entry` = 41520;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 41520;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 77682;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(17, 0, 77682, 0, 0, 31, 1, 3, 41520, 0, 0, 0, "", "Hurl Net - Implicit Target [Horde]"),
(17, 0, 77682, 0, 0, 9, 0, 25989, 0, 0, 0, 0, "", "Hurl Net only if quest taken [Horde]"),
(17, 0, 77682, 0, 1, 31, 1, 3, 41520, 0, 0, 0, "", "Hurl Net - Implicit Target [Alliance]"),
(17, 0, 77682, 0, 1, 9, 0, 25909, 0, 0, 0, 0, "", "Hurl Net only if quest taken [Alliance]"),
(18, 41520, 77684, 0, 0, 9, 0, 25989, 0, 0, 0, 0, "", "Capture the Crab [Horde]"),
(18, 41520, 77684, 0, 1, 9, 0, 25909, 0, 0, 0, 0, "", "Capture the Crab [Alliance]");

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 41520;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(41520, 77684, 1, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 41520 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(41520, 0, 0, 0, 0, 0, 100, 0, 7000, 9000, 12000, 16000, 11, 79175, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Deepseeker Crab - In Combat - Cast Slap & Chop"),
(41520, 0, 1, 2, 8, 0, 100, 1, 77682, 0, 0, 0, 2, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Deepseeker Crab - On Spellhit - Set Faction"),
(41520, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 81, 16777216, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Deepseeker Crab - On Link - Set Npc Flag"),
(41520, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 101, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Deepseeker Crab - On Link - Set Home Position"),
(41520, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 89, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Deepseeker Crab - On Link - Stop Random Movements"),
(41520, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 48, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Deepseeker Crab - On Link - Set Active: On"),
(41520, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 120000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Deepseeker Crab - Out of Combat - Despawn"),
(41520, 0, 7, 0, 73, 0, 100, 0, 0, 0, 0, 0, 41, 1500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Deepseeker Crab - On Spellclick - Despawn"),
(41520, 0, 8, 0, 11, 0, 100, 0, 0, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Deepseeker Crab - On Respawn - Set Active: Off");

-- Something Edible [questID 25595] will now work correctly
UPDATE `creature_template` SET `minlevel` = 81, `maxlevel` = 81, `faction` = 7, `unit_flags` = 32768, `spell1` = 79442, `AIName` = 'SmartAI', `InhabitType` = 2 WHERE `entry` = 40912;
UPDATE `quest_template` SET `RewardFactionId1` = 1135, `RewardFactionValue1` = 5 WHERE `Id` = 25595;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 40912 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(40912, 0, 0, 0, 0, 0, 100, 0, 7000, 9000, 9000, 12000, 11, 79442, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Snapjaw Grouper - In Combat - Cast Snapjaw");

-- Shelled Salvation [questID 25593] fully scripted
UPDATE `creature` SET `modelid` = 31561 WHERE `id` = 39745;
UPDATE `creature_template` SET `unit_flags` = 33536, `AIName` = 'SmartAI', `InhabitType` = 3 WHERE `entry` = 39729;
UPDATE `creature_template` SET `IconName` = 'LootAll', `exp` = 3, `faction` = 2028, `npcflag` = 16777216, `AIName` = 'SmartAI', `InhabitType` = 1 WHERE `entry` = 39745;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 39745;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 76350;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(17, 0, 76350, 0, 0, 31, 1, 3, 39729, 0, 0, 0, "", "Spiralung - Implicit Target [Horde]"),
(17, 0, 76350, 0, 0, 9, 0, 25593, 0, 0, 0, 0, "", "Spiralung usable only if quest taken [Horde]"),
(17, 0, 76350, 0, 0, 1, 1, 76350, 0, 0, 1, 0, "", "Spiralung usable only if the aura is not active on the target"),
(18, 39745, 76337, 0, 0, 9, 0, 25593, 0, 0, 0, 0, "", "Shelled Salvation [Horde]");

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 39729;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+1,39729, 0, 5146, 5144, 1, 1, 0, 0, -6656.75, 4340.98, -505.487, 1.41372, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+2,39729, 0, 5146, 5144, 1, 1, 0, 0, -6657.84, 4343.04, -503.23, 5.75959, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+3,39729, 0, 5146, 5144, 1, 1, 0, 0, -6655.86, 4343.98, -507.566, 4.39823, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+4,39729, 0, 5146, 5144, 1, 1, 0, 0, -6653.3, 4342.65, -508.266, 3.07178, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+5,39729, 0, 5146, 5144, 1, 1, 0, 0, -6742.64, 4293.07, -444.065, 0.855211, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+6,39729, 0, 5146, 5144, 1, 1, 0, 0, -6743.3, 4296.12, -445.778, 5.35816, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+7,39729, 0, 5146, 5144, 1, 1, 0, 0, -6833.28, 4232.83, -446.634, 4.10152, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+8,39729, 0, 5146, 5144, 1, 1, 0, 0, -6764.78, 4384.43, -446.301, 2.18166, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+9,39729, 0, 5146, 5144, 1, 1, 0, 0, -6767.63, 4388.76, -444.826, 5.044, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+10,39729, 0, 5146, 5144, 1, 1, 0, 0, -6767.32, 4467.76, -446.428, 2.67035, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+11,39729, 0, 5146, 5144, 1, 1, 0, 0, -6771.44, 4467.97, -445.441, 0.907571, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+12,39729, 0, 5146, 5144, 1, 1, 0, 0, -6769.58, 4471.04, -444.207, 4.69494, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+13,39729, 0, 5146, 5144, 1, 1, 0, 0, -6838.21, 4230.34, -446.519, 0.244346, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+14,39729, 0, 5146, 5144, 1, 1, 0, 0, -6883.68, 4147.04, -443.332, 4.67748, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+15,39729, 0, 5146, 5144, 1, 1, 0, 0, -6885.72, 4145.72, -445.005, 6.26573, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+16,39729, 0, 5146, 5144, 1, 1, 0, 0, -6925.49, 4072, -467.215, 3.87463, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+17,39729, 0, 5146, 5144, 1, 1, 0, 0, -6928.3, 4070, -467.507, 0.349066, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+18,39729, 0, 5146, 5144, 1, 1, 0, 0, -6992.85, 4001.63, -466.932, 5.65487, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+19,39729, 0, 5146, 5144, 1, 1, 0, 0, -6995.56, 4000.75, -465.07, 0.296706, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+20,39729, 0, 5146, 5144, 1, 1, 0, 0, -6985.13, 3839.66, -471.871, 4.83456, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+21,39729, 0, 5146, 5144, 1, 1, 0, 0, -6986.88, 3837.73, -470.447, 0.0872665, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+22,39729, 0, 5146, 5144, 1, 1, 0, 0, -6983.93, 3836.68, -471.932, 2.1293, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+23,39729, 0, 5146, 5144, 1, 1, 0, 0, -7019.13, 3752.52, -466.901, 1.06465, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+24,39729, 0, 5146, 5144, 1, 1, 0, 0, -7020.01, 3749.34, -462.729, 1.36136, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+25,39729, 0, 5146, 5144, 1, 1, 0, 0, -7021.6, 3750.31, -465.845, 0.837758, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+26,39729, 0, 5146, 5144, 1, 1, 0, 0, -6976.33, 3677.44, -466.301, 1.29154, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+27,39729, 0, 5146, 5144, 1, 1, 0, 0, -6976.2, 3683.08, -466.198, 4.57276, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+28,39729, 0, 5146, 5144, 1, 1, 0, 0, -6978.49, 3679.14, -466.425, 0.10472, 120, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 39729;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES 
(39729, 0, 0, "I thought I'd been left behind for sure.  Thanks for coming back for me!", 12, 0, 100, 1, 0, 0, "Nespirah Survivor"),
(39729, 0, 1, "Thank you, stranger! We're free!", 12, 0, 100, 1, 0, 0, "Nespirah Survivor"),
(39729, 0, 2, "HOORAY! HOORAY!", 12, 0, 100, 1, 0, 0, "Nespirah Survivor"),
(39729, 0, 3, "Yippee! We're saved!", 12, 0, 100, 1, 0, 0, "Nespirah Survivor"),
(39729, 0, 4, "You're a life saver, $c.", 12, 0, 100, 1, 0, 0, "Nespirah Survivor"),
(39729, 0, 5, "I owe you.  Big time.", 12, 0, 100, 1, 0, 0, "Nespirah Survivor"),
(39729, 0, 6, "I won't forget this.  Thank you.", 12, 0, 100, 1, 0, 0, "Nespirah Survivor"),
(39729, 0, 7, "I'm going to name my firstborn $n.", 12, 0, 100, 1, 0, 0, "Nespirah Survivor"),
(39729, 0, 8, "How many times is that that you've saved me today?  I lost count.", 12, 0, 100, 1, 0, 0, "Nespirah Survivor"),
(39729, 0, 9, "None left behind, eh?  You're a stand-up $r.", 12, 0, 100, 1, 0, 0, "Nespirah Survivor"),
(39729, 0, 10, "I could kiss you.  I'll spare you the shell-breath though.", 12, 0, 100, 1, 0, 0, "Nespirah Survivor");

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 39745;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(39745, 76337, 3, 0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (39729,39745);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(39729, 0, 0, 1, 8, 0, 100, 1, 76350, 0, 0, 0, 1, 0, 4000, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nespirah Survivor - On Spellhit - Say Line 0"),
(39729, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 33, 39729, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nespirah Survivor - On Link - Kill Credit"),
(39729, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nespirah Survivor - On Link - Set Orientation"),
(39729, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 48, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nespirah Survivor - On Link - Set Active: On"),
(39729, 0, 4, 5, 52, 0, 100, 0, 0, 39729, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, -6935.39, 4370.03, -16.38, 0, "Nespirah Survivor - On Link - Set Orientation"),
(39729, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 6000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nespirah Survivor - On Link - Despawn"),
(39729, 0, 6, 7, 11, 0, 100, 0, 0, 0, 0, 0, 28, 76350, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nespirah Survivor - On Respawn - Remove Aura"),
(39729, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 48, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nespirah Survivor - On Link - Set Active: Off"),

(39745, 0, 0, 1, 11, 0, 100, 0, 0, 0, 0, 0, 75, 74298, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spiralung - On Respawn - Add Aura"),
(39745, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 19, 33554432, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spiralung - On Link - Remove Unit Flags"),
(39745, 0, 2, 3, 73, 0, 100, 0, 0, 0, 0, 0, 18, 33554944, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spiralung - On Spellclick - Set Unit Flag"),
(39745, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spiralung - On Link - Despawn");

-- Kvaldir Marauder [npcID 39602] will now work correctly and use its abilities
UPDATE `creature_template` SET `unit_flags` = 32768, `unit_flags2` = 50333696, `dynamicflags` = 0, `AIName` = 'SmartAI', `InhabitType` = 3, `flags_extra` = 0 WHERE `entry` = 39602;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 39602 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(39602, 0, 0, 0, 9, 0, 100, 0, 3, 5, 2000, 2000, 11, 9080, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Kvaldir Marauder - On Range - Cast Hamstring"),
(39602, 0, 1, 0, 9, 0, 100, 0, 5, 30, 12000, 15000, 11, 78623, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Kvaldir Marauder - On Range - Cast Heroic Leap");

-- Kvaldir Pillager [npcID 41102] will now work correctly and use its abilities
UPDATE `creature_template` SET `unit_flags` = 32768, `dynamicflags` = 0, `AIName` = 'SmartAI', `InhabitType` = 3, `flags_extra` = 0 WHERE `entry` = 41102;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 41102 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(41102, 0, 0, 0, 9, 0, 100, 0, 10, 40, 2000, 2200, 11, 76881, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Kvaldir Pillager - On Range - Cast Throw Harpoon"),
(41102, 0, 1, 0, 9, 0, 100, 0, 5, 30, 9000, 12000, 11, 22120, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Kvaldir Pillager - On Range - Cast Charge"),
(41102, 0, 2, 0, 9, 0, 100, 0, 0, 4, 15000, 15000, 11, 37704, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Kvaldir Pillager - On Range - Cast Whirlwind");

-- Enormous Eel Egg [itemID 56812] drop chance fixed
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `Id` = 26090;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` IN (41925,41926) AND `SourceEntry` = 56812;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(1, 41925, 56812, 0, 0, 2, 0, 56812, 1, 1, 1, 0, "", "Enormous Eel Egg drops only if you don't have it (check in bank as well)"),
(1, 41925, 56812, 0, 0, 9, 0, 26090, 0, 0, 1, 0, "", "Enormous Eel Egg drops only if quest is not taken"),
(1, 41925, 56812, 0, 0, 28, 0, 26090, 0, 0, 1, 0, "", "Enormous Eel Egg drops only if quest is not complete"),
(1, 41925, 56812, 0, 0, 8, 0, 26090, 0, 0, 1, 0, "", "Enormous Eel Egg drops only if quest is not rewarded"),

(1, 41926, 56812, 0, 0, 2, 0, 56812, 1, 1, 1, 0, "", "Enormous Eel Egg drops only if you don't have it (check in bank as well)"),
(1, 41926, 56812, 0, 0, 9, 0, 26090, 0, 0, 1, 0, "", "Enormous Eel Egg drops only if quest is not taken"),
(1, 41926, 56812, 0, 0, 28, 0, 26090, 0, 0, 1, 0, "", "Enormous Eel Egg drops only if quest is not complete"),
(1, 41926, 56812, 0, 0, 8, 0, 26090, 0, 0, 1, 0, "", "Enormous Eel Egg drops only if quest is not rewarded");

DELETE FROM `creature_loot_template` WHERE `item` = 56812;
INSERT INTO `creature_loot_template` (`entry`,`item`,`reference`,`chance`,`questrequired`,`lootmode`,`groupid`,`mincount`,`maxcount`,`comment`) VALUES
(41925, 56812, 0, 7, 0, 1, 0, 1, 1, "Enormous Eel Egg"),
(41926, 56812, 0, 6, 0, 1, 0, 1, 1, "Enormous Eel Egg");

-- Gauging Success  [questID 25965] [Horde] [questID 25754] [Alliance] will now work correctly
UPDATE `creature_template` SET `minlevel` = 81, `maxlevel` = 81, `unit_flags` = 32768, `AIName` = 'SmartAI', `flags_extra` = 2097280, `InhabitType` = 4 WHERE `entry` IN (41303,41304);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` IN (41303,41304);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(22, 1, 41303, 0, 1, 28, 0, 25965, 2, 0, 1, 0, "", "Northwestern Terrace Credit - Event only if quest taken [Horde]"),
(22, 1, 41303, 0, 1, 9, 0, 25965, 0, 0, 0, 0, "", "Northwestern Terrace Credit - Event only if quest taken [Horde]"),
(22, 1, 41303, 0, 2, 28, 0, 25754, 2, 0, 1, 0, "", "Northwestern Terrace Credit - Event only if quest taken [Alliance]"),
(22, 1, 41303, 0, 2, 9, 0, 25754, 0, 0, 0, 0, "", "Northwestern Terrace Credit - Event only if quest taken [Alliance]"),
(22, 1, 41304, 0, 1, 28, 0, 25965, 1, 0, 1, 0, "", "Terrace Tunnel Credit - Event only if quest taken [Horde]"),
(22, 1, 41304, 0, 1, 9, 0, 25965, 0, 0, 0, 0, "", "Terrace Tunnel Credit - Event only if quest taken [Horde]"),
(22, 1, 41304, 0, 2, 28, 0, 25754, 1, 0, 1, 0, "", "Terrace Tunnel Credit - Event only if quest taken [Alliance]"),
(22, 1, 41304, 0, 2, 9, 0, 25754, 0, 0, 0, 0, "", "Terrace Tunnel Credit - Event only if quest taken [Alliance]");

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` IN (41303,41304);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+1, 41303, 0, 5144, 5090, 1, 1, 0, 0, -7104.902, 5153.819, -404.301, 1.998, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+2, 41304, 0, 5144, 5090, 1, 1, 0, 0, -6941.978, 5024.933, -393.666, 1.624, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID+3, 41304, 0, 5144, 5090, 1, 1, 0, 0, -6942.108, 5142.372, -398.571, 4.744, 120, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` IN (41303,41304);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES 
(41303, 0, 0, "The assault looks like it did almost no damage at all. They're already back in formation!", 41, 0, 100, 0, 0, 0, "Northwestern Terrace"),
(41304, 0, 0, "The naga priestesses look to be summoning a near endless stream of reinforcements!", 41, 0, 100, 0, 0, 0, "Terrace Tunnel");

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (41303,41304);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(41303, 0, 0, 1, 10, 0, 100, 0, 1, 40, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Northwestern Terrace Credit - On OOC LOS - Say Line 0"),
(41303, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 41303, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Northwestern Terrace Credit - On Link - Kill Credit"),

(41304, 0, 0, 1, 10, 0, 100, 0, 1, 40, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Terrace Tunnel Credit - On OOC LOS - Say Line 0"),
(41304, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 41304, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Terrace Tunnel Credit - On Link - Kill Credit");

-- A Better Vantage [questID 25955] [Horde] and [questID 25582] [Alliance] will now work correctly
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `unit_flags` = 32768, `AIName` = 'SmartAI', `flags_extra` = 2097280, `InhabitType` = 4 WHERE `entry` IN (40963,40964,40965);

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` IN (40963,40964,40965);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+1, 40963, 0, 5144, 5090, 1, 1, 0, 0, -6665.701, 4774.541, -606.242, 4.801, 120, 0, 0, 1, 0, 0, 0, 0, 0), 
(@GUID+2, 40964, 0, 5144, 5090, 1, 1, 0, 0, -6789.648, 5023.565, -546.811, 4.672, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID+3, 40965, 0, 5144, 5090, 1, 1, 0, 0, -7128.263, 4692.381, -557.095, 3.208, 120, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (40963,40964,40965);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(40963, 0, 0, 0, 60, 0, 100, 0, 0, 0, 0, 0, 33, 40963, 0, 0, 0, 0, 0, 17, 0, 100, 0, 0, 0, 0, 0, "Vashj'ir Gardens Credit - On Update - Kill Credit"),
(40964, 0, 0, 0, 60, 0, 100, 0, 0, 0, 0, 0, 33, 40964, 0, 0, 0, 0, 0, 17, 0, 100, 0, 0, 0, 0, 0, "Vashj'ir Underpass Credit - On Update - Kill Credit"),
(40965, 0, 0, 0, 60, 0, 100, 0, 0, 0, 0, 0, 33, 40965, 0, 0, 0, 0, 0, 17, 0, 100, 0, 0, 0, 0, 0, "Vashj'ir Southern Structures Credit - On Update - Kill Credit");

-- Losing Ground [questID 25967] [Horde] and [questID 25892] [Alliance] will now work correctly
UPDATE `creature_template` SET `exp` = 3, `unit_flags` = 164614, `AIName` = 'SmartAI' WHERE `entry` = 41562;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 41562;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(22, 1, 41562, 0, 0, 9, 0, 25967, 0, 0, 0, 0, "", "Northwestern Terrace Credit - Event only if quest taken [Horde]"),
(22, 1, 41562, 0, 1, 9, 0, 25892, 0, 0, 0, 0, "", "Northwestern Terrace Credit - Event only if quest taken [Alliance]");

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 41562;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+1, 41562, 0, 5144, 4967, 1, 1, 0, 1, -6997.35, 5070.87, -609.388, 3.211, 120, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `entry` = 41562;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES 
(41562, 0, 0, "They attacked while you were gone... the Captain fell fighting them off. The rest retreated to the cave, you should do the same.", 12, 0, 100, 1, 0, 0, "Injured Lookout");

DELETE FROM `smart_scripts` WHERE `entryorguid` = 41562 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(41562, 0, 0, 1, 10, 0, 100, 0, 1, 15, 0, 0, 1, 0, 5000, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Injured Lookout - On OoC LoS - Say Line 0"),
(41562, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 33, 41562, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Injured Lookout - On Link - Kill Credit"),
(41562, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 33, 41779, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Injured Lookout - On Link - Kill Credit"),
(41562, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Injured Lookout - On Link - Set Orientation"),
(41562, 0, 4, 0, 52, 0, 100, 0, 0, 41562, 0, 0, 66, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Injured Lookout - On Text Over - Set Orientation");

-- Fixed some cosmetic stuff in Vashj'ir now the area looks better
UPDATE `creature_template` SET `InhabitType` = 1, `flags_extra` = 2097152 WHERE `entry` = 48848;
UPDATE `creature` SET `spawndist` = 0, `MovementType` = 0 WHERE `id` IN (39638,41102,41106,41108,41249,41250,42549);
UPDATE `creature_template` SET `flags_extra` = 2097280 WHERE `entry` IN (40874,41155,41180,41745);
UPDATE `creature_template` SET `unit_flags` = 537133824 WHERE `entry` = 43983;

-- Here Fishie Fishie 2: Eel-Egg-Trick Boogaloo [questID 26091] [Horde] and The Brothers Digsong 2: Eel-Egg-Trick Boogaloo [questID 26021] [Alliance] will now work correctly
UPDATE `creature_template` SET `exp` = 3, `unit_flags` = 32832, `unit_flags2` = 2099200, `spell1` = 78516, `spell2` = 78279, `spell3` = 83088, `spell4` = 32739, `AIName` = 'SmartAI', `InhabitType` = 2, `flags_extra` = 2097152 WHERE `entry` = 41927;
UPDATE `creature_template` SET `unit_flags` = 33587968, `InhabitType` = 4, `flags_extra` = 2097280, `AIName` = 'SmartAI' WHERE `entry` IN (42007,42099);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `SourceEntry` IN (78514,78277);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(17, 0, 78514, 0, 0, 29, 0, 41927, 25, 0, 0, 0, "", "Summon Eel-splosive Device - Usable only nearby the target [Horde]"),
(17, 0, 78514, 0, 0, 29, 0, 42099, 50, 0, 1, 0, "", "Summon Eel-splosive Device - Not usable if already used [Horde]"),
(17, 0, 78277, 0, 0, 29, 0, 41927, 25, 0, 0, 0, "", "Summon Eel-splosive Device - Usable only nearby the target [Alliance]"),
(17, 0, 78277, 0, 0, 29, 0, 42007, 50, 0, 1, 0, "", "Summon Eel-splosive Device - Not usable if already used [Alliance]");

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id`=41927;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+1,41927, 0, 5145, 4974, 1, 1, 0, 0, -7091.49, 6590.1, -901.342, 0.584629, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+2,41927, 0, 5145, 4974, 1, 1, 0, 0, -7153.56, 6618.04, -910.755, 2.84259, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+3,41927, 0, 5145, 4974, 1, 1, 0, 0, -7053.56, 6509.5, -904.097, 5.62591, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+4,41927, 0, 5145, 4974, 1, 1, 0, 0, -7050.06, 6651.46, -927.032, 1.78833, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+5,41927, 0, 5145, 4974, 1, 1, 0, 0, -7149.34, 6724.02, -899.542, 5.25713, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+6,41927, 0, 5145, 4974, 1, 1, 0, 0, -6975.05, 6618.97, -919.615, 3.01521, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+7,41927, 0, 5145, 4974, 1, 1, 0, 0, -7046.32, 6637.99, -928.31, 3.35529, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+8,41927, 0, 5145, 4974, 1, 1, 0, 0, -6889.44, 6557.21, -903.178, 1.72367, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+9,41927, 0, 5145, 4974, 1, 1, 0, 0, -6891.08, 6591.98, -850.648, 2.56931, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+10,41927, 0, 5145, 4974, 1, 1, 0, 0, -6807.81, 6459.75, -853.118, 3.54273, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+11,41927, 0, 5145, 4974, 1, 1, 0, 0, -6683.41, 6474.96, -904.263, 5.0178, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+12,41927, 0, 5145, 4974, 1, 1, 0, 0, -6574.89, 6483.31, -931.721, 2.43766, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+13,41927, 0, 5145, 4974, 1, 1, 0, 0, -6375.2, 6370.22, -850.693, 3.02909, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+14,41927, 0, 5145, 4974, 1, 1, 0, 0, -6464.13, 6365.39, -904.263, 0.529614, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+15,41927, 0, 5145, 4974, 1, 1, 0, 0, -6405.42, 6424.2, -931.038, 1.92522, 60, 0, 0, 0, 0, 0, 0, 0, 0), 
(@GUID+16,41927, 0, 5145, 4974, 1, 1, 0, 0, -6324.25, 6364.79, -847.519, 2.98195, 60, 0, 0, 0, 0, 0, 0, 0, 0); 

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (41927,42007,42099);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(41927, 0, 0, 0, 0, 0, 100, 0, 2000, 8000, 7000, 11000, 11, 83088, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Devious Great-Eel - In Combat - Cast Slimy Skin"),
(41927, 0, 1, 0, 0, 0, 10, 0, 0, 0, 2000, 2000, 11, 32739, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Devious Great-Eel - In Combat - Cast Venomous Bite"),
(41927, 0, 2, 0, 0, 0, 100, 0, 9000, 11000, 9000, 11000, 11, 69203, 32, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Devious Great-Eel - In Combat - Cast Vicious Bite"),
(41927, 0, 3, 4, 38, 0, 100, 1, 11, 11, 0, 0, 11, 78279, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Devious Great-Eel - On Data - Cast Eel-splosion"),
(41927, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 33, 42007, 0, 0, 0, 0, 0, 17, 0, 40, 0, 0, 0, 0, 0, "Devious Great-Eel - On Data - Cast Eel-splosion"),
(41927, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 40, 0, 0, 0, 0, 0, 0, "Devious Great-Eel - On Link - Start Attacking"),

(42007, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 45, 11, 11, 0, 0, 0, 0, 19, 41927, 25, 0, 0, 0, 0, 0, "Egg-splosive Bunny (Alliance) - On Just Summoned - Send Data"),
(42099, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 45, 11, 11, 0, 0, 0, 0, 19, 41927, 25, 0, 0, 0, 0, 0, "Egg-splosive Bunny (Horde) - On Just Summoned - Send Data");

-- Environmental Awareness [questID 26122] [Horde] and Bio-Fuel [questID 26103] [Alliance] will now work correctly
UPDATE `creature_template` SET `InhabitType` = 2, `AIName` = 'SmartAI', `flags_extra` = 2097152 WHERE `entry` IN (42108,42112,42113);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `SourceEntry` = 78547;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(17, 0, 78547, 0, 0, 31, 1, 3, 42108, 0, 0, 0, "", "Extract Oil - Target A"),
(17, 0, 78547, 0, 0, 36, 1, 0, 0, 0, 1, 0, "", "Extract Oil - Target must be dead"),
(17, 0, 78547, 0, 1, 31, 1, 3, 42112, 0, 0, 0, "", "Extract Oil - Target B"),
(17, 0, 78547, 0, 1, 36, 1, 0, 0, 0, 1, 0, "", "Extract Oil - Target must be dead"),
(17, 0, 78547, 0, 2, 31, 1, 3, 42113, 0, 0, 0, "", "Extract Oil - Target C"),
(17, 0, 78547, 0, 2, 36, 1, 0, 0, 0, 1, 0, "", "Extract Oil - Target must be dead");

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (42108,42112,42113);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(42108, 0, 0, 1, 8, 0, 0, 1, 78547, 0, 0, 0, 56, 56818, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Seabrush Terrapin - On Spellhit - Add Item"),
(42108, 0, 1, 0, 61, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Seabrush Terrapin - On Link - Despawn"),
(42108, 0, 2, 0, 0, 0, 0, 0, 7000, 12000, 15000, 15000, 11, 79384, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Seabrush Terrapin - In Combat - Cast Sea Slam"),

(42112, 0, 0, 1, 8, 0, 0, 1, 78547, 0, 0, 0, 56, 56819, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Scourgut Remora - On Spellhit - Add Item"),
(42112, 0, 1, 0, 61, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Scourgut Remora - On Link - Despawn"),
(42112, 0, 2, 0, 0, 0, 0, 0, 5000, 7000, 5000, 7000, 11, 79490, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Scourgut Remora - In Combat - Cast Diseased Bite"),
(42112, 0, 3, 0, 9, 0, 0, 0, 5, 30, 9000, 12000, 11, 79449, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Scourgut Remora - On Range - Cast Body Slam"),

(42113, 0, 0, 1, 8, 0, 0, 1, 78547, 0, 0, 0, 56, 56820, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Spinescale Hammerhead - On Spellhit - Add Item"),
(42113, 0, 1, 0, 61, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spinescale Hammerhead - On Link - Despawn"),
(42113, 0, 2, 0, 0, 0, 0, 0, 7000, 12000, 15000, 15000, 11, 79384, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Spinescale Hammerhead - In Combat - Cast Sea Slam");

-- Debriefing [questID 26007] will now work correctly
UPDATE `creature_template` SET `gossip_menu_id` = 11555, `npcflag` = 3, `unit_flags` = 164610, `AIName` = 'SmartAI' WHERE `entry` = 41885;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11555;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(15, 11555, 0, 0, 0, 9, 0, 26007, 0, 0, 0, 0, "", "Gurrok - Gossip Appear on Quest: Debriefing [Horde]");

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` IN (41324,41340,41341,41344,41345,41346,41347,41863,41885);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1,41340, 0, 4815, 5058, 1, 1, 0, 1, -5136.17, 3283.01, -118.672, 3.108, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+2,41341, 0, 4815, 5058, 1, 1, 0, 1, -5138.93, 3281.58, -118.778, 5.341, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+3,41344, 0, 4815, 5058, 1, 1, 0, 1, -5138.36, 3271.63, -118.44, 1.082, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+4,41345, 0, 4815, 5058, 1, 1, 0, 1, -5140.87, 3275.99, -118.57, 0.908, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+5,41346, 0, 4815, 5058, 1, 1, 0, 1, -5139.79, 3273.42, -118.493, 0.908, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+6,41347, 0, 4815, 5058, 1, 1, 0, 1, -5128.43, 3280.5, -118.202, 3.194, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+7,41885, 0, 4815, 5058, 1, 1, 0, 1, -5136.71, 3280.03, -118.637, 2.526, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1); 

DELETE FROM `creature_template_bytes` WHERE `entry` IN (41324,41340,41863,41885);
INSERT INTO `creature_template_bytes` (`entry`,`index`,`bytes`) VALUES
(41340, 0, 1),
(41885, 0, 1);

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (11555,11557,11558,11559,11560,11562);
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(11555, 0, 0, "Tell me your name, orc.", 1, 3, 11557, 0, 0, 0, ""),
(11557, 0, 0, "How did you get down here?", 1, 3, 11558, 0, 0, 0, ""),
(11558, 0, 0, "Tell us about your captors, Gurrok.", 1, 3, 11560, 0, 0, 0, ""),
(11559, 0, 0, "Did you see Nazgrim and his troops?", 1, 3, 11562, 0, 0, 0, ""),
(11560, 0, 0, "How were you able to get away?", 1, 3, 11559, 0, 0, 0, ""),
(11562, 0, 0, "What is there to report of these beasts, Gurrok? How do we defeat them?", 1, 3, 11561, 0, 0, 0, "");

DELETE FROM `smart_scripts` WHERE `entryorguid` = 41885 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(41885, 0, 0, 0, 62, 0, 100, 0, 11562, 0, 0, 0, 33, 41885, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Gurrok - On Gossip Select - Kill Credit");

-- Debriefing [questID 25824] will now work correctly
UPDATE `creature_template` SET `gossip_menu_id` = 11489, `npcflag` = 3, `unit_flags` = 164610, `AIName` = 'SmartAI' WHERE `entry` = 41340;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11489;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(15, 11489, 0, 0, 0, 9, 0, 25824, 0, 0, 0, 0, "", "Private Pollard - Gossip Appear on Quest: Debriefing [Alliance]");

DELETE FROM `gossip_menu` WHERE `entry` IN (11489,51000,51001,51002,51003,51004,51005);
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(11489,16033),
(51000,16061),
(51001,16062),
(51002,16063),
(51003,16064),
(51004,16066),
(51005,16067);

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (11489,51000,51001,51002,51003,51004);
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(11489, 0, 0, "Who are you, friend?", 1, 3, 51000, 0, 0, 0, ""),
(51000, 0, 0, "How did you get down here?", 1, 3, 51001, 0, 0, 0, ""),
(51001, 0, 0, "What can you tell me about your captors?", 1, 3, 51002, 0, 0, 0, ""),
(51002, 0, 0, "How did you escape, Pollard?", 1, 3, 51003, 0, 0, 0, ""),
(51003, 0, 0, "Did you see Captain Taylor and his men?", 1, 3, 51004, 0, 0, 0, ""),
(51004, 0, 0, "Are there any weaknesses we can exploit? Any holes in the naga defenses?", 1, 3, 11561, 0, 0, 0, "");

DELETE FROM `smart_scripts` WHERE `entryorguid` = 41340 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(41340, 0, 0, 0, 62, 0, 100, 0, 51004, 0, 0, 0, 33, 41340, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Private Pollard - On Gossip Select - Kill Credit");

-- Art of Attraction [questID 25537] will now work correctly
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `SourceEntry` = 75868;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(17, 0, 75868, 0, 0, 29, 0, 40654, 10, 0, 0, 0, "", "Anemone Chemical Extraction usable only near the objective");

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 40654;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1,40654, 0, 5144, 4963, 1, 1, 0, 1, -6482.65, 4472.03, -611.451, 3.438, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+2,40654, 0, 5144, 4963, 1, 1, 0, 1, -6479.88, 4457.89, -613.689, 3.211, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+3,40654, 0, 5144, 4963, 1, 1, 0, 1, -6480.13, 4468.15, -625.207, 3.351, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+4,40654, 0, 5144, 4963, 1, 1, 0, 1, -6472.03, 4443.48, -662.022, 3.7, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+5,40654, 0, 5144, 4963, 1, 1, 0, 1, -6472.91, 4439.94, -641.212, 3.334, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+6,40654, 0, 5144, 4963, 1, 1, 0, 1, -6532.81, 4322.96, -564.243, 2.426, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+7,40654, 0, 5144, 4963, 1, 1, 0, 1, -6525.63, 4337.38, -573.817, 2.618, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+8,40654, 0, 5144, 4963, 1, 1, 0, 1, -6526.56, 4342.94, -560.365, 2.618, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+9,40654, 0, 5144, 4963, 1, 1, 0, 1, -6365.06, 4611.4, -655.359, 2.077, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+10,40654, 0, 5144, 4963, 1, 1, 0, 1, -6528.77, 4326.48, -597.586, 2.583, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+11,40654, 0, 5144, 4961, 1, 1, 0, 1, -6244.56, 4158.22, -470.193, 3.386, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+12,40654, 0, 5144, 4963, 1, 1, 0, 1, -6255.19, 4168.73, -469.183, 4.171, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+13,40654, 0, 5144, 4963, 1, 1, 0, 1, -6250.72, 4167.28, -482.967, 3.787, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+14,40654, 0, 5144, 4963, 1, 1, 0, 1, -6219.3, 4581.84, -665.349, 0.052, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+15,40654, 0, 5144, 4963, 1, 1, 0, 1, -6290.16, 4202.04, -518.756, 4.852, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+16,40654, 0, 5144, 4963, 1, 1, 0, 1, -6262.85, 4389.1, -624.579, 0, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+17,40654, 0, 5144, 4963, 1, 1, 0, 1, -6272.17, 4204.87, -534.448, 4.224, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+18,40654, 0, 5144, 4963, 1, 1, 0, 1, -6264.7, 4247.14, -562.678, 0.401, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+19,40654, 0, 5144, 4963, 1, 1, 0, 1, -6277.2, 4264.4, -589.11, 6.196, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+20,40654, 0, 5144, 4963, 1, 1, 0, 1, -6212.17, 4578.85, -649.87, 0.157, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+21,40654, 0, 5144, 4963, 1, 1, 0, 1, -6189.81, 4580.99, -618.455, 6.231, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+22,40654, 0, 5144, 4963, 1, 1, 0, 1, -6245.68, 4395.07, -597.153, 6.213, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+23,40654, 0, 5144, 4963, 1, 1, 0, 1, -6198.12, 4505.5, -580.013, 5.847, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+24,40654, 0, 5144, 4963, 1, 1, 0, 1, -6200.57, 4493.72, -591.262, 0.07, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+25,40654, 0, 5144, 4963, 1, 1, 0, 1, -6197.11, 4489.28, -577.817, 6.266, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+26,40654, 0, 5144, 4962, 1, 1, 0, 1, -6413.47, 4248.93, -630.774, 4.922, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+27,40654, 0, 5144, 4962, 1, 1, 0, 1, -6415.37, 4241.84, -593.138, 4.643, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+28,40654, 0, 5144, 4962, 1, 1, 0, 1, -6399.28, 4242.57, -595.373, 4.381, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+29,40654, 0, 5144, 4963, 1, 1, 0, 1, -6264.06, 4236.58, -578.365, 0.524, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+30,40654, 0, 5144, 4963, 1, 1, 0, 1, -6258, 4234.33, -565.391, 0.838, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+31,40654, 0, 5144, 4963, 1, 1, 0, 0, -6224.525, 4235.704, -523.086, 6.276, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+32,40654, 0, 5144, 4963, 1, 1, 0, 0, -6220.927, 4222.371, -534.943, 0.263, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+33,40654, 0, 5144, 4963, 1, 1, 0, 0, -6215.091, 4221.057, -520.446, 6.138, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+34,40654, 0, 5144, 4963, 1, 1, 0, 0, -6523.065, 4337.54, -610.448, 3.277, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+35,40654, 0, 5144, 4963, 1, 1, 0, 0, -6410.598, 4243.713, -608.383, 4.266, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+36,40654, 0, 5144, 4963, 1, 1, 0, 0, -6378.977, 4604.974, -637.466, 1.152, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+37,40654, 0, 5144, 4963, 1, 1, 0, 0, -6358.68, 4619.721, -665.779, 2.441, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1), 
(@GUID+38,40654, 0, 5144, 4963, 1, 1, 0, 0, -6358.87, 4624.65, -650.108, 2.646, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1); 

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 40654;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(40654, 0, 0, 1, 8, 0, 100, 1, 75868, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Anemone Gas Bunny - On Spellhit - Despawn"),
(40654, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Anemone Gas Bunny - On Link - Die"),
(40654, 0, 2, 0, 23, 0, 100, 0, 75850, 0, 0, 0, 75, 75850, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Anemone Gas Bunny - On Missing Aura - Add Aura");

-- A Distracting Scent [questID 25215] will now work correctly
UPDATE `creature_template` SET `npcflag` = 16777216, `faction` = 7, `unit_flags` = 537035522, `unit_flags2` = 34817, `dynamicflags` = 32, `InhabitType` = 3, `AIName` = 'SmartAI' WHERE `entry` = 39911;
UPDATE `creature_template` SET `InhabitType` = 4, `flags_extra` = 2097280 WHERE `entry` = 40654;
UPDATE `creature_template` SET `faction` = 35, `unit_flags` = 537035522, `unit_flags2` = 2049, `dynamicflags` = 32, `InhabitType` = 3, `speed_run` = 0.8, `AIName` = 'SmartAI' WHERE `entry` = 40847;
UPDATE `quest_template` SET `RewardFactionId1` = 1135, `RewardFactionValue1` = 5 WHERE `Id` = 25215;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 39911 AND `SourceEntry` = 76193;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(18, 39911, 76193, 0, 0, 9, 0, 25215, 0, 0, 0, 0, "", "Dead Zin'jatar Raider clickable only during the quest");

SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
DELETE FROM `creature` WHERE `id` = 40654 AND `spawntimesecs` = 123;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`,`flags_extra`,`VerifiedBuild`) VALUES
(@GUID+1, 40654, 0, 5144, 4963, 1, 1, 0, 0, -6306.49, 4248.27, -490.786, 5.709, 123, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 39911;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(39911, 76193, 1, 0);

DELETE FROM `smart_scripts` WHERE `comment` = "Anemone Gas Bunny";
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (39911,40847);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(-(@GUID+1), 0, 0, 0, 60, 0, 100, 0, 0, 0, 0, 0, 45, 13, 13, 0, 0, 0, 0, 9, 40847, 0, 100, 0, 0, 0, 0, "Anemone Gas Bunny - On Update - Send Data"),

(39911, 0, 0, 1, 11, 0, 100, 0, 0, 0, 0, 0, 19, 33554432, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Respawn - Remove Unitflag"),
(39911, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 28, 86877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Link - Remove Aura"),
(39911, 0, 2, 3, 73, 0, 100, 0, 0, 0, 0, 0, 18, 570458112, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Spellclick - Set Unitflags"),
(39911, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 75, 86877, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Link - Add Aura"),
(39911, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Link - Despawn"),

(40847, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Just Summoned - Store Target"),
(40847, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 86, 84171, 2, 12, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Link - Cross Cast Rope Beam"),
(40847, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 29, 4, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Link - Follow"),
(40847, 0, 3, 4, 38, 0, 100, 1, 13, 13, 0, 0, 33, 39911, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Data - Kill Credit"),
(40847, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 18, 570589954, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Link - Set Unit Flags"),
(40847, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 3, 0, 11686, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Link - Set Model"),
(40847, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 28, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Link - Remove Auras"),
(40847, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Link - Despawn"),
(40847, 0, 8, 0, 23, 0, 100, 0, 83159, 0, 0, 0, 75, 83159, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dead Zin'jatar Raider - On Missing Aura - Add Aura");

-- Narshola Ward [objectID 203185] will now spawn correctly
SET @GUID = (SELECT MAX(`guid`) FROM `gameobject`);
DELETE FROM `gameobject` WHERE `id` = 203185;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(@GUID+1,203185, 0, 1, 1, -7330.03, 4815.77, -426.723, -0.855211, 0, 0, -0.414693, 0.909962, 120, 255, 1), 
(@GUID+2,203185, 0, 1, 1, -7105.33, 5220.44, -426.723, -1.32645, 0, 0, -0.615661, 0.788011, 120, 255, 1), 
(@GUID+3,203185, 0, 1, 1, -7185.8, 4871.79, -426.724, 2.05949, 0, 0, 0.857167, 0.515038, 120, 255, 1), 
(@GUID+4,203185, 0, 1, 1, -6838.45, 5214.18, -426.609, 0, 0, 0, 0, 1, 120, 255, 1), 
(@GUID+5,203185, 0, 1, 1, -7096.54, 5131.77, -426.723, -2.84489, 0, 0, -0.989016, 0.147811, 120, 255, 1), 
(@GUID+6,203185, 0, 1, 1, -7019.38, 5146.04, -423.978, 1.71042, 0, 0, 0.754709, 0.656059, 120, 255, 1), 
(@GUID+7,203185, 0, 1, 1, -7096.21, 5032.67, -426.723, -2.9845, 0, 0, -0.996917, 0.0784662, 120, 255, 1), 
(@GUID+8,203185, 0, 1, 1, -6854.77, 5144.94, -423.978, 1.88495, 0, 0, 0.809016, 0.587786, 120, 255, 1), 
(@GUID+9,203185, 0, 1, 1, -6837.7, 4940.32, -426.667, 0, 0, 0, 0, 1, 120, 255, 1), 
(@GUID+10,203185, 0, 1, 1, -6926.18, 5117.07, -418.469, 1.44862, 0, 0, 0.66262, 0.748956, 120, 255, 1), 
(@GUID+11,203185, 0, 1, 1, -7258.33, 4847.74, -426.723, 0, 0, 0, 0, 1, 120, 255, 1), 
(@GUID+12,203185, 0, 1, 1, -7324.08, 4931.77, -426.723, 0, 0, 0, 0, 1, 120, 255, 1), 
(@GUID+13,203185, 0, 1, 1, -7272.18, 4720.05, -426.723, -2.84489, 0, 0, -0.989016, 0.147811, 120, 255, 1), 
(@GUID+14,203185, 0, 1, 1, -7031.09, 5006.65, -423.978, -1.50098, 0, 0, -0.681998, 0.731354, 120, 255, 1), 
(@GUID+15,203185, 0, 1, 1, -6867.88, 5005.59, -423.978, -1.55334, 0, 0, -0.700909, 0.713251, 120, 255, 1), 
(@GUID+16,203185, 0, 1, 1, -6772.29, 4988.72, -425.161, -1.53589, 0, 0, -0.694658, 0.71934, 120, 255, 1), 
(@GUID+17,203185, 0, 1, 1, -7156.8, 4971.87, -426.723, -0.575958, 0, 0, -0.284015, 0.95882, 120, 255, 1), 
(@GUID+18,203185, 0, 1, 1, -6765.92, 5165.34, -425.147, 1.58825, 0, 0, 0.71325, 0.70091, 120, 255, 1), 
(@GUID+19,203185, 0, 1, 1, -6581.88, 4826.87, -427.149, 0.0174525, 0, 0, 0.00872612, 0.999962, 120, 255, 1), 
(@GUID+20,203185, 0, 1, 1, -6845.04, 5002.97, -405.587, 0, 0, 0, 0, 1, 120, 255, 1), 
(@GUID+21,203185, 0, 1, 1, -7191.31, 4940.64, -426.723, -0.680679, 0, 0, -0.333807, 0.942641, 120, 255, 1), 
(@GUID+22,203185, 0, 1, 1, -7039.18, 5152.37, -405.526, 0, 0, 0, 0, 1, 120, 255, 1), 
(@GUID+23,203185, 0, 1, 1, -7141.61, 5067.39, -424.05, 0.104719, 0, 0, 0.0523357, 0.99863, 120, 255, 1), 
(@GUID+24,203185, 0, 1, 1, -7157.61, 5172.57, -426.723, 0, 0, 0, 0, 1, 120, 255, 1), 
(@GUID+25,203185, 0, 1, 1, -6964.42, 5214.69, -426.849, 0, 0, 0, 0, 1, 120, 255, 1), 
(@GUID+26,203185, 0, 1, 1, -6710.57, 4933.28, -426.723, -1.81514, 0, 0, -0.788011, 0.615662, 120, 255, 1), 
(@GUID+27,203185, 0, 1, 1, -7027.73, 5141.52, -426.723, 1.69297, 0, 0, 0.748956, 0.66262, 120, 255, 1); 


SET FOREIGN_KEY_CHECKS = 1;