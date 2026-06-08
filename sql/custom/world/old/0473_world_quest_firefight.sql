-- [SQL] [Blue's report] Quests - Firefight scripted
UPDATE `creature_template` SET `exp` = '3', `faction_A` = '2146', `faction_H` = '2146', `speed_walk` = '1.55556', `unit_class` = '2', `unit_flags` = '32768', `AIName` = 'SmartAI' WHERE `entry` = '41396';
DELETE FROM `smart_scripts` WHERE `entryorguid` = '41396' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
('41396', '0', '0', '1', '4', '0', '100', '1', '0', '0', '0', '0', '22', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - On Aggro - Set Phase 1"),
('41396', '0', '1', '2', '61', '0', '100', '0', '0', '0', '0', '0', '21', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - On Aggro - Stop Moving"),
('41396', '0', '2', '0', '61', '0', '100', '0', '0', '0', '0', '0', '11', '75025', '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - On Aggro - Cast Rush of Flame"),
('41396', '0', '3', '0', '9', '1', '100', '0', '0', '40', '3400', '4700', '11', '77508', '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - Phase 1 - Cast Fireball"),
('41396', '0', '4', '0', '9', '1', '100', '0', '40', '100', '0', '0', '21', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - Phase 1 - Start Moving when not in Fireball Range"),
('41396', '0', '5', '0', '9', '1', '100', '0', '10', '15', '0', '0', '21', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - Phase 1 - Stop Moving at 15 Yards"),
('41396', '0', '6', '0', '9', '1', '100', '0', '0', '40', '0', '0', '21', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - Phase 1 - Stop Moving when in Fireball Range"),
('41396', '0', '7', '0', '3', '1', '100', '0', '0', '15', '0', '0', '22', '2', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - Phase 1 - Set Phase 2 at 15% Mana"),
('41396', '0', '8', '0', '3', '2', '100', '0', '0', '15', '0', '0', '21', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - Phase 2 - Start Moving at 15% Mana"),
('41396', '0', '9', '0', '3', '2', '100', '0', '30', '100', '1000', '1000', '22', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - Phase 2 - Set Phase 1 When Mana is above 30%"),
('41396', '0', '10', '0', '0', '1', '100', '0', '5000', '5000', '16000', '18000', '11', '13729', '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - Phase 1 - Cast Flame Shock"),
('41396', '0', '11', '0', '0', '1', '100', '0', '7000', '8000', '14000', '15000', '11', '75025', '3', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - Phase 1 - Cast Rush of Flame"),
('41396', '0', '12', '0', '0', '1', '100', '0', '2000', '2000', '4000', '4000', '11', '75024', '1', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Fiery Tormentor - Phase 1 - Cast Rush of Flame trail");
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = '75025';
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
('75025', '75024', '0', "Rush of Flame");