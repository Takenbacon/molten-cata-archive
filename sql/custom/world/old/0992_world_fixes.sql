-- (14435, 14434, 14433, 14432, 14431, 14430, 14429, 14428, 14427, 14426, 14425, 14424, 14420, 14419, 14418, 14422) Harpax, Grennik, Krexcil, Sky-Master Maxxor, Fhyn Leafshadow, Unoke Tenderhoof, Du'ga, Gursha, Kerna, Alieshor, Maddix, Drek'Gol, Danica Saint, Gurric, Maaka and Aludane Whitecloud health and level corrected
UPDATE `creature_template` SET `minlevel`='85', `maxlevel`='85', `exp`='3' WHERE `entry` IN('20515', '19583', '18938', '22455', '22216', '18953', '18791', '18808', '18807', '21766', '19581', '19317', '28618', '28623', '28624', '28674');


-- (14414, 14413, 14412, 14411, 14409, 14408, 14407, 14406, 14405, 14404, 14403, 14402, 14401, 14399, 14398) Shavalius the Fancy, Breck Rockbrow, Kabarg Windtamer, Skizzle Slickslide, Aedan Moran, Helidan Lightwing, Morlia Doomwing, Dreadwind, Herzo Safeflight, Marvin Wobblesprocket, The Spirit of Gnomeregan, Kimbiza, Warmage Adami, Turida Coldwind, Bilko Driftspark, health and level corrected
UPDATE `creature_template` SET `minlevel`='85', `maxlevel`='85', `exp`='3' WHERE `entry` IN('29951', '29950', '29757', '29721', '30433', '33849', '30314', '31078', '30870', '28574', '28037', '26848', '27046', '25288', '28195');

-- (14415, 14397) Hyeyoung Parka and Narzun Skybreaker health corrected
UPDATE `creature_template` SET `Health_mod`='3' WHERE `entry` IN('26566', '29762');

-- (14395, 14394, 14392, 14391, 14390, 14389, 14388) Cid Flounderfix, Junter Weiss, Makki Wintergale, Adeline Chambers, Tobias Sarkhoff, Trawlskip, Lilleth Radescu, health and level corrected
UPDATE `creature_template` SET `minlevel`='85', `maxlevel`='85', `exp`='3' WHERE `entry` IN('28196', '26845', '26853', '27344', '24155', '28197', '26844');

