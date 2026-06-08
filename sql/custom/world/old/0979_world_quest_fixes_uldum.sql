-- Budd's Plan
DELETE FROM `gameobject_loot_template` WHERE `item` = '62821';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('206588', '62821', '-100'),
('206591', '62821', '-100');

DELETE FROM `gameobject` WHERE `id` IN('206588', '206591');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
('28801', '206588', '1', '1', '1', '-11008.8', '-1361.59', '12.2339', '0', '0', '0', '-0.366501', '0.930418', '300', '100', '1'),
('28802', '206588', '1', '1', '1', '-11116.1', '-1390.73', '12.2273', '0', '0', '0', '-0.66913', '0.743145', '300', '100', '1'),
('28803', '206588', '1', '1', '1', '-11088.3', '-1337.69', '12.3042', '0', '0', '0', '0', '1', '300', '100', '1'),
('28804', '206588', '1', '1', '1', '-11027.7', '-1320.94', '12.2415', '0', '0', '0', '0', '1', '300', '100', '1'),
('28805', '206588', '1', '1', '1', '-11100.8', '-1273.78', '13.395', '0', '0', '0', '0', '1', '300', '100', '1'),
('28806', '206588', '1', '1', '1', '-11132.5', '-1322.1', '12.7107', '0', '0', '0', '0.34202', '0.939693', '300', '100', '1'),
('28807', '206591', '1', '1', '1', '-11013.9', '-1386.1', '12.6462', '0', '0', '0', '-0.958819', '0.284016', '300', '100', '1'),
('28808', '206591', '1', '1', '1', '-11133.1', '-1327.69', '12.8276', '0', '0', '0', '-0.743144', '0.669132', '300', '100', '1'),
('28809', '206591', '1', '1', '1', '-11064.8', '-1273.31', '13.5378', '0', '0', '0', '0.861628', '0.50754', '300', '100', '1');

-- Kavem the Callous
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='47567') AND (`item`='62817');

DELETE FROM `creature` WHERE `id` ='47567';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('183304', '47567', '1', '1', '1', '0', '1', '-11083.2', '-1274.33', '12.9304', '5.37561', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- Smoke in Their Eyes
DELETE FROM `quest_template_addon` WHERE `Id` = '27923';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `Comment`) VALUES ('27923', '-206684', '5', 'Smoke in Their Eyes');

UPDATE `gameobject_template` SET `displayId`='8701' WHERE (`entry`='206684');

DELETE FROM `gameobject` WHERE `id` = '206684';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
('28810', '206684', '1', '1', '1', '-11025.3', '-1397.11', '10.8068', '0', '0', '0', '0.66262', '0.748956', '300', '255', '1'),
('28811', '206684', '1', '1', '1', '-11102.6', '-1422.79', '10.8068', '0', '0', '0', '0.958819', '0.284016', '300', '255', '1'),
('28812', '206684', '1', '1', '1', '-11145', '-1449.7', '10.8068', '0', '0', '0', '0.66262', '0.748956', '300', '255', '1'),
('28813', '206684', '1', '1', '1', '-11041.4', '-1375.85', '10.8068', '0', '0', '0', '0.66262', '0.748956', '300', '255', '1'),
('28814', '206684', '1', '1', '1', '-11075.6', '-1333.9', '10.8068', '0', '0', '0', '0.484809', '0.87462', '300', '255', '1'),
('28815', '206684', '1', '1', '1', '-11080.2', '-1314.31', '10.8068', '0', '0', '0', '0.66262', '0.748956', '300', '255', '1'),
('28816', '206684', '1', '1', '1', '-11105.9', '-1312.27', '10.8068', '0', '0', '0', '0.66262', '0.748956', '300', '255', '1'),
('28817', '206684', '1', '1', '1', '-11135.2', '-1382.03', '10.8073', '0', '0', '0', '0.66262', '0.748956', '300', '255', '1'),
('28818', '206684', '1', '1', '1', '-11082.7', '-1407.14', '10.8068', '0', '0', '0', '0.771625', '0.636078', '300', '255', '1');

-- Venomblood Antidote
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='88882') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='31');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='88882') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='36');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('17', '88882', '36', '1', '0', '1', 'Drain Venom - target corpse');

