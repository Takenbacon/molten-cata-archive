-- [SQL] [Implex' report] [11823] Quests - The Princess Unleashed fixed
UPDATE `creature_template` SET `minlevel` = 30, `maxlevel` = 30, `AIName` = "SmartAI" WHERE `entry` = 2755;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = 2755;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 2755 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(2755, 0, 0, 0, 0, 0, 75, 0, 1000, 1000, 5000, 5000, 11, 4938, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Myzrael - IC - Cast Myzrael Earthquake");