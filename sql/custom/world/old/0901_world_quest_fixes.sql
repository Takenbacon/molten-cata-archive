-- The Lost Report and The Orc Report from Loose Dirt
DELETE FROM `gameobject_queststarter` WHERE `quest` IN('27244', '27246');
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES ('20985', '27244'),
('20985', '27246');

-- WANTED: Goreclaw the Ravenous from Wanted Poster
DELETE FROM `gameobject_queststarter` WHERE `quest` = '27412';
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES ('186426', '27412');

DELETE FROM `creature` WHERE `id` = '23873';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('170001', '23873', '1', '1', '1', '0', '0', '-4321.78', '-2659.26', '34.1389', '5.3058', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- Ursangous spawned
DELETE FROM `creature` WHERE `id` = '12678';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('170000', '12678', '1', '1', '1', '0', '0', '2048.26', '-709.841', '102.572', '0.956454', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- The Honored Ancestors
DELETE FROM `gameobject_questender` WHERE `quest` = '11605';
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES ('187565', '11605');

-- Stop the Plague
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='25654');
DELETE FROM `creature_ai_scripts` WHERE (`creature_id`='25654');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='25654') AND (`source_type`='0') AND (`id`='0') AND (`link`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('25654', '8', '45834', '33', '25654', '7', 'Raufen - On Spell Hit - Give KC');

DELETE FROM `disables` WHERE `sourceType` = '0' AND `entry` = '45834';
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `comment`) VALUES ('0', '45834', '64', 'Ignore LOS for 45834');

-- Carved Boar Idol
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='30' WHERE (`item`='49932');

-- Worm Wrangler
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='47431');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES ('17', '0', '47431', '0', '0', '31', '1', '11', '26359', '0', '0', '0', '0', '', 'Capture Jormungar Spawn can only be used in Ice Heart Cavern');

-- A Thorn in our Side
DELETE FROM `creature_loot_template` WHERE `item` = '52077';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('1662', '52077', '-100'),
('1537', '52077', '-25'),
('1536', '52077', '-25');

