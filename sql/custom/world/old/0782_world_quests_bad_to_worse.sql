-- [SQL] [11881] Quests - Bad to Worse corrected
-- [SQL] [11881] Quests - Make 'em Squeal corrected
UPDATE `creature_template` SET `mingold` = 118, `maxgold` = 119, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = 3261;
UPDATE `creature_template` SET `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = 37511;
UPDATE `creature_template` SET `speed_run` = 1.14286, `mindmg` = 38, `maxdmg` = 57, `attackpower` = 14, `dmg_multiplier` = 1.1, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = 38884;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (3261, 37511, 38884);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (3261, 37511, 38884) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(3261, 0, 0, 0, 0, 0, 80, 0, 6000, 6000, 12000, 16000, 11, 12747, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bristleback Thornweaver - IC - Cast Entangling Roots"),
(3261, 0, 1, 0, 0, 0, 100, 0, 4000, 5000, 10000, 13000, 11, 9739, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bristleback Thornweaver - IC - Cast Wrath"),
(37511, 0, 0, 0, 0, 0, 100, 0, 4000, 5000, 10000, 13000, 11, 9739, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bristleback Bladewarden - IC - Cast Quilboar Rush"),
(38884, 0, 0, 0, 0, 0, 80, 0, 6000, 6000, 12000, 16000, 11, 12747, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Deviate Thornweaver - IC - Cast Entangling Roots"),
(38884, 0, 1, 0, 0, 0, 100, 0, 4000, 5000, 10000, 13000, 11, 9739, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Deviate Thornweaver - IC - Cast Wrath");
DELETE FROM `creature_template_aura` WHERE `entry` IN (3261, 37511);