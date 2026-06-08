-- [SQL] [Implex' report] [11479] Quests - Tanaris is Calling (both factions) fixed
-- [SQL] [Implex' report] [11479] Quests - Seaside Salvage fixed
-- [SQL] [Implex' report] [11479] Quests - Puddle Stomping fixed
-- [SQL] Quests - Dead Man's Chest (both factions) fixed
-- [SQL] Quests - Filling Our Pockets (both factions) fixed
-- [SQL] Quests - Bootlegger Outpost (both factions) fixed
UPDATE `creature_template` SET `gossip_menu_id` = 11066, `npcflag` = 3, `WDBVerified` = 15595 WHERE `entry` = 38535;
UPDATE `creature_template` SET `gossip_menu_id` = 11141, `minlevel` = 50, `maxlevel` = 50, `faction_A` = 875, `faction_H` = 875, `npcflag` = 15, `mindmg` = 80, `maxdmg` = 120, `attackpower` = 30, `baseattacktime` = 2000, `unit_flags` = 33536, `flags_extra` = 2, `WDBVerified` = 15595 WHERE `entry` = 38704;
UPDATE `creature_template` SET `minlevel` = 50, `maxlevel` = 50, `faction_A` = 2159, `faction_H` = 2159, `mindmg` = 80, `maxdmg` = 120, `attackpower` = 30, `baseattacktime` = 2000, `unit_flags` = 33536, `WDBVerified` = 15595 WHERE `entry` = 38703;
DELETE FROM `creature_template_aura` WHERE `entry` IN (38535, 38532, 38534);
UPDATE `quest_template` SET `PrevQuestId` = 25121 WHERE `Id` IN (25052, 25054);
DELETE FROM `creature` WHERE `id` IN (38703, 38704);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(51880, 38704, 1, 1, 1, 0, 1, -7945.07, -5270.22, 0.852259, 1.85005, 30, 0, 0, 6645, 0, 0, 0, 0, 0),
(51881, 38703, 1, 1, 1, 0, 1, -7954.87, -5245.22, 1.33514, 5.06145, 30, 0, 0, 6645, 0, 0, 0, 0, 0);
-- [SQL] Quests - Lootin' Plunder fixed
-- [SQL] Quests - Booty Duty fixed
UPDATE `gameobject` SET `spawntimesecs` = 120 WHERE `id` = 202263;
UPDATE `gameobject_template` SET `flags` = 4, `WDBVerified` = 15595 WHERE `entry` = 202263;
-- [SQL] Quests - To The Ground! (both factions) scripted
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 72520;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 7, 72520, 0, 0, 31, 0, 3, 38660, 0, 0, 0, "", "Throw Burning Rum targets Lost Rigger Building 01 Bunny"),
(13, 7, 72520, 0, 1, 31, 0, 3, 38662, 0, 0, 0, "", "Throw Burning Rum targets Lost Rigger Building 02 Bunny"),
(13, 7, 72520, 0, 2, 31, 0, 3, 38665, 0, 0, 0, "", "Throw Burning Rum targets Lost Rigger Building 03 Bunny");
UPDATE `creature` SET `spawntimesecs` = 10 WHERE `id` IN (38660, 38662, 38665);
UPDATE `creature_template` SET `unit_flags` = 33554944, `AIName` = "SmartAI", `ScriptName` = "", `WDBVerified` = 15595 WHERE `entry` IN (38660, 38662, 38665);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (38660, 38662, 38665);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (38660, 38662, 38665) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(38660, 0, 0, 1, 8, 0, 100, 0, 72520, 0, 0, 0, 33, 38660, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lost Rigger Building 01 Bunny - On Spellhit - KC"),
(38660, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 11, 71025, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lost Rigger Building 01 Bunny - On Spellhit - Cast Fire"),
(38660, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 25000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lost Rigger Building 01 Bunny - On Spellhit - Delayed Despawn"),
(38662, 0, 0, 1, 8, 0, 100, 0, 72520, 0, 0, 0, 33, 38662, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lost Rigger Building 02 Bunny - On Spellhit - KC"),
(38662, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 11, 71025, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lost Rigger Building 02 Bunny - On Spellhit - Cast Fire"),
(38662, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 25000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lost Rigger Building 02 Bunny - On Spellhit - Delayed Despawn"),
(38665, 0, 0, 1, 8, 0, 100, 0, 72520, 0, 0, 0, 33, 38665, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lost Rigger Building 03 Bunny - On Spellhit - KC"),
(38665, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 11, 71025, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lost Rigger Building 03 Bunny - On Spellhit - Cast Fire"),
(38665, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 25000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Lost Rigger Building 03 Bunny - On Spellhit - Delayed Despawn");
DELETE FROM `quest_template_addon` WHERE `Id` = 25053;
-- [SQL] Quests - Going Off-Task (both factions) scripted
UPDATE `creature_template` SET `minlevel` = 46, `maxlevel` = 46, `faction_A` = 14, `faction_H` = 14, `mindmg` = 69, `maxdmg` = 103, `attackpower` = 26, `baseattacktime` = 2000, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = 40593;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 40593 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(40593, 0, 0, 0, 0, 0, 100, 0, 3500, 4500, 12000, 16000, 11, 81754, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Southsea Taskmaster - IC - Cast Motivate"),
(40593, 0, 1, 0, 9, 0, 100, 0, 0, 15, 34000, 37000, 11, 81753, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Southsea Taskmaster - On Range - Cast Threatening Shout");
DELETE FROM `creature` WHERE `id` = 40593;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(51882, 40593, 1, 1, 1, 0, 1, -7961.07, -5442.14, 7.51865, 2.05249, 90, 15, 0, 3838, 0, 1, 0, 0, 0);
-- [SQL] Quests - Captain Dreadbeard (both factions) scripted
UPDATE `creature_template` SET `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = 38749;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 38749 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(38749, 0, 0, 0, 0, 0, 100, 0, 5000, 6500, 18500, 21000, 11, 75361, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Captain Dreadbeard - IC - Cast Swashbuckling Slice"),
(38749, 0, 1, 0, 2, 0, 100, 0, 0, 40, 14000, 17500, 11, 83639, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Captain Dreadbeard - On Low Health - Cast Bloodbath");