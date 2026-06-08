-- [SQL] [9513] Quests - Amidst Death, Life scripted
SET @ENTRY_CONTROLLER_SE := 45486;
SET @ENTRY_CONTROLLER_NE := 45487;
SET @ENTRY_CONTROLLER_W := 45488;
SET @ENTRY_FLOWERS := 45485;
SET @SPELL_RAYNE_SEED := 84964;
SET @SPELL_DUMMY := 88529;
SET @SPELL_FLOWER_AURA := 84961;
DELETE FROM `gameobject` WHERE `id` = '301077';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
('49921', '301077', '0', '1', '1', '2406.45', '-3801.06', '185.472', '0.499034', '0', '0', '0.246936', '0.969032', '90', '255', '1'),
('49922', '301077', '0', '1', '1', '2562.52', '-3810.19', '185.058', '0.499034', '0', '0', '0.246936', '0.969032', '90', '255', '1'),
('49923', '301077', '0', '1', '1', '2509.77', '-3645.18', '186.609', '0.499034', '0', '0', '0.246936', '0.969032', '90', '255', '1');
UPDATE `creature_template` SET `unit_flags` = '33554432', `AIName` = 'SmartAI' WHERE `entry` BETWEEN @ENTRY_FLOWERS AND @ENTRY_CONTROLLER_W;
UPDATE `creature` SET `modelid` = '11686' WHERE `id` BETWEEN @ENTRY_FLOWERS AND @ENTRY_CONTROLLER_W;
DELETE FROM `smart_scripts` WHERE (`entryorguid` BETWEEN @ENTRY_FLOWERS AND @ENTRY_CONTROLLER_W) AND (`source_type` = '0');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_CONTROLLER_SE, '0', '0', '1', '8', '0', '100', '0', @SPELL_DUMMY, '0', '0', '0', '33', @ENTRY_CONTROLLER_SE, '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Necropolis Flower Controller SE - On Spellhit KC"),
(@ENTRY_CONTROLLER_SE, '0', '1', '0', '61', '0', '100', '0', '0', '0', '0', '0', '45', '1', '1', '0', '0', '0', '0', '9', @ENTRY_FLOWERS, '0', '30', '0', '0', '0', '0', "Nepenthe-Necropolis Flower Controller SE - On Spellhit set data to Necropolis Flowers"),
(@ENTRY_CONTROLLER_NE, '0', '0', '1', '8', '0', '100', '0', @SPELL_DUMMY, '0', '0', '0', '33', @ENTRY_CONTROLLER_NE, '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Necropolis Flower Controller NE - On Spellhit KC"),
(@ENTRY_CONTROLLER_NE, '0', '1', '0', '61', '0', '100', '0', '0', '0', '0', '0', '45', '1', '1', '0', '0', '0', '0', '9', @ENTRY_FLOWERS, '0', '30', '0', '0', '0', '0', "Nepenthe-Necropolis Flower Controller NE - On Spellhit set data to Necropolis Flowers"),
(@ENTRY_CONTROLLER_W, '0', '0', '1', '8', '0', '100', '0', @SPELL_DUMMY, '0', '0', '0', '33', @ENTRY_CONTROLLER_W, '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Necropolis Flower Controller W - On Spellhit KC"),
(@ENTRY_CONTROLLER_W, '0', '1', '0', '61', '0', '100', '0', '0', '0', '0', '0', '45', '1', '1', '0', '0', '0', '0', '9', @ENTRY_FLOWERS, '0', '30', '0', '0', '0', '0', "Nepenthe-Necropolis Flower Controller W - On Spellhit set data to Necropolis Flowers"),
(@ENTRY_FLOWERS, '0', '0', '0', '38', '0', '100', '0', '1', '1', '0', '0', '11', @SPELL_FLOWER_AURA, '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Necropolis Flowers - On data Cast Flower Aura");
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = @SPELL_RAYNE_SEED;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(@SPELL_RAYNE_SEED, @SPELL_DUMMY, '0', "Rayne's Seed - Generic Dummy");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '13' AND `SourceEntry` IN (@SPELL_RAYNE_SEED, @SPELL_DUMMY);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
('13', '1', @SPELL_DUMMY, '0', '0', '31', '0', '3', @ENTRY_CONTROLLER_SE, '0', '0', '0', '', "Rayne's Seed target Flower Controller SE"),
('13', '1', @SPELL_DUMMY, '0', '1', '31', '0', '3', @ENTRY_CONTROLLER_NE, '0', '0', '0', '', "Rayne's Seed target Flower Controller NE"),
('13', '1', @SPELL_DUMMY, '0', '2', '31', '0', '3', @ENTRY_CONTROLLER_W, '0', '0', '0', '', "Rayne's Seed target Flower Controller W");