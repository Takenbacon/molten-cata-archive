-- [SQL] Quests - A Sister's Pledge scripted
-- [SQL] Quests - Sasha's Hunt fixed
-- [SQL] Quests - Hour Of The Worg fixed
SET @NPC_SASHA := 26935;
SET @NPC_ANYA := 27646;
SET @GO_CAGE := 189977;
SET @QUEST_A_SISTERS_PLEDGE := 12411;
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `id` = @NPC_ANYA;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_ANYA, @NPC_SASHA);
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` IN (@NPC_ANYA, @NPC_SASHA);
UPDATE `gameobject_template` SET `AIName` = "SmartGameObjectAI" WHERE `entry` = @GO_CAGE;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_ANYA AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_SASHA AND `id` IN (8, 9, 10, 11, 12, 13) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @GO_CAGE AND `source_type` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_ANYA*100, @GO_CAGE*100, @NPC_SASHA*100+1) AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_ANYA, 0, 0, 1, 20, 0, 100, 0, @QUEST_A_SISTERS_PLEDGE, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anya - On quest A Sister's Pledge rewarded - Say line 0"),
(@NPC_ANYA, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 13, @GO_CAGE, 0, 5, 0, 0, 0, 0, "Nepenthe-Anya - On quest A Sister's Pledge rewarded - Activate GO"),
(@NPC_ANYA, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SASHA, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 4001.751, -4555.144, 196.4673, 1.719485, "Nepenthe-Anya - On quest A Sister's Pledge rewarded - Summon Sasha"),
(@NPC_ANYA, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_ANYA*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anya - On quest A Sister's Pledge rewarded - Run script"),
(@GO_CAGE, 1, 0, 0, 70, 0, 100, 0, 0, 0, 0, 0, 80, @GO_CAGE*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Cage - On GO activated - Run script"),
(@GO_CAGE*100, 9, 0, 0, 0, 0, 100, 0, 10000, 10000, 0, 0, 32, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Cage - On script - Reset GO"),
(@NPC_SASHA, 0, 8, 9, 38, 0, 100, 0, 1, 2, 0, 0, 53, 1, @NPC_SASHA, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sasha - On data 1 2 - Start WP movement"),
(@NPC_SASHA, 0, 9, 0, 61, 0, 100, 0, 0, 0, 0, 0, 81, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sasha - On data 1 2 - Remove Questgiver flag"),
(@NPC_SASHA, 0, 10, 11, 40, 0, 100, 0, 4, 0, 0, 0, 90, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sasha - On WP 4 reached - Set unit_field_bytes1 (kneel)"),
(@NPC_SASHA, 0, 11, 12, 61, 0, 100, 0, 0, 0, 0, 0, 40, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sasha - On data 1 2 - Set sheath unarmed"),
(@NPC_SASHA, 0, 12, 13, 61, 0, 100, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sasha - On data 1 2 - Set emote none"),
(@NPC_SASHA, 0, 13, 0, 61, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_SASHA*100+1, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sasha - On WP 4 reached - Run script"),
(@NPC_SASHA*100+1, 9, 0, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 1, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sasha - On script - Say line 6"),
(@NPC_ANYA*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 1, 2, 0, 0, 0, 0, 9, @NPC_SASHA, 0, 50, 0, 0, 0, 0, "Nepenthe-Anya - On script - Set data 1 2"),
(@NPC_ANYA*100, 9, 1, 0, 0, 0, 100, 0, 1700, 1700, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 3996.337, -4516.717, 196.3168, 0, "Nepenthe-Anya - On script - Move to position"),
(@NPC_ANYA*100, 9, 2, 0, 0, 0, 100, 0, 13300, 13300, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anya - On script - Say line 1"),
(@NPC_SASHA*100+1, 9, 1, 0, 0, 0, 100, 0, 16800, 16800, 0, 0, 1, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sasha - On script - Say line 7"),
(@NPC_ANYA*100, 9, 3, 0, 0, 0, 100, 0, 16800, 16800, 0, 0, 1, 2, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anya - On script - Say line 2"),
(@NPC_SASHA*100+1, 9, 2, 0, 0, 0, 100, 0, 16900, 16900, 0, 0, 1, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sasha - On script - Say line 8"),
(@NPC_SASHA*100+1, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 81, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sasha - On data 1 2 - Add back Questgiver flag"),
(@NPC_SASHA*100+1, 9, 4, 0, 0, 0, 100, 0, 90000, 90000, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sasha - On script - Despawn"),
(@NPC_ANYA*100, 9, 4, 0, 0, 0, 100, 0, 90000, 90000, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anya - On script - Despawn");
DELETE FROM `creature_text` WHERE `entry` = @NPC_SASHA AND `groupid` IN (6, 7, 8);
DELETE FROM `creature_text` WHERE `entry` = @NPC_ANYA;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_ANYA, 0, 0, "You won't eat me, will you?", 12, 0, 100, 0, 0, 0, "Anya"),
(@NPC_SASHA, 6, 0, "Anya!! You're all right!", 12, 0, 100, 0, 0, 0, "Sasha"),
(@NPC_ANYA, 1, 0, "Sister! The mean men were going to take me to Badmoon Isle. They wanted to turn me into one of them.", 12, 0, 100, 0, 0, 0, "Anya"),
(@NPC_SASHA, 7, 0, "Badmoon? You mean Bloodmoon?", 12, 0, 100, 0, 0, 0, "Sasha"),
(@NPC_ANYA, 2, 0, "That's what I said! Badmoon! Sasha... don't ever leave me again! First they took papa, then they took you... I don't want to be alone with them!", 12, 0, 100, 0, 0, 0, "Anya"),
(@NPC_SASHA, 8, 0, "Don't worry, sister... no one can hurt you now.", 12, 0, 100, 0, 0, 0, "Sasha");
DELETE FROM `waypoints` WHERE `entry` = @NPC_SASHA;
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(@NPC_SASHA, 1, 4002.467, -4556.807, 196.4988, "Sasha"),
(@NPC_SASHA, 2, 4001.879, -4555.998, 196.4988, "Sasha"),
(@NPC_SASHA, 3, 3997.248, -4525.081, 195.3569, "Sasha"),
(@NPC_SASHA, 4, 3996.828, -4519.888, 195.6831, "Sasha");