-- (14376) Spawned Kroum
DELETE FROM `creature` WHERE `id` = '36728';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('163752', '36728', '1', '1', '1', '0', '0', '2990.2', '-4164.11', '101.422', '0.837758', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- (14375, 14374, 14371, 14370) Friz Groundspin, Blitz Blastospazz , Burok, Handler Marnlek, health corrected
UPDATE `creature_template` SET `Health_mod`='3' WHERE `entry` IN('37005', '43328', '41140', '41142');

-- (14372) Spawned Ranela Featherglen
DELETE FROM `creature` WHERE `id` = '54393';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('188', '54393', '1', '1', '1', '38781', '1', '4394.14', '-2107.48', '1204.52', '6.23082', '300', '0', '0', '232470', '0', '0', '0', '0', '0');

-- (14369, 14368, 14367, 14366, 14363, 14362, 14360, 14358) Thunk's Wyvern, Lastrea Greengale, Narimar, Korrah's Hippogryph, Crador, Unega, Kurzel, Flizzy Coilspanner, health corrected
UPDATE `creature_template` SET `Health_mod`='3' WHERE `entry` IN('35556', '35478', '35315', '35562', '39330', '39340', '48275', '39175');

-- (14359) Jock Lindsey spawned
DELETE FROM `creature` WHERE `id` = '48274';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('511', '48274', '1', '1', '1', '0', '1', '-8374.98', '793.747', '148.469', '5.53269', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- (14167) Spawned Yellow-Bellied Marmot
UPDATE `creature_template` SET `faction_A`='31', `faction_H`='31', `speed_run`='0.857143' WHERE (`entry`='48683');

DELETE FROM `creature` WHERE `id` = '48683';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
('106', '48683', '0', '1', '1', '2838', '0', '-3624.97', '-6059.08', '14.2864', '3.20709', '300', '3', '0', '8', '0', '1', '0', '0', '0'),
('107', '48683', '0', '1', '1', '2838', '0', '-3726.92', '-6141.98', '22.4799', '2.11878', '300', '3', '0', '8', '0', '1', '0', '0', '0'),
('108', '48683', '0', '1', '1', '2838', '0', '-3987.9', '-3728.79', '349.321', '4.26671', '300', '3', '0', '8', '0', '1', '0', '0', '0'),
('109', '48683', '0', '1', '1', '2838', '0', '-3065.92', '-3789.89', '259.005', '3.37805', '300', '3', '0', '8', '0', '1', '0', '0', '0'),
('110', '48683', '0', '1', '1', '2838', '0', '-2946.12', '-3946.22', '269.608', '3.67599', '300', '3', '0', '8', '0', '1', '0', '0', '0'),
('111', '48683', '0', '1', '1', '2838', '0', '-2975.3', '-3754.96', '232.54', '1.54541', '300', '3', '0', '8', '0', '1', '0', '0', '0'),
('112', '48683', '0', '1', '1', '2838', '0', '-3092.86', '-3990.45', '263.375', '1.79296', '300', '3', '0', '8', '0', '1', '0', '0', '0'),
('113', '48683', '0', '1', '1', '2838', '0', '-3321.88', '-3969.34', '200.991', '5.86883', '300', '3', '0', '8', '0', '1', '0', '0', '0');

-- (14166) Spawned Higlnads Turkey
DELETE FROM `creature` WHERE `id` = '48706';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(146, 48706, 0, 1, 1, 21774, 0, -3230.510, -5115.280, 124.347, 3.340, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(147, 48706, 0, 1, 1, 21774, 0, -2943.550, -3968.140, 266.295, 0.664, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(148, 48706, 0, 1, 1, 21774, 0, -2924.950, -4058.450, 270.880, 6.144, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(149, 48706, 0, 1, 1, 21774, 0, -3109.160, -3819.920, 261.543, 0.211, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(150, 48706, 0, 1, 1, 21774, 0, -3090.770, -3878.900, 272.605, 5.963, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(151, 48706, 0, 1, 1, 21774, 0, -3027.830, -3889.270, 270.301, 0.098, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(152, 48706, 0, 1, 1, 21774, 0, -3206.800, -4104.070, 221.726, 5.178, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(153, 48706, 0, 1, 1, 21774, 0, -3065.040, -4087.090, 265.420, 5.858, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(154, 48706, 0, 1, 1, 21774, 0, -3144.330, -4074.810, 241.284, 3.140, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(155, 48706, 0, 1, 1, 21774, 0, -3144.970, -3943.760, 248.806, 1.813, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(156, 48706, 0, 1, 1, 21774, 0, -3141.080, -3993.600, 237.144, 5.192, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(157, 48706, 0, 1, 1, 21774, 0, -3182.500, -4001.690, 225.226, 2.523, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(158, 48706, 0, 1, 1, 21774, 0, -3282.800, -3815.180, 204.799, 4.610, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(159, 48706, 0, 1, 1, 21774, 0, -3278.530, -4156.850, 229.391, 4.341, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(160, 48706, 0, 1, 1, 21774, 0, -2985.440, -3656.520, 222.257, 5.628, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(161, 48706, 0, 1, 1, 21774, 0, -2904.460, -3773.920, 221.885, 5.366, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(162, 48706, 0, 1, 1, 21774, 0, -2787.370, -3787.820, 196.078, 3.253, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(163, 48706, 0, 1, 1, 21774, 0, -3245.300, -3933.590, 205.072, 5.593, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(164, 48706, 0, 1, 1, 21774, 0, -3251.860, -4005.490, 216.327, 1.602, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(165, 48706, 0, 1, 1, 21774, 0, -3300.330, -3917.180, 202.331, 0.924, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0),
(166, 48706, 0, 1, 1, 21774, 0, -3337.410, -3978.520, 199.415, 1.678, 300, 3, 0, 102, 0, 1, 0, 0, 0, 0);

-- (14165) Spawned Grotto Vole
UPDATE `creature_template` SET `faction_A`='31', `faction_H`='31' WHERE `entry` IN('48706', '50419');

DELETE FROM `creature` WHERE `id` = '50419';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(208, 50419, 1, 1, 1, 36357, 0, 5139.560, -2305.210, 1278.550, 2.377, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(209, 50419, 1, 1, 1, 36357, 0, 5142.740, -2309.460, 1278.520, 1.135, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(210, 50419, 1, 1, 1, 36357, 0, 5677.490, -3356.570, 1556.440, 5.203, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(211, 50419, 1, 1, 1, 4960, 0, 5674.640, -3361.700, 1556.440, 3.344, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(212, 50419, 1, 1, 1, 36357, 0, 5658.430, -3368.150, 1556.460, 4.055, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(213, 50419, 1, 1, 1, 4959, 0, 5679.150, -3337.150, 1556.170, 5.148, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(214, 50419, 1, 1, 1, 36357, 0, 5683.900, -3336.300, 1556.440, 3.945, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(215, 50419, 1, 1, 1, 4959, 0, 5623.770, -3291.370, 1568.070, 0.302, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(216, 50419, 1, 1, 1, 36357, 0, 5617.300, -3285.490, 1568.070, 2.810, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(217, 50419, 1, 1, 1, 36357, 0, 5639.710, -3342.280, 1556.440, 0.304, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(218, 50419, 1, 1, 1, 4960, 0, 5657.640, -3257.780, 1568.070, 1.121, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(219, 50419, 1, 1, 1, 4960, 0, 5675.140, -3316.410, 1556.440, 3.868, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(220, 50419, 1, 1, 1, 36357, 0, 5670.580, -3225.970, 1573.460, 0.341, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(221, 50419, 1, 1, 1, 36357, 0, 5682.430, -3282.950, 1583.030, 5.947, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(222, 50419, 1, 1, 1, 36357, 0, 5141.260, -2308.120, 1278.500, 0.231, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(223, 50419, 1, 1, 1, 36357, 0, 5663.790, -3222.910, 1573.430, 4.477, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(224, 50419, 1, 1, 1, 4960, 0, 5718.400, -3241.530, 1582.690, 1.727, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(225, 50419, 1, 1, 1, 4960, 0, 5677.910, -3310.580, 1556.310, 1.255, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0),
(226, 50419, 1, 1, 1, 4959, 0, 5718.540, -3246.800, 1582.820, 2.539, 300, 3, 0, 8, 0, 1, 0, 0, 0, 0);

-- (14164) Spawned Baradin Fox Kit
DELETE FROM `creature` WHERE `id` = '48630';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
('98', '48630', '732', '1', '1', '36549', '0', '-1022.78', '915.956', '124.081', '2.78858', '300', '3', '0', '42', '0', '1', '0', '0', '0'),
('99', '48630', '732', '1', '1', '36547', '0', '-1101.43', '1038.01', '121.393', '3.50015', '300', '3', '0', '42', '0', '1', '0', '0', '0'),
('100', '48630', '732', '1', '1', '36547', '0', '-933.742', '1112.96', '122.735', '1.44783', '300', '3', '0', '42', '0', '1', '0', '0', '0');

-- (10099) Temporarly removed phase-aura from Gidwin Goldbraids
-- INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('45428', '80852')
DELETE FROM `creature_template_aura` WHERE (`entry`='45428') AND (`aura`='80852');

-- (14230) Take it to 'Em!
DELETE FROM `creature_template_bytes` WHERE `entry` = '44860';
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
('44860', '0', '65544'),
('44860', '1', '1');

UPDATE `creature_template` SET `ScriptName`='npc_harrison_jones_uldum' WHERE (`entry`='44860');

-- Premature Explosion
UPDATE `gameobject_template` SET `ScriptName`='go_powder_keg' WHERE (`entry`='205394');

-- Field Work
DELETE FROM `creature_template_aura` WHERE `entry` = '45186';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('45186', '29266');

DELETE FROM `creature_template_bytes` WHERE `entry` = '45186';
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
('45186', '0', '65536'),
('45186', '1', '1');

DELETE FROM `creature` WHERE `id` = '45186';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('524', '45186', '1', '1', '1', '0', '1', '-9206.574', '-1554.276', '65.453', '5.444', '300', '0', '0', '53681', '0', '0', '0', '0', '0', '0');

-- On to Something
DELETE FROM `creature` WHERE (`id`='45238');

UPDATE `creature_template` SET `ScriptName`='npc_harrison_jones_obelisk' WHERE (`entry`='45180');
UPDATE `creature_template` SET `speed_run`='0.90', `ScriptName`='npc_harrison_jones_on_to_something' WHERE (`entry`='45238');

DELETE FROM `creature_text` WHERE `entry` = '45238';
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES
('45238', '0', 'Let\'s go, $N. Stay close.', '12', '100', 'Raufen - Harrison Jones talk'),
('45238', '1', 'Stay alert, now. There\'s no telling what we might run into down here...', '12', '100', 'Raufen - Harrison Jones talk'),
('45238', '2', 'Watch your step!', '12', '100', 'Raufen - Harrison Jones talk');

-- The thrill
DELETE FROM `creature` WHERE `id` = '45296';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('525', '45296', '1', '1', '1', '22354', '0', '-9185.5', '-1553.5', '-172.477', '3.12414', '300', '0', '0', '774900', '0', '0', '0', '0', '0');

UPDATE quest_template SET Flags = Flags & ~65536 WHERE Id = 27511;

DELETE FROM `areatrigger_scripts` WHERE `entry` IN('6284', '6288', '6289');
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
('6284', 'at_chambers_of_the_star'),
('6288', 'at_chambers_of_the_star'),
('6289', 'at_chambers_of_the_star');

-- Lessons From the Past
DELETE FROM `creature` WHERE `id` = '45874';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('526', '45874', '1', '1', '1', '34751', '0', '-9370.83', '-1487.7', '-170.827', '5.51524', '300', '0', '0', '53681', '0', '0', '0', '0', '0');

DELETE FROM `creature_template_aura` WHERE `entry` = '45874';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('45874', '29266');
DELETE FROM `creature_template_bytes` WHERE `entry` = '45874';
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES ('45874', '1', '1');

UPDATE `creature_template` SET `ScriptName`='npc_schnottz_scout' WHERE (`entry`='45874');

-- Be Prepared
DELETE FROM `gameobject` WHERE id = '205539';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(332, 205539, 1, 1, 1, -9369.230, -1696.830, -170.910, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(333, 205539, 1, 1, 1, -9397.480, -1620.310, -170.910, 0.681, 0, 0, 0, 1, 120, 255, 1, 0),
(334, 205539, 1, 1, 1, -9304.340, -1731.740, -169.261, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(335, 205539, 1, 1, 1, -9405.740, -1564.240, -170.910, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(336, 205539, 1, 1, 1, -9406.130, -1476.630, -170.910, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(337, 205539, 1, 1, 1, -9271.370, -1734.930, -169.261, 5.952, 0, 0, 0, 1, 120, 255, 1, 0),
(338, 205539, 1, 1, 1, -9401.490, -1516.580, -170.910, 5.934, 0, 0, 0, 1, 120, 255, 1, 0),
(339, 205539, 1, 1, 1, -9312.690, -1697.330, -170.910, 3.456, 0, 0, 0, 1, 120, 255, 1, 0),
(340, 205539, 1, 1, 1, -9285.380, -1719.840, -169.261, 3.369, 0, 0, 0, 1, 120, 255, 1, 0),
(341, 205539, 1, 1, 1, -9372.610, -1588.040, -170.910, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(342, 205539, 1, 1, 1, -9351.450, -1623.010, -172.597, 4.468, 0, 0, 0, 1, 120, 255, 1, 0),
(343, 205539, 1, 1, 1, -9366.910, -1550.910, -170.910, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(344, 205539, 1, 1, 1, -9294.250, -1668.800, -170.583, 4.817, 0, 0, 0, 1, 120, 255, 1, 0),
(345, 205539, 1, 1, 1, -9347.840, -1569.350, -172.655, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(346, 205539, 1, 1, 1, -9333.250, -1547.010, -172.560, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(347, 205539, 1, 1, 1, -9276.180, -1618.810, -172.560, 4.346, 0, 0, 0, 1, 120, 255, 1, 0),
(348, 205539, 1, 1, 1, -9311.090, -1405.620, -170.910, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(349, 205539, 1, 1, 1, -9306.380, -1372.390, -169.259, 6.248, 0, 0, 0, 1, 120, 255, 1, 0),
(350, 205539, 1, 1, 1, -9278.870, -1418.710, -170.902, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(351, 205539, 1, 1, 1, -9231.200, -1472.580, -172.560, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(352, 205539, 1, 1, 1, -9203.210, -1413.980, -170.910, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(353, 205539, 1, 1, 1, -9238.490, -1446.410, -170.388, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(354, 205539, 1, 1, 1, -9235.170, -1413.160, -170.910, 4.817, 0, 0, 0, 1, 120, 255, 1, 0),
(355, 205539, 1, 1, 1, -9269.090, -1370.640, -169.261, 2.443, 0, 0, 0, 1, 120, 255, 1, 0),
(356, 205539, 1, 1, 1, -9175.660, -1407.280, -170.910, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(357, 205539, 1, 1, 1, -9135.630, -1425.590, -170.910, 3.857, 0, 0, 0, 1, 120, 255, 1, 0),
(358, 205539, 1, 1, 1, -9125.180, -1513.060, -170.910, 2.862, 0, 0, 0, 1, 120, 255, 1, 0),
(359, 205539, 1, 1, 1, -9086.370, -1561.430, -169.303, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(360, 205539, 1, 1, 1, -9172.770, -1512.300, -172.560, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(361, 205539, 1, 1, 1, -9171.810, -1479.140, -172.560, 1.309, 0, 0, 0, 1, 120, 255, 1, 0),
(362, 205539, 1, 1, 1, -9137.860, -1496.480, -170.910, 2.007, 0, 0, 0, 1, 120, 255, 1, 0),
(363, 205539, 1, 1, 1, -9234.770, -1619.300, -172.560, 5.637, 0, 0, 0, 1, 120, 255, 1, 0),
(364, 205539, 1, 1, 1, -9116.170, -1589.480, -170.910, 4.189, 0, 0, 0, 1, 120, 255, 1, 0),
(365, 205539, 1, 1, 1, -9142.680, -1608.360, -170.910, 0.227, 0, 0, 0, 1, 120, 255, 1, 0),
(366, 205539, 1, 1, 1, -9224.140, -1732.280, -169.261, 1.134, 0, 0, 0, 1, 120, 255, 1, 0),
(367, 205539, 1, 1, 1, -9240.750, -1721.250, -169.261, 5.952, 0, 0, 0, 1, 120, 255, 1, 0),
(368, 205539, 1, 1, 1, -9230.280, -1692.380, -170.910, 3.211, 0, 0, 0, 1, 120, 255, 1, 0),
(369, 205539, 1, 1, 1, -9202.560, -1717.270, -169.254, 2.007, 0, 0, 0, 1, 120, 255, 1, 0);

-- Corrections to chaining
UPDATE `quest_template` SET `NextQuestId`='0' WHERE (`Id`='27517');
UPDATE `quest_template` SET `PrevQuestId`='28602' WHERE (`Id`='27431');
DELETE FROM `creature_queststarter` WHERE (`id`='45296') AND (`quest`='29007');
UPDATE `quest_template` SET `NextQuestId`='27431' WHERE (`Id`='28602');

-- After the Fall
DELETE FROM `gameobject` WHERE `id` IN('205884', '205886', '205887', '205889');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
('68919', '205884', '1', '1', '1', '-9120.21', '-1523.47', '-166.919', '-1.67551', '0', '0', '-0.743144', '0.669132', '300', '100', '1'),
('68920', '205889', '1', '1', '1', '-9350.49', '-1430.75', '-167.02', '2.19912', '0', '0', '0.891007', '0.453991', '300', '100', '1'),
('68921', '205887', '1', '1', '1', '-9377.57', '-1599.99', '-167.962', '0', '0', '0', '0', '1', '300', '100', '1'),
('68922', '205886', '1', '1', '1', '-9186.67', '-1693.73', '-167.893', '0', '0', '0', '0', '1', '300', '100', '1');

DELETE FROM `gameobject_template` WHERE `entry` IN('205884', '205886', '205887', '205889');
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `faction`, `flags`, `size`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `currencyId`, `currencyCnt`, `data0`, `data1`, `data2`, `data3`, `data4`, `data5`, `data6`, `data7`, `data8`, `data9`, `data10`, `data11`, `data12`, `data13`, `data14`, `data15`, `data16`, `data17`, `data18`, `data19`, `data20`, `data21`, `data22`, `data23`, `data24`, `data25`, `data26`, `data27`, `data28`, `data29`, `data30`, `data31`, `unkInt32`, `AIName`, `ScriptName`, `WDBVerified`) VALUES
('205884', '3', '10079', 'Watcher Head', '', 'Extricating', '', '0', '4', '0.6', '61044', '0', '0', '0', '0', '0', '0', '0', '93', '205884', '30', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '', '', '13329'),
('205886', '3', '10079', 'Watcher Head', '', 'Extricating', '', '0', '4', '0.6', '61975', '0', '0', '0', '0', '0', '0', '0', '93', '205886', '30', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '47578', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '', '', '1'),
('205887', '3', '10079', 'Watcher Head', '', 'Extricating', '', '0', '4', '0.6', '61977', '0', '0', '0', '0', '0', '0', '0', '93', '205887', '30', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '47578', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '', '', '1'),
('205889', '3', '10079', 'Watcher Head', '', 'Extricating', '', '0', '4', '0.6', '61976', '0', '0', '0', '0', '0', '0', '0', '93', '205889', '30', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '47578', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '', '', '1');

DELETE FROM `gameobject_loot_template` WHERE `entry` IN('205884', '205886', '205887', '205889');
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
('205884', '61044', '-100', '1', '0', '1', '1'),
('205886', '61975', '-100', '1', '0', '1', '1'),
('205887', '61977', '-100', '1', '0', '1', '1'),
('205889', '61976', '-100', '1', '0', '1', '1');

-- Do the Honors
DELETE FROM `creature` WHERE `id` = '48034';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('527', '48034', '1', '1', '1', '22354', '0', '-9426.72', '-1516.31', '67.7264', '2.67035', '300', '0', '0', '105930', '0', '0', '0', '0', '0');

DELETE FROM `gameobject` WHERE `id` = '301083';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('160', '301083', '1', '1', '1', '-9219.743', '-1552.635', '-167.531', '3.089', '0', '0', '0.999652', '0.0263633', '300', '0', '1', '0');

DELETE FROM `spell_script_names` WHERE `spell_id` = '89314';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('89314', 'spell_orb_of_the_stars');

-- Efficient Excavations item will now drop after completing Do the Honors
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='100' WHERE (`entry`='46993') AND (`item`='62768');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='1') AND (`SourceGroup`='46993') AND (`SourceEntry`='62768');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('1', '46993', '62768', '8', '27669', 'Raufen - Book drops only after fininshing chain');

-- Eastern Hospitality
DELETE FROM `creature` WHERE `id` = '47187';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
('528', '47187', '1', '1', '1', '35475', '0', '-10637.8', '1063.55', '26.2506', '4.36332', '300', '0', '0', '30951', '7988', '0', '0', '0', '0'),
('529', '47187', '1', '1', '1', '35475', '0', '-10677', '1090.45', '25.2911', '4.36332', '300', '0', '0', '30951', '7988', '0', '0', '0', '0'),
('530', '47187', '1', '1', '1', '35474', '0', '-10695.8', '1044.95', '24.1869', '3.59538', '300', '0', '0', '30951', '7988', '0', '0', '0', '0'),
('531', '47187', '1', '1', '1', '35474', '0', '-10672.2', '1069.89', '24.012', '4.36332', '300', '0', '0', '30951', '7988', '0', '0', '0', '0');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('47176', '47185', '47187', '47189');

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN('12217', '12214', '12220', '12211', '12218', '12215', '12221', '12210', '12222');
INSERT INTO `gossip_menu_option` (`menu_id`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`) VALUES
('12217', 'Indeed! And how do you find the Commander, friend?', '1', '1', '12218'),
('12214', 'What do you know of our generous host, sir?', '1', '1', '12215'),
('12220', 'Ahh, yes. How have you been enjoying your time here?', '1', '1', '12221'),
('12211', 'Quite an operation, indeed. What do you think of our host?', '1', '1', '12210'),
('12218', 'His troops, these guards... It all seems a little intense.', '1', '1', '12219'),
('12215', 'Hmmm, well what is it that brings you to these parts?', '1', '1', '12216'),
('12221', 'Uhhh.. I\'m not sure. Anything else you can tell me about him?', '1', '1', '12222'),
('12210', 'I\'ve encountered some of his underlings out in the field. They\'ve been quite hostile.', '1', '1', '12212'),
('12222', 'What do you think about the troops he\'s arming? Seems a little excessive, no?', '1', '1', '12223');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='15') AND `SourceGroup` IN('12217', '12214', '12220', '12211');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
('15', '12217', '9', '27926', 'Raufen - Show gossip menu with quest only'),
('15', '12214', '9', '27926', 'Raufen - Show gossip menu with quest only'),
('15', '12220', '9', '27926', 'Raufen - Show gossip menu with quest only'),
('15', '12211', '9', '27926', 'Raufen - Show gossip menu with quest only');

DELETE FROM `smart_scripts` WHERE (`source_type`='0') AND (`id`='0') AND `entryorguid` IN('47176', '47185', '47187', '47189');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('47187', '62', '12218', '33', '47187', '7', 'Raufen - On Gossip Select - Give KC'),
('47185', '62', '12215', '33', '47185', '7', 'Raufen - On Gossip Select - Give KC'),
('47189', '62', '12222', '33', '47189', '7', 'Raufen - On Gossip Select - Give KC'),
('47176', '62', '12210', '33', '47176', '7', 'Raufen - On Gossip Select - Give KC');

-- Fashionism
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '47213';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('47213', '88068', '11');

DELETE FROM `creature_template_aura` WHERE `entry` = '47213';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('47213', '29266');
DELETE FROM `creature_template_bytes` WHERE `entry` = '47213';
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES ('47213', '1', '1');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='47213') AND (`SourceEntry`='88068');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '47213', '88068', '9', '27941', 'Raufen - Required Active quest for spellclick');

-- Make Yourself Useful
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('47292');

DELETE FROM `gossip_menu_option` WHERE `menu_id` = '12238';
INSERT INTO `gossip_menu_option` (`menu_id`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES ('12238', 'Enough slacking! You\'re behind schedule...', '1', '1');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='15') AND (`SourceGroup`='12238') AND (`SourceEntry`='0');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('15', '12238', '9', '27969', 'Raufen - Show gossip menu with quest');

DELETE FROM `smart_scripts` WHERE (`source_type`='0') AND (`event_type`='62') AND (`entryorguid`='47292');

INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('47292', '1', '62', '12238', '41', '5000', '1', 'Raufen - On Gossip Select - Force Despawn'),
('47292', '2', '62', '12238', '33', '47127', '7', 'Raufen - On Gossip Select - Give KC'),
('47292', '3', '62', '12238', '1', '0', '7', 'Raufen - On Gossip Select -Talk');

DELETE FROM `creature_text` WHERE `entry` = '47292';
INSERT INTO `creature_text` (`entry`, `id`, `text`, `type`, `probability`, `comment`) VALUES
('47292', '0', 'I can\'t believe I fell for Schnottz\'s lies! I\'m out of here!', '12', '100', 'Raufen - Slacking Laborer - Talk'),
('47292', '1', 'I didn\'t sign up for this...', '12', '100', 'Raufen - Slacking Laborer - Talk'),
('47292', '2', 'I have a message for you to deliver to that tyrant!', '12', '100', 'Raufen - Slacking Laborer - Talk'),
('47292', '3', 'I haven\'t been paid since I got here! I\'m through with this place!', '12', '100', 'Raufen - Slacking Laborer - Talk'),
('47292', '4', 'I should never have left Tanaris.', '12', '100', 'Raufen - Slacking Laborer - Talk'),
('47292', '5', 'I was happier as a Wastewander.', '12', '100',  'Raufen - Slacking Laborer - Talk'),
('47292', '6', 'I\'m done working in this heat!', '12', '100', 'Raufen - Slacking Laborer - Talk'),
('47292', '7', 'I\'m not working for that maniac anymore!', '12', '100', 'Raufen - Slacking Laborer - Talk'),
('47292', '8', 'Yeah, yeah. When aren\'t we behind schedule?', '12', '100', 'Raufen - Slacking Laborer - Talk');

-- Crisis Management
DELETE FROM `creature` WHERE `id` = '47516';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('532', '47516', '1', '1', '1', '35634', '0', '-10665.3', '1055.73', '23.8976', '1.41372', '300', '0', '0', '30951', '7988', '0', '0', '0', '0');

DELETE FROM `creature_template_bytes` WHERE `entry` = '47516';
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES ('47516', '0', '8');

UPDATE `npc_text` SET `text0_1`='He just came stumbling out of the barracks.$b$bI screamed for help, but the guards wouldn\'t even look at me!' WHERE (`ID`='17258');

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN ('12288', '12289', '12290', '12314', '12315', '12317', '12318', '12284', '12285', '12286');

INSERT INTO `gossip_menu_option` (`menu_id`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`) VALUES
('12288', 'Just calm down. Are you alright?', '1', '1', '12289'),
('12289', 'Did you see what happened?', '1', '1', '12290'),
('12290', 'Maybe you should go lie down for a little while.', '1', '1', '12291'),

('12314', 'Don\'t you want to know what happened to the man?', '1', '1', '12315'),
('12315', 'Your only concern here is your stake in this operation?', '1', '1', '12316'),

('12317', 'Just take a deep breath. Did you see anything?', '1', '1', '12318'),
('12318', 'Just relax... Panicking will only make it worse.', '1', '1', '12319'),

('12284', 'Who could have done such a thing?', '1', '1', '12285'),
('12285', 'Will you investigate the murder?', '1', '1', '12286'),
('12286', 'Well, you WILL at least write about it, won\'t you?', '1', '1', '12287');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='15') AND `SourceGroup` IN('12288', '12314', '12317', '12284');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
('15', '12288', '9', '28002', 'Raufen - Show gossip menu with quest only'),
('15', '12314', '9', '28002', 'Raufen - Show gossip menu with quest only'),
('15', '12317', '9', '28002', 'Raufen - Show gossip menu with quest only'),
('15', '12284', '9', '28002', 'Raufen - Show gossip menu with quest only');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('47519', '47520', '47707', '47516');
DELETE FROM `smart_scripts` WHERE (`source_type`='0') AND (`id`='0') AND `entryorguid` IN('47519', '47520', '47707', '47516');

INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('47519', '62', '12290', '33', '47519', '7', 'Raufen - On Gossip Select - Give KC'),
('47520', '62', '12315', '33', '47520', '7', 'Raufen - On Gossip Select - Give KC'),
('47707', '62', '12318', '33', '47707', '7', 'Raufen - On Gossip Select - Give KC'),
('47516', '62', '12286', '33', '47516', '7', 'Raufen - On Gossip Select - Give KC');

-- Camel Tow
UPDATE `creature_template` SET `ScriptName`='npc_wild_camel' WHERE (`entry`='51193');

UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='94428') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='31');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='94428') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='38');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES ('17', '0', '94428', '0', '0', '38', '1', '35', '4', '0', '0', '175', '121', '', 'Raufen - Shackle Camel - Require 35% HP');

-- Unlimited Potential
DELETE FROM `creature` WHERE `id` = '51217';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(453, 51217, 1, 1, 1, 37141, 1, -8991.540, 705.713, 185.784, 6.238, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(454, 51217, 1, 1, 1, 37141, 1, -9164.250, 651.323, 178.648, 3.301, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(455, 51217, 1, 1, 1, 37141, 1, -9191.890, 638.450, 177.564, 4.439, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(456, 51217, 1, 1, 1, 37141, 1, -9122.640, 610.335, 156.223, 2.617, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(457, 51217, 1, 1, 1, 37141, 1, -9388.200, 579.313, 159.326, 3.295, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(458, 51217, 1, 1, 1, 37141, 1, -9423.220, 651.037, 174.664, 2.939, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(459, 51217, 1, 1, 1, 37141, 1, -9237.220, 575.708, 160.797, 0.275, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(460, 51217, 1, 1, 1, 37141, 1, -9455.350, 630.226, 163.960, 2.541, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(461, 51217, 1, 1, 1, 37141, 1, -9198.120, 739.389, 215.001, 2.615, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(462, 51217, 1, 1, 1, 37141, 1, -9892.350, 529.116, 44.665, 2.803, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(463, 51217, 1, 1, 1, 37141, 1, -9811.890, 523.059, 67.961, 0.532, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(464, 51217, 1, 1, 1, 37141, 1, -9930.100, 618.238, 44.615, 1.524, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(465, 51217, 1, 1, 1, 37141, 1, -10009.800, 704.028, 51.827, 0.303, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0),
(466, 51217, 1, 1, 1, 37141, 1, -9779.480, 656.504, 76.343, 2.649, 300, 3, 0, 53681, 0, 1, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE (`entryorguid`='51217') AND (`source_type`='0') AND (`id`='2');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='51217') AND (`source_type`='0') AND (`id`='3');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('51217', '2', '8', '93753', '41', '1000', '1', 'Raufen - On Spell Hit - Force Despawn'),
('51217', '3', '8', '93753', '33', '51188', '7', 'Raufen - On Spell Hit - Give KC');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='93753');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('17', '93753', '31', '1', '3', '51217', 'Raufen - target Cavorting Pygmy');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ErrorType`, `ErrorTextId`, `Comment`) VALUES ('17', '93753', '38', '1', '35', '4', '175', '121', 'Raufen - Require 35% HP');

-- TEMP workaround for Gobbles!
DELETE FROM `creature_questender` WHERE `quest` = '27950';
INSERT INTO `creature_questender` (`id`, `quest`) VALUES ('47159', '27950');

-- Lockdown!
UPDATE `creature_template` SET `unit_flags`='33554688', `ScriptName`='npc_schnottz_guests_trigger' WHERE (`entry`='47970');

-- Missed Me By Zhat Much!
DELETE FROM `creature` WHERE `id` = '47940';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('550', '47940', '1', '1', '1', '0', '0', '-10675.551', '924.585', '26.304', '2.172', '300', '0', '0', '77490', '0', '0', '0', '0', '0', '0');

DELETE FROM `gossip_menu_option` WHERE `menu_id` = '12354';
INSERT INTO `gossip_menu_option` (`menu_id`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES ('12354', 'Alright, let\'s move.', '1', '1');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='15') AND `SourceGroup` IN('12354');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
('15', '12354', '9', '28187', 'Raufen - Show gossip menu with quest only');

DELETE FROM `creature_text` WHERE `entry` = '47957';
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES
('47957', '0', 'Follow me! Zhere is much to be done!', '12', '100', 'Raufen - Missed Me By Zhat Much! quest talk'),
('47957', '1', 'Auch! Zhis is an outrage!', '12', '100', 'Raufen - Missed Me By Zhat Much! quest talk'),
('47957', '2', 'You take a group of miserable bandits, make them part of somezhink historical, and zhis is vhat you get?', '12', '100', 'Raufen - Missed Me By Zhat Much! quest talk'),
('47957', '3', 'I am goink find out who is behind zhis treachery, and you are goink to help me!', '12', '100', 'Raufen - Missed Me By Zhat Much! quest talk'),
('47957', '4', 'Zhis vork is bigger zhan you or me... Bigger zhan anyvone knows!', '12', '100', 'Raufen - Missed Me By Zhat Much! quest talk'),
('47957', '5', 'Zhese vould-be assassins don\'t know who zhey are meddling vizh!', '12', '100', 'Raufen - Missed Me By Zhat Much! quest talk'),
('47957', '6', 'Soon, zhey shall learn... and vhen zhey do, zhey vill tremble!', '12', '100', 'Raufen - Missed Me By Zhat Much! quest talk');

UPDATE `creature_template` SET `ScriptName`='npc_commander_schnottz_q28187' WHERE (`entry`='47940');

UPDATE `creature_template` SET `ScriptName`='npc_commander_schnottz_escort' WHERE (`entry`='47957');

DELETE FROM `script_waypoint` WHERE `entry` = '47957';
INSERT INTO `script_waypoint` (`entry`, `pointid`, `location_x`, `location_y`, `location_z`, `waittime`, `point_comment`) VALUES
('47957', '0', '-10676.14', '944.91', '25.26', '3000', 'RAUFEN_COMMANDER_0'),
('47957', '1', '-10664.74', '978.35', '26.16', '3000', 'RAUFEN_COMMANDER_1'),
('47957', '2', '-10657.56', '998.14', '27.16', '1000', 'RAUFEN_COMMANDER_2'),
('47957', '3', '-10656.16', '1028.07', '23.96', '1000', 'RAUFEN_COMMANDER_3'),
('47957', '4', '-10656.04', '1056.07', '24.49', '1000', 'RAUFEN_COMMANDER_4'),
('47957', '5', '-10644.3', '1059.05', '26.203', '0', 'RAUFEN_COMMANDER_5'),
('47957', '6', '-10637.84', '1044.52', '25.83', '0', 'RAUFEN_COMMANDER_6');

-- Bad Datas
DELETE FROM `gameobject` WHERE `id` IN('207130', '207151', '207166');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
('416', '207130', '1', '1', '1', '-8999.67', '197.632', '1.37239', '1.01229', '0', '0', '0.484809', '0.87462', '300', '255', '1'),
('417', '207151', '1', '1', '1', '-8808.98', '80.8108', '1.37239', '1.02974', '0', '0', '0.492423', '0.870356', '300', '255', '1'),
('418', '207166', '1', '1', '1', '-8810.06', '79.1458', '-21.7706', '1.02974', '0', '0', '0.492423', '0.870356', '300', '255', '1'),
('419', '207166', '1', '1', '1', '-9001.04', '196.299', '-21.7509', '0.994836', '0', '0', '0.477158', '0.878817', '300', '255', '1');

-- delete wrong Harrison Jones spawns
DELETE FROM `creature` WHERE `id` = '48547';

DELETE FROM `gossip_menu_option` WHERE `menu_id` = '12441';
INSERT INTO `gossip_menu_option` (`menu_id`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES ('12441', 'Ready when you are, Doctor Jones!', '1', '1');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='15') AND `SourceGroup` IN('12441');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
('15', '12441', '9', '28403', 'Raufen - Show gossip menu with quest only');

UPDATE `creature_template` SET `ScriptName`='npc_harrison_jones_q28403' WHERE (`entry`='48528');

UPDATE `creature_template` SET `speed_run`='1', `ScriptName`='npc_harrison_jones_bad_datas' WHERE (`entry`='48547');

DELETE FROM `script_waypoint` WHERE `entry` = '48547';
INSERT INTO `script_waypoint` (`entry`, `pointid`, `location_x`, `location_y`, `location_z`, `waittime`, `point_comment`) VALUES
('48547', '0', '-8872.38', '192.35', '-21.765', '1000', 'RAUFEN_HARRISON_0'),
('48547', '1', '-8888.4', '184.73', '-21.724', '0', 'RAUFEN_HARRISON_1'),
('48547', '2', '-8913.9', '198.58', '-21.763', '0', 'RAUFEN_HARRISON_2'),
('48547', '3', '-8949.86', '191.68', '-21.77', '0', 'RAUFEN_HARRISON_3'),
('48547', '4', '-8990.67', '211.59', '-21.8', '0', 'RAUFEN_HARRISON_4'),
('48547', '5', '-8998.14', '199.9', '-21.76', '5000', 'RAUFEN_HARRISON_5'),
('48547', '6', '-8990.14', '213.37', '-21.8', '20000', 'RAUFEN_HARRISON_6'),
('48547', '7', '-8952.84', '193.91', '-21.78', '0', 'RAUFEN_HARRISON_7'),
('48547', '8', '-8916.38', '198.22', '-21.77', '0', 'RAUFEN_HARRISON_8'),
('48547', '9', '-8889.44', '176.85', '-21.67', '0', 'RAUFEN_HARRISON_9'),
('48547', '10', '-8941.5', '76.95', '-20.97', '0', 'RAUFEN_HARRISON_10');

DELETE FROM `creature_text` WHERE `entry` = '48547';
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES
('48547', '0', 'My gut\'s telling me....', '12', '100', 'Raufen - Harrison Jones - Bad Datas talk'),
('48547', '1', '...this way!', '12', '100', 'Raufen - Harrison Jones - Bad Datas talk'),
('48547', '2', 'This should just take a moment.', '12', '100', 'Raufen - Harrison Jones - Bad Datas talk'),
('48547', '3', 'Well, that went smoothly for a change.', '12', '100', 'Raufen - Harrison Jones - Bad Datas talk'),
('48547', '4', 'Too good to be true. I might have known.', '12', '100', 'Raufen - Harrison Jones - Bad Datas talk'),
('48547', '5', 'Looks like we do this the hard way. Let\'s go!', '12', '100', 'Raufen - Harrison Jones - Bad Datas talk');

-- Temp workaround for Two Tents
UPDATE `creature_template` SET `ScriptName`='npc_sullah_two_tents' WHERE (`entry`='48203');

-- Temp workaround for Battlezone, Tipping the Balance, Firing Squad quests
-- REVERT QUERY:
-- UPDATE quest_template SET Flags = Flags & ~65536 WHERE Id IN('27431', '28267', '27990', '27950');

UPDATE quest_template SET Flags = Flags | 65536 WHERE Id IN('27431', '28267', '27990', '27950');
UPDATE `quest_template` SET `Method`='0', `Flags`='136' WHERE (`Id`='27990');
