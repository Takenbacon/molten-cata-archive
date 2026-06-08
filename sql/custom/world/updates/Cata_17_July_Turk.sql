/* "Pokey" Thornmantle (npcID: 43720) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/3025
UPDATE `creature_template` SET `unit_flags` = 32832, `AIName` = 'SmartAI' WHERE `entry` = 43720;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 43720 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(43720, 0, 0, 0, 1, 0, 100, 1, 1, 1, 0, 0, 28, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "\"Pokey\" Thornmantle - Remove Bristleback OOC"),
(43720, 0, 1, 0, 0, 0, 100, 0, 4000, 5000, 13000, 17000, 11, 81691, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "\"Pokey\" Thornmantle - Cast Quillhorn"),
(43720, 0, 2, 0, 0, 0, 100, 1, 1, 1, 0, 0, 11, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "\"Pokey\" Thornmantle - Cast Bristleback");

/* Young Battleboar (npcID: 2966) will now use its ability */
-- https://www.warmane.com/bugtracker/report/2991
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 2966;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 2966 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(2966, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 17000, 11, 79581, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Young Battleboar - Cast Angry Snort");

/* Bristleback Invader (npcID: 36943) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2992
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 36943;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 36943 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(36943, 0, 0, 0, 1, 0, 100, 1, 1, 1, 0, 0, 28, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Invader - Remove Bristleback OOC"),
(36943, 0, 1, 0, 0, 0, 100, 0, 5000, 6000, 26000, 35000, 11, 11977, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bristleback Invader - Cast Rend"),
(36943, 0, 2, 0, 0, 0, 100, 1, 1, 1, 0, 0, 11, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Invader - Cast Bristleback");

/* Bristleback Invaders (npcID: 2952) will now use its ability */
-- https://www.warmane.com/bugtracker/report/2993
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 2952;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 2952 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(2952, 0, 0, 0, 1, 0, 100, 1, 1, 1, 0, 0, 28, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Invaders - Remove Bristleback OOC"),
(2952, 0, 1, 0, 0, 0, 100, 1, 1, 1, 0, 0, 11, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Invaders - Cast Bristleback");

/* Bristleback Gun Thief (npcID: 36708) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2994
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 36708;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 36708 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(36708, 0, 0, 0, 1, 0, 100, 1, 1, 1, 0, 0, 28, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Gun Thief - Remove Bristleback OOC"),
(36708, 0, 1, 0, 0, 0, 100, 1, 1, 1, 0, 0, 11, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Gun Thief - Cast Bristleback"),
(36708, 0, 2, 0, 9, 0, 100, 0, 0, 5, 3000, 3000, 46, 20, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Gun Thief - Run away if too near"),
(36708, 0, 3, 0, 9, 0, 100, 0, 30, 100, 1000, 1000, 46, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Gun Thief - Follow the enemy if too far away"),
(36708, 0, 4, 0, 9, 0, 100, 0, 5, 30, 2000, 2000, 11, 70095, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bristleback Gun Thief - Cast Shoot Gun"),
(36708, 0, 5, 0, 9, 0, 100, 0, 5, 30, 15000, 20000, 11, 81654, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bristleback Gun Thief - Cast Clumsy Shot");

/* Bristleback Thorncaller (npcID: 36697) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2995
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 36697;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 36697 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(36697, 0, 0, 0, 1, 0, 100, 1, 1, 1, 0, 0, 28, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Thorncaller - Remove Bristleback OOC"),
(36697, 0, 1, 0, 0, 0, 100, 0, 1, 1, 12000, 22000, 11, 31287, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bristleback Thorncaller - Cast Entangling Roots"),
(36697, 0, 2, 0, 0, 0, 100, 1, 1, 1, 0, 0, 11, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Bristleback Thorncaller - Cast Bristleback");

/* Armored Battleboar (npcID: 36696) will now use its ability */
-- https://www.warmane.com/bugtracker/report/2996
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 36696;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 36696 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(36696, 0, 0, 0, 0, 0, 100, 0, 1, 1, 14000, 24000, 11, 3385, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Armored Battleboar - Cast Boar Charge");

/* Thornguard (npcID: 43599) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2997
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 43599;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 43599 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(43599, 0, 0, 0, 1, 0, 100, 1, 1, 1, 0, 0, 28, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Thornguard - Remove Bristleback OOC"),
(43599, 0, 1, 0, 0, 0, 100, 0, 6000, 7000, 9000, 14000, 11, 15496, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Thornguard - Cast Cleave"),
(43599, 0, 2, 0, 0, 0, 100, 1, 1, 1, 0, 0, 11, 81653, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Thornguard - Cast Bristleback");

/* Chief Squealer Thornmantle (npcID: 36712) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2998
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 36712;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 36712 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(36712, 0, 0, 0, 0, 0, 100, 0, 4000, 5000, 11000, 15000, 11, 81691, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Chief Squealer Thornmantle - Cast Quillhorn"),
(36712, 0, 1, 0, 0, 0, 100, 0, 12000, 13000, 16000, 21000, 11, 81695, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Chief Squealer Thornmantle - Cast Torch Toss");

/* Adult Plainstrider (npcID: 2956) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2999
UPDATE `creature_template` SET `unit_flags` = 67141632, `AIName` = 'SmartAI' WHERE `entry` = 2956;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 2956 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(2956, 0, 0, 0, 9, 0, 100, 0, 4, 40, 7000, 9000, 11, 66060, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Adult Plainstrider - Cast Sprint"),
(2956, 0, 1, 0, 0, 0, 100, 0, 5000, 6000, 15000, 22000, 11, 81678, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Adult Plainstrider - Cast Eye Peck");
