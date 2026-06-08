-- Pack Your Bags
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='201704') AND (`item`='49756');
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='201705') AND (`item`='49755');

-- Rockjaw Invader shouldn't have quest
DELETE FROM `creature_questrelation` WHERE (`id`='37070') AND (`quest`='24469');

-- Kezan quest area
DELETE FROM `spell_area` WHERE (`spell`='68480') AND (`area`='4737') AND (`quest_start`='14121') AND (`quest_end`='14121');
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `autocast`, `quest_start_status`) VALUES ('68480', '4737', '14121', '14121', '1', '74');

-- Lost isles missing spawns:
-- Gyrochoppa
DELETE FROM `creature` WHERE (`id`='36127');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('493', '36127', '648', '1', '1', '0', '1', '849.189', '3334.299', '6.862', '1.496', '300', '0', '0', '198', '0', '0', '0', '0', '0', '0');

-- Scout Brax
DELETE FROM `creature` WHERE (`id`='36112');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('486', '36112', '648', '1', '1', '0', '1', '1083.406', '3239.451', '82.355', '2.835', '300', '0', '0', '156', '0', '0', '0', '0', '0', '0');

-- Thrall for Precious Cargo quest
DELETE FROM `creature` WHERE (`id`='36145');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('542', '36145', '648', '1', '1', '0', '1', '993.053', '3852.509', '3.227', '4.263', '300', '0', '0', '85892', '4735', '0', '0', '0', '0', '0');

-- Stocking up
DELETE FROM `fishing_loot_template` WHERE `item` = '69912';
INSERT INTO `fishing_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('1657', '69912', '-35');

-- The Race to Restock
UPDATE `fishing_loot_template` SET `ChanceOrQuestChance`='-40', `entry`='223' WHERE `item` IN('69967', '69964');

-- A Furious Catch
UPDATE `fishing_loot_template` SET `entry`='814' WHERE (`entry`='14') AND (`item`='58951');
UPDATE `fishing_loot_template` SET `ChanceOrQuestChance`='-40' WHERE (`item`='58951');

-- Fish fer Squirky
DELETE FROM `creature` WHERE `id` = '53544';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('487', '53544', '0', '1', '1', '0', '0', '-4609.17', '-1095.77', '505.063', '2.79253', '120', '0', '0', '1', '0', '0', '0', '0', '0');
UPDATE `creature_template` SET `faction_A` = 35, `faction_H` = 35, `speed_run` = 1.42857, `mindmg` = 1, `maxdmg` = 2, `attackpower` = 6, `baseattacktime` = 2000, `WDBVerified` = 15595 WHERE `entry` = 53544;

DELETE FROM `fishing_loot_template` WHERE (`entry`='1537') AND (`item`='69933');
INSERT INTO `fishing_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('1537', '69933', '80');

DELETE FROM `conditions` WHERE `SourceEntry`=69933;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(3, 1537, 69933, 0, 0, 9, 0, 29344, 0, 0, 0, 0, '', 'show loot if player has quest');

DELETE FROM `spell_scripts` WHERE  `id`=99431;
INSERT INTO `spell_scripts` (`id`, `effIndex`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(99431, 0, 0, 8, 53543, 0, 0, 0, 0, 0, 0);

DELETE FROM `conditions` WHERE  `SourceEntry`=99431;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 99431, 0, 0, 29, 0, 53544, 5, 0, 0, 0, '', 'Cast spell if caster is near creature');

-- One fer the Ages (10133)
DELETE FROM `fishing_loot_template` WHERE `item` = '69932';
INSERT INTO `fishing_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('1537', '69932', '80');
DELETE FROM `conditions` WHERE `SourceEntry`=69932;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(3, 1537, 69932, 0, 0, 9, 0, 29343, 0, 0, 0, 0, '', 'show loot if player has quest');

-- I Need to Cask a Favor (10128)
UPDATE `creature_template` SET `ScriptName`='npc_daryl_riknussun' WHERE  `entry`=5159;

DELETE FROM `gameobject` WHERE `id` = '208872';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('1000', '208872', '0', '1', '1', '-5597.49', '-505.41', '401.333', '5.44543', '0', '0', '0', '1', '120', '255', '1');

-- Tadpole Terror (11397)
UPDATE `fishing_loot_template` SET `entry`='810' WHERE (`entry`='85') AND (`item`='69905');

-- The Ring's the Thing (10226)
UPDATE `creature_template` SET `npcflag`='82' WHERE (`entry`='30709');

-- Arcane Sliver drop-rate (11434)
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-75' WHERE (`item`='20482');

-- Dark Iron Scheming (10694)
DELETE FROM `creature_loot_template` WHERE `item` = '56264';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('6124', '56264', '-100');

-- Fresh From The Hills (10623)
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='49233');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='49233') AND (`source_type`='0') AND (`id`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_flags`, `event_param2`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES ('49233', '32', '1', '10000', '11', '91850', '19', '7', 'Raufen - Fresh From The Hills - Add Item');

