-- [SQL] [11050] Quests - A Bird of Legend corrected
UPDATE `creature_classlevelstats` SET `basehp3` = 4906 WHERE `level` = 53 AND `class` = 2;
UPDATE `creature_template` SET `exp` = 3,  `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = 50044;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 50044 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(50044, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 24000, 25000, 11, 31298, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Hell-Hoot - IC - Cast Rain of Fire"),
(50044, 0, 1, 0, 0, 0, 100, 0, 6000, 9000, 17000, 28000, 11, 79846, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Hell-Hoot - IC - Cast Flamestrike"),
(50044, 0, 2, 0, 0, 0, 100, 0, 11000, 12000, 33000, 34000, 11, 81119, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Hell-Hoot - IC - Cast Howling Screech"),
(50044, 0, 3, 0, 9, 0, 100, 0, 0, 5, 12000, 16000, 11, 49865, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Hell-Hoot - On Range - Cast Eye Peck");