-- Impending Retribution
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('47715', '46603', '47930');

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN('12358', '12356', '12361');
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`, `box_text`) VALUES
('12356', '0', '0', 'King Phaoris sent me to ask you about Neferset activity', '1', '1', '12357', '0', '0', '0', '0', ''),
('12358', '0', '0', 'I might be able to help. Were the Neferset behind this?', '1', '1', '12359', '0', '0', '0', '0', ''),
('12361', '0', '0', 'The king wishes to be informed about recent Neferset activity.', '1', '1', '12360', '0', '0', '0', '0', '');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('47715', '46603', '47930');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('46603', '0', '62', '12356', '33', '47932', '7', 'Raufen - On Gossip Select - Give KC'),
('47715', '0', '62', '12358', '33', '47933', '7', 'Raufen - On Gossip Select - Give KC'),
('47930', '0', '62', '12361', '33', '47936', '7', 'Raufen - On Gossip Select - Give KC');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='15') AND `SourceGroup` IN('12358', '12356', '12361');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
('15', '12358', '9', '28134', 'Raufen - Show gossip menu with quest'),
('15', '12356', '9', '28134', 'Raufen - Show gossip menu with quest'),
('15', '12361', '9', '28134', 'Raufen - Show gossip menu with quest');

-- The Scepter of Orsis
DELETE FROM `gameobject_loot_template` WHERE `item` = '62267';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('205824', '62267', '-100');

UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='46041') AND (`item`='61971');

-- The Cypher of Keset
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='49214') AND (`item`='64649');

-- Bleeding the Enemy
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = '-100' WHERE `item` = '64352';

-- Traitors!
UPDATE `creature_template` SET `VehicleId`='1267' WHERE (`entry`='47473');

-- Camera Trigger
DELETE FROM `creature` WHERE `id` = '47473';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('5032', '47473', '1', '1', '1', '0', '0', '-10962.554', '-1378.438', '35.528', '5.437', '300', '0', '0', '42', '0', '0', '0', '0', '0', '0');
UPDATE `creature_template` SET `ScriptName`='npc_uldum_camera' WHERE (`entry`='47473');

-- Neferset Frond gameobject
DELETE FROM `gameobject` WHERE `id` = '206579';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('28800', '206579', '1', '1', '1', '-10965.3', '-1381.42', '35.5283', '0', '0', '0', '0.737277', '0.675591', '300', '255', '1', '0');
UPDATE `gameobject_template` SET `AIName`='go_neferset_frond' WHERE (`entry`='206579');

-- Siamat spawned
DELETE FROM `creature` WHERE `id` = '47451';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('5033', '47451', '1', '1', '1', '0', '0', '-10948.484', '-1400.069', '35.49', '0.356', '300', '0', '0', '820', '420', '0', '0', '0', '0', '0');
-- Traitors spawned
DELETE FROM `creature` WHERE `id` = '47478';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
('5034', '47478', '1', '1', '1', '0', '0', '-10937.716', '-1392.203', '35.529', '3.635', '300', '0', '0', '42', '0', '0', '0', '0', '0', '0'),
('5035', '47478', '1', '1', '1', '0', '0', '-10935.897', '-1396.677', '35.529', '3.456', '300', '0', '0', '42', '0', '0', '0', '0', '0', '0');

DELETE FROM `creature_text` WHERE `entry` = '47451';
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES
('47451', '0', 'You\'re the last of your tribe with any sense left. As a reward for giving us Prince Nadun, I grant you the gift that is your birthright and more!', '12', '100', 'Raufen - Traitors quest'),
('47451', '1', 'Your makers failed you... your flawed race succumbed to the curse of flesh! Lord Deathwing\'s gift makes you perfect again!', '12', '100', 'Raufen - Traitors quest');

-- Prince Nadun for Al'Akir's Vengeance
DELETE FROM `creature` WHERE `id` = '45799';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('5036', '45799', '1', '1', '1', '35131', '0', '-9596.83', '-360.608', '96.2326', '1.20428', '300', '0', '0', '53681', '0', '0', '0');
-- General Ammantep
DELETE FROM `creature` WHERE `id` = '45772';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('5037', '45772', '1', '1', '1', '35995', '0', '-9589.92', '-364.141', '96.2326', '1.72788', '300', '0', '0', '53681', '0', '0', '0');

-- Under the Choking Sands
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '45715';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('45715', '85372', '1');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='45715') AND (`SourceEntry`='85372');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '45715', '85372', '9', '27519', 'Raufen - require quest for spellclick');

UPDATE `smart_scripts` SET `event_type`='8', `event_param1`='85372' WHERE (`entryorguid`='45715') AND (`source_type`='0') AND (`id`='0') AND (`link`='1');

-- Prophet Hadassi
DELETE FROM `creature` WHERE `id` = '46003';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('5038', '46003', '1', '1', '1', '0', '1', '-9703.3', '-35.6406', '88.3794', '1.81514', '120', '0', '0', '1', '0', '0', '0', '0', '0');
DELETE FROM `creature_template_aura` WHERE `entry` = '46003';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('46003', '29266');
DELETE FROM `creature_template_bytes` WHERE `entry` = '46003';
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES ('46003', '1', '1');

-- Prequest for The High Commander's Vote
UPDATE `quest_template` SET `PrevQuestId`='27628' WHERE (`Id`='27631');

-- Stopping the Spread
DELETE FROM `quest_template_addon` WHERE `Id` = '27836';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `Comment`) VALUES ('27836', '-206390', '6', 'Stopping the Spread req eggs');
DELETE FROM `gameobject` WHERE `id` = '206390';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(77594, 206390, 1, 1, 1, -9827.770, -802.035, 60.878, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(77597, 206390, 1, 1, 1, -9855.270, -783.536, 52.983, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(77598, 206390, 1, 1, 1, -9776.710, -785.457, 72.089, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(77602, 206390, 1, 1, 1, -9631.630, -735.905, 91.720, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(77603, 206390, 1, 1, 1, -9596.740, -737.722, 82.392, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(77604, 206390, 1, 1, 1, -9511.260, -756.514, 83.279, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(77605, 206390, 1, 1, 1, -9490.850, -758.682, 89.984, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(77607, 206390, 1, 1, 1, -9457.220, -729.286, 92.063, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(77608, 206390, 1, 1, 1, -9426.250, -703.016, 93.238, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(77668, 206390, 1, 1, 1, -9526.630, -1128.600, 80.660, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(77669, 206390, 1, 1, 1, -9590.010, -1100.280, 77.394, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(77670, 206390, 1, 1, 1, -9589.680, -1128.490, 82.453, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(77754, 206390, 1, 1, 1, -9457.430, -1191.560, 82.483, 0.000, 0, 0, 0, 1, 120, 255, 1, 0);

-- Tanotep's Son
UPDATE `quest_template` SET `Flags`='262280' WHERE (`Id`='27632');

-- Salhet for Salhet's Secret
UPDATE `creature` SET `phaseMask`='0', `guid` = '5039' WHERE (`id`='48022');

-- Belloc Brightblade spawned
DELETE FROM `creature` WHERE `id` = '47670';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('5040', '47670', '1', '1', '1', '0', '1', '-10694.4', '932.092', '26.7455', '4.93928', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- Angered Spirits
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='87996') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='31');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='87996') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='38');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('17', '87996', '38', '1', '50', '2', 'Raufen - Fire LPAC require lower than 50% HP');

-- Harrison Jones at the Oasis of Vir'sar
DELETE FROM `creature` WHERE `id` = '48186';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('5041', '48186', '1', '1', '1', '22354', '0', '-8341.09', '767.182', '152.618', '2.63545', '300', '0', '0', '774900', '0', '0', '0');

-- Harrison Jones to start Meet Me In Vir'sar
DELETE FROM `creature` WHERE `id` = '48162';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('5060', '48162', '1', '1', '1', '22354', '0', '-10517.2', '982.76', '44.0004', '1.98968', '300', '0', '0', '774900', '0', '0', '0');

-- Sullah for Friend of a Friend
DELETE FROM `creature` WHERE `id` = '48203';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('5061', '48203', '1', '1', '1', '36043', '0', '-8360.76', '792.823', '150.845', '4.34587', '300', '0', '0', '774900', '0', '0', '0');

-- Sullah for Sullah
DELETE FROM `creature` WHERE `id` = '48431';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('5062', '48431', '1', '1', '1', '36043', '0', '-8931.12', '607.832', '151.34', '2.47837', '300', '0', '0', '774900', '0', '0', '0');

-- Sending a Message (NPCs spawned)
DELETE FROM `creature` WHERE `id` IN('47981', '47980', '47978');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES
('5042', '47981', '1', '1', '1', '35928', '0', '-10819.5', '1059.74', '17.5559', '5.5676', '300', '3', '0', '64496', '0', '1', '0'),
('5043', '47980', '1', '1', '1', '35927', '0', '-10877.2', '900.573', '18.2239', '0', '300', '3', '0', '64496', '0', '1', '0'),
('5044', '47978', '1', '1', '1', '35926', '0', '-10863.2', '826.094', '18.5987', '0', '300', '3', '0', '64496', '0', '1', '0');

-- Drop-rate of Meat Scrap
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='51193') AND (`item`='63541');

-- The Great Escape (NPCs spawned)
DELETE FROM `creature` WHERE `id` = '47982';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(5045, 47982, 1, 1, 1, 34895, 0, -10889.900, 900.740, 7.729, 0.000, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5046, 47982, 1, 1, 1, 35375, 0, -10858.600, 819.189, 7.830, 0.000, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5047, 47982, 1, 1, 1, 34893, 0, -10865.800, 826.012, 12.883, 0.000, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5048, 47982, 1, 1, 1, 34895, 0, -10873.500, 827.200, 7.830, 0.000, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5049, 47982, 1, 1, 1, 35374, 0, -10859.200, 903.924, 11.848, 2.339, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5050, 47982, 1, 1, 1, 34893, 0, -10851.500, 887.910, 12.833, 4.451, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5051, 47982, 1, 1, 1, 35374, 0, -10818.600, 1033.290, 12.213, 3.421, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5052, 47982, 1, 1, 1, 34895, 0, -10809.900, 1047.270, 12.196, 0.000, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5053, 47982, 1, 1, 1, 35375, 0, -10802.100, 1024.050, 12.496, 4.608, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5054, 47982, 1, 1, 1, 34893, 0, -10817.500, 1063.680, 11.957, 4.049, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5055, 47982, 1, 1, 1, 35375, 0, -10823.900, 1071.680, 6.901, 5.009, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5056, 47982, 1, 1, 1, 34895, 0, -10821.700, 821.695, 13.646, 3.211, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5057, 47982, 1, 1, 1, 34895, 0, -10842.100, 900.894, 11.702, 0.000, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5058, 47982, 1, 1, 1, 34893, 0, -10838.400, 830.446, 13.079, 1.292, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0),
(5059, 47982, 1, 1, 1, 35374, 0, -10844.700, 816.707, 13.010, 3.979, 300, 3, 0, 64496, 0, 1, 0, 0, 0, 0);

-- Shroud of the Makers
DELETE FROM `quest_template_addon` WHERE `Id` = '28367';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGoCount1`, `Comment`) VALUES ('28367', '-207127', '7', 'Shroud of the Makers');

