-- [SQL] [12083] [Raufen's report] Quests - WANTED: The Dark Iron Spy fixed
SET @NPC_GORICK_GUZZLEDRAUGHT := 33456;
DELETE FROM `gameobject_queststarter` WHERE `quest` = 13648;
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(256, 13648);
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @NPC_GORICK_GUZZLEDRAUGHT;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_GORICK_GUZZLEDRAUGHT;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_GORICK_GUZZLEDRAUGHT AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_GORICK_GUZZLEDRAUGHT, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Felwood Honey Bunny - On Aggro - Say Line 0");
DELETE FROM `creature_text` WHERE `entry` = @NPC_GORICK_GUZZLEDRAUGHT;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_GORICK_GUZZLEDRAUGHT, 0, 0, "Managed to find me, eh? No matter, you won't live to tell anyone of it!", 12, 0, 100, 0, 0, 0, "Gorick Guzzledraught");