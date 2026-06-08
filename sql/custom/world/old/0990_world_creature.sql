-- Bosses in Violet Hold shouldnt move
UPDATE creature SET MovementType = 0 WHERE map = 608;

-- (14105) Cerellean Whiteclaw spawned
DELETE FROM `creature` WHERE `id` = '32959';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('4231', '32959', '1', '1', '1', '1757', '0', '7384.1', '-223.969', '8.78887', '4.50295', '300', '0', '0', '328', '0', '0', '0');

-- (14208) Gilblin Plunderer
DELETE FROM `creature` WHERE `id` = '41746';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(4497, 41746, 0, 1, 1, 0, 0, -4414.780, 4064.390, -31.691, 0.782, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4498, 41746, 0, 1, 1, 0, 0, -4407.540, 4037.580, -41.178, 5.111, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4499, 41746, 0, 1, 1, 0, 0, -4360.160, 4007.950, -23.119, 3.950, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4500, 41746, 0, 1, 1, 0, 0, -4471.190, 3956.450, -74.221, 4.414, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4501, 41746, 0, 1, 1, 0, 0, -4510.420, 3992.470, -77.000, 0.570, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4502, 41746, 0, 1, 1, 0, 0, -4440.400, 4059.680, -39.653, 3.956, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4503, 41746, 0, 1, 1, 0, 0, -4440.410, 4034.020, -53.249, 3.656, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4504, 41746, 0, 1, 1, 0, 0, -4464.680, 4045.970, -63.344, 2.754, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4505, 41746, 0, 1, 1, 0, 0, -4510.490, 4025.540, -67.280, 3.586, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4506, 41746, 0, 1, 1, 0, 0, -4601.750, 4061.140, -69.652, 4.680, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4507, 41746, 0, 1, 1, 0, 0, -4572.860, 4064.480, -70.335, 0.811, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4508, 41746, 0, 1, 1, 0, 0, -4611.560, 4036.810, -71.821, 6.035, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4509, 41746, 0, 1, 1, 0, 0, -4618.820, 4103.670, -71.227, 2.684, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4510, 41746, 0, 1, 1, 0, 0, -4654.700, 4080.260, -69.334, 0.992, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4511, 41746, 0, 1, 1, 0, 0, -4693.260, 4032.360, -77.664, 6.266, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4512, 41746, 0, 1, 1, 0, 0, -4713.700, 4014.160, -71.914, 4.513, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4513, 41746, 0, 1, 1, 0, 0, -4704.020, 3996.140, -83.631, 5.074, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4514, 41746, 0, 1, 1, 0, 0, -4672.510, 3981.260, -81.811, 0.793, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(4515, 41746, 0, 1, 1, 0, 0, -4747.360, 4046.010, -82.223, 6.152, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0);

-- (13592) Fixed faction of Broyk
UPDATE `creature_template` SET `faction_A`='125', `faction_H`='125' WHERE (`entry`='34510');

-- (12618, 12619) Darkwood Broodmother and Darkwood Lurker skinnable
UPDATE `skinning_loot_template` SET `lootmode`='1' WHERE `entry` IN('46508', '46507');

-- (12200) Corrected model of Dragonflayer Hunting Hound
UPDATE `creature` SET `modelid`='37572' WHERE `id` = '23994';

-- (14268) Spawned Mahka in Southern Barrens
DELETE FROM `creature` WHERE `id` = '37812';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('153971', '37812', '1', '1', '1', '0', '0', '-4017.23', '-1990.21', '92.7356', '1.39626', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- (14015) Rembar Bellanne <Provisioner> vendor template
DELETE FROM `npc_vendor` WHERE `entry` = '43419';
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `type`) VALUES
('43419', '1', '159', '0', '0', '0', '1'),
('43419', '2', '1179', '0', '0', '0', '1'),
('43419', '7', '4470', '0', '0', '0', '1'),
('43419', '5', '4496', '0', '0', '0', '1'),
('43419', '6', '4498', '0', '0', '0', '1'),
('43419', '3', '4540', '0', '0', '0', '1'),
('43419', '4', '4541', '0', '0', '0', '1'),
('43419', '8', '5042', '0', '0', '0', '1');

-- (13702) Spawned Arctanus
DELETE FROM `creature` WHERE `id` = '34292';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('178007', '34292', '1', '1', '1', '0', '0', '2492.7', '-1303.6', '135.117', '0.0349066', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- (12533) Fixed template of King Moltron
UPDATE `creature_template` SET `minlevel`='82', `maxlevel`='82', `exp`='3', `faction_A`='2234', `faction_H`='2234', `mindmg`='3600', `maxdmg`='5900', `attackpower`='2400', `dmg_multiplier`='10', `baseattacktime`='2000' WHERE (`entry`='40998');

-- (14053) Spawned Mylune
DELETE FROM `creature` WHERE `id` = '52671';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('17892', '52671', '1', '1', '1', '25082', '0', '4439.89', '-2079.85', '1206.1', '5.39307', '300', '0', '0', '77490', '0', '0', '0');

-- (12615) Spawned Vin
DELETE FROM `creature` WHERE `id` = '54117';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('30425', '54117', '0', '1', '1', '0', '0', '-8606.63', '699.455', '97.1096', '1.98968', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- (10658, 12205) Fixed spawn of Earthmender Sophurus and Earthmender Splinthoof
DELETE FROM `pool_creature` WHERE (`guid`='76723');
DELETE FROM `pool_creature` WHERE (`guid`='76724');
DELETE FROM `pool_creature` WHERE (`guid`='76725');

-- (13283) Spawned Cork Gizelton
DELETE FROM `creature` WHERE `id` = '11625';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('40730', '11625', '1', '1', '1', '11629', '0', '-1942.03', '2435.75', '60.3215', '3.96898', '300', '0', '0', '1395', '0', '0', '0');

-- (14163) Fixed drop of Weather-Beaten Coin
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='100' WHERE (`entry`='43454') AND (`item`='59143');

-- (14199) Hyjal Guardian fighting creatures will no longer kill them
UPDATE `creature_template` SET `ScriptName`='npc_hyjal_combat_guardians' WHERE `entry` IN('38915', '38902');

-- (14085) Spawned Mazoga
DELETE FROM `creature` WHERE `id` = '38968';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('40731', '38968', '1', '1', '1', '31217', '0', '-7435.9', '-2880.45', '8.79371', '3.28122', '300', '0', '0', '3696', '0', '0', '0');

-- (13858) Spawned Crusader Lord Dalfors
DELETE FROM `creature` WHERE `id` = '30224';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('138668', '30224', '571', '1', '6', '0', '0', '6259.09', '46.9782', '388.4', '0.977384', '300', '0', '0', '88200', '63904', '0', '0');

-- (13260) Spawned The Bomb for quest They Set Them Up The Bomb!
UPDATE `creature_template` SET `minlevel`='30', `maxlevel`='30', `faction_A`='7', `faction_H`='7' WHERE (`entry`='40988');
DELETE FROM `creature` WHERE `id` = '40988';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('40732', '40988', '1', '1', '1', '32236', '0', '1005.73', '-420.611', '9.74126', '0', '300', '0', '0', '955', '0', '0', '0', '0', '0');

DELETE FROM `gameobject_queststarter` WHERE `id` = '195134';
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES ('195134', '13981');
DELETE FROM `gameobject` WHERE `id` = '195134';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('77198', '195134', '1', '1', '1', '2311.96', '-963.543', '117.651', '4.13643', '0', '0', '0', '1', '120', '255', '1');

-- (13257) Spawned Minx
DELETE FROM `creature` WHERE `id` = '40881';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('40733', '40881', '1', '1', '1', '0', '0', '927.846', '-274.866', '22.4111', '5.34071', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- (13432) Spawned Sunreaver Agent for The Sunreaver Plan
DELETE FROM `creature` WHERE `id` = '36776';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('40734', '36776', '571', '1', '1', '30438', '1', '5916.81', '554.344', '609.942', '3.85718', '120', '0', '0', '17010', '0', '0', '0', '0', '0');

-- (13342) Spawned Black Blood of Draenor
DELETE FROM `creature` WHERE `id` = '23286';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(35224, 23286, 530, 1, 1, 0, 0, -5131.780, 676.455, 39.969, 2.730, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0),
(35225, 23286, 530, 1, 1, 0, 0, -5031.130, 611.928, 18.548, 5.541, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0),
(35226, 23286, 530, 1, 1, 0, 0, -5034.560, 351.159, 2.625, 0.190, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0),
(35227, 23286, 530, 1, 1, 0, 0, -5130.950, 258.301, -32.923, 3.791, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0),
(35228, 23286, 530, 1, 1, 0, 0, -5128.100, 426.904, -11.476, 0.309, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0),
(35229, 23286, 530, 1, 1, 0, 0, -5048.540, 452.742, -12.216, 4.981, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0),
(35230, 23286, 530, 1, 1, 0, 0, -5013.250, 546.614, -4.474, 4.582, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0),
(35231, 23286, 530, 1, 1, 0, 0, -5102.490, 518.483, -10.967, 4.889, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0),
(35232, 23286, 530, 1, 1, 0, 0, -5012.190, 280.135, -0.545, 2.488, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0),
(35233, 23286, 530, 1, 1, 0, 0, -5032.660, 162.460, -14.555, 2.620, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0),
(35234, 23286, 530, 1, 1, 0, 0, -5180.400, 160.744, -11.902, 5.903, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0),
(35235, 23286, 530, 1, 1, 0, 0, -4958.740, 352.647, -2.146, 3.931, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0),
(35236, 23286, 530, 1, 1, 0, 0, -4927.200, 543.691, 6.076, 2.396, 600, 0, 0, 5240, 0, 0, 0, 0, 0, 0);

-- (10362) Fixed vendor template of "Chef" Overheat
DELETE FROM `npc_vendor` WHERE `entry` = '48060';
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `type`) VALUES
('48060', '0', '159', '0', '0', '0', '1'),
('48060', '0', '2678', '0', '0', '0', '1'),
('48060', '0', '16767', '3', '3600', '0', '1'),
('48060', '0', '21099', '0', '0', '0', '1'),
('48060', '0', '21219', '0', '0', '0', '1'),
('48060', '0', '30817', '0', '0', '0', '1');

-- (10555) Sylannia will now sell Sasparilla Sinker and Stamp Thunderhorn will now sell Salty Sea Dog
DELETE FROM `npc_vendor` WHERE (`entry`='14844') AND (`item`='74822');
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `type`) VALUES ('14844', '0', '74822', '0', '0', '0', '1');
DELETE FROM `npc_vendor` WHERE (`entry`='14845') AND (`item`='73260');
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `type`) VALUES ('14845', '0', '73260', '0', '0', '0', '1');

-- (12579) Spawned Bwemba (Alliance version in Stormwind)
DELETE FROM `creature` WHERE `id` = '52654';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('31436', '52654', '0', '1', '1', '0', '1', '-8335.13', '1272.46', '3.84482', '4.60767', '120', '0', '0', '1', '0', '0', '0', '0', '0');
UPDATE `creature_template` SET `faction_A`='35', `faction_H`='35', `npcflag`='3' WHERE (`entry`='52654');

DELETE FROM `creature_questender` WHERE (`id`='52654') AND (`quest`='29158');
INSERT INTO `creature_questender` (`id`, `quest`) VALUES ('52654', '29158');

-- (11783) Spawned Officer Jankie
DELETE FROM `creature` WHERE `id` = '36410';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('373731', '36410', '1', '1', '1', '0', '0', '175.338', '1782.81', '89.6453', '5.6715', '300', '0', '0', '1848', '0', '0', '0', '0', '0');

-- (12758) Spawned Maximillian of Northshire
DELETE FROM `creature` WHERE `id` = '38237';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('280806', '38237', '1', '1', '1', '30999', '1', '-7228.15', '-599.62', '-271.164', '1.15192', '300', '0', '0', '2442', '2434', '0', '0', '0', '0');