DELETE FROM `gameobject` WHERE `id` = '207127';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(4647, 207127, 1, 1, 1, -9027.990, -69.260, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4648, 207127, 1, 1, 1, -9022.010, 98.071, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4649, 207127, 1, 1, 1, -9073.590, 17.929, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4650, 207127, 1, 1, 1, -9049.800, 74.912, 141.049, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4651, 207127, 1, 1, 1, -9058.900, 57.090, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4652, 207127, 1, 1, 1, -8927.030, 80.408, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4653, 207127, 1, 1, 1, -8915.240, 80.384, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4654, 207127, 1, 1, 1, -8995.540, 43.365, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4655, 207127, 1, 1, 1, -8959.620, 28.965, 141.071, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4656, 207127, 1, 1, 1, -8914.380, 101.415, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4657, 207127, 1, 1, 1, -9016.070, -90.101, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4658, 207127, 1, 1, 1, -9073.220, -39.026, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4659, 207127, 1, 1, 1, -9071.100, -79.118, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4660, 207127, 1, 1, 1, -9078.590, -6.174, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4661, 207127, 1, 1, 1, -8930.040, -51.451, 141.053, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4662, 207127, 1, 1, 1, -8964.640, -81.064, 141.093, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4663, 207127, 1, 1, 1, -9035.620, -102.552, 141.048, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0),
(4664, 207127, 1, 1, 1, -8879.610, -25.868, 141.047, 0.000, 0, 0, -0.707107, 0.707107, 300, 255, 1, 0);