-- Boss Copperplug for Read the Manual
DELETE FROM `creature` WHERE `id` = '9336';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('170002', '9336', '1', '1', '1', '0', '1', '1345.19', '-3504.68', '93.4708', '2.81431', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- Garona Halforcen
DELETE FROM `creature` WHERE `id` IN('46386', '45675');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES
('170003', '46386', '0', '1', '1', '34613', '0', '-5230.02', '-4690.27', '368.051', '3.83972', '300', '3', '0', '774900', '100', '1', '0'),
('170004', '46386', '0', '1', '1', '34613', '0', '-5091.62', '-4655.57', '379.033', '3.61283', '300', '3', '0', '774900', '100', '1', '0'),
('170005', '46386', '0', '1', '1', '34613', '0', '-4648.6', '-4359.03', '293.639', '1.51844', '300', '3', '0', '774900', '100', '1', '0'),
('170006', '45675', '0', '1', '1', '34613', '0', '-4474.2', '-4354.51', '322.4', '3.01942', '300', '0', '0', '774900', '100', '0', '0');

-- Kaldorei Spirit
DELETE FROM `creature_template_aura` WHERE (`entry`='48658') AND (`aura`='91218');

-- Sniff Out the Enemy
DELETE FROM `gameobject_questender` WHERE `quest` = '11253';
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES ('186585', '11253');

-- Subject to Interpretation
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `name` LIKE '%Drakuru\'s Bunny%';

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('26498', '26559', '26700', '26789');

INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('26498', '0', '0', '0', '8', '0', '100', '0', '47110', '0', '0', '0', '11', '50439', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Drakuru\'s Bunny 05 - On spellhit - Spellcast Script Cast Summon Image of Drakuru 05'),
('26559', '0', '0', '0', '8', '0', '100', '0', '47110', '0', '0', '0', '11', '50439', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Drakuru\'s Bunny 05 - On spellhit - Spellcast Script Cast Summon Image of Drakuru 05'),
('26700', '0', '0', '0', '8', '0', '100', '0', '47110', '0', '0', '0', '11', '50439', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Drakuru\'s Bunny 05 - On spellhit - Spellcast Script Cast Summon Image of Drakuru 05'),
('26789', '0', '0', '0', '8', '0', '100', '0', '47110', '0', '0', '0', '11', '50439', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Drakuru\'s Bunny 05 - On spellhit - Spellcast Script Cast Summon Image of Drakuru 05');

-- Warchief's Command: Badlands!
DELETE FROM `gameobject_queststarter` WHERE `quest` = '28580';
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES ('207324', '28580');

-- When the Going Gets Tough, Cheat
DELETE FROM `creature_loot_template` WHERE `item` = '62396';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('46693', '62396', '-100');

-- Maul 'Em With Kindness
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('5471', '5472', '5473', '5474', '5475');

DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN('5471', '5472', '5473', '5474', '5475');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('5471', '5472', '5473', '5474', '5475');

DELETE FROM `smart_scripts` WHERE `source_type` = '9' AND `entryorguid` = '547100';

INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('5471', '0', '0', '0', '1', '0', '100', '1', '1000', '1000', '0', '0', '11', '7165', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Dunemaul Ogre - Out Of Combat - Cast Battle Stance'),
('5471', '0', '1', '0', '0', '0', '100', '0', '3000', '6000', '6000', '9000', '11', '25710', '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', 'Dunemaul Ogre - In Combat - Cast Heroic Strike'),
('5471', '0', '2', '0', '8', '0', '100', '0', '73068', '0', '10000', '10000', '80', '547100', '2', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Run Script'),
('5472', '0', '0', '0', '0', '0', '100', '0', '2000', '4000', '30000', '40000', '11', '13730', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Dunemaul Enforcer - In Combat - Cast Demoralizing Shout'),
('5472', '0', '1', '0', '8', '0', '100', '0', '73068', '0', '10000', '10000', '80', '547100', '2', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Run Script'),
('5473', '0', '1', '0', '8', '0', '100', '0', '73068', '0', '10000', '10000', '80', '547100', '2', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Run Script'),
('5474', '0', '0', '0', '0', '0', '100', '0', '4000', '7000', '9000', '12000', '11', '10966', '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', 'Dunemaul Brute - In Combat - Cast Uppercut'),
('5474', '0', '1', '0', '8', '0', '100', '0', '73068', '0', '10000', '10000', '80', '547100', '2', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Run Script'),
('547100', '9', '0', '0', '0', '0', '100', '0', '0', '0', '0', '0', '2', '35', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Linked Script - Change faction'),
('547100', '9', '1', '0', '0', '0', '100', '0', '0', '0', '0', '0', '41', '3000', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Linked Script - Forced Despawn'),
('547100', '9', '2', '0', '0', '0', '100', '0', '0', '0', '0', '0', '33', '39073', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Linked Script - Give KC'),
('547100', '9', '3', '0', '0', '0', '100', '0', '0', '0', '0', '0', '24', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Linked Script - Evade');

-- Ergll spawned
DELETE FROM `creature` WHERE `id` = '35142';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('170007', '35142', '1', '1', '1', '0', '0', '4048.45', '-7253', '3.63456', '0.546526', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- Details of the Attack
DELETE FROM `gameobject_loot_template` WHERE (`entry`='2086') AND (`item`='3921');
DELETE FROM `gameobject_loot_template` WHERE (`entry`='2087') AND (`item`='3920');
UPDATE `gameobject_loot_template` SET `item`='59145' WHERE (`entry`='2087') AND (`item`='3921');

-- Pay It Forward
UPDATE `creature_template` SET `minlevel`='80', `maxlevel`='80', `exp`='3', `unit_flags`='32768', `dynamicflags`='4', `InhabitType`='7', `movementId`='114', `AIName`='SmartAI' WHERE (`entry`='41672');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='39663');

DELETE FROM `creature` WHERE `id` = '41672';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
('170008', '41672', '0', '1', '1', '32535', '0', '-4540.38', '4011.16', '-53.808', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170009', '41672', '0', '1', '1', '32532', '0', '-4690.29', '3897.32', '-77.104', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170010', '41672', '0', '1', '1', '32534', '0', '-4686.41', '3910.15', '-99.998', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170011', '41672', '0', '1', '1', '32533', '0', '-4530.84', '3908.59', '-83.234', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170012', '41672', '0', '1', '1', '32535', '0', '-4669.5', '3948.6', '-76.276', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170013', '41672', '0', '1', '1', '32532', '0', '-4511.76', '3959.39', '-77.534', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170014', '41672', '0', '1', '1', '32532', '0', '-4640.36', '3877.29', '-91.497', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170015', '41672', '0', '1', '1', '32534', '0', '-4671.5', '3872.07', '-87.323', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170016', '41672', '0', '1', '1', '32532', '0', '-4548.2', '3903.02', '-66.006', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170017', '41672', '0', '1', '1', '32533', '0', '-4560.43', '3924.56', '-84.768', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170018', '41672', '0', '1', '1', '32533', '0', '-4581.79', '3907.24', '-90.789', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170019', '41672', '0', '1', '1', '32533', '0', '-4574.12', '3870.06', '-90.672', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170020', '41672', '0', '1', '1', '32533', '0', '-4612.37', '3892.34', '-62.03', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170021', '41672', '0', '1', '1', '32535', '0', '-4589.73', '3875.84', '-80.586', '2.042', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170022', '41672', '0', '1', '1', '32533', '0', '-4573.88', '3900.77', '-74.135', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170023', '41672', '0', '1', '1', '32533', '0', '-4606.16', '3860.97', '-75.015', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170024', '41672', '0', '1', '1', '32535', '0', '-4634.14', '3856.53', '-76.46', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170025', '41672', '0', '1', '1', '32532', '0', '-4539.88', '3947.88', '-76.817', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170026', '41672', '0', '1', '1', '32532', '0', '-4518.5', '3993.7', '-74.571', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170027', '41672', '0', '1', '1', '32532', '0', '-4517.56', '3932.95', '-60.397', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0'),
('170028', '41672', '0', '1', '1', '32534', '0', '-4538.06', '3959.77', '-54.754', '2.025', '300', '3', '0', '61902', '0', '1', '0', '0', '0', '0');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('41672', '39663');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('41672', '0', '0', '1', '8', '0', '100', '0', '77825', '0', '10000', '10000', '33', '41672', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Give KC'),
('41672', '0', '1', '2', '61', '0', '100', '0', '0', '0', '0', '0', '11', '75989', '6', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Cast Bubbled'),
('41672', '0', '2', '0', '61', '0', '100', '0', '0', '0', '0', '0', '41', '8000', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Forced Despawn'),
('39663', '0', '0', '1', '8', '0', '100', '0', '74151', '0', '10000', '10000', '33', '39663', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Give KC'),
('39663', '0', '1', '2', '61', '0', '100', '0', '0', '0', '0', '0', '11', '75989', '6', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Cast Bubbled'),
('39663', '0', '2', '0', '61', '0', '100', '0', '0', '0', '0', '0', '41', '8000', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Forced Despawn');

-- Pay Attention!
DELETE FROM `gameobject_questender` WHERE `quest` = '27668';
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES ('203395', '27668');
-- Helm's Deep
DELETE FROM `gameobject_queststarter` WHERE `quest` = '25946';
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES ('203395', '25946');

-- Girding Our Loins, To Arms!
DELETE FROM `gameobject` WHERE `id` IN('203393', '203016');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
('130000', '203393', '0', '1', '1', '-4392.97', '4052.61', '-37.9797', '1.83259', '0', '0', '0', '1', '120', '255', '1'),
('130001', '203393', '0', '1', '1', '-4388.04', '3982.19', '-51.8997', '0', '0', '0', '0', '1', '120', '255', '1'),
('130002', '203393', '0', '1', '1', '-4369.7', '3948.71', '-59.5612', '0', '0', '0', '0', '1', '120', '255', '1'),
('130003', '203393', '0', '1', '1', '-4423.55', '3945.89', '-76.8378', '0', '0', '0', '0', '1', '120', '255', '1'),
('130004', '203393', '0', '1', '1', '-4426.18', '4026.08', '-47.4298', '0', '0', '0', '0', '1', '120', '255', '1'),
('130005', '203393', '0', '1', '1', '-4488.16', '4059.9', '-66.9196', '4.79966', '0', '0', '0', '1', '120', '255', '1'),
('130006', '203393', '0', '1', '1', '-4501.32', '4077.19', '-47.4798', '2.32129', '0', '0', '0', '1', '120', '255', '1'),
('130007', '203393', '0', '1', '1', '-4604.02', '4058.72', '-69.205', '3.26377', '0', '0', '0', '1', '120', '255', '1'),
('130008', '203393', '0', '1', '1', '-4607.06', '4035.82', '-77.3731', '0', '0', '0', '0', '1', '120', '255', '1'),
('130009', '203393', '0', '1', '1', '-4664.72', '3972.5', '-99.1433', '4.62512', '0', '0', '0', '1', '120', '255', '1'),
('130010', '203393', '0', '1', '1', '-4626.02', '4084.63', '-80.0369', '0', '0', '0', '0', '1', '120', '255', '1'),
('130011', '203393', '0', '1', '1', '-4675.88', '4060.25', '-81.0691', '0', '0', '0', '0', '1', '120', '255', '1'),
('130012', '203016', '0', '1', '1', '-4356.07', '3816.02', '-73.1594', '0', '0', '0', '0', '1', '120', '255', '1'),
('130013', '203016', '0', '1', '1', '-4393.79', '3847.5', '-81.5602', '0', '0', '0', '0', '1', '120', '255', '1'),
('130014', '203016', '0', '1', '1', '-4388.43', '3772.05', '-83.1206', '0', '0', '0', '0', '1', '120', '255', '1'),
('130015', '203016', '0', '1', '1', '-4392.42', '3670.36', '-102.152', '0', '0', '0', '0', '1', '120', '255', '1'),
('130016', '203016', '0', '1', '1', '-4406.43', '3599.31', '-87.8894', '0', '0', '0', '0', '1', '120', '255', '1'),
('130017', '203016', '0', '1', '1', '-4388.99', '3644.28', '-98.1883', '0', '0', '0', '0', '1', '120', '255', '1'),
('130018', '203016', '0', '1', '1', '-4583.98', '3608.75', '-103.892', '0', '0', '0', '0', '1', '120', '255', '1'),
('130019', '203016', '0', '1', '1', '-4623.68', '3628.37', '-118.676', '0', '0', '0', '0', '1', '120', '255', '1'),
('130020', '203016', '0', '1', '1', '-4609.21', '3678.04', '-121.812', '0', '0', '0', '0', '1', '120', '255', '1'),
('130021', '203016', '0', '1', '1', '-4660.35', '3677.57', '-118.287', '0', '0', '0', '0', '1', '120', '255', '1');

-- Bring It On!
DELETE FROM `creature` WHERE `id` = '41750';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('170180', '41750', '0', '1', '1', '0', '0', '-4550.49', '3946.92', '-89.4373', '3.47331', '120', '0', '0', '61902', '0', '0', '0');

DELETE FROM `creature_template_aura` WHERE `entry` = '41750';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('41750', '80815');

DELETE FROM `spell_scripts` WHERE `id` = '77858' AND `effIndex` = '1';
INSERT INTO `spell_scripts` (`id`, `effIndex`, `command`, `datalong`, `datalong2`) VALUES ('77858', '1', '15', '77859', '2');

-- Ain't Too Proud to Beg
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='39669');

DELETE FROM `gossip_menu_option` WHERE (`menu_id`='11444') AND (`id`='0');
INSERT INTO `gossip_menu_option` (`menu_id`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES ('11444', 'Make for that cave to the west. It\'s safe and dry.', '1', '1');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='15') AND (`SourceGroup`='11444') AND (`SourceEntry`='0');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES ('15', '11444', '0', '0', '0', '9', '0', '25598', '0', '0', '0', '0', '0', '', 'Raufen - Show Gossip if quest taken');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '39669';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('39669', '0', '0', '1', '62', '0', '100', '0', '11444', '0', '0', '0', '33', '39669', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Gossip Select - Give KC'),
('39669', '0', '1', '0', '61', '0', '100', '0', '0', '0', '0', '0', '72', '0', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Gossip Select - Close Gossips');

-- An Opened Can of Whoop Gnash
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='1') AND (`SourceGroup`='40987') AND (`SourceEntry`='62138');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES ('1', '40987', '62138', '0', '0', '8', '0', '25598', '0', '0', '0', '0', '0', '', 'Raufen - Gnash\'s Head - Drop only if quest completed');

UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='100' WHERE (`entry`='40987') AND (`item`='62138');

-- Can't Start a Fire Without a Spark
UPDATE `quest_template` SET `PrevQuestId`='27687' WHERE (`Id`='25602');

-- Oh, the Insanity!
DELETE FROM `gameobject_loot_template` WHERE `item` = '55185';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('203139', '55185', '-100');

-- Shark Weak
UPDATE `gameobject_loot_template` SET `lootmode`='1', `groupid`='0', `mincountOrRef`='1', `maxcount`='1' WHERE (`entry`='203170') AND (`item`='55212');