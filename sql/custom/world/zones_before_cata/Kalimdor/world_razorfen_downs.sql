/*-------------------------------------------------------------------------------
-------------------------------- Razorfen Downs ---------------------------------
-------------------------------------------------------------------------------*/

-- Battle Boar Horror

UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 7334;

-- Death's Head Geomancer

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 7335;

-- Withered Battle Boar

UPDATE `creature_template` SET `DamageModifier` = 0.7 WHERE `entry` = 7333;

-- Withered Quilguard

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 7329;

-- Withered Reaver

UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 7328;

-- Withered Spearhead

SET @npc	:= 7332;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 0, 0, 3000, 3500, 11, 6660, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Withered Spearhide - In Combat - Cast 'Shoot' (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 100, 2, 5000, 7000, 300000, 300000, 11, 11397, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Withered Spearhide - In Combat - Cast Diseased Shot (No Repeat) (Normal Dungeon)"),
(@npc, 0, 2, 3, 2, 0, 100, 2, 0, 20, 120000, 120000, 11, 8599, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Withered Spearhide - On Health PCT - Cast 'Enrage' (Normal Dungeon)"),
(@npc, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Withered Spearhide - On Link - Say Line 0 (Normal Dungeon)");

-- Withered Warrior

SET @npc	:= 7327;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 1, 2, 0, 100, 2, 0, 20, 120000, 125000, 11, 8599, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Withered Warrior - On Health PCT - Cast 'Enrage' (Normal Dungeon)"),
(@npc, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Withered Warrior - On Link - Say Line 0 (Normal Dungeon)"),
(@npc, 0, 2, 0, 4, 0, 100, 2, 0, 0, 0, 0, 11, 6268, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Withered Warrior - On Aggro - Cast 'Rushing Charge' (Normal Dungeon)");

-- Splinterbone Skeleton

UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 7343;

-- Mordresh Fire Eye

UPDATE `creature_template` SET `DamageModifier` = 2.4, `mechanic_immune_mask` = 617299803 WHERE `entry` = 7357;

-- Thorn Eater Ghoul

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 7348;

-- Frozen Soul

SET @npc	:= 7352;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 2000, 5000, 10000, 12000, 11, 12528, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Frozen Soul - In Combat - Cast 'Silence'"),
(@npc, 0, 1, 0, 0, 0, 100, 2, 0, 5000, 5000, 9000, 11, 7815, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Frozen Soul - In Combat - Cast 'Lash of Pain'");
	
-- Skeletal Frostweaver

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 7341;

-- Glutton

UPDATE `creature_template` SET `DamageModifier` = 3.5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 8567;

-- Freezing Spirit

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 7353;

-- Boneflayer Ghoul

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 7347;

-- Skeletal Summoner

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 7342;

-- Skeletal Shadowcaster

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 7340;

-- Splinterbone Captain

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 7345;

-- Amnennar the Coldbringer

UPDATE `creature_template` SET `DamageModifier` = 3.5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 7358;

-- Frost Spectre

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 8585;

-- Tomb Fiend

UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 7349;

-- Tomb Reaver

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 7351;

-- Tuten'kash

UPDATE `creature_template` SET `DamageModifier` = 5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 7355;

-- Plaguemaw the Rotting

SET @npc	:= 7356;

UPDATE `creature_template` SET `DamageModifier` = 7.5, `AIName` = "SmartAI", `mechanic_immune_mask` = 617299803 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 8000, 12000, 15000, 23000, 11, 12946, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Plaguemaw the Rotting - In Combat - Cast 'Putrid Stench'"),
(@npc, 0, 1, 0, 25, 0, 100, 2, 0, 0, 0, 0, 11, 12947, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Plaguemaw the Rotting - On Reset - Cast 'Withered Touch'");

-- Ragglesnout

SET @npc	:= 7354;
SET @guid	:= (SELECT max(guid) FROM `creature`);
SET @entry 	:= (SELECT max(entry) FROM `pool_template`) +1;

DELETE FROM `creature` WHERE `id` = @npc;

INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `VerifiedBuild`)
VALUES
(@guid +1, @npc, 129, 722, 722, 1, 1, 0, 1, 2334.74292, 944.76641, 27.32953, 5.46726, 14400, 0, 0, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `pool_template` WHERE `entry` IN (SELECT `pool_entry` FROM `pool_creature` WHERE `guid` = @guid);

DELETE FROM `pool_creature` WHERE `guid` = @guid +1;

INSERT INTO `pool_template`
(`entry`, `max_limit`, `description`)
VALUES
(@entry, 1, "Ragglesnout");

INSERT INTO `pool_creature`
(`guid`, `pool_entry`, `chance`, `description`)
VALUES
(@guid +1, @entry, 15, "Ragglesnout");

UPDATE `creature_template` SET `DamageModifier` = 5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 0, 0, 2400, 3800, 11, 12471, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Ragglesnout - In Combat CMC - Cast 'Shadow Bolt' (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 100, 2, 3000, 5000, 20000, 25000, 11, 11639, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Ragglesnout - In Combat - Cast 'Shadow Word: Pain' (Normal Dungeon)"),
(@npc, 0, 2, 0, 0, 0, 100, 2, 9000, 13000, 15000, 20000, 11, 7645, 1, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Ragglesnout - In Combat - Cast 'Dominate Mind' (Normal Dungeon)"),
(@npc, 0, 3, 0, 0, 0, 100, 2, 25000, 31000, 19000, 25000, 11, 12039, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ragglesnout - In Combat - Cast 'Heal' (Normal Dungeon)"),
(@npc, 0, 4, 0, 74, 0, 100, 2, 0, 40, 12000, 16000, 11, 12039, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Ragglesnout - On Friendly Between 0-40% Health - Cast 'Heal' (Normal Dungeon)");

-- Death's Head Necromancer

SET @npc	:= 7337;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 1, 0, 100, 2, 1000, 1000, 30000, 30000, 11, 12420, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Death's Head Necromancer - Out of Combat - Cast 'Summon Skeletal Servant' (Normal Dungeon)"),
(@npc, 0, 1, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 11445, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Death's Head Necromancer - On Aggro - Cast 'Bone Armor' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 2, 0, 0, 0, 100, 2, 0, 0, 2400, 3800, 11, 9613, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Death's Head Necromancer - In Combat CMC - Cast 'Shadow Bolt' (Normal Dungeon)"),
(@npc, 0, 3, 0, 0, 0, 100, 2, 8000, 15000, 18000, 25000, 11, 11443, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Death's Head Necromancer - In Combat - Cast 'Cripple' (Normal Dungeon)"),
(@npc, 0, 4, 0, 2, 0, 100, 3, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Death's Head Necromancer - Between 0-15% Health - Flee For Assist (No Repeat) (Normal Dungeon)");

-- Frost Spectres

DELETE FROM `smart_scripts` WHERE `entryorguid` = 8585 AND `source_type` = 0;

-- Belnistrasz

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 8516;
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(8516, 1, 1, 2603.31, 724.335, 54.608),
(8516, 1, 2, 2593.38, 726.272, 55.112),
(8516, 1, 3, 2588.5, 733.195, 55.3959),
(8516, 1, 4, 2572.57, 752.516, 54.7182),
(8516, 1, 5, 2558.07, 748.301, 54.3559),
(8516, 1, 6, 2539.68, 777.136, 46.9515),
(8516, 1, 7, 2527.83, 800.84, 44.7471),
(8516, 1, 8, 2496, 785.754, 39.512),
(8516, 1, 9, 2484.36, 814.891, 43.5779),
(8516, 1, 10, 2501.13, 847.961, 47.5574),
(8516, 1, 11, 2537.36, 874.471, 47.678),
(8516, 1, 12, 2548.49, 894.651, 47.6931),
(8516, 1, 13, 2541.48, 910.51, 46.1722),
(8516, 1, 14, 2519.4, 925.633, 46.515),
(8516, 1, 15, 2527.24, 951.461, 49.2807),
(8516, 1, 16, 2541.68, 976.589, 50.4122),
(8516, 1, 17, 2554.08, 973.867, 50.3616),
(8516, 1, 18, 2575.6, 950.138, 52.8459);