UPDATE `gameobject_template` SET `type`='10', `castBarCaption`='Sabotaging', `data0`='43', `data1`='28367', `data3`='3000', `data5`='0', `data6`='0' WHERE (`entry`='207127');

-- Sullah spawned for Sullah's Gift
DELETE FROM `creature` WHERE `id` = '48621';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('5063', '48621', '1', '1', '1', '36043', '0', '-9099.61', '-169.63', '142.528', '0.802851', '300', '0', '0', '774900', '0', '0', '0');

-- Harrison Jones spawned for Fire From the Sky
DELETE FROM `creature` WHERE `id` = '48698';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('5064', '48698', '1', '1', '1', '22354', '0', '-8258.54', '-120.427', '324.861', '2.77507', '300', '0', '0', '774900', '0', '0', '0');

-- Harrison Jones to end Take it to 'Em!
DELETE FROM `creature` WHERE `id` = '44860';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('5065', '44860', '1', '1', '1', '22354', '0', '-8951.19', '-1545.78', '94.6721', '1.01229', '300', '0', '0', '105930', '0', '0', '0');

-- Harrison Jones to end Premature Explosionation
DELETE FROM `creature` WHERE `id` = '45180';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('5066', '45180', '1', '1', '1', '22354', '0', '-9210.19', '-1557.09', '65.5352', '5.8294', '300', '0', '0', '774900', '0', '0', '0');