-- An Old Favorite (10575)
DELETE FROM `fishing_loot_template` WHERE (`entry`='141') AND (`item`='69987');
INSERT INTO `fishing_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('141', '69987', '-75');

-- The Secret to Perfect Kimchi (10578)
DELETE FROM `gameobject_loot_template` WHERE (`entry`='39754') AND (`item`='69898');
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES ('39754', '69898', '-100', '1', '0', '1', '1');

DELETE FROM `gameobject` WHERE `id` = '208814'
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(801, 208814, 1, 1, 1, 9974.740, 2424.540, 1315.270, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(802, 208814, 1, 1, 1, 10112.000, 2179.290, 1327.190, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(803, 208814, 1, 1, 1, 10032.200, 2229.100, 1328.660, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(804, 208814, 1, 1, 1, 10057.500, 2258.920, 1327.900, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(805, 208814, 1, 1, 1, 10132.200, 2242.670, 1328.110, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(806, 208814, 1, 1, 1, 10154.500, 2263.040, 1329.220, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(807, 208814, 1, 1, 1, 10103.900, 2283.380, 1328.490, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(808, 208814, 1, 1, 1, 9986.750, 2265.790, 1332.260, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(809, 208814, 1, 1, 1, 10071.400, 2322.670, 1317.970, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(810, 208814, 1, 1, 1, 10047.600, 2328.310, 1318.970, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(811, 208814, 1, 1, 1, 10129.100, 2335.980, 1327.580, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(812, 208814, 1, 1, 1, 10141.300, 2346.170, 1327.510, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(813, 208814, 1, 1, 1, 10092.500, 2383.080, 1314.760, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(814, 208814, 1, 1, 1, 9967.050, 2362.700, 1316.760, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(815, 208814, 1, 1, 1, 10098.300, 2402.900, 1317.410, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(816, 208814, 1, 1, 1, 10116.000, 2402.250, 1317.090, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(817, 208814, 1, 1, 1, 10017.700, 2415.720, 1316.790, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(818, 208814, 1, 1, 1, 10082.400, 2445.410, 1317.730, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(819, 208814, 1, 1, 1, 10080.700, 2482.310, 1319.740, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(820, 208814, 1, 1, 1, 10081.900, 2494.140, 1317.930, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(821, 208814, 1, 1, 1, 9921.670, 2516.570, 1318.130, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(822, 208814, 1, 1, 1, 9961.220, 2540.120, 1317.660, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(823, 208814, 1, 1, 1, 9928.610, 2538.510, 1318.530, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(824, 208814, 1, 1, 1, 9964.730, 2602.730, 1316.410, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(825, 208814, 1, 1, 1, 9902.750, 2565.950, 1316.140, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(826, 208814, 1, 1, 1, 10060.500, 2600.670, 1316.420, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(827, 208814, 1, 1, 1, 9884.650, 2571.350, 1315.640, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(828, 208814, 1, 1, 1, 9924.090, 2614.980, 1316.520, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(829, 208814, 1, 1, 1, 9983.110, 2649.680, 1315.540, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(830, 208814, 1, 1, 1, 10064.300, 2649.910, 1316.490, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(831, 208814, 1, 1, 1, 9866.160, 2565.040, 1316.190, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(832, 208814, 1, 1, 1, 10082.300, 2585.360, 1319.960, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(833, 208814, 1, 1, 1, 10092.700, 2545.080, 1318.690, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(834, 208814, 1, 1, 1, 10113.200, 2549.700, 1320.800, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(835, 208814, 1, 1, 1, 10155.300, 2560.210, 1321.690, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(836, 208814, 1, 1, 1, 10162.100, 2557.480, 1321.500, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(837, 208814, 1, 1, 1, 10134.700, 2501.360, 1328.850, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(838, 208814, 1, 1, 1, 10173.200, 2534.370, 1328.620, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(839, 208814, 1, 1, 1, 10118.800, 2446.360, 1318.010, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(840, 208814, 1, 1, 1, 10184.900, 2468.830, 1328.960, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(841, 208814, 1, 1, 1, 10223.100, 2445.790, 1330.490, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(842, 208814, 1, 1, 1, 10139.600, 2414.850, 1316.650, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(843, 208814, 1, 1, 1, 10198.900, 2417.640, 1329.080, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(844, 208814, 1, 1, 1, 10168.900, 2320.770, 1328.690, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(845, 208814, 1, 1, 1, 10203.300, 2364.430, 1328.890, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(846, 208814, 1, 1, 1, 10240.200, 2371.790, 1329.030, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(847, 208814, 1, 1, 1, 10167.500, 2254.410, 1330.060, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(848, 208814, 1, 1, 1, 9979.900, 2183.730, 1328.240, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(849, 208814, 1, 1, 1, 9928.040, 2152.650, 1328.880, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(850, 208814, 1, 1, 1, 9908.230, 2189.860, 1327.980, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(851, 208814, 1, 1, 1, 9862.510, 2236.000, 1328.710, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(852, 208814, 1, 1, 1, 9870.960, 2217.730, 1327.560, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(853, 208814, 1, 1, 1, 9871.780, 2163.360, 1329.100, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(854, 208814, 1, 1, 1, 9871.080, 2265.310, 1329.190, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(855, 208814, 1, 1, 1, 9840.170, 2215.840, 1328.370, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(856, 208814, 1, 1, 1, 9814.840, 2162.860, 1327.960, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(857, 208814, 1, 1, 1, 9809.620, 2210.650, 1327.860, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(858, 208814, 1, 1, 1, 9838.000, 2265.050, 1328.220, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(859, 208814, 1, 1, 1, 9839.310, 2269.930, 1327.950, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(860, 208814, 1, 1, 1, 9749.690, 2234.560, 1328.810, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(861, 208814, 1, 1, 1, 9736.470, 2247.540, 1327.490, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(862, 208814, 1, 1, 1, 9813.090, 2314.230, 1316.780, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(863, 208814, 1, 1, 1, 9726.220, 2275.070, 1328.170, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(864, 208814, 1, 1, 1, 9785.190, 2319.180, 1318.740, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(865, 208814, 1, 1, 1, 9824.040, 2322.760, 1315.720, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(866, 208814, 1, 1, 1, 9830.110, 2352.570, 1314.700, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(867, 208814, 1, 1, 1, 9687.960, 2266.070, 1327.790, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(868, 208814, 1, 1, 1, 9726.680, 2334.160, 1328.760, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(869, 208814, 1, 1, 1, 9703.110, 2348.480, 1328.080, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(870, 208814, 1, 1, 1, 9694.450, 2387.860, 1327.180, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(871, 208814, 1, 1, 1, 9725.830, 2392.980, 1319.950, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(872, 208814, 1, 1, 1, 9682.560, 2388.450, 1327.720, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(873, 208814, 1, 1, 1, 9686.420, 2418.090, 1327.690, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(874, 208814, 1, 1, 1, 9831.310, 2568.140, 1316.180, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(875, 208814, 1, 1, 1, 9857.790, 2447.680, 1316.610, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(876, 208814, 1, 1, 1, 9901.740, 2443.310, 1314.470, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(877, 208814, 1, 1, 1, 10010.200, 2153.130, 1328.810, 0.000, 0, 0, 0, 1, 120, 255, 1, 0);

-- The Twilight Egg
DELETE FROM `gameobject_questrelation` WHERE (`id`='207359') AND (`quest`='25644');
INSERT INTO `gameobject_questrelation` (`id`, `quest`) VALUES ('207359', '25644');

-- Brood of Evil
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-75' WHERE (`entry`='40687') AND (`item`='54973');

DELETE FROM `creature` WHERE `id` = '40687';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`) VALUES
('878', '40687', '1', '1', '1', '29179', '0', '3996.1', '-3431.56', '1010.92', '3.81287', '30', '0', '0', '44679', '8338', '0'),
('879', '40687', '1', '1', '1', '29179', '0', '3971.77', '-3415.65', '1010.38', '4.43314', '30', '0', '0', '44679', '8338', '0');

