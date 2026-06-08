/*------------------------------------------------------------------------------------------------
------------------------------------------ Razorfen Kraul ----------------------------------------
------------------------------------------------------------------------------------------------*/

-- Razorfen Handler

SET @npc	:= 4530;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 3000, 2000, 5000, 11, 6660, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Razorfen Handler - In Combat - Cast 'Shoot' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 25, 0, 100, 0, 0, 0, 0, 0, 11, 8274, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorfen Handler - On Reset - Cast 'Summon Tamed Battleboar' (No Repeat) (Normal Dungeon)");

-- Stone Rumbler

DELETE FROM `creature` WHERE `id` = 4528;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 4528;

-- Razorfen Quilguard

SET @npc	:= 4436;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 11, 0, 100, 3, 0, 0, 0, 0, 11, 7165, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorfen Quilguard - On Respawn - Cast 'Battle Stance'"),
(@npc, 0, 1, 0, 0, 0, 100, 3, 3000, 7000, 12000, 17000, 11, 15548, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Razorfen Quilguard - In Combat - Cast 'Thunderclap'");

-- Tamed Battleboar

SET @npc	:= 4535;

DELETE FROM `creature` WHERE `id` = @npc;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 6268, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Tamed Battleboar - On Aggro - Cast 'Rushing Charge'");

-- Razorfen Warior

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4435;

-- Razorfen Defender

SET @npc	:= 4442;
SET @guid	:= (SELECT max(guid) FROM `creature`);

DELETE FROM `creature` WHERE `id` = @npc;

INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `VerifiedBuild`)
VALUES
(@guid +1, @npc, 47, 491, 491, 1, 1, 0, 1, 2020.39, 1493.41, 74.5037, 1.79769, 7200, 6, 0, 0, 0, 1, 0, 0, 0, 0),
(@guid +2, @npc, 47, 491, 491, 1, 1, 0, 1, 2080.18, 1565.26, 81.7072, 3.71137, 7200, 5, 0, 0, 0, 1, 0, 0, 0, 0),
(@guid +3, @npc, 47, 491, 491, 1, 1, 0, 1, 2101.38, 1594.22, 80.493, 2.3911, 7200, 1, 0, 0, 0, 1, 0, 0, 0, 0),
(@guid +4, @npc, 47, 491, 491, 1, 1, 0, 1, 2132.31, 1584.01, 81.5, 0.791037, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +5, @npc, 47, 491, 491, 1, 1, 0, 1, 2131.74, 1573.88, 81.4973, 4.40274, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +6, @npc, 47, 491, 491, 1, 1, 0, 1, 2030.6, 1498.11, 72.9933, 2.33874, 7200, 6, 0, 0, 0, 1, 0, 0, 0, 0),
(@guid +7, @npc, 47, 491, 491, 1, 1, 0, 1, 2137.49, 1506.01, 72.6925, 4.3872, 7200, 0, 1, 0, 0, 2, 0, 0, 0, 0),
(@guid +8, @npc, 47, 491, 491, 1, 1, 0, 1, 2152.14, 1525.3, 72.9292, 4.19474, 7200, 2, 0, 0, 0, 1, 0, 0, 0, 0),
(@guid +9, @npc, 47, 491, 491, 1, 1, 0, 1, 2036.76, 1475.77, 67.6265, 2.25853, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +10, @npc, 47, 491, 491, 1, 1, 0, 1, 2169.8, 1522.93, 71.2909, 0.226893, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +11, @npc, 47, 491, 491, 1, 1, 0, 1, 2160.14, 1507.1, 67.0769, 0.885894, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +12, @npc, 47, 491, 491, 1, 1, 0, 1, 2157.61, 1508.76, 67.4724, 0.852833, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +13, @npc, 47, 491, 491, 1, 1, 0, 1, 2182.08, 1526.04, 71.5105, 3.31613, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +14, @npc, 47, 491, 491, 1, 1, 0, 1, 2152.56, 1474.26, 67.0982, 2.98618, 7200, 2, 0, 0, 0, 1, 0, 0, 0, 0),
(@guid +15, @npc, 47, 491, 491, 1, 1, 0, 1, 2178.74, 1496.08, 73.0912, 4.17241, 7200, 0, 1, 0, 0, 2, 0, 0, 0, 0),
(@guid +16, @npc, 47, 491, 491, 1, 1, 0, 1, 2194.78, 1501.7, 73.3301, 1.8675, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +17, @npc, 47, 491, 491, 1, 1, 0, 1, 2116.94, 1439.54, 64.0232, 4.485, 7200, 0, 1, 0, 0, 2, 0, 0, 0, 0),
(@guid +18, @npc, 47, 491, 491, 1, 1, 0, 1, 2124.19, 1434.84, 64.4478, 2.3911, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +19, @npc, 47, 491, 491, 1, 1, 0, 1, 2119.56, 1430.03, 64.191, 2.51327, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 7164, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorfen Defender - On Aggro - Cast 'Defensive Stance'"),
(@npc, 0, 1, 0, 0, 0, 100, 3, 2000, 5000, 6000, 12000, 11, 3248, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorfen Defender - In Combat - Cast 'Improved Blocking'"),
(@npc, 0, 2, 0, 0, 0, 100, 3, 3000, 5000, 5000, 9000, 11, 11972, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Razorfen Defender - In Combat - Cast 'Shield Bash'");

-- Razorfen Geomancer

SET @npc	:= 4520;
SET @guid	:= (SELECT max(guid) FROM `creature`);

DELETE FROM `creature` WHERE `id` = @npc;

INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `VerifiedBuild`)
VALUES
(@guid +1, @npc, 47, 491, 491, 1, 1, 0, 1, 2019.37, 1510.51, 78.6182, 0.962607, 7200, 0, 1, 0, 0, 2, 0, 0, 0, 0),
(@guid +2, @npc, 47, 491, 491, 1, 1, 0, 1, 1996.25, 1630.64, 80.9216, 2.57618, 7200, 5, 0, 0, 0, 1, 0, 0, 0, 0),
(@guid +3, @npc, 47, 491, 491, 1, 1, 0, 1, 2019.32, 1660.39, 82.7042, 4.57276, 7200, 1, 0, 0, 0, 1, 0, 0, 0, 0),
(@guid +4, @npc, 47, 491, 491, 1, 1, 0, 1, 2183.96, 1480.54, 72.9076, 5.19729, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 25, 0, 100, 3, 0, 0, 0, 0, 11, 8270, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorfen Geomancer - On Reset - Cast 'Summon Earth Rumbler'"),
(@npc, 0, 1, 0, 0, 0, 100, 3, 0, 3000, 3000, 5000, 11, 9532, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Razorfen Geomancer - In Combat - Cast 'Lightning Bolt'");

-- Death's Head Adept

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4516;

-- Razorfen Groundshaker

SET @npc	:= 4523;
SET @guid	:= (SELECT max(guid) FROM `creature`);

DELETE FROM `creature` WHERE `id` = @npc;

INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `VerifiedBuild`)
VALUES
(@guid +1, @npc, 47, 491, 491, 1, 1, 0, 1, 2158.89, 1549.53, 72.0155, 5.16617, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +2, @npc, 47, 491, 491, 1, 1, 0, 1, 2152.3, 1539.39, 72.9732, 5.74726, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +3, @npc, 47, 491, 491, 1, 1, 0, 1, 2135.65, 1493.45, 73.0833, 0.447883, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +4, @npc, 47, 491, 491, 1, 1, 0, 1, 2078.71, 1443.38, 66.6624, 1.18513, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +5, @npc, 47, 491, 491, 1, 1, 0, 1, 2143.27, 1450.44, 77.9961, 3.27257, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +6, @npc, 47, 491, 491, 1, 1, 0, 1, 2155.1, 1429.69, 74.3329, 4.68963, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(@guid +7, @npc, 47, 491, 491, 1, 1, 0, 1, 2154.74, 1414.62, 74.248, 2.00713, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 3, 5000, 9000, 7000, 12000, 11, 6524, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Razorfen Groundshaker - In Combat - Cast 'Ground Tremor'"),
(@npc, 0, 1, 0, 0, 0, 100, 3, 0, 3000, 8000, 1200, 11, 8046, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Razorfen Groundshaker - In Combat - Cast 'Earth Shock'");

-- Tamed Hyena

DELETE FROM `creature` WHERE `id` = 4534;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 4534;

-- Razorfen Beastmaster

SET @npc	:= 4532;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 3000, 2000, 5000, 11, 6660, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Razorfen Beastmaster - In Combat - Cast 'Shoot' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 5000, 12000, 40000, 60000, 11, 8275, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Razorfen Beastmaster - In Combat - Cast 'Poisoned Shot' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 2, 0, 25, 0, 100, 0, 0, 0, 0, 0, 11, 8276, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorfen Beastmaster - On Reset - Cast 'Summon Tamed Hyena' (No Repeat) (Normal Dungeon)");

-- Razorfen Dustweaver

SET @npc	:= 4530;

UPDATE `creature_template` SET `DamageModifier` = 5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 5000, 12000, 12000, 19000, 11, 6728 , 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Razorfen Dustweaver - In Combat - Cast 'Enveloping Wind' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 25, 0, 100, 0, 0, 0, 0, 0, 11, 8271, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorfen Dustweaver - On Reset - Cast 'Summon Wind Howler' (No Repeat) (Normal Dungeon)");

-- Wind Howler

DELETE FROM `creature` WHERE `id` = 4526;

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4526;

-- Razorfen Beast Trainer

SET @npc	:= 4531;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 3000, 2000, 5000, 11, 6660, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Razorfen Beast Trainer - In Combat - Cast 'Shoot'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 5000, 12000, 12000, 19000, 11, 6984, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Razorfen Beast Trainer - In Combat - Cast 'Frost Shot'");

-- Aggem Thorncurse

SET @npc	:= 4424;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI", `mechanic_immune_mask` = 617299803 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 2000, 3000, 240000, 240000, 11, 8286, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Aggem Thorncurse - In Combat - Cast 'Summon Boar Spirit'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 0, 0, 120000, 120000, 11, 6192, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Aggem Thorncurse - In Combat - Cast 'Battle Shout'"),
(@npc, 0, 2, 0, 0, 0, 100, 0, 15000, 19000, 19000, 22000, 11, 14900, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Aggem Thorncurse - In Combat - Cast 'Chain Heal'");

-- Boar Spirit

DELETE FROM `creature` WHERE `id` = 6021;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 6021;

-- Razorfen Totemic

SET @npc	:= 4440;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 8376, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorfen Totemic - On Aggro - Cast 'Earthgrab Totem' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 100, 3, 7000, 12000, 35000, 40000, 11, 4971, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorfen Totemic - In Combat - Cast 'Healing Ward' (No Repeat) (Normal Dungeon)");

-- Death Speaker Jargba

UPDATE `creature_template` SET `DamageModifier` = 2.4, `mechanic_immune_mask` = 617299803 WHERE `entry` = 4428;

-- Quilguard Champion

SET @npc	:= 4623;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 25, 0, 100, 3, 0, 0, 0, 0, 11, 7164, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Quilguard Champion - On Reset - Cast 'Defensive Stance' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 8258, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Quilguard Champion - On Aggro - Cast 'Devotion Aura' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 2, 0, 0, 0, 100, 3, 7000, 12000, 35000, 40000, 11, 15572, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Quilguard Champion - In Combat - Cast 'Sunder Armor' (No Repeat) (Normal Dungeon)");

-- Razorfen Earthbreaker

SET @npc	:= 4525;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 0, 8000, 15000, 11, 8046, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Razorfen Earthbreaker - In Combat - Cast 'Earth Shock'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 5000, 7000, 65000, 65000, 11, 8272, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorfen Earthbreaker - In Combat - Cast 'Mind Tremor'");

-- Death's Head Sage

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4518;

-- Razorfen Spearhide

SET @npc	:= 4438;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI", `rank` = 0 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 8148, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorfen Spearhide - On Aggro - Cast 'Thorns Aura' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 100, 3, 5000, 7000, 9000, 12000, 11, 8259, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Razorfen Spearhide - In Combat - Cast 'Whirling Barrage' (No Repeat) (Normal Dungeon)");

-- Overlord Ramtusk

SET @npc	:= 4420;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI", `mechanic_immune_mask` = 617299803 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 9128, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Overlord Ramstuk - On Aggro - Cast 'Battle Shout' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 100, 3, 5000, 7000, 9000, 12000, 11, 15548, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Overlord Ramstuk - In Combat - Cast 'Thunderclap' (No Repeat) (Normal Dungeon)");

-- Razorfen Stalker

SET @npc	:= 6035;

DELETE FROM `creature_template_bytes` WHERE `entry` = @npc;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 11, 22766, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorfen Stalker - On Reset - Cast 'Sneak' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 3000, 7000, 5000, 7000, 11, 4159, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Razorfen Stalker - On Behind Target - Cast 'Backstab' (No Repeat) (Normal Dungeon)");

-- Kraul Bat

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4538;

-- Greater Kraul Bat

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4539;

-- Ward Guardian

SET @npc	:= 4427;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 3, 9000, 17000, 17000, 23000, 11, 959, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ward Guardian - In Combat - Cast 'Healing Wave' (No Repeat) (Normal Dungeon)");

-- Death's head Ward Keeper

UPDATE `creature_template` SET `DamageModifier` = 3.5, `faction` = 14 WHERE `entry` = 4625;

-- Agathelos the Raging

SET @npc	:= 4422;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI", `mechanic_immune_mask` = 617299803 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 3, 7000, 15000, 9000, 12000, 11, 8555, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Agathelos the Raging - In Combat - Cast 'Left for Dead' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 100, 3, 12000, 15000, 12000, 19000, 11, 8285, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Agathelos the Raging - In Combat - Cast 'Rampage' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 2, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 8260, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Agathelos the Raging - On Aggro - Cast 'Rushing Charge' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 3, 0, 2, 0, 100, 3, 0, 20, 120000, 120000, 11, 8269, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Agathelos the Raging - On Healt PCT - Cast 'Enrage' (No Repeat) (Normal Dungeon)");

-- Gharlga Razorflank

SET @npc	:= 4421;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI", `mechanic_immune_mask` = 617299803 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 3, 3000, 9000, 9000, 17000, 11, 8292, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Gharlga Razorflank - In Combat - Cast 'Chain Bolt' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 100, 3, 12000, 15000, 12000, 19000, 11, 8361, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gharlga Razorflank - In Combat - Cast 'Purity' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 2, 0, 0, 0, 100, 3, 15000, 19000, 25000, 32000, 11, 6077, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gharlga Razorflank - In Combat - Cast 'Renew' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 3, 0, 2, 0, 100, 3, 0, 20, 120000, 120000, 11, 8358, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gharlga Razorflank - On Healt PCT - Cast 'Mana Spike' (No Repeat) (Normal Dungeon)");

-- Death's Head Seer

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4519;

-- Roogug

SET @npc	:= 6168;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI", `mechanic_immune_mask` = 617299803 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 3, 0, 3000, 3000, 5000, 11, 9532, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Roogug - In Combat - Cast 'Lightning Bolt' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 25, 0, 100, 3, 0, 0, 0, 0, 11, 8270, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Roogug - On Reset - Cast 'Summon Earth Rambler' (No Repeat) (Normal Dungeon)");

-- Raging Agam'ar

SET @npc	:= 4514;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 2, 0, 100, 3, 0, 20, 120000, 120000, 11, 8269, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Raging Agam'ar - On Healt PCT - Cast 'Frenzy' (No Repeat) (Normal Dungeon)");

-- Agam'ar

SET @npc	:= 4511;

UPDATE `creature_template` SET `DamageModifier` = 3.7, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 6268, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Roogug - On Aggro - Cast 'Rushing Charge' (No Repeat) (Normal Dungeon)");

-- Death's Head Acolyte

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4515;

-- Rotting Agam'ar

SET @npc	:= 4512;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 8267, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Rotting Agam'ar - On Aggro - Cast 'Cursed Blood' (No Repeat) (Normal Dungeon)");

-- Blood of Agamaggan

SET @npc	:= 4541;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 8282, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Blood of Agamaggan - On Aggro - Cast 'Curse of Blood' (No Repeat) (Normal Dungeon)");

-- Razorfen Warden
DELETE FROM creature WHERE id = 4437;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES 
(NULL, 4437, 47, 491, 491, 1, 1, 0, 1, 2184.15, 1806.62, 64.4971, 1.43117, 7200, 0, 0, 2097, 0, 0, 0, 0, 0, 0, 0),
(NULL, 4437, 47, 491, 491, 1, 1, 0, 1, 2162.25, 1857.61, 56.9991, 2.76155, 7200, 0, 1, 2097, 0, 2, 0, 0, 0, 0, 0),
(NULL, 4437, 47, 491, 491, 1, 1, 0, 1, 2196.63, 1805.74, 64.9593, 2.14675, 7200, 0, 0, 2097, 0, 0, 0, 0, 0, 0, 0),
(NULL, 4437, 47, 491, 491, 1, 1, 0, 1, 2195.43, 1817.05, 62.2787, 3.32956, 7200, 2, 0, 2097, 0, 1, 0, 0, 0, 0, 0),
(NULL, 4437, 47, 491, 491, 1, 1, 0, 1, 2185.42, 1828.12, 60.8356, 4.73733, 7200, 2, 0, 2097, 0, 1, 0, 0, 0, 0, 0),
(NULL, 4437, 47, 491, 491, 1, 1, 0, 1, 2161.58, 1861.86, 56.8861, 3.76991, 7200, 0, 0, 2097, 0, 0, 0, 0, 0, 0, 0),
(NULL, 4437, 47, 491, 491, 1, 1, 0, 1, 2163.72, 1852.09, 56.9746, 3.05433, 7200, 0, 0, 2097, 0, 0, 0, 0, 0, 0, 0);

SET @npc	:= 4437;
SET @guid	:= (SELECT `guid` FROM `creature` WHERE `id` = 4437 LIMIT 1);
SET @entry 	:= (SELECT max(entry) FROM `pool_template`) +1;

DELETE FROM `pool_template` WHERE `entry` IN (SELECT `pool_entry` FROM `pool_creature` WHERE `guid` = @guid);

DELETE FROM `pool_creature` WHERE `guid` = @guid;

INSERT INTO `pool_template`
(`entry`, `max_limit`, `description`)
VALUES
(@entry, 1, "Razorfen Warden");

INSERT INTO `pool_creature`
(`guid`, `pool_entry`, `chance`, `description`)
VALUES
(@guid, @entry, 20, "Razorfen Warden");

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 3, 3000, 5000, 5000, 9000, 11, 6533, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Razorfen Warden - In Combat - Cast 'Net' (No Repeat) (Normal Dungeon)");

-- Death's Head Priest

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4517;

-- Blind Hunter

UPDATE `creature_template` SET `DamageModifier` = 7.5 WHERE `entry` = 4425;

-- Earthcaller Halmgar

SET @npc	:= 4842;
SET @guid	:= (SELECT max(guid) FROM `creature`);
SET @entry 	:= (SELECT max(entry) FROM `pool_template`) +1;

DELETE FROM `pool_template` WHERE `entry` IN (SELECT `pool_entry` FROM `pool_creature` WHERE `guid` = @guid);

DELETE FROM `pool_creature` WHERE `guid` = @guid;

INSERT INTO `pool_template`
(`entry`, `max_limit`, `description`)
VALUES
(@entry, 1, "Earthcaller Halmgar");

INSERT INTO `pool_creature`
(`guid`, `pool_entry`, `chance`, `description`)
VALUES
(@guid +1, @entry, 5, "Earthcaller Halmgar");

DELETE FROM `creature` WHERE `id` = @npc;

INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `VerifiedBuild`)
VALUES
(@guid +1, @npc, 47, 491, 491, 1, 1, 0, 1, 2124.16088, 1699.00305, 79.94862, 5.10279, 7200, 0, 0, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 25, 0, 100, 3, 0, 0, 0, 0, 11, 8270, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthcaller Halmgar - On Reset - Cast 'Summon Earth Rumbler' (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 100, 2, 0, 0, 2400, 3800, 11, 9532, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Earthcaller Halmgar - In Combat CMC - Cast 'Lightning Bolt' (Normal Dungeon)"),
(@npc, 0, 2, 0, 0, 0, 100, 2, 0, 2000, 50000, 60000, 11, 2484, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthcaller Halmgar - In Combat - Cast 'Earthbind Totem' (Normal Dungeon)"),
(@npc, 0, 3, 0, 2, 0, 100, 3, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthcaller Halmgar - Between 0-15% Health - Flee For Assist (No Repeat) (Normal Dungeon)");

-- An Unholy Alliance (Quest)

UPDATE `quest_template` SET `PrevQuestId` = 14352 WHERE `ID` = 14353;