-- Enable instance
DELETE FROM `disables` WHERE (`sourceType`='2') AND (`entry`='546');

-- Bosses texts and emotes
DELETE FROM `creature_text` WHERE `entry` = '18105';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES ('18105', '0', '0', '%s becomes enraged!', '16', '0', '100', '0', '0', '0', 'Ghaz\'an');

DELETE FROM `creature_text` WHERE `entry` = '17826';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17826', '0', '0', 'Beast! Obey me! Kill them at once!', '14', '0', '100', '0', '0', '10383', 'Swamplord Musel\'ek bear'),
('17826', '1', '0', 'We fight to the death!', '14', '0', '100', '0', '0', '10384', 'Swamplord Musel\'ek Aggro'),
('17826', '1', '1', 'I will end this quickly...', '14', '0', '100', '0', '0', '10385', 'Swamplord Musel\'ek Aggro'),
('17826', '1', '2', 'Acalah pek ecta!', '14', '0', '100', '0', '0', '10386', 'Swamplord Musel\'ek Aggro'),
('17826', '2', '0', 'Krypta!', '14', '0', '100', '0', '0', '10387', 'Swamplord Musel\'ek Slay'),
('17826', '2', '1', 'It is finished.', '14', '0', '100', '0', '0', '10388', 'Swamplord Musel\'ek Slay'),
('17826', '3', '0', 'Well... done...', '14', '0', '100', '0', '0', '10389', 'Swamplord Musel\'ek Death');

DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN('17826', '17827');
UPDATE `creature_template` SET `faction`='74', `AIName` = 'SmartAI' WHERE `entry` IN('17826', '17827');

UPDATE `creature_template` SET `faction`='74', `unit_flags`='0' WHERE `entry` IN('20165', '17827');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('17826', '17827');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(17826, 0, 1, 0, 0, 0, 100, 6, 35000, 38000, 30000, 40000, 11, 18813, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - Combat - Cast Knock Away'),
(17826, 0, 2, 0, 0, 0, 100, 6, 500, 1000, 2300, 3900, 11, 22907, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - Combat - Cast Knock Away'),
(17826, 0, 3, 0, 0, 0, 100, 6, 4000, 8000, 12000, 16000, 11, 31615, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - Combat - Cast Hunter\'s Mark'),
(17826, 0, 4, 0, 0, 0, 100, 6, 4000, 8000, 12000, 16000, 11, 31946, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - Combat - Cast Throw Freezing Trap'),
(17826, 0, 5, 6, 0, 0, 100, 6, 12500, 21500, 20000, 30000, 11, 31623, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - Combat - Cast Aimed Shot'),
(17826, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 40, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - Combat - Set ranged weapon'),
(17826, 0, 7, 8, 0, 0, 100, 6, 12500, 21500, 20000, 30000, 11, 34974, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - Combat - Cast Multi-Shot'),
(17826, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 40, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - Combat - Set ranged weapon'),
(17826, 0, 9, 0, 4, 0, 100, 6, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - On Aggro - Say 1'),
(17826, 0, 10, 0, 5, 0, 100, 6, 5, 5000, 5000, 1, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - On Kill - Say 2'),
(17826, 0, 11, 12, 6, 0, 100, 6, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - On Death - Say 3'),
(17826, 0, 12, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 0, 1, 0, 0, 0, 0, 19, 17827, 100, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - On Death - Set Data on Claw'),
(17826, 0, 13, 14, 38, 0, 100, 6, 0, 1, 0, 0, 70, 0, 0, 0, 0, 0, 0, 19, 17827, 100, 1, 0, 0, 0, 0, 'Swamplord Musel\'ek - On dataset - Respawn dead claw'),
(17826, 0, 14, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - Combat - Say 0'),
(17827, 0, 0, 0, 0, 0, 100, 6, 7400, 7400, 20000, 20000, 11, 39435, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 'Claw - Combat - Cast Feral Charge'),
(17827, 0, 1, 0, 0, 0, 100, 6, 2400, 2400, 10600, 21200, 11, 31429, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Claw - Combat - Cast Echoing Roar'),
(17827, 0, 2, 0, 0, 0, 100, 6, 5000, 5000, 30500, 30500, 11, 34971, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Claw - Combat - Cast Frenzy'),
(17827, 0, 3, 0, 0, 0, 100, 6, 5300, 5300, 11100, 21500, 11, 34298, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Claw - Combat - Cast Maul'),
(17827, 0, 4, 0, 2, 1, 100, 7, 0, 20, 0, 0, 80, 1782700, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Claw - HP@20% - Run Script'),
(17827, 0, 5, 0, 64, 0, 100, 6, 0, 0, 0, 0, 33, 17894, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Claw - On Gossip Hello - Give Kill Credit'),
(17827, 0, 6, 0, 6, 0, 100, 6, 0, 0, 0, 0, 45, 0, 1, 0, 0, 0, 0, 19, 17826, 100, 0, 0, 0, 0, 0, 'Claw - On Death - Set Data on Swamplord Musel\'ek'),
(17827, 0, 7, 0, 38, 0, 100, 6, 0, 1, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Swamplord Musel\'ek - On dataset - Set Phase 1');
