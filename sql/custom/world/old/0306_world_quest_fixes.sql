-- (9552) Time for Slime quest fixed
DELETE FROM `creature` WHERE `id` = '53517';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`) VALUES 
('7260919', 53517, 0, 1, 1, 38376, 0, 1596.87, 272.664, -66.343, 5.41543, 300, 0, 0, 55, 0, 0),
('7260920', 53517, 0, 1, 1, 38376, 0, 1657.53, 391.031, -66.3119, 2.36867, 300, 0, 0, 55, 0, 0),
('7260921', 53517, 0, 1, 1, 38376, 0, 1629.36, 229.459, -66.3344, 1.09774, 300, 0, 0, 55, 0, 0),
('7260922', 53517, 0, 1, 1, 38376, 0, 1580.87, 206.921, -66.3343, 4.76976, 300, 0, 0, 55, 0, 0),
('7260923', 53517, 0, 1, 1, 38376, 0, 1704.91, 358.366, -66.3119, 6.06043, 300, 0, 0, 55, 0, 0),
('7260924', 53517, 0, 1, 1, 38376, 0, 1608.52, 212.481, -66.3341, 1.91668, 300, 0, 0, 55, 0, 0),
('7260925', 53517, 0, 1, 1, 38376, 0, 1626.39, 251.818, -66.3341, 6.10966, 300, 0, 0, 55, 0, 0),
('7260926', 53517, 0, 1, 1, 38376, 0, 1617.97, 268.235, -66.3344, 5.85523, 300, 0, 0, 55, 0, 0),
('7260927', 53517, 0, 1, 1, 38376, 0, 1562.84, 259.259, -66.3344, 3.36642, 300, 0, 0, 55, 0, 2),
('7260928', 53517, 0, 1, 1, 38376, 0, 1560.01, 239.802, -66.3345, 0.913747, 300, 0, 0, 55, 0, 2),
('7260929', 53517, 0, 1, 1, 38376, 0, 1568.58, 225.099, -66.334, 3.36297, 300, 0, 0, 55, 0, 2),
('7260930', 53517, 0, 1, 1, 38376, 0, 1577.32, 272.443, -66.3346, 4.68082, 300, 0, 0, 55, 0, 2),
('7260931', 53517, 0, 1, 1, 38376, 0, 1737.26, 174.796, -66.3119, 0.48263, 300, 0, 0, 55, 0, 0),
('7260932', 53517, 0, 1, 1, 38376, 0, 1745.13, 301.452, -66.3119, 5.95176, 300, 0, 0, 55, 0, 0),
('7260933', 53517, 0, 1, 1, 38376, 0, 1745.05, 186.5, -66.3119, 5.21091, 300, 0, 0, 55, 0, 0),
('7260934', 53517, 0, 1, 1, 38376, 0, 1735.21, 174.211, -66.3119, 1.74208, 300, 0, 0, 55, 0, 0),
('7260935', 53517, 0, 1, 1, 38376, 0, 1751.02, 257.826, -66.3119, 3.78063, 300, 0, 0, 55, 0, 0),
('7260936', 53517, 0, 1, 1, 38376, 0, 1721.81, 334.743, -66.3119, 3.28169, 300, 0, 0, 55, 0, 0),
('7260937', 53517, 0, 1, 1, 38376, 0, 1751.23, 219.24, -66.3119, 3.25074, 300, 0, 0, 55, 0, 0),
('7260938', 53517, 0, 1, 1, 38376, 0, 1734.99, 319.604, -66.3119, 5.45663, 300, 0, 0, 55, 0, 0);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '53517';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('53517', '99328', '11');
REPLACE INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '53517', '99328', '9', '29322', 'Raufen - Required Active quest for spellclick');

-- (9494) Weapons of Mass Dysfunction quest fixed
UPDATE `conditions` SET `SourceGroup`='1', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='79545') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='31') AND (`ConditionTarget`='0') AND (`ConditionValue1`='3') AND (`ConditionValue2`='42673') AND (`ConditionValue3`='0');

-- (9576) Latent Disease quest fixed
DELETE FROM `smart_scripts` WHERE `entryorguid` = '1815' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('1815', '5000', '14000', '7000', '15000', '11', '3427', '2', 'Raufen - Cast Infected Wound');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('1815', '1', '6', '0', '11', '83105', '1', 'Raufen - Cast Summon Plague Tangle');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('1815', '2', '6', '0', '11', '83105', '1', 'Raufen - Cast Summon Plague Tangle');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('1815', '3', '6', '0', '11', '83105', '1', 'Raufen - Cast Summon Plague Tangle');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('1815', '4', '6', '0', '11', '83105', '1', 'Raufen - Cast Summon Plague Tangle');
DELETE FROM `creature_loot_template` WHERE (`entry`='44473') AND (`item`='60679');
DELETE FROM `creature_ai_scripts` WHERE (`creature_id`='1815');
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='1815');

-- (9577) King of the Foulweald quest fixed
DELETE FROM `gameobject` WHERE `id` = '300131';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('280464', '300131', '1', '1', '1', '2232.68', '-1550.47', '93.21', '0', '0', '0', '0', '1', '-300', '0', '1');

-- (9579) Yetiphobia quest fixed
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='10978');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='10978') AND (`source_type`='0') AND (`id`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('10978', '8', '17166', '33', '10978', '7', 'Raufen - Give Killcredit On Spellhit');

-- (9644) Blood Theory quest fixed
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '36059';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('36059', '68291', '11');
REPLACE INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '36059', '68291', '9', '14304', 'Raufen - Required Active quest for spellclick');
UPDATE `conditions` SET `SourceGroup`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='68290');
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='35412');
DELETE FROM `smart_scripts`  WHERE `entryorguid` = '35412' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('35412', '5000', '10000', '7000', '12000', '11', '77601', '1', 'Raufen - Cast Lightning Nova');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('35412', '1', '3000', '3000', '4000', '4000', '11', '15611', '2', 'Raufen - Cast Lizard Bolt');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('35412', '2', '6', '11', '77593', '1', 'Raufen - Cast Revitalize!');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('35412', '3', '6', '11', '68292', '1', 'Raufen - Summon Blood-filled Leech');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='22') AND (`SourceGroup`='4') AND (`SourceEntry`='35412');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES ('22', '4', '35412', '0', '0', '1', '0', '68290', '0', '0', '0', '0', '0', '', 'Raufen - Cast Summon Blood-filled Leech only with aura');

-- Hitting Them Where It Hurts (alliance / horde) fixed
DELETE FROM `gameobject` WHERE `id` = '209348';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('280465', '209348', '543', '3', '1', '-1283.56', '1647.6', '91.6681', '3.85718', '0', '0', '-0.936671', '0.35021', '7200', '100', '1');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('280466', '209348', '543', '3', '1', '-1264.57', '1670.25', '68.5171', '5.13127', '0', '0', '-0.544639', '0.838671', '7200', '100', '1');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('280467', '209348', '543', '3', '1', '-1314.51', '1585.18', '91.7782', '2.18166', '0', '0', '0.887011', '0.461749', '7200', '100', '1');
DELETE FROM `gameobject_loot_template` WHERE `entry` = '40281' AND `item` = '72160';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('40281', '72160', '-100');
DELETE FROM `gameobject` WHERE `id` = '209347';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
('280468', 209347, 543, 3, 1, -1147.19, 1480.38, 68.4076, 0.767944, 0, 0, 0.374606, 0.927184, 7200, 100, 1),
('280469', 209347, 543, 3, 1, -1240.52, 1510.89, 68.5482, 3.85718, 0, 0, -0.936671, 0.35021, 7200, 100, 1),
('280470', 209347, 543, 3, 1, -1206.15, 1470.25, 68.4997, 3.85718, 0, 0, -0.936671, 0.35021, 7200, 100, 1),
('280471', 209347, 543, 3, 1, -1232.14, 1438.36, 68.6028, 3.07177, 0, 0, 0.999391, 0.0349059, 7200, 100, 1),
('280472', 209347, 543, 3, 1, -1283.56, 1647.6, 91.6681, 3.85718, 0, 0, -0.936671, 0.35021, 7200, 100, 1),
('280473', 209347, 543, 3, 1, -1223.78, 1478.13, 68.5555, 4.31097, 0, 0, -0.833885, 0.551938, 7200, 100, 1),
('280474', 209347, 543, 3, 1, -1243.24, 1505.19, 68.5283, 1.69297, 0, 0, 0.748956, 0.66262, 7200, 100, 1),
('280475', 209347, 543, 3, 1, -1198.6, 1472.03, 68.4753, 5.18363, 0, 0, -0.522498, 0.852641, 7200, 100, 1),
('280476', 209347, 543, 3, 1, -1314.51, 1585.18, 91.7782, 2.18166, 0, 0, 0.887011, 0.461749, 7200, 100, 1),
('280477', 209347, 543, 3, 1, -1277.05, 1468.48, 68.6074, 3.85718, 0, 0, -0.936671, 0.35021, 7200, 100, 1),
('280478', 209347, 543, 3, 1, -1200.61, 1555.9, 68.4293, 5.35816, 0, 0, -0.446198, 0.894934, 7200, 100, 1),
('280479', 209347, 543, 3, 1, -1163.05, 1447.38, 68.4046, 3.85718, 0, 0, -0.936671, 0.35021, 7200, 100, 1),
('280480', 209347, 543, 3, 1, -1264.57, 1670.25, 68.5171, 5.13127, 0, 0, -0.544639, 0.838671, 7200, 100, 1),
('280481', 209347, 543, 3, 1, -1269.1, 1523.96, 68.5462, 3.85718, 0, 0, -0.936671, 0.35021, 7200, 100, 1),
('280482', 209347, 543, 3, 1, -1200.04, 1515.36, 68.511, 3.85718, 0, 0, -0.936671, 0.35021, 7200, 100, 1),
('280483', 209347, 543, 3, 1, -1197.91, 1423.77, 68.5334, 1.27409, 0, 0, 0.594822, 0.803858, 7200, 100, 1),
('280484', 209347, 543, 3, 1, -1239.39, 1632.29, 68.4675, 3.85718, 0, 0, -0.936671, 0.35021, 7200, 100, 1),
('280485', 209347, 543, 3, 1, -1156.44, 1527.98, 68.4006, 5.28835, 0, 0, -0.477158, 0.878817, 7200, 100, 1);
