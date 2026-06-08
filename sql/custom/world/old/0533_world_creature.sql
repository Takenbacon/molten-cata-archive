-- [SQL] [Implex' report] [10055] Npcs - Lost Barrens Kodo will no longer look dead and will have an AI
SET @ENTRY_LOST_BARRENS_KODO := 3234;
UPDATE `creature_template` SET `unit_flags` = 67108864, `AIName` = "SmartAI" WHERE `entry` = @ENTRY_LOST_BARRENS_KODO;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @ENTRY_LOST_BARRENS_KODO AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_LOST_BARRENS_KODO, 0, 0, 0, 0, 0, 100, 0, 4000, 9000, 14000, 20000, 11, 6266, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lost Barrens Kodo - On Aggro - Cast Kodo Stomp");
UPDATE `creature` SET `MovementType` = 1, `spawndist` = 8 WHERE `id` = @ENTRY_LOST_BARRENS_KODO;
DELETE FROM `creature_template_aura` WHERE `entry` = @ENTRY_LOST_BARRENS_KODO;