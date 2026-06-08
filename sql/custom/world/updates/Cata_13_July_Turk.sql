/* Burning Blade Apprentice (npcID: 3198) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2846
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3198;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3198 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(3198, 0, 0, 0, 0, 0, 100, 0, 9000, 11000, 70000, 80000, 11, 80174, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Burning Blade Apprentice - Cast Felblood"),
(3198, 0, 1, 0, 0, 0, 100, 0, 1000, 2000, 12000, 14000, 11, 77721, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Burning Blade Apprentice - Cast Shadow Weave");

/* Burning Blade Fanatic (npcID: 3197) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2847
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3197;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3197 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(3197, 0, 0, 0, 0, 0, 100, 0, 9000, 11000, 70000, 80000, 11, 80174, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Burning Blade Fanatic - Cast Felblood"),
(3197, 0, 1, 0, 0, 0, 100, 0, 1, 1, 20000, 24000, 11, 5262, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Burning Blade Fanatic - Cast Fanatic Blade");

/* Death Flayer (npcID: 5823) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2848
UPDATE `creature_template` SET `unit_flags` = 67141632, `AIName` = 'SmartAI' WHERE `entry` = 5823;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 5823 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(5823, 0, 0, 0, 0, 0, 100, 0, 9000, 11000, 20000, 30000, 11, 79607, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Death Flayer - Cast Venom Splash"),
(5823, 0, 1, 0, 0, 0, 100, 0, 1, 1, 12000, 28000, 11, 79840, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Death Flayer - Cast Harden");

/* Captain Flat Tusk (npcID: 5824) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2849
UPDATE `creature_template` SET `unit_flags` = 32832, `AIName` = 'SmartAI' WHERE `entry` = 5824;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 5824 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(5824, 0, 0, 0, 0, 0, 100, 0, 1, 1, 120000, 120000, 11, 79733, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Captain Flat Tusk - Cast Commanding Shout"),
(5824, 0, 1, 0, 0, 0, 100, 0, 2, 2, 300000, 300000, 11, 5280, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Captain Flat Tusk - Cast Razor Mane"),
(5824, 0, 2, 0, 0, 0, 100, 0, 2000, 4000, 13000, 14000, 11, 77558, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Captain Flat Tusk - Cast Bloody Strike"),
(5824, 0, 3, 0, 2, 0, 100, 0, 0, 60, 120000, 120000, 11, 8599, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Captain Flat Tusk - Cast Enrage");

/* Bloodtalon Taillasher (npcID: 3122) will now use its ability */
-- https://www.warmane.com/bugtracker/report/2850
UPDATE `creature_template` SET `unit_flags` = 67141632, `AIName` = 'SmartAI' WHERE `entry` = 3122;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3122 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(3122, 0, 0, 0, 9, 0, 100, 0, 5, 25, 3000, 6000, 11, 6268, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodtalon Taillasher - Cast Rushing Charge");

/* Armored Scorpid (npcID: 3126) will now use its ability */
-- https://www.warmane.com/bugtracker/report/2851
UPDATE `creature_template` SET `unit_flags` = 67141632, `AIName` = 'SmartAI' WHERE `entry` = 3126;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3126 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(3126, 0, 0, 0, 0, 0, 100, 0, 1, 1, 14000, 24000, 11, 79840, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Armored Scorpid - Cast Harden");

/* Dire Mottled Boar (npcID: 3099) will now use its ability */
-- https://www.warmane.com/bugtracker/report/2852
UPDATE `creature_template` SET `unit_flags` = 67141632, `AIName` = 'SmartAI' WHERE `entry` = 3099;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3099 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(3099, 0, 0, 0, 9, 0, 100, 0, 5, 25, 3000, 6000, 11, 6268, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dire Mottled Boar - Cast Rushing Charge");

/* Wildmane Cat (npcID: 38046) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2853
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 38046;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 38046 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(38046, 0, 0, 0, 0, 0, 100, 0, 6000, 8000, 9000, 11000, 11, 31279, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Wildmane Cat - Cast Swipe"),
(38046, 0, 1, 0, 9, 0, 100, 0, 5, 45, 7000, 9000, 11, 75002, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Wildmane Cat - Cast Leaping Rush"),
(38046, 0, 2, 0, 9, 0, 100, 0, 8, 40, 12000, 14000, 11, 71232, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Wildmane Cat - Cast Wild Pounce");

/* Bloodtalon Raptor (npcID: 37956) will now use its ability */
-- https://www.warmane.com/bugtracker/report/2854
DELETE FROM `smart_scripts` WHERE `entryorguid` = 37956 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(37956, 0, 0, 0, 9, 0, 100, 0, 5, 25, 3000, 6000, 11, 6268, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Bloodtalon Raptor - Cast Rushing Charge");

/* Corrupted Bloodtalon (npcID: 37961) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2855
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 37961;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 37961 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(37961, 0, 0, 0, 9, 0, 100, 0, 5, 25, 3000, 6000, 11, 6268, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Corrupted Bloodtalon - Cast Rushing Charge"),
(37961, 0, 1, 0, 0, 0, 100, 0, 1, 1, 3600000, 3600000, 11, 79773, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Corrupted Bloodtalon - Cast Corrupted");

/* Morakki (npcID: 38442) will now spawn correctly */
-- https://www.warmane.com/bugtracker/report/2856
DELETE FROM `creature` WHERE `id` = 38442;
INSERT INTO `creature` (`id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES 
(38442, 1, 1, 1, 0, 1, -802.984, -5555.74, 4.601, 5.777, 300, 0, 0, 1, 0, 0, 0, 0, 0);

/* Spitescale Siren (npcID: 38301) will now use its abilities */
-- https://www.warmane.com/bugtracker/report/2857
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 38301;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 38301 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(38301, 0, 0, 0, 9, 0, 100, 0, 0, 5, 3000, 3000, 46, 20, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spitescale Siren - Run away if too near"),
(38301, 0, 1, 0, 9, 0, 100, 0, 30, 100, 1000, 1000, 46, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Spitescale Siren - Follow the enemy if too far away"),
(38301, 0, 2, 0, 9, 0, 100, 0, 5, 45, 15000, 17000, 11, 32011, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Spitescale Siren - Cast Water Bolt"),
(38301, 0, 3, 0, 9, 0, 100, 0, 5, 30, 1600, 1800, 11, 6660, 4, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Spitescale Siren - Cast Shoot"),
(38301, 0, 4, 0, 9, 0, 100, 0, 5, 30, 18000, 25000, 11, 15117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Spitescale Siren - Cast Chain Lightning");

/* Spitescale Wavethrasher (npcID: 38300) will now use its ability */
-- https://www.warmane.com/bugtracker/report/2858
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = 'SmartAI' WHERE `entry` = 38300;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 38300 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(38300, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 15000, 11, 79810, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Spitescale Wavethrasher - Cast Frost Cleave");

/* Manifestation of the Sea Witch (npcID: 38302) will now use its ability */
-- https://www.warmane.com/bugtracker/report/2859
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 38302;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 38302 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(38302, 0, 0, 0, 0, 0, 100, 0, 4000, 5000, 15000, 16000, 11, 73432, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Manifestation of the Sea Witch - Cast Soul Scar");

/* Cactus Apple (objectID: 171938) will now drop correctly Cactus Apple (itemID: 11583) */
-- https://www.warmane.com/bugtracker/report/2862
DELETE FROM `gameobject_loot_template` WHERE `entry` = 171938;
INSERT INTO `gameobject_loot_template` VALUES 
(171938, 11583, -100, 1, 0, 1, 1);
