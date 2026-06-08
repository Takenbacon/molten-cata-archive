-- [SQL] [Implex' report] [11254] Quests - Duskwing, Oh How I Hate Thee... scripted
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 85431;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 3, 85431, 0, 0, 31, 0, 3, 11897, 0, 0, 0, "", "Duskwing's Flare targets Duskwing");
UPDATE `creature_template` SET `faction_A` = 16, `faction_H` = 16, `InhabitType` = 7, `speed_walk` = 1.76, `speed_run` = 2.6, `AIName` = "SmartAI" WHERE `entry` = 11897;
DELETE FROM `creature_model_info` WHERE `modelid`=34691;
INSERT INTO `creature_model_info` (`modelid`, `bounding_radius`, `combat_reach`, `gender`, `modelid_other_gender`) VALUES
(34691, 1.05, 4.5, 2, 0);
DELETE FROM `creature` WHERE `id` = 11897;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(268262, 11897, 0, 1, 1, 0, 0, 2803.58, -4151.6, 133.357, 3.12124, 90, 0, 0, 3564, 0, 2, 0, 0, 0);
DELETE FROM `waypoint_data` WHERE `id` = 268262;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_flag`, `action`, `action_chance`, `wpguid`) VALUES
(268262, 1, 2820.55, -4149, 133.357, 0, 0, 0, 0, 100, 0),
(268262, 2, 2786.12, -4148.1, 133.357, 0, 0, 0, 0, 100, 0),
(268262, 3, 2762.41, -4123.12, 133.357, 0, 0, 0, 0, 100, 0),
(268262, 4, 2763.31, -4088.69, 133.357, 0, 0, 0, 0, 100, 0),
(268262, 5, 2788.3, -4064.98, 133.357, 0, 0, 0, 0, 100, 0),
(268262, 6, 2822.73, -4065.88, 133.357, 0, 0, 0, 0, 100, 0),
(268262, 7, 2846.44, -4090.86, 133.357, 0, 0, 0, 0, 100, 0),
(268262, 8, 2845.53, -4125.29, 133.357, 0, 0, 0, 0, 100, 0),
(268262, 9, 2820.55, -4149, 133.357, 0, 0, 0, 0, 100, 0),
(268262, 10, 2786.12, -4148.1, 133.357, 0, 0, 0, 0, 100, 0),
(268262, 11, 2762.41, -4123.12, 133.357, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_path` WHERE `guid` = 268262;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(268262, 268262);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = 11897;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 11897 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(11897, 0, 0, 0, 8, 0, 100, 0, 85431, 0, 0, 0, 55, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Duskwing - On Spellhit - WP Stop"),
(11897, 0, 1, 0, 8, 0, 100, 0, 85431, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Duskwing - On Spellhit - Attack Start"),
(11897, 0, 2, 0, 0, 0, 100, 0, 4000, 8000, 10000, 13000, 11, 77522, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Duskwing - IC - Cast Swoop"),
(11897, 0, 3, 0, 0, 0, 100, 0, 9000, 14000, 19000, 22000, 11, 8281, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Duskwing - IC - Cast Sonic Burst"),
(11897, 0, 4, 0, 0, 0, 100, 0, 2000, 7000, 9000, 11000, 11, 69203, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Duskwing - IC - Cast Vicious Bite");