-- Death to the Broodmother
UPDATE `creature_template` SET `minlevel`='82', `maxlevel`='82', `exp`='3', `faction_A`='2253', `faction_H`='2253', `rank`='2', `mindmg`='420', `maxdmg`='631', `attackpower`='157', `dmg_multiplier`='30.6' WHERE (`entry`='40974');

DELETE FROM `creature` WHERE `id` = '40974';

DELETE FROM `event_scripts` WHERE (`id`='24603');
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `x`, `y`, `z`, `o`) VALUES ('24603', '3', '10', '40974', '300000', '3773', '-3233', '983', '4');

-- Baby Stealers (11478) - Make all eggs lootable
UPDATE `gameobject_template` SET `data0`='1690', `data1`='191770' WHERE (`entry`='191773');

-- Portents of Uldum - spawned  Historian Karnik (11475)
DELETE FROM `creature` WHERE `id` = '2916';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`) VALUES ('880', '2916', '0', '1', '1', '3595', '0', '-4631.63', '-1326.66', '503.465', '1.76278', '300', '0', '0', '484', '0', '0');

-- Winterfall Activity (11470)
UPDATE `conditions` SET `ConditionValue1`='28522' WHERE (`SourceTypeOrReferenceId`='1') AND (`SourceEntry`='21383') AND ConditionTypeOrReference`='8') AND (`ConditionValue1`='8464');

-- Freedom for the Lingering (11446)
DELETE FROM `gameobject_involvedrelation` WHERE (`id`='188419') AND (`quest`='12031');
INSERT INTO `gameobject_involvedrelation` (`id`, `quest`) VALUES ('188419', '12031');
