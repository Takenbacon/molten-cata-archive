-- Traitors Among Us

DELETE FROM `smart_scripts` WHERE (`entryorguid`='23602') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(23602, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Deserter Agitator - On reset - Set faction default'),
(23602, 0, 1, 0, 1, 0, 100, 0, 0, 1, 30000, 40000, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Deserter Agitator - On update OOC - Say line'),
(23602, 0, 2, 3, 62, 0, 100, 0, 8762, 0, 0, 0, 11, 42203, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Deserter Agitator - On Gossip option select - Cast Discovered'),
(23602, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Deserter Agitator - On Gossip option select - Close Gossip'),
(23602, 0, 4, 5, 8, 0, 100, 0, 42219, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Deserter Agitator - On spellhit Discovered (Sub) - Turn to invoker'),
(23602, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Deserter Agitator - On spellhit Discovered (Sub) - Say line'),
(23602, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 87, 2360200, 2360201, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Deserter Agitator - On spellhit Discovered (Sub) - Run script');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '2360200' AND `source_type` = '9';
DELETE FROM `smart_scripts` WHERE `entryorguid` = '2360201' AND `source_type` = '9';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('2360200', '9', '0', '0', '0', '0', '100', '0', '2000', '2000', '0', '0', '2', '14', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Deserter Agitator\'s script 0 - Set faction monster'),
('2360200', '9', '1', '0', '0', '0', '100', '0', '0', '0', '0', '0', '49', '0', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Deserter Agitator\'s script 0 - Attack'),
('2360201', '9', '0', '0', '0', '0', '100', '0', '0', '0', '0', '0', '83', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Deserter Agitator\'s script 1 - Remove npcflag gossip'),
('2360201', '9', '1', '0', '0', '0', '100', '0', '0', '0', '0', '0', '33', '23602', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Deserter Agitator\'s script 1 - Credit'),
('2360201', '9', '2', '0', '0', '0', '100', '0', '30000', '30000', '0', '0', '82', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Deserter Agitator\'s script 1 - Add npcflag gossip');

UPDATE `conditions` SET `ConditionValue1`='27210', `Comment`='Traitors Among Us Show gossip if on quest' WHERE (`SourceTypeOrReferenceId`='15') AND (`SourceGroup`='8762') AND (`SourceEntry`='0');

UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE (`entry`='23602');

DELETE FROM `creature_text` WHERE `entry` = '23602';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES 
(23602, 0, 0, 'It\'s good to see you defending Theramore with pride, friend.', 12, 7, 100, 25, 0, 0, 'Deserter Agitator'),
(23602, 0, 1, 'When you\'re off duty, let\'s go to the inn. I\'ll buy a round and we can reminisce about the good old days.', 12, 7, 100, 1, 0, 0, 'Deserter Agitator'),
(23602, 0, 2, 'Wouldn\'t you like to bring those days back? I have some friends who know just the way to do that...\'', 12, 7, 100, 1, 0, 0, 'Deserter Agitator'),
(23602, 1, 0, 'These people will know Admiral Proudmoore for the true hero he was!', 12, 7, 100, 5, 0, 0, 'Deserter Agitator'),
(23602, 1, 1, 'You can\'t stop us from exposing the truth about Jaina\'s cowardice!', 12, 7, 100, 5, 0, 0, 'Deserter Agitator'),
(23602, 1, 2, 'If you think you can stop us, you\'re mistaken, \'friend.\'', 12, 7, 100, 5, 0, 0, 'Deserter Agitator'),
(23602, 1, 3, 'It\'s people like you who weaken the Alliance and invite the Horde to take away all we\'ve fought for!', 12, 7, 100, 5, 0, 0, 'Deserter Agitator');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='42219');

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES ('13', '1', '42219', '0', '0', '31', '0', '3', '23602', '0', '0', '0', '0', '', 'Spell Discovered (Sub) only targets Deserter Agitator');

-- (10893) The Eye of Shadra
DELETE FROM `gameobject_loot_template` WHERE `entry` = '204133';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('204133', '58282', '-100');

-- (10717) The Enemy's Legacy
DELETE FROM `gameobject` WHERE `id` = '186831';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('216', '186831', '571', '1', '1', '957.102', '-5308.23', '189.353', '2.60053', '0', '0', '0.96363', '0.267241', '300', '100', '1');

-- (11236) The Keystone Shard
DELETE FROM `gameobject` WHERE `id` = '201579';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('217', '201579', '1', '1', '1', '2772.32', '-6545.09', '78.7276', '4.55531', '0', '0', '0', '1', '120', '255', '1');

DELETE FROM `gameobject_loot_template` WHERE `entry` = '201579';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('201579', '49094', '-100');

-- (10662) Super Strong Metal Plates!
UPDATE `gameobject_template` SET `data0`='43', `data1`='187685' WHERE (`entry`='187685');
UPDATE `gameobject_template` SET `data0`='43', `data1`='187686' WHERE (`entry`='187686');
UPDATE `gameobject_template` SET `data0`='43', `data1`='187687' WHERE (`entry`='187687');

-- (11036) The Sister's Pendant
DELETE FROM `fishing_loot_template` WHERE `item` = '69914';
INSERT INTO `fishing_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('1662', '69914', '-10');

-- (10222) Mistress of Deception
DELETE FROM `creature` WHERE `id` = '11872';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('200', '11872', '0', '1', '1', '0', '0', '1134.97', '-1767.47', '64.7515', '6.16101', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- (11130) Ghoulish Effigy
DELETE FROM `creature_loot_template` WHERE (`entry`='1270') AND (`item`='884');
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('1270', '884', '-90');

-- (11223) Happy as a Clam Digger
UPDATE `gameobject_template` SET `questItem1`='69910' WHERE (`entry`='208831');

DELETE FROM `gameobject_loot_template` WHERE (`entry`='39774') AND (`item`='69910');
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('39774', '69910', '-100');

DELETE FROM `gameobject` WHERE `id` = '208831';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(220, 208831, 1, 1, 1, 8480.420, 1546.880, -49.073, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(221, 208831, 1, 1, 1, 8518.660, 1506.430, -47.905, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(222, 208831, 1, 1, 1, 8474.880, 1483.690, -49.324, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(223, 208831, 1, 1, 1, 8503.080, 1441.620, -49.324, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(224, 208831, 1, 1, 1, 8540.830, 1428.840, -40.149, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(226, 208831, 1, 1, 1, 8593.920, 1391.080, -20.233, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(227, 208831, 1, 1, 1, 8511.370, 1369.000, -46.391, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(228, 208831, 1, 1, 1, 8552.250, 1357.660, -44.199, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(229, 208831, 1, 1, 1, 8572.580, 1290.580, -21.407, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(230, 208831, 1, 1, 1, 8523.430, 1289.690, -41.239, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(231, 208831, 1, 1, 1, 8478.990, 1274.110, -38.432, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(232, 208831, 1, 1, 1, 8450.800, 1174.640, -1.390, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(233, 208831, 1, 1, 1, 8470.690, 1192.720, -1.269, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(234, 208831, 1, 1, 1, 8502.810, 1191.520, -1.583, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(235, 208831, 1, 1, 1, 8539.890, 1205.520, -0.566, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(236, 208831, 1, 1, 1, 8507.730, 1169.460, -1.188, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(237, 208831, 1, 1, 1, 8546.330, 1164.590, -1.389, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(238, 208831, 1, 1, 1, 8580.310, 1176.890, -12.563, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(239, 208831, 1, 1, 1, 8574.380, 1133.400, -1.482, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(240, 208831, 1, 1, 1, 8496.500, 1144.520, -0.982, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(241, 208831, 1, 1, 1, 8529.670, 1126.600, -6.184, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(242, 208831, 1, 1, 1, 8468.370, 1126.170, -3.710, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(243, 208831, 1, 1, 1, 8454.240, 1154.900, -1.964, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(244, 208831, 1, 1, 1, 8537.810, 1104.980, -1.777, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(245, 208831, 1, 1, 1, 8365.390, 1188.350, -38.219, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(246, 208831, 1, 1, 1, 8434.970, 1139.260, -3.553, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(247, 208831, 1, 1, 1, 8431.180, 1170.470, -2.491, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(248, 208831, 1, 1, 1, 8402.350, 1136.230, -8.181, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(249, 208831, 1, 1, 1, 8414.900, 1107.410, -2.062, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(250, 208831, 1, 1, 1, 8330.740, 1208.100, -46.202, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(251, 208831, 1, 1, 1, 8297.770, 1186.320, -44.152, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(252, 208831, 1, 1, 1, 8300.520, 1120.110, -1.094, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(253, 208831, 1, 1, 1, 8264.830, 1125.140, 0.052, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(254, 208831, 1, 1, 1, 8324.290, 1109.450, -1.048, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(255, 208831, 1, 1, 1, 8251.830, 1105.760, -0.846, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(256, 208831, 1, 1, 1, 8189.880, 1130.820, -17.567, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(257, 208831, 1, 1, 1, 8223.940, 1093.710, -8.352, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(258, 208831, 1, 1, 1, 8199.420, 1098.300, -13.601, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(259, 208831, 1, 1, 1, 8326.330, 1086.350, -1.496, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(260, 208831, 1, 1, 1, 8306.700, 1091.640, -1.336, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(261, 208831, 1, 1, 1, 8283.260, 1083.140, -1.333, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(262, 208831, 1, 1, 1, 8388.790, 1089.490, -0.554, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(263, 208831, 1, 1, 1, 8373.780, 1095.450, -0.699, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(264, 208831, 1, 1, 1, 8438.860, 1085.100, -2.016, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(265, 208831, 1, 1, 1, 8455.500, 1082.740, -2.084, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(266, 208831, 1, 1, 1, 8514.520, 1066.030, -1.435, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(267, 208831, 1, 1, 1, 8550.090, 1075.230, -1.188, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(268, 208831, 1, 1, 1, 8626.170, 1049.240, -1.382, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(269, 208831, 1, 1, 1, 8569.260, 1034.920, -1.343, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(270, 208831, 1, 1, 1, 8523.830, 1043.230, -1.258, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(271, 208831, 1, 1, 1, 8240.860, 1061.120, -14.888, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(272, 208831, 1, 1, 1, 8089.230, 1048.980, -47.235, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(273, 208831, 1, 1, 1, 8202.150, 1048.710, -21.189, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(274, 208831, 1, 1, 1, 8142.140, 1063.770, -33.562, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(275, 208831, 1, 1, 1, 8089.500, 1104.990, -47.606, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(276, 208831, 1, 1, 1, 8121.740, 1106.890, -30.285, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(277, 208831, 1, 1, 1, 8139.010, 1130.400, -28.638, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(278, 208831, 1, 1, 1, 8104.380, 1022.130, -47.012, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(279, 208831, 1, 1, 1, 8049.250, 1092.840, -49.324, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(280, 208831, 1, 1, 1, 8058.960, 1037.490, -49.324, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(281, 208831, 1, 1, 1, 8078.300, 991.201, -49.324, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(282, 208831, 1, 1, 1, 8157.230, 1011.360, -39.798, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(283, 208831, 1, 1, 1, 8123.980, 992.443, -42.819, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(284, 208831, 1, 1, 1, 8214.890, 1015.310, -15.841, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(285, 208831, 1, 1, 1, 8134.050, 961.399, -39.911, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(286, 208831, 1, 1, 1, 8203.900, 927.538, -18.184, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(287, 208831, 1, 1, 1, 8148.570, 913.747, -32.137, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(288, 208831, 1, 1, 1, 8091.900, 952.748, -49.109, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(289, 208831, 1, 1, 1, 8239.230, 1012.850, -10.969, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(290, 208831, 1, 1, 1, 8172.570, 938.118, -28.813, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(291, 208831, 1, 1, 1, 8155.960, 949.740, -39.378, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(292, 208831, 1, 1, 1, 8209.320, 950.221, -19.190, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(293, 208831, 1, 1, 1, 8197.830, 957.717, -20.812, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(294, 208831, 1, 1, 1, 8241.100, 952.627, -5.713, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(295, 208831, 1, 1, 1, 8182.880, 906.233, -21.306, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(296, 208831, 1, 1, 1, 8503.940, 1029.740, -1.126, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(297, 208831, 1, 1, 1, 8467.000, 1000.410, -2.304, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(298, 208831, 1, 1, 1, 8456.430, 1047.020, -1.640, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(299, 208831, 1, 1, 1, 8450.570, 1025.480, -2.122, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(300, 208831, 1, 1, 1, 8544.570, 1014.840, -0.972, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(301, 208831, 1, 1, 1, 8569.260, 990.719, -1.330, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(302, 208831, 1, 1, 1, 8621.430, 990.172, -1.334, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(303, 208831, 1, 1, 1, 8066.080, 925.906, -49.343, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(304, 208831, 1, 1, 1, 8231.030, 887.141, 0.404, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(305, 208831, 1, 1, 1, 8248.520, 888.984, -0.567, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(306, 208831, 1, 1, 1, 8128.660, 856.658, -39.443, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(307, 208831, 1, 1, 1, 8156.420, 862.945, -28.593, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(308, 208831, 1, 1, 1, 8374.250, 824.747, -15.431, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(309, 208831, 1, 1, 1, 8203.240, 835.747, -15.437, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(310, 208831, 1, 1, 1, 8152.960, 811.891, -20.717, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(311, 208831, 1, 1, 1, 8214.300, 789.717, -15.281, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(312, 208831, 1, 1, 1, 8248.930, 809.221, -15.633, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(313, 208831, 1, 1, 1, 8351.270, 784.115, -15.687, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(314, 208831, 1, 1, 1, 8277.940, 789.948, -15.714, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(315, 208831, 1, 1, 1, 8329.280, 807.097, -15.687, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(316, 208831, 1, 1, 1, 8320.090, 823.840, -13.414, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(317, 208831, 1, 1, 1, 8301.640, 818.793, -15.479, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(318, 208831, 1, 1, 1, 8274.040, 815.436, -15.158, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(319, 208831, 1, 1, 1, 8379.620, 785.547, -15.687, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(320, 208831, 1, 1, 1, 8412.430, 795.188, -15.687, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(321, 208831, 1, 1, 1, 8439.180, 750.337, -15.707, 0.000, 0, 0, 0, 1, 120, 255, 1, 0);

-- (11224) Elder Mana'loa
DELETE FROM `gameobject_involvedrelation` WHERE (`id`='188419') AND (`quest`='12030');
INSERT INTO `gameobject_involvedrelation` (`id`, `quest`) VALUES ('188419', '12030');

-- (9852) Reinforcements Denied (H)
UPDATE `creature_template` SET `faction_A`='1732', `faction_H`='1732' WHERE (`entry`='46775');
-- (9853) Reinforcements Denied (A)
UPDATE `creature_template` SET `faction_A`='1735', `faction_H`='1735' WHERE (`entry`='46770')

DELETE FROM `creature` WHERE `id` IN(46770, 46775);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(201, 46775, 0, 1, 1, 0, 0, -10182.300, -3512.450, 22.334, 2.921, 300, 0, 0, 2453, 0, 0, 0, 0, 0, 0),
(202, 46775, 0, 1, 1, 0, 0, -10174.500, -3507.350, 23.541, 2.741, 300, 0, 0, 2453, 0, 0, 0, 0, 0, 0),
(203, 46775, 0, 1, 1, 0, 0, -10213.300, -3625.380, 23.504, 6.115, 300, 0, 0, 2453, 0, 0, 0, 0, 0, 0),
(204, 46775, 0, 1, 1, 0, 0, -10209.700, -3647.130, 22.422, 3.135, 300, 0, 0, 2533, 0, 0, 0, 0, 0, 0),
(205, 46775, 0, 1, 1, 0, 0, -10271.400, -3663.930, 21.576, 4.376, 300, 0, 0, 2533, 0, 0, 0, 0, 0, 0),
(206, 46775, 0, 1, 1, 0, 0, -10262.700, -3684.840, 25.087, 3.419, 300, 0, 0, 2453, 0, 0, 0, 0, 0, 0),
(207, 46775, 0, 1, 1, 0, 0, -10289.300, -3656.450, 20.054, 3.553, 300, 0, 0, 2453, 0, 0, 0, 0, 0, 0),
(208, 46770, 0, 1, 1, 0, 0, -10396.100, -3462.380, 19.345, 6.146, 300, 0, 0, 2453, 0, 0, 0, 0, 0, 0),
(209, 46770, 0, 1, 1, 0, 0, -10339.500, -3388.440, 24.727, 3.499, 300, 0, 0, 2533, 0, 0, 0, 0, 0, 0),
(210, 46770, 0, 1, 1, 0, 0, -10259.600, -3448.450, 23.470, 5.857, 300, 0, 0, 2453, 0, 0, 0, 0, 0, 0),
(211, 46770, 0, 1, 1, 0, 0, -10331.800, -3418.600, 24.727, 3.977, 300, 0, 0, 2533, 0, 0, 0, 0, 0, 0),
(212, 46770, 0, 1, 1, 0, 0, -10377.300, -3564.580, 20.674, 1.272, 300, 0, 0, 2453, 0, 0, 0, 0, 0, 0),
(213, 46770, 0, 1, 1, 0, 0, -10363.200, -3491.310, 21.145, 3.036, 300, 0, 0, 2453, 0, 0, 0, 0, 0, 0),
(214, 46770, 0, 1, 1, 0, 0, -10325.300, -3470.310, 23.845, 5.858, 300, 0, 0, 2533, 0, 0, 0, 0, 0, 0);

-- (10242) Blood Oath of the Horde
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='26184');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='26184') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(26184, 0, 0, 1, 62, 0, 100, 0, 9303, 0, 0, 0, 11, 47029, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Taunka\'le Refugee - On gossip option select - Spellcast Taunka Sworn In'),
(26184, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Taunka\'le Refugee - On gossip option select - Close gossip'),
(26184, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 33, 26179, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Taunka\'le Refugee - On gossip option select - Quest credit'),
(26184, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Taunka\'le Refugee - On gossip option select - Remove npcflag gossip'),
(26184, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 20, 188252, 20, 0, 0, 0, 0, 0, 'Taunka\'le Refugee - On gossip option select - Move to Recovered Horde Armaments'),
(26184, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 20, 188253, 20, 0, 0, 0, 0, 0, 'Taunka\'le Refugee - On gossip option select - Move to Recovered Horde Armaments'),
(26184, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 20, 188254, 20, 0, 0, 0, 0, 0, 'Taunka\'le Refugee - On gossip option select - Move to Recovered Horde Armaments'),
(26184, 0, 7, 0, 34, 0, 100, 0, 0, 1, 0, 0, 80, 2617900, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Taunka\'le Refugee - On movement inform - Run script'),
(26184, 0, 8, 9, 34, 0, 100, 0, 0, 2, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Taunka\'le Refugee - On movement inform - Despawn'),
(26184, 0, 9, 0, 61, 0, 100, 0, 0, 0, 0, 0, 82, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Taunka\'le Refugee - On gossip option select - Add npcflag gossip');

-- (10962) Wild Mustards respawn time
UPDATE `gameobject` SET `spawntimesecs`='600' WHERE `id` = '192827';

-- (10227) Shiny Baubles
UPDATE `creature_template` SET `minlevel`='30', `maxlevel`='30', `npcflag`='83' WHERE (`entry`='52657');

-- (10198) Large Candle drop-chance increased
UPDATE creature_loot_template SET ChanceOrQuestChance = -66 WHERE item = 772;

-- (10934) The Seer's Relic
UPDATE `quest_template` SET `SpecialFlags`='0' WHERE (`Id`='9545');

-- (9563) Dread Head Redemption
UPDATE `smart_scripts` SET id='6' WHERE (`entryorguid`='4441400') AND (`source_type`='9') AND (`id`='5') AND `action_type` = '3';

DELETE FROM `smart_scripts` WHERE (`entryorguid`='4441400') AND (`source_type`='9') AND (`id`='5');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('4441400', '9', '5', '2', '16', '1', 'Raufen - Durak - Change faction to hostile');

-- (10998) Unfit For Death
DELETE FROM `item_script_names` WHERE (`Id`='35127');
INSERT INTO `item_script_names` (`Id`, `ScriptName`) VALUES ('35127', 'item_pile_fake_furs');

-- (10038) Mysterious Egg
DELETE FROM `item_script_names` WHERE (`Id`='39878');
INSERT INTO `item_script_names` (`Id`, `ScriptName`) VALUES ('39878', 'item_mysterious_egg');

DELETE FROM `item_template_addon` WHERE (`Id`='39878');
INSERT INTO `item_template_addon` (`Id`, `FlagsCu`) VALUES ('39878', '1');

-- (10303) Disgusting Jar
DELETE FROM `item_script_names` WHERE (`Id`='44717');
INSERT INTO `item_script_names` (`Id`, `ScriptName`) VALUES ('44717', 'item_disgusting_jar');

DELETE FROM `item_template_addon` WHERE (`Id`='44717');
INSERT INTO `item_template_addon` (`Id`, `FlagsCu`) VALUES ('44717', '1');

-- Help Those That Cannot Help Themselves
DELETE FROM `item_script_names` WHERE (`Id`='35228');
INSERT INTO `item_script_names` (`Id`, `ScriptName`) VALUES ('35228', 'item_dehta_trap_smasher');

-- Incendiary Explosives only usable near Sinkholes
DELETE FROM `item_script_names` WHERE (`Id`='35704');
INSERT INTO `item_script_names` (`Id`, `ScriptName`) VALUES ('35704', 'item_incendiary_explosives');
