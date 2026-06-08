-- Atal'ai Witch Doctor

SET @npc	:= 5259;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = @npc;

-- Unliving Atal'ai

SET @npc	:= 5267;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(5267, 0, 0, 0, 4, 0, 100, 2, 0, 0, 0, 0, 11, 8247, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Unliving Atal'ai - On Aggro - Cast 'Wandering Plague' (Normal Dungeon)"),
(5267, 0, 1, 0, 0, 0, 100, 2, 3000, 5000, 5000, 7000, 11, 9532, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Unliving Atal'ai - In Combat - Cast 'Lightning Bolt' (Normal Dungeon)"),
(5267, 0, 2, 3, 2, 0, 100, 3, 0, 30, 0, 0, 11, 6742, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Unliving Atal'ai - Between 0-30% Health - Cast 'Bloodlust' (No Repeat) (Normal Dungeon)"),
(5267, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Unliving Atal'ai - Between 0-30% Health - Say Line 0 (No Repeat) (Normal Dungeon)");

-- Atal'ai Slave

SET @npc	:= 8318;

UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = @npc;

-- Atal'ai Corpse Eater

SET @npc	:= 5270;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = @npc;

-- Atal'ai Warrior

SET @npc	:= 5256;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = @npc;

-- Oozeling

SET @npc	:= 8257;

UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = @npc;

-- Murk Work

SET @npc	:= 5226;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = @npc;

-- Deep Lurker

SET @npc	:= 8384;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = @npc;

-- Slime Maggmot

SET @npc	:= 8311;

UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = @npc;

-- Saturad Ooze:

SET @npc	:= 5228;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = @npc;

-- Mijan

SET @npc	:= 5717;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 14100, 14100, 63800, 66700, 11, 8148, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mijan - In Combat - Cast 'Thorns Aura'"),
(@npc, 0, 1, 0, 74, 0, 100, 2, 0, 40, 19500, 28100, 11, 8362, 1, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0, "Mijan - On Friendly Between 0-40% Health - Cast 'Renew'"),
(@npc, 0, 2, 0, 0, 0, 100, 2, 9500, 18000, 33400, 45600, 11, 11899, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mijan - In Combat - Cast 'Healing Ward'"),
(@npc, 0, 3, 0, 2, 0, 100, 2, 0, 30, 9000, 12000, 11, 12492, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mijan - Between 0-30% Health - Cast 'Healing Wave'"),
(@npc, 0, 4, 0, 6, 0, 100, 0, 0, 0, 0, 0, 34, 3, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mijan - On Death - Set Instance Data (3, 1)");

-- Zul'Lor

SET @npc	:= 5716;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 9800, 14300, 7900, 16200, 11, 40505, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Zul'Lor - In Combat - Cast 'Cleave'"),
(@npc, 0, 1, 0, 0, 0, 100, 2, 1000, 1000, 6100, 14500, 11, 12530, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Zul'Lor - In Combat - Cast 'Frailty'"),
(@npc, 0, 2, 0, 6, 0, 100, 0, 0, 0, 0, 0, 34, 3, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Zul'Lor - On Death - Set Instance Data (3, 1)");

-- Zolo

SET @npc	:= 5712;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 6900, 10100, 9500, 12400, 11, 12058, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Zolo - In Combat - Cast 'Chain Lightning'"),
(@npc, 0, 1, 0, 0, 0, 100, 2, 7000, 12000, 25000, 35000, 11, 12506, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Zolo - In Combat - Cast 'Atal'ai Skeleton Totem'"),
(@npc, 0, 2, 0, 6, 0, 100, 0, 0, 0, 0, 0, 34, 3, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Zolo - On Death - Set Instance Data (3, 1)");

-- Atal'ai Skeleton

SET @npc	:= 8324;

UPDATE `creature_template` SET `DamageModifier` = 1.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 0, 15000, 17000, 11, 10893, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Atal'ai Skeleton - On IC - Cast Shadow Word: Pain");

-- Gasher

SET @npc	:= 5713;

UPDATE `creature_template` SET `DamageModifier` = 5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 3000, 5000, 11, 15580, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Gasher - On IC - Cast Strike"),
(@npc, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 34, 3, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gasher - On Death - Set Instance Data (3, 1)");

-- Loro

SET @npc	:= 5714;

UPDATE `creature_template` SET `DamageModifier` = 5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 9, 0, 100, 0, 0, 5, 7900, 16600, 11, 8242, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Loro - Within 0-5 Range - Cast 'Shield Slam'"),
(@npc, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 11, 12782, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Loro - In Combat - Cast 'Shield Spike'"),
(@npc, 0, 2, 0, 6, 0, 100, 0, 0, 0, 0, 0, 34, 3, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Loro - On Death - Set Instance Data (3, 1)");

-- Hukku

SET @npc	:= 5715;

UPDATE `creature_template` SET `DamageModifier` = 5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 11, 12790, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hukku - On Aggro - Cast 'Hukku's Guardians"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 7000, 9000, 9000, 12000, 11, 12471, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hukku - On IC - Cast 'Shadow Bolt'"),
(@npc, 0, 2, 0, 0, 0, 100, 0, 0, 12000, 22000, 25000, 11, 12279, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hukku - On IC - Cast 'Curse of Blood'"),
(@npc, 0, 3, 0, 0, 0, 100, 0, 15000, 35000, 15000, 35000, 11, 32963, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hukku - On IC - Cast 'Curse of Blood'"),
(@npc, 0, 4, 0, 6, 0, 100, 0, 0, 0, 0, 0, 34, 3, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hukku - On Death - Set Instance Data (3, 1)");

-- Hukku's Voidwalker

SET @npc	:= 8656;

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = @npc;

-- Hukku's Imp

SET @npc	:= 8658;

UPDATE `creature_template` SET `DamageModifier` = 2.4 WHERE `entry` = @npc;

-- Hukku's Succubus

SET @npc	:= 8657;

UPDATE `creature_template` SET `DamageModifier` = 2.4, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 67, 0, 100, 0, 5000, 9000, 0, 0, 11, 21987, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hukku's Succubus - On Behind Target - Cast 'Lash of Pain"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 7000, 9000, 9000, 12000, 11, 6359, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Hukku's Succubus - On IC - Cast 'Seduction'");

-- Zekkis

SET @npc	:= 5400;
SET @guid   := (SELECT max(guid) FROM `creature`) + 1;

DELETE FROM `creature` WHERE `id` = @npc;

INSERT INTO `creature` 
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `VerifiedBuild`)
VALUES
(@guid, @npc, 0, 1477, 1477, 1, 1, 0, 0, -10228.65136, -3996.28979, -109.881302, 4.44062, 14400, 0, 0, 1, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `DamageModifier` = 7.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 0, 20000, 22000, 11, 8282, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Zekkis - On IC - Cast 'Curse of Blood"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 5000, 9000, 15000, 17000, 11, 7102, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Zekkis - On IC - Cast 'Contagion Rot'");

-- Veyzhak the Cannibal

SET @npc	:= 5399;
SET @guid   := (SELECT max(guid) FROM `creature`) + 1;

DELETE FROM `creature` WHERE `id` = @npc;

INSERT INTO `creature` 
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `VerifiedBuild`)
VALUES
(@guid, @npc, 0, 1477, 1477, 1, 1, 0, 0, -10289.116211, -4030.650391, -76.35316, 2.885531, 14400, 0, 0, 1, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `DamageModifier` = 7.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 2, 0, 100, 0, 0, 20, 120000, 120000, 11, 8599, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Veyzhak the Cannibal - On 20% HP - Cast 'Enrage");

-- Nightmare Wyrmkin

SET @npc	:= 5280;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = @npc;

-- Nightmare Scalebane

SET @npc	:= 5277;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = @npc;

-- Nightmare Wanderer

SET @npc	:= 5283;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = @npc;

-- Nightmare Whelp

SET @npc	:= 8319;

UPDATE `creature_template` SET `DamageModifier` = 1, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 5000, 7000, 11, 15653, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nightmare Whelp - On IC - Cast 'Acid Spit`");

-- Nightmare Suppressor

SET @npc	:= 8497;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 0, 15000, 20000, 11, 11672, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nightmare Suppressor - On Aggro - Cast 'Corruption`");

-- Hakkari Frostwing

SET @npc	:= 5291;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = @npc;

-- Avatar of Hakkari

SET @npc	:= 8443;

UPDATE `creature_template` SET `DamageModifier` = 8.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 0, 15000, 19000, 11, 10893, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Avatar of Hakkar - On IC - Cast 'Shadow Word: Pain`"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 9000, 17000, 15000, 17000, 11, 12888, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Avatar of Hakkar - On IC - Cast 'Cause Insanity`"),
(@npc, 0, 2, 0, 0, 0, 100, 0, 5000, 12000, 12000, 17000, 11, 12889, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Avatar of Hakkar - On IC - Cast 'Curse of Tongues`"),
(@npc, 0, 3, 0, 0, 0, 100, 0, 12000, 12000, 12000, 20000, 11, 6607, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Avatar of Hakkar - On IC - Cast 'Lash`");

-- Atal'ai Deathwalker

SET @npc	:= 5271;

UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = @npc;

-- Mummified Atal'ai

SET @npc	:= 5263;

UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = @npc;

-- Atal'ai High Priest

SET @npc	:= 5263;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;

UPDATE `smart_scripts` SET `action_param1` = 11660 WHERE `entryorguid` = @npc AND `action_param1` = 9613;

-- Ogom the Wretched

SET @npc	:= 5711;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 0, 15000, 19000, 11, 15654, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Ogom the Wretched - On IC - Cast 'Shadow Word: Pain`"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 3000, 5000, 5000, 9000, 11, 11660, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Ogom the Wretched - On IC - Cast 'Shadow Bolt`");

-- Spawn of Hakkar:

SET @npc	:= 5708;
SET @guid	:= (SELECT `guid` FROM `creature` WHERE `id` = @npc LIMIT 1);

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;

DELETE FROM `creature` WHERE `id` = @npc;

INSERT INTO `creature` 
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `VerifiedBuild`)
VALUES
(@guid, @npc, 109, 1477, 1477, 1, 1, 0, 0, -530.971, 23.9701, -148.802, 5.95448, 1000000, 0, 0, 1, 0, 0, 0, 0, 0, 0);

-- Altar of Hakkar

SET @go	:= 148836;

UPDATE `gameobject_template` SET `ScriptName` = "go_altar_of_hakkar" WHERE `entry` = @go;

-- Atal'alarion

SET @npc	:= 8580;

DELETE FROM `creature` WHERE `id` = @npc;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;

-- Jammal'an The Prophet

SET @npc	:= 5710;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 1, 10, 0, 100, 0, 0, 85, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Jammal'an the Prophet - Within 0-85 Range Out of Combat LoS - Say Line 0"),
(@npc, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Jammal'an the Prophet - Within 0-85 Range Out of Combat LoS - Set Event Phase 1"),
(@npc, 0, 2, 0, 0, 1, 100, 0, 0, 0, 31400, 76200, 1, 1, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Jammal'an the Prophet - In Combat - Say Line 1"),
(@npc, 0, 3, 0, 0, 0, 100, 0, 8100, 35600, 20100, 52900, 11, 12468, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Jammal'an the Prophet - In Combat - Cast 'Flamestrike'"),
(@npc, 0, 4, 0, 0, 1, 100, 0, 6200, 16500, 26100, 36600, 11, 8376, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Jammal'an the Prophet - In Combat - Cast 'Earthgrab Totem'"),
(@npc, 0, 5, 6, 0, 1, 100, 0, 16300, 19900, 31400, 53500, 11, 12479, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Jammal'an the Prophet - In combat - Cast 'Hex of Jammal'an' (Phase 1)"),
(@npc, 0, 6, 0, 61, 1, 100, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Jammal'an the Prophet - Out of Combat - Say Line 2 (Phase 1)"),
(@npc, 0, 7, 8, 2, 1, 100, 1, 0, 30, 0, 0, 11, 12492, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Jammal'an the Prophet - Between 0-30% Health - Cast 'Healing Wave' (Phase 1) (No Repeat)"),
(@npc, 0, 8, 0, 61, 1, 100, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Jammal'an the Prophet - Between 0-30% Health - Say Line 3 (Phase 1) (No Repeat)"),
(@npc, 0, 9, 0, 5, 1, 100, 0, 0, 0, 0, 0, 4, 5863, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Jammal'an the Prophet - On Killed Unit - Play Sound 5863 (Phase 1) (No Repeat)"),
(@npc, 0, 10, 11, 6, 1, 100, 0, 0, 0, 0, 0, 12, 5721, 1, 300000, 0, 0, 0, 8, 0, 0, 0, -472.02, 105.823, -94.6299, 0.0301925, "Jammal'an the Prophet - On Just Died - Summon Creature 'Dreamscythe' (Phase 1)"),
(@npc, 0, 11, 0, 61, 1, 100, 0, 0, 0, 0, 0, 12, 5720, 1, 300000, 0, 0, 0, 8, 0, 0, 0, -467.099, 85.2944, -94.7318, 3.95326, "Jammal'an the Prophet - On Just Died - Summon Creature 'Weaver' (Phase 1)"),
(@npc, 0, 12, 0, 4, 0, 100, 0, 0, 0, 0, 0, 34, 3, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Jammal'an the Prophet - On Aggro - Set Instance Data (3, 2)");

-- -- Forcefield

SET @go		:= 149431;
SET @guid	:= (SELECT max(guid) FROM `gameobject`) + 1;

DELETE FROM `gameobject` WHERE `id` = @go;

INSERT INTO `gameobject` 
(`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`)
VALUES
(@guid, @go, 109, 1, 1, -518.154, -85.2353, -74.488, 3.14159, 0, 0, 0, 0, 43200, 100, 1 );

-- Dreamscythe:

SET @npc	:= 5721;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;

-- Weaver:

SET @npc	:= 5720;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;

-- Hazzas

SET @npc	:= 5722;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 2800, 6100, 8300, 17900, 11, 12884, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hazzas - In Combat - Cast 'Acid Breath'"),
(@npc, 0, 1, 0, 0, 0, 100, 2, 8700, 13900, 19300, 34700, 11, 12882, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hazzas - In Combat - Cast 'Wing Flap'"),
(@npc, 0, 2, 3, 4, 0, 100, 1, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Hazzas - On Aggro - Store Target List"),
(@npc, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 9, 5719, 0, 100, 0, 0, 0, 0, "Hazzas - On Link - Send Target List to Morphaz"),
(@npc, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, 5719, 0, 100, 0, 0, 0, 0, "Hazzas - On Link - Set Data (1, 1)"),
(@npc, 0, 5, 0, 38, 0, 100, 0, 1, 1, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, "Hazzas - On Data Set (1, 1) - Attack Stored Target");

-- Morphaz

SET @npc	:= 5719;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 2, 2800, 6100, 8300, 17900, 11, 12884, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Morphaz - In Combat - Cast 'Acid Breath'"),
(@npc, 0, 1, 0, 0, 0, 100, 2, 8700, 13900, 19300, 34700, 11, 12882, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Morphaz - In Combat - Cast 'Wing Flap'"),
(@npc, 0, 2, 3, 4, 0, 100, 0, 0, 0, 0, 0, 64, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Morphaz - In Combat - Store Target List"),
(@npc, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 0, 9, 5722, 0, 100, 0, 0, 0, 0, "Morphaz - On Link - Send Target List to Hazzaz"),
(@npc, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, 5722, 0, 100, 0, 0, 0, 0, "Morphaz - On Link - Set Data (1, 1)"),
(@npc, 0, 5, 0, 38, 0, 100, 0, 1, 1, 0, 0, 49, 0, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, "Morphaz - On Data Set (1, 1) - Attack Stored Target");

-- Shade of Eranikus

SET @npc	:= 5709;

UPDATE `creature_template` SET `DamageModifier` = 5, `unit_flags` = 131328, `flags_extra` = 0 WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 1, 4, 0, 100, 3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Shade of Eranikus - On Aggro - Say Line 0 (No Repeat) (Normal Dungeon)"),
(@npc, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 34, 4, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Shade of Eranikus - On Link - Set Instance Data (4, 1)"),
(@npc, 0, 2, 0, 0, 0, 100, 2, 7200, 13300, 16900, 32100, 11, 12891, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Shade of Eranikus - In Combat - Cast 'Acid Breath' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 3, 0, 9, 0, 100, 2, 0, 5, 7300, 19200, 11, 3417, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Shade of Eranikus - Within 0-5 Range - Cast 'Thrash' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 4, 0, 0, 0, 100, 2, 14300, 14300, 28800, 39200, 11, 12890, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Shade of Eranikus - In Combat - Cast 'Deep Slumber' (No Repeat) (Normal Dungeon)"),
(@npc, 0, 5, 0, 0, 0, 100, 2, 17000, 20000, 18000, 22000, 11, 11876, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Shade of Eranikus - In Combat - Cast 'War Stomp' (No Repeat) (Normal Dungeon)");


/* 										Hakkar Event                                              */

-- Eternal Flame
UPDATE `gameobject_template` SET `flags` = 0, `ScriptName` = "go_sk_eternal_flame" WHERE `entry` IN (148418, 148419, 148420, 148421);

-- Doors
UPDATE `gameobject_template` SET `flags` = 4 WHERE `entry` IN (149432, 149433);

SET @GUID = (SELECT max(guid) FROM `gameobject`);

DELETE FROM `gameobject` WHERE `id` IN (149432, 149433);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@GUID+1, 149432, 109, 1, 1, -517.8881, -276.1284, -91.2010, 3.1400, 0, 0, 0, 0, 43200, 100, 0),
(@GUID+2, 149432, 109, 1, 1, -415.9467, 275.90847, -91.2010, 6.2679, 0, 0, 0, 0, 43200, 100, 0);

-- Glyphs
UPDATE `gameobject_template` SET `flags` = 16 WHERE `entry` = 148998;

-- Shade of Hakkar
DELETE FROM `creature_text` WHERE `entry` = 8440;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(8440, 0, 0, "I DRAW CLOSER TO THIS WORLD!", 14, 0, 100, 0, 0, 4543, 0, 0, "Shade of Hakkar - SAY_SPAWN"),
(8440, 1, 0, "NOOOO!!", 14, 0, 100, 0, 0, 4544, 0, 0, "Shade of Hakkar - SAY_FAIL");

-- Avatar of Hakkar
UPDATE `creature_template` SET `ScriptName` = "npc_avatar_of_hakkar" WHERE `entry` = 8443;

DELETE FROM `creature_text` WHERE `entry` = 8443;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(8443, 0, 0, "I AM HERE!", 14, 0, 100, 0, 0, 4543, 0, 0, "Avatar of Hakkar - SAY_SPAWN"),
(8443, 1, 0, "DIE, MORTALS!", 14, 0, 100, 0, 0, 4543, 0, 0, "Avatar of Hakkar - SAY_SLAY"),
(8443, 2, 0, "NOOOO!!", 14, 0, 100, 0, 0, 4544, 0, 0, "Shade of Hakkar - SAY_DEATH");

-- Nightmare Suppressor
UPDATE `creature_template` SET `ScriptName` = "npc_nightmare_suppressor" WHERE `entry` = 8497;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` = 12623;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(13, 1, 12623, 0, 0, 31, 0, 3, 8440, 0, 0, 0, "", "Suppression Target Entry Condition");

DELETE FROM `creature_text` WHERE `entry` = 8497;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(8497, 0, 0, "No!  We cannot allow you to summon Hakkar!", 14, 0, 100, 0, 0, 4529, 0, 0, "Nightmare Suppressor - SAY_SPAWN"),
(8497, 0, 1, "You must not summon our god!", 14, 0, 100, 0, 0, 4530, 0, 0, "Nightmare Suppressor - SAY_SPAWN"),
(8497, 0, 2, "No!  You must not do this!", 14, 0, 100, 0, 0, 4531, 0, 0, "Nightmare Suppressor - SAY_SPAWN"),
(8497, 0, 3, "Stop!  Infidels!", 14, 0, 100, 0, 0, 4532, 0, 0, "Nightmare Suppressor - SAY_SPAWN");

-- Hakkari Bloodkeeper
UPDATE `creature_template` SET `ScriptName` = "npc_hakkari_bloodkeeper" WHERE `entry` = 8497;

-- Hakkari Minion
UPDATE `creature_template` SET `ScriptName` = "npc_hakkari_minion" WHERE `entry` = 8437;

-- Boss Immunities

UPDATE `creature_template` SET `mechanic_immune_mask` = 617299803 WHERE `entry` IN (5708, 8580, 5715, 5713, 5714, 5717, 5712, 5716, 5710, 5711, 5720, 5721, 5719, 5722, 5709, 8443);