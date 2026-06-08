-- (13255) Leave No Man Behind!
UPDATE `creature_template` SET `unit_flags`='32768', `AIName`='SmartAI' WHERE (`entry`='41283');

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '41283';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('41283', '77412', '1');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '41283' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
('41283', '0', '73', '11', '77408', '4', '7', 'Raufen - On Spellclick - Cast Credit Spell'),
('41283', '1', '73', '41', '4000', '0', '1', 'Raufen - On Spellclick - Force Despawn'),
('41283', '2', '73', '1', '0', '0', '1', 'Raufen - On Spellclick - Talk'),
 ('41283', '3', '73', '83', '16777216', '0', '1', 'Raufen - On Spellclick - Remove spellclick flag');

DELETE FROM `creature_text` WHERE `entry` = '41283';
INSERT INTO `creature_text` (`entry`, `id`, `text`, `type`, `probability`, `comment`) VALUES
('41283', '0', 'Is it safe?', '12', '100', 'Raufen - On Spell Hit - Talk'),
('41283', '1', 'Thank the Light! I\'m saved!', '12', '100', 'Raufen - On Spell Hit - Talk');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='41283') AND (`SourceEntry`='77412');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '41283', '77412', '9', '25809', 'Raufen - Require active quest for spellclick');

-- (13618) A Spirit Guide
DELETE FROM `creature_text` WHERE `entry` = '17077';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17077', '0', '0', '%s lifts its head into the air, as if listening for something.', '16', '0', '100', '0', '0', '0', 'ancestral wolf EMOTE_WOLF_LIFT_HEAD'),
('17077', '1', '0', '%s lets out a howl that rings across the mountains to the north and motions for you to follow.', '16', '0', '100', '0', '0', '0', 'ancestral wolf EMOTE_WOLF_HOWL');

-- (13036) Lousy Pieces of Ship
DELETE FROM `gameobject` WHERE `id` = '195012';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(5100, 195012, 1, 1, 1, 4019.890, 1320.400, -22.661, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5101, 195012, 1, 1, 1, 4006.560, 1217.830, -34.943, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5102, 195012, 1, 1, 1, 3949.930, 1146.690, -36.203, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5103, 195012, 1, 1, 1, 3887.620, 1351.200, -42.253, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5104, 195012, 1, 1, 1, 3883.950, 1245.110, -44.337, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5105, 195012, 1, 1, 1, 3857.400, 1151.250, -34.133, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5106, 195012, 1, 1, 1, 3805.700, 1310.070, -45.977, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5107, 195012, 1, 1, 1, 3793.370, 1154.500, -43.916, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5108, 195012, 1, 1, 1, 3781.610, 1241.270, -60.821, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5110, 195012, 1, 1, 1, 3758.540, 1388.770, -45.603, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5111, 195012, 1, 1, 1, 3727.490, 1261.180, -57.014, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5112, 195012, 1, 1, 1, 3723.850, 1342.380, -59.965, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5113, 195012, 1, 1, 1, 3712.350, 1427.220, -44.894, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5114, 195012, 1, 1, 1, 3687.320, 1343.030, -59.655, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5115, 195012, 1, 1, 1, 3686.050, 1413.140, -46.300, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5116, 195012, 1, 1, 1, 3685.760, 1516.990, -70.132, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5117, 195012, 1, 1, 1, 3673.710, 1229.880, -65.484, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5118, 195012, 1, 1, 1, 3619.770, 1450.180, -62.091, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5119, 195012, 1, 1, 1, 3527.400, 1458.540, -62.096, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5120, 195012, 1, 1, 1, 3484.430, 1267.030, -55.768, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5121, 195012, 1, 1, 1, 3475.500, 1494.870, -65.643, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5122, 195012, 1, 1, 1, 3474.910, 1416.020, -70.976, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5123, 195012, 1, 1, 1, 3451.400, 1397.490, -70.499, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5124, 195012, 1, 1, 1, 3450.560, 1175.860, -28.594, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5125, 195012, 1, 1, 1, 3447.350, 1233.380, -37.928, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5126, 195012, 1, 1, 1, 3443.090, 1513.370, -66.537, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5127, 195012, 1, 1, 1, 3433.920, 1239.900, -38.085, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5128, 195012, 1, 1, 1, 3411.750, 1150.570, -28.382, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5129, 195012, 1, 1, 1, 3405.190, 1370.660, -61.248, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5130, 195012, 1, 1, 1, 3403.180, 1223.430, -39.896, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5131, 195012, 1, 1, 1, 3394.030, 1198.120, -39.839, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5132, 195012, 1, 1, 1, 3386.080, 1126.590, -19.132, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5133, 195012, 1, 1, 1, 3372.500, 1181.550, -34.602, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5134, 195012, 1, 1, 1, 3366.930, 1428.420, -59.686, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5135, 195012, 1, 1, 1, 3361.320, 1482.850, -42.523, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5136, 195012, 1, 1, 1, 3338.210, 1313.430, -16.026, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5137, 195012, 1, 1, 1, 3329.510, 1351.270, -33.096, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(5138, 195012, 1, 1, 1, 3284.470, 1375.780, -20.964, 0.000, 0, 0, 0, 1, 120, 255, 1, 0);

-- (13963) BEWARE OF CRAGJAW! from STAY OUT!
DELETE FROM `gameobject_queststarter` WHERE `id` = '203186';
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
('203186', '25730'),
('203186', '26043');

-- (14043) Slaves of the Stormforged
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='29384');

DELETE FROM `creature_ai_scripts` WHERE `creature_id` = '29384';
DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '29384';
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('29384', '0', '62', '9871', '33', '51933', '7', 'Raufen - On Gossip Select - Give KC'),
('29384', '1', '62', '9871', '72', '0', '7', 'Raufen - On Gossip Select - Close Gossip'),
('29384', '2', '62', '9871', '83', '1', '1', 'Raufen - On Gossip Select - Remove Flag'),
('29384', '3', '62', '9871', '41', '3000', '1', 'Raufen - On Gossip Select - Force Despawn'),
('29384', '4', '62', '9871', '1', '0', '1', 'Raufen - On Gossip Select - Say Line');

-- (14072) Guided by the Light
DELETE FROM `gameobject_questender` WHERE `quest` = '26725';
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES ('204817', '26725');

-- (11141) Pick your Part
UPDATE `gameobject_template` SET `data0`='1690', `data1`='183814' WHERE (`entry`='183814');

-- (11249) Distortions in Time
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='30446');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '30446';
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('30446', '0', '8', '56765', '33', '30444', '7', 'Raufen - On Spell Hit - Give KC'),
('30446', '1', '8', '56765', '41', '2000', '1', 'Raufen - On Spell Hit - Force Despawn');

-- (13925) Ears Are Burning
DELETE FROM `creature_loot_template` WHERE `item` = '49008';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('4663', '49008', '-100'),
('4664', '49008', '-100'),
('4665', '49008', '-100'),
('4666', '49008', '-100'),
('4667', '49008', '-100');

-- (13645) Blackout
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='27075');

DELETE FROM `creature_ai_scripts` WHERE `creature_id` = '27075';
DELETE FROM `smart_scripts` WHERE `entryorguid` = '27075' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('27075', '0', '8', '47935', '33', '27075', '7', 'Raufen - On Spell Hit - Give KC'),
('27075', '1', '8', '47935', '11', '60080', '1', 'Raufen - On Spell Hit - Cast Spell'),
('27075', '2', '8', '47935', '41', '2000', '1', 'Raufen - On Spell Hit - Force Despawn');
