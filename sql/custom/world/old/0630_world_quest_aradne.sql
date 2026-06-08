-- [SQL] [Implex' report] [11943] Quests - Aradne fixed
SET @NPC_ARADNE := 45235;
UPDATE `creature_template` SET `minlevel` = 40, `maxlevel` = 40, `faction_A` = 1801, `faction_H` = 1801, `mindmg` = 49, `maxdmg` = 72, `attackpower` = 18, `dmg_multiplier` = 8.6, `baseattacktime` = 2000, `unit_class` = 2, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_ARADNE;
DELETE FROM `creature` WHERE `id` = @NPC_ARADNE;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(373703, @NPC_ARADNE, 0, 1, 1, 0, 0, 1296.94, -1320.61, 99.262, 0.18766, 120, 0, 0, 8582, 1283, 0, 0, 0, 0);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_ARADNE;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_ARADNE AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_ARADNE, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Aradne - On Aggro - Yell Line 0"),
(@NPC_ARADNE, 0, 1, 0, 0, 0, 100, 1, 10000, 10000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Aradne - On Aggro - Say Line 1");
DELETE FROM `creature_text` WHERE `entry` = @NPC_ARADNE;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_ARADNE, 0, 0, "Kneel, Alliance! Kneel before the might of the Forsaken!", 14, 0, 100, 0, 0, 0, "Aradne"),
(@NPC_ARADNE, 1, 0, "You have already lost.", 12, 0, 100, 0, 0, 0, "Aradne");