/*-------------------------------------------------------------------------------
----------------------------------- Maraudon ------------------------------------
-------------------------------------------------------------------------------*/

-- Ghostly Raider

SET @npc	:= 11686;

UPDATE `creature_template` SET `DamageModifier` = 1.7, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 1000, 3000, 3500, 11, 6660, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Ghostly Raider - In Combat - Cast 'Shoot'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 0, 0, 5000, 12000, 11, 17174, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Ghostly Raider - In Combat - Cast 'Concussive Shot'"),
(@npc, 0, 2, 0, 0, 0, 100, 0, 5000, 9000, 5000, 9000, 11, 6533, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Ghostly Raider - In Combat - Cast 'Net'");

-- Ghostly Marauder

SET @npc	:= 11687;

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 2000, 5000, 11, 11976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Ghostly Raider - In Combat - Cast 'Strike'");

-- The Nameless Prophet

SET @npc	:= 13718;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 0, 120000, 130000, 11, 15848, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "The Nameless Prophet - On Aggro - Cast 'Festering Rash'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 2000, 5000, 60000, 60000, 11, 16098, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "The Nameless Prophet - In Combat - Cast 'Curse of Blood'"),
(@npc, 0, 2, 0, 0, 0, 100, 0, 9000, 12000, 9000, 17000, 11, 15501, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "The Nameless Prophet - In Combat - Cast 'Earth Shock'");

-- Maraudine Priest

SET @npc	:= 11685;

UPDATE `creature_template` SET `DamageModifier` = 1, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 5000, 9000, 11, 16568, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Maraudine Priest - In Combat - Cast 'Mind Flay'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 0, 0, 15000, 17000, 11, 11639, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Maraudine Priest - On Aggro - Cast 'Shadow Word: Pain'");

-- Rock Worm

SET @npc	:= 11788;

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 5000, 7000, 11, 44477, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Rock Worm - In Combat - Cast 'Acid Spit'");

-- Rock Borer

SET @npc	:= 11787;

UPDATE `creature_template` SET `DamageModifier` = 1.7, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 3000, 5000, 5000, 9000, 11, 14120, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Rock Borer - In Combat - Cast 'Tunneler Acid'");

-- Shadowshard Rumbler

SET @npc	:= 11777;

UPDATE `creature_template` SET `DamageModifier` = 1.7, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 3000, 5000, 5000, 9000, 11, 5568, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Shadowshard Rumbler - In Combat - Cast 'Trample'");

-- Ambershard Destroyer

SET @npc	:= 11782;

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 11, 3417, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Ambershard Destroyer - On Aggro - Cast 'Thrash'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 7000, 12000, 15000, 17000, 11, 19701, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Ambershard Destroyer - In Combat - Cast 'Boulder'"),
(@npc, 0, 2, 0, 0, 0, 100, 0, 2000, 5000, 5000, 9000, 11, 13728, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Ambershard Destroyer - In Combat - Cast 'Earth Shock'");

-- Poison Sprite

SET @npc	:= 12216;

UPDATE `creature_template` SET `DamageModifier` = 1.7, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 0, 12000, 15000, 11, 21067, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Poison Sprite - In Combat - Cast 'Poison Bolt'");

-- Deeproot Stomper

SET @npc	:= 13141;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 3000, 7000, 11, 13446, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Deeproot Stomper - In Combat - Cast 'Strike'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 9000, 12000, 12000, 17000, 11, 11876, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Deeproot Stomper - In Combat - Cast 'War Stomp'");

-- Putridus Satyr

SET @npc	:= 11790;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 12000, 19000, 11, 15667, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Putridus Satyr - In Combat - Cast 'Sinister Strike'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 7000, 9000, 9000, 17000, 11, 12540, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Putridus Satyr - In Combat - Cast 'Gouge'");

-- Corruptor

SET @npc	:= 12217;

UPDATE `creature_template` SET `DamageModifier` = 1.7, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 1000, 1000, 15000, 20000, 11, 21068, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Corruptor - In Combat - Cast 'Corruption'"),
(@npc, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 11, 5413, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Corruptor - On Aggro - Cast 'Noxious Catalyst'");

-- Putridus Shadowstalker

SET @npc	:= 11792;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `creature_template_bytes` WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 12000, 15000, 11, 9080, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Putridus Shadowstalker - In Combat - Cast 'Hamstring'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 12000, 15000, 22000, 31000, 11, 15087, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Putridus Shadowstalker - In Combat - Cast 'Evasion'");

-- Putridus Trickster

SET @npc	:= 11791;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 11, 3417, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Putridus Trickster - On Aggro - Cast 'Thrash'"),
(@npc, 0, 1, 0, 67, 0, 100, 0, 3000, 5000, 0, 0, 11, 15657, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Putridus Trickster - On Behind Target - Cast 'Backstab'");

-- Deeprot Tangler

SET @npc	:= 13142;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 5000, 7000, 17000, 19000, 11, 21331, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Deeprot Tangler - In Combat - Cast 'Entangling Roots'"),
(@npc, 0, 1, 0, 60, 0, 100, 0, 0, 0, 600500, 600500, 11, 21337, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Deeprot Tangler - On Update - Cast 'Thorns'");

-- Lord Vyletongue

UPDATE `creature_template` SET `DamageModifier` = 3.5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 12236;

-- Tinkerer Gizlock

UPDATE `creature_template` SET `DamageModifier` = 5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 13601;

-- Creeping Sludge

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 12222;

-- Cavern Lurker

SET @npc	:= 12223;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 5000, 7000, 7000, 12000, 11, 11428, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Cavern Lurker - In Combat - Cast 'Knockdown'");

-- Cavern Shambler

SET @npc	:= 12224;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 5000, 7000, 5000, 12000, 11, 16790, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Cavern Shambler - In Combat - Cast 'Knockdown'"),
(@npc, 0, 1, 0, 2, 0, 100, 0, 0, 40, 20000, 25000, 11, 7948, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Cavern Shambler - On Health PCT - Cast 'Wild Regeneration'");

-- Noxious Slime

SET @npc	:= 12221;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 5000, 7000, 12000, 17000, 11, 21070, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Noxious Slime - In Combat - Cast 'Noxious Cloud'");

-- Barbed Lasher

SET @npc	:= 12219;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 5000, 7000, 12000, 17000, 11, 21749, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Barbed Lasher - In Combat - Cast 'Thorn Volley'");

-- Constrictor Vine

SET @npc	:= 12220;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 5000, 7000, 9000, 15000, 11, 11922, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Constrictor Vine - In Combat - Cast 'Entangling Roots'");

-- Razorlash

UPDATE `creature_template` SET `DamageModifier` = 5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 12258;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 12258 AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(12258, 0, 0, 0, 4, 0, 70, 2, 0, 0, 0, 0, 11, 3417, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Razorlash - On Aggro - Cast 'Thrash'"),
(12258, 0, 1, 0, 0, 0, 100, 2, 6000, 6000, 8000, 8000, 11, 40504, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Razorlash - In Combat - Cast 'Cleave'"),
(12258, 0, 2, 0, 0, 0, 100, 2, 12000, 12000, 12000, 12000, 11, 15976, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Razorlash - In Combat - Cast 'Puncture'");

-- Sister of Celebras

SET @npc	:= 11794;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 5000, 7000, 11, 14516, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Sister of Celebras - In Combat - Cast 'Strike'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 0, 3000, 3000, 5000, 11, 15795, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Sister of Celebras - On Range - Cast 'Throw'");

-- Celebrian Dryad

SET @npc	:= 11793;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 3000, 3000, 5000, 11, 16000, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Celebrian Dryad - On Range - Cast 'Throw'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 5000, 7000, 5000, 7000, 11, 15795, 0, 0, 0, 0, 0, 9, 0, 0, 30, 0, 0, 0, 0, "Celebrian Dryad - In Combat - Cast 'Dispel Magic'");

-- Corrupt Force of Nature

SET @npc	:= 13743;

UPDATE `creature_template` SET `DamageModifier` = 1, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 7000, 12000, 11, 25025, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Corrupt Force of Nature - In Combat - Cast 'Earth Shock'");

-- Vile Larva

SET @npc	:= 12218;

UPDATE `creature_template` SET `DamageModifier` = 1, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 7000, 12000, 11, 21069, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Vile Larva - In Combat - Cast 'Larva Goo'");

-- Spewed Larva

SET @npc	:= 13533;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 9, 0, 100, 0, 0, 0, 20000, 25000, 11, 5413, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Spewed Larva - In Combat - Cast 'Noxious Catalyst'");

-- Noxxion’s Spawn

UPDATE `creature_template` SET `DamageModifier` = 1.7, `lootid` = 0 WHERE `entry` = 13456;

-- Stolid Snapjaw

SET @npc	:= 13599;

UPDATE `creature_template` SET `DamageModifier` = 1.7, `AIName` = '' WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

DELETE FROM `creature_template_aura` WHERE `entry` = @npc;

INSERT INTO `creature_template_aura`
(`entry`, `aura`)
VALUES
(@npc, 14104); -- Spikes

-- Deep Borer

UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 11789;

-- Thessala Hydra

SET @npc	:= 12207;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 11, 3417, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Thessala Hydra - On Aggro - Cast 'Thrash'"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 5000, 9000, 12000, 22000, 11, 21790, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Thessala Hydra - In Combat - Cast 'Aqua Jet'");

-- Subterranean Diemetradon

SET @npc	:= 13323;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 7000, 12000, 17000, 25000, 11, 8281, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Subterranean Diemetradon - In Combat - Cast 'Sonic Burst'");

-- Theradrim Shardling

UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 11783;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 11783 AND `source_type` = 0 AND `id` = 1;

-- Theradrim Guardian

UPDATE `creature_template` SET `DamageModifier` = 3.4 WHERE `entry` = 11784;

-- Primordial Behemoth

SET @npc	:= 12206;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 3000, 5000, 5000, 9000, 11, 5568, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Primordial Behemoth - In Combat - Cast 'Trample'"),
(@npc, 0, 1, 0, 0, 0, 100, 2, 7000, 9000, 12000, 25000, 11, 21071, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Primordial Behemoth - In Combat - Cast 'Boulder'");

-- Rotgrip

SET @npc	:= 13596;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI", `mechanic_immune_mask` = 617299803 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 7000, 9000, 9000, 15000, 11, 16495, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Rotgrip - In Combat - Cast 'Fatal Bite'"),
(@npc, 0, 1, 0, 4, 0, 100, 2, 0, 0, 0, 0, 11, 15976, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Rotgrip - On Aggro - Cast 'Puncture'");

-- Landslide

UPDATE `creature_template` SET `DamageModifier` = 5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 12203;

-- Princess Theradress

UPDATE `creature_template` SET `DamageModifier` = 7.5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 12201;

-- Noxxious Scion

SET @npc	:= 13696;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 11, 21883, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Noxxious Scion - On Aggro - Cast 21883"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 2000, 2000, 15000, 19000, 11, 21068, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Noxxious Scion - In Combat - Cast 'Corruption'"),
(@npc, 0, 2, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 11, 5413, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Noxxious Scion - On Aggro - Cast 'Noxious Catalyst'"),
(@npc, 0, 3, 0, 63, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 20, 0, 0, 0, 0, 0, 0, "Noxxious Scion - On Just created - Attack Nearest Player");

-- Noxxion

UPDATE `creature_template` SET `DamageModifier` = 5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 13282;

-- The Scepter of Celebras (Quest)

SET @quest	:= 7046;
SET @npc	:= 13716; -- Celebras the Redeemed
SET @go1	:= 178965;
SET @go2	:= 178560;
SET @go3	:= 178963;

UPDATE `quest_template` SET `NextQuestIdChain` = 7046 WHERE `ID` = 7044;

-- -- Quotes

DELETE FROM `creature_text` WHERE `entry` = @npc;

INSERT INTO `creature_text`
(`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`)
VALUES
(@npc, 0, 0, "You wish to learn of the stone? Follow me.", 12, 0, 100, 0, 0, 0, 8952, 0, "Celebras the Redeemed"),
(@npc, 1, 0, "For so long I have drifted in my cursed form. You have freed me... Your hard work shall be repaid.", 12, 0, 100, 0, 0, 0, 8953, 0, "Celebras the Redeemed"),
(@npc, 2, 0, "Please do as I instruct you, $n.", 12, 0, 100, 0, 0, 0, 8954, 0, "Celebras the Redeemed"),
(@npc, 3, 0, "Read this tome I have placed before you, and speak the words aloud.", 12, 0, 100, 0, 0, 0, 8950, 0, "Celebras the Redeemed"),
(@npc, 4, 0, "Together, the two parts shall become one, once again.", 12, 0, 100, 0, 0, 0, 8948, 0, "Celebras the Redeemed"),
(@npc, 5, 0, "Shal myrinan ishnu daldorah...", 12, 0, 100, 0, 0, 0, 8949, 0, "Celebras the Redeemed"),
(@npc, 6, 0, "My scepter will once again become whole!", 12, 0, 100, 0, 0, 0, 8955, 0, "Celebras the Redeemed");

-- -- GameObject

UPDATE `gameobject_template` SET `flags` = 80, `data3` = 0 WHERE `entry` = @go1;

DELETE FROM `gameobject_template` WHERE `entry` = @go3;

INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `flags`, `data0`, `data1`)
VALUES
(@go3, 22, 3871, "Incantation of Celebras", 0, 21950, 1);

-- -- Condition

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 21950;

INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
(13, 1, 21950, 0, 0, 31, 0, 5, @go2, 0, 0, 0, 0, '', "Recite Words of Celebras Target Entry Condition");

-- -- SAI

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @npc;  

UPDATE `gameobject_template` SET `AIName` = "SmartGameObjectAI" WHERE `entry` = @go2;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @go2 AND `source_type` = 1;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 1, 19, 0, 100, 0, @quest, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Quest Accepted - Talk"),
(@npc, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 67, 0, 5000, 5000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 651.9826, 83.9275, -86.8297, 0, "Celebras the Redeemed - On Link - Move to Pos"),
(@npc, 0, 3, 4, 34, 0, 100, 0, 8, 1, 0, 0, 66, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 4.6665, "Celebras the Redeemed - On Movement Inform - Set Orientation"),
(@npc, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Talk"),
(@npc, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Set Run Off"),
(@npc, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 67, 1, 5000, 5000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 67, 2, 8000, 8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 67, 3, 10000, 10000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 9, 10, 61, 0, 100, 0, 0, 0, 0, 0, 67, 4, 12000, 12000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 67, 5, 13000, 13000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 11, 0, 59, 0, 100, 0, 1, 0, 0, 0, 69, 2, 0, 0, 0, 0, 0, 8, 0, 0, 0, 657.5218, 78.3797, -86.8297, 0, "Celebras the Redeemed - On Timed Event - Move to Pos"),
(@npc, 0, 12, 13, 59, 0, 100, 0, 2, 0, 0, 0, 69, 3, 0, 0, 0, 0, 0, 8, 0, 0, 0, 657.0008, 73.3693, -86.8297, 0, "Celebras the Redeemed - On Timed Event - Move to Pos"),
(@npc, 0, 13, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Talk"),
(@npc, 0, 14, 0, 59, 0, 100, 0, 3, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 2.9878, "Celebras the Redeemed - On Timed Event - Set Orientation"),
(@npc, 0, 15, 16, 59, 0, 100, 0, 4, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Timed Event - Talk"),
(@npc, 0, 16, 17, 61, 0, 100, 0, 0, 0, 0, 0, 11, 32994, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Cast"),
(@npc, 0, 17, 18, 61, 0, 100, 0, 0, 0, 0, 0, 50, @go1, 600, 0, 0, 0, 0, 8, 0, 0, 0, 652.6642, 73.9917, -85.3353, 3.0261, "Celebras the Redeemed - On Link - Summon GameObject"),
(@npc, 0, 18, 0, 61, 0, 100, 0, 0, 0, 0, 0, 50, @go3, 600, 0, 0, 0, 0, 8, 0, 0, 0, 652.6642, 73.9917, -85.3353, 3.0261, "Celebras the Redeemed - On Link - Summon GameObject"),
(@npc, 0, 19, 0, 59, 0, 100, 0, 5, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Timed Event - Talk"),
(@npc, 0, 20, 21, 38, 0, 100, 0, 0, 1, 0, 0, 1, 5, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Data Set - Talk"),
(@npc, 0, 21, 22, 61, 0, 100, 0, 0, 0, 0, 0, 69, 4, 0, 0, 0, 0, 0, 8, 0, 0, 0, 653.3588, 73.8460, -85.8595, 0, "Celebras the Redeemed - On Link - Move to Pos"),
(@npc, 0, 22, 23, 61, 0, 100, 0, 0, 0, 0, 0, 50, 178964, 0, 0, 0, 0, 0, 8, 0, 0, 0, 652.6642, 73.9917, -85.3353, 3.0261, "Celebras the Redeemed - On Link - Summon GameObject"),
(@npc, 0, 23, 24, 61, 0, 100, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 15, @go1, 20, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Activate GameObject"),
(@npc, 0, 24, 25, 61, 0, 100, 0, 0, 0, 0, 0, 67, 6, 6000, 6000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 25, 26, 61, 0, 100, 0, 0, 0, 0, 0, 67, 7, 8000, 8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 26, 27, 61, 0, 100, 0, 0, 0, 0, 0, 67, 8, 10000, 10000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 27, 28, 61, 0, 100, 0, 0, 0, 0, 0, 67, 9, 12000, 12000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 28, 29, 61, 0, 100, 0, 0, 0, 0, 0, 67, 10, 14000, 14000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 29, 30, 61, 0, 100, 0, 0, 0, 0, 0, 67, 11, 16000, 16000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 30, 0, 61, 0, 100, 0, 0, 0, 0, 0, 67, 12, 19000, 19000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Create Timed Event"),
(@npc, 0, 31, 0, 59, 0, 100, 0, 6, 0, 0, 0, 69, 5, 0, 0, 0, 0, 0, 8, 0, 0, 0, 657.0008, 73.3693, -86.8297, 0, "Celebras the Redeemed - On Timed Event - Move to Pos"),
(@npc, 0, 32, 0, 59, 0, 100, 0, 7, 0, 0, 0, 69, 6, 0, 0, 0, 0, 0, 8, 0, 0, 0, 655.9412, 67.6603, -86.8283, 0, "Celebras the Redeemed - On Timed Event - Move to Pos"),
(@npc, 0, 33, 34, 59, 0, 100, 0, 8, 0, 0, 0, 69, 7, 0, 0, 0, 0, 0, 8, 0, 0, 0, 650.3162, 67.3810, -86.7230, 0, "Celebras the Redeemed - On Timed Event - Move to Pos"),
(@npc, 0, 34, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 6, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Talk"),
(@npc, 0, 35, 0, 59, 0, 100, 0, 9, 0, 0, 0, 69, 8, 0, 0, 0, 0, 0, 8, 0, 0, 0, 655.9412, 67.6603, -86.8283, 0, "Celebras the Redeemed - On Timed Event - Move to Pos"),
(@npc, 0, 36, 0, 59, 0, 100, 0, 10, 0, 0, 0, 69, 9, 0, 0, 0, 0, 0, 8, 0, 0, 0, 657.5218, 78.3797, -86.8297, 0, "Celebras the Redeemed - On Timed Event - Move to Pos"),
(@npc, 0, 37, 0, 59, 0, 100, 0, 11, 0, 0, 0, 69, 10, 0, 0, 0, 0, 0, 8, 0, 0, 0, 651.9826, 83.9275, -86.8297, 0, "Celebras the Redeemed - On Timed Event - Move to Pos"),
(@npc, 0, 38, 39, 59, 0, 100, 0, 12, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 6.1267, "Celebras the Redeemed - On Timed Event - Set Orientation"),
(@npc, 0, 39, 0, 61, 0, 100, 0, 0, 0, 0, 0, 15, @quest, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Celebras the Redeemed - On Link - Quest Credit"),
(@go2, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 45, 0, 1, 0, 0, 0, 0, 9, @npc, 0, 20, 0, 0, 0, 0, "Doodad_MaraudonStaffCreator01 - On Activated - Set Celebras the Reedemed Data (0, 1)");

-- Cursed Centaur

SET @npc		:= 11688;	
SET @guid		:= (SELECT max(guid) FROM `creature`);

UPDATE `creature_template` SET `DamageModifier` = 5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 1, 9000, 12000, 0, 0, 11, 21048, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Cursed Centaur - In Combat - Cast 'Curse of the Tribes'");

DELETE FROM `creature` WHERE `id` = @npc;

INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `MovementType`)
VALUES
(@guid +1, @npc, 1, 2100, 2100, 1, 1, 0, 0, -1424.84533, 2989.71533, 13.20573, 4.74744, 14400, 0, 1);

-- Celebras the Cursed

UPDATE `creature_template` SET `mechanic_immune_mask` = 617299803 WHERE `entry` = 12225;