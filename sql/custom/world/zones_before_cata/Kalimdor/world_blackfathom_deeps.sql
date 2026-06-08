/*-------------------------------------------------------------------------------------
----------------------------------- Blackfathom Deeps ---------------------------------
-------------------------------------------------------------------------------------*/

-- Marksahllow Snapclaw

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4815;

-- Blindlight Murloc

SET @npc	:= 4818;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 3, 0, 0, 0, 0, 11, 7164, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Blindlight Murloc - On Aggro - Cast 'Defensive Stance' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 75, 2, 3000, 5000, 8000, 11000, 11, 7386, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Blindlight Murloc - In Combat - Cast 'Sunder Armor' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 2, 0, 0, 0, 75, 2, 5000, 9000, 15000, 19000, 11, 22691, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Blindlight Murloc - In Combat - Cast 'Disarm' (No Repeat) (Normal Dungeon)");

-- Skittering Crustacean

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4821;

-- Blackfathom Sea Witch

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4805;

-- Aku'mai Fisher

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4824;

-- Ghamoo-ra

UPDATE `creature_template` SET `DamageModifier` = 2.4, `mechanic_immune_mask` = 617299803 WHERE `entry` = 4887;

-- Blackfathom Myrmidon

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4807;

-- Snapping Crustacean

UPDATE `creature_template` SET `DamageModifier` = 7.5 WHERE `entry` = 4822;

-- Argent Guard Thaelrid

UPDATE `creature_template` SET `faction` = 7, `DamageModifier` = 1 WHERE `entry` = 4787;

-- Lady Sarevess

UPDATE `creature_template` SET `DamageModifier` = 2.4, `mechanic_immune_mask` = 617299803 WHERE `entry` = 4831;

-- Fallenroot Shadowstalker

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 4798;

DELETE FROM `creature_template_bytes` WHERE `entry` = '4789';

-- Fallenroot Hellcaler

SET @npc	:= 4799;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 0, 0, 2400, 3800, 11, 9613, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Fallenroot Hellcaller - In Combat CMC - Cast 'Shadow Bolt' (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 100, 2, 12000, 15000, 15000, 17000, 11, 8129, 1, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Fallenroot Hellcaller - In Combat - Cast 'Mana Burn' (Normal Dungeon)");

-- Blindlight Muckdweller

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4819;

-- Blindlight Oracle

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4820;

-- Gelihast

UPDATE `creature_template` SET `DamageModifier` = 7.5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 6243;

-- Lorgus Jett

UPDATE `creature_template` SET `DamageModifier` = 7.5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 12905;

-- Twilight Reaver

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 4810;

-- Twilight Aquamancer

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4811;

-- Twilight Acolyte

UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 4809;

-- Twilight Loreseeker

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 4812;

-- Aqua Guardian

UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 6047;

-- Deep Pool Threshfin

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4827;

-- Barbed Crustacean

UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 4823;

-- Old Serra'kis

UPDATE `creature_template` SET `DamageModifier` = 5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 4830;

-- Twilight Shadowmage

SET @npc	:= 4813;

UPDATE `creature_template` SET `DamageModifier` = 7.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 1, 0, 100, 3, 1000, 1000, 0, 0, 11, 12746, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Twilight Shadowmage - Out of Combat - Cast 'Summon Voidwalker' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 0, 0, 100, 2, 0, 0, 2400, 3800, 11, 9613, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Twilight Shadowmage - In Combat CMC - Cast 'Shadow Bolt' (Normal Dungeon)"),
(@npc, 0, 2, 0, 0, 0, 100, 2, 5000, 9000, 15000, 22000, 11, 7645, 1, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Twilight Shadowmage - In Combat - Cast 'Dominate Mind' (Normal Dungeon)"),
(@npc, 0, 3, 0, 2, 0, 100, 3, 0, 15, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Twilight Shadowmage - Between 0-15% Health - Flee For Assist (No Repeat) (Normal Dungeon)");

-- Twilight Elementalist

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 4814;

-- Twilight Lord Kelris

UPDATE `creature_template` SET `DamageModifier` = 7.5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 4832;

-- Aku'mai Snapjaw

UPDATE `creature_template` SET `DamageModifier` = 1.7 WHERE `entry` = 4825;

-- Murkshallow Softshell

UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 4977;

-- Aku'mai Servant

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = 4978;

-- Aku'mai

UPDATE `creature_template` SET `DamageModifier` = 5, `mechanic_immune_mask` = 617299803 WHERE `entry` = 4829;

-- Morridune

UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 6729;

-- Baron Aquanis

UPDATE `creature_template` SET `mechanic_immune_mask` = 617299803 WHERE `entry` = 12876;