-- Elaborate Disc spawned for Just the Tip
DELETE FROM `gameobject` WHERE `id` = '205266';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('77690', '205266', '1', '1', '1', '-9250.13', '-1575.13', '67.7473', '0', '0', '0', '0', '1', '120', '255', '1');

UPDATE `gameobject_template` SET `size`='0.006' WHERE (`entry`='205266');

DELETE FROM `gameobject_queststarter` WHERE `id` = '205266';
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES ('205266', '27176');

DELETE FROM `creature` WHERE `id` = '45205';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('5067', '45205', '1', '1', '1', '0', '1', '-9332.62', '-1782.67', '72.2853', '2.20862', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- Brann Bronzebeard to finish The Coffer of Promise
DELETE FROM `creature` WHERE `id` = '49351';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('5068', '49351', '1', '1', '1', '26353', '0', '-10808.7', '-336.406', '4.92463', '3.56047', '300', '0', '0', '77490', '0', '0', '0');

-- Uldum Camera Bunny vehicles
UPDATE `creature_template` SET `VehicleId`='1082' WHERE (`entry`='45146');
UPDATE `creature_template` SET `VehicleId`='1099' WHERE (`entry`='45309');
UPDATE `creature_template` SET `VehicleId`='1143' WHERE (`entry`='45737');
UPDATE `creature_template` SET `VehicleId`='1176' WHERE (`entry`='46289');
UPDATE `creature_template` SET `VehicleId`='1203' WHERE (`entry`='46557');
UPDATE `creature_template` SET `VehicleId`='1234' WHERE (`entry`='47055');
UPDATE `creature_template` SET `VehicleId`='1374' WHERE (`entry`='49109');
UPDATE `creature_template` SET `VehicleId`='1423' WHERE (`entry`='50392');
UPDATE `creature_template` SET `VehicleId`='1515' WHERE (`entry`='50394');
UPDATE `creature_template` SET `VehicleId`='1525' WHERE (`entry`='50402');
UPDATE `creature_template` SET `VehicleId`='1452' WHERE (`entry`='50403');
UPDATE `creature_template` SET `VehicleId`='1449' WHERE (`entry`='50404');
UPDATE `creature_template` SET `VehicleId`='1441' WHERE (`entry`='50405');
UPDATE `creature_template` SET `VehicleId`='1437' WHERE (`entry`='50406');
UPDATE `creature_template` SET `VehicleId`='1432' WHERE (`entry`='50407');
UPDATE `creature_template` SET `VehicleId`='1425' WHERE (`entry`='50408');

-- Uldum Camera Bunny 00 - View on caravan attack
-- 01 - View underground (later)
-- Uldum Camera Bunny 15 - Explosive quest



-- Easy Money
-- Crew riding camels etc

DELETE FROM `creature` WHERE `id` IN('46523', '46520', '46522', '46528', '46514', '46530', '46529', '46525');

-- Cammels
UPDATE `creature_template` SET `VehicleId`='1195' WHERE (`entry`='46519');
UPDATE `creature_template` SET `VehicleId`='1196' WHERE (`entry`='46521');
UPDATE `creature_template` SET `VehicleId`='1197' WHERE (`entry`='46524');
-- Caravan
UPDATE `creature_template` SET `VehicleId`='1199' WHERE (`entry`='46516');

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN('46524', '46521', '46519', 46516);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES
('46519', '46598', '1'),
('46521', '46598', '1'),
('46524', '46598', '1'),
('46516', '46598', '1');

DELETE FROM `vehicle_template_accessory` WHERE `entry` IN('46524', '46521', '46519', '46516');
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`) VALUES
('46524', '46523', '0', '1', 'Mack - Ride Mack\'s Camel'),
('46521', '46520', '0', '1', 'Budd - Ride Budd\'s Camel'),
('46519', '46522', '0', '1', 'Samir - Ride Samir\'s Camel'),
('46516', '46525', '0', '1', 'NPC - Ride Caravan'),
('46516', '46529', '4', '1', 'NPC - Ride Caravan'),
('46516', '46530', '5', '1', 'NPC - Ride Caravan'),
('46516', '46514', '3', '1', 'Kodo - Ride Caravan'),
('46516', '46528', '2', '1', 'NPC - Ride Caravan');

DELETE ca.* FROM creature_aura as ca INNER JOIN creature ON creature.guid = ca.guid WHERE creature.id IN('46516', '46519', '46524', '46521', '46523', '46520', '46522', '46528', '46514', '46530', '46529', '46525', '46517');
DELETE FROM `creature_template_aura` WHERE `entry` IN('46516', '46519', '46524', '46521', '46523', '46520', '46522', '46528', '46514', '46530', '46529', '46525', '46517');

-- Prince Nadun spawn replaced
UPDATE `creature` SET `id`='46872' WHERE (`guid`='6597980');

UPDATE `creature_template` SET `ScriptName`='npc_prince_nadun_lost_city' WHERE (`entry`='46872');

-- Easy Money and prequests template
UPDATE `quest_template` SET `Flags`='6291464' WHERE (`Id`='27003');
UPDATE `quest_template` SET `NextQuestId`='0', `NextQuestIdChain`='27003' WHERE (`Id`='28295');
UPDATE `quest_template` SET `NextQuestId`='0', `NextQuestIdChain`='27003' WHERE (`Id`='28296');

-- Prequest for The Vizier's Vote
UPDATE `quest_template` SET `PrevQuestId`='27628' WHERE (`Id`='27629');


UPDATE `creature_template` SET  `npcflag`='1', `ScriptName`='npc_lady_hump_tanaris' WHERE (`entry`='46517');
UPDATE `creature_template` SET `ScriptName`='npc_adarrah_easy_money' WHERE (`entry`='46873');

-- Ploughshares to Swords
UPDATE `creature_template` SET `npcflag`='1' WHERE (`entry`='46333');

UPDATE `smart_scripts` SET `link`='2' WHERE (`entryorguid`='46333') AND (`source_type`='0') AND (`id`='1') AND (`link`='0');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='46333') AND (`source_type`='0') AND (`id`='2') AND (`link`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `target_type`, `comment`) VALUES ('46333', '2', '61', '1', '7', 'Raufen - On Link (Gossip) - Talk');

DELETE FROM `creature_text` WHERE `entry` = '46333';
INSERT INTO `creature_text` (`entry`, `id`, `text`, `type`, `probability`, `comment`) VALUES
('46333', '0', 'I heard of what you did in Orsis. I will be honored to fight along your side.', '12', '100', 'Raufen - On Gossip - Talk'),
('46333', '1', 'I will defend Ramkahen with my bare hands if I have to!', '12', '100', 'Raufen - On Gossip - Talk'),
('46333', '2', 'If the rumors about you are true, stranger, I will gladly join you in the fight against the Neferset!', '12', '100', 'Raufen - On Gossip - Talk'),
('46333', '3', 'It\'s about time we started doing something.', '12', '100', 'Raufen - On Gossip - Talk'),
('46333', '4', 'We will defend our lands!', '12', '100', 'Raufen - On Gossip - Talk'),
('46333', '5', 'The $R that rescued Prince Nadun is the only worgen that I\'ll ever take orders from.', '12', '100', 'Raufen - On Gossip - Talk');


-- Prince Nadun spawned
-- DELETE FROM `creature` WHERE `id` = '46872';
-- INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('181846', '46872', '1', '1', '1', '0', '0', '-11002.9', '-1248.02', '13.3259', '4.66003', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- UPDATE `creature_template` SET `VehicleId`='1198' WHERE (`entry`='46596');
