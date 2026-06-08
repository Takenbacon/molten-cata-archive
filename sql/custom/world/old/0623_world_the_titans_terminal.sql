-- [SQL] Quests - The Titans' Terminal has been scripted
SET @GO_BURIED_DEBRIS := 195055;
SET @ENTRY_BUNNY := 34356;
SET @GO_SPELLFOCUS := 301014;
SET @GO_SPELLFOCUS_OLD := 300243;
SET @SPELL_PING_ARTIFACT := 65300;
SET @SPELL_SUMMON_BURIED_TREASURE_PILE := 65306;
SET @SPELL_PING_BACK := 65305;
SET @ITEM_ANCIENT_DEVICE_FRAGMENT := 46702;
SET @QUEST := 13918;
SET @OGUID := 50019;
UPDATE `creature_template` SET `modelid1` = 328, `AIName` = "SmartAI" WHERE `entry` = @ENTRY_BUNNY;
DELETE FROM `creature_equip_template` WHERE `entry` = @ENTRY_BUNNY;
UPDATE `creature` SET `modelid` = '27823', `equipment_id` = 0, `spawntimesecs` = 90 WHERE `id` = @ENTRY_BUNNY;
DELETE FROM `gameobject_template` WHERE `entry` IN (@GO_SPELLFOCUS_OLD, @GO_SPELLFOCUS, @GO_BURIED_DEBRIS);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `faction`, `flags`, `size`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `data0`, `data1`, `data2`, `data3`, `data4`, `data5`, `data6`, `data7`, `data8`, `data9`, `data10`, `data11`, `data12`, `data13`, `data14`, `data15`, `data16`, `data17`, `data18`, `data19`, `data20`, `data21`, `data22`, `data23`, `AIName`, `ScriptName`, `WDBVerified`) VALUES
(@GO_SPELLFOCUS, 8, 299, "Remtravel Excavation Beach", "", "", "", 0, 0, 1, 0, 0, 0, 0, 0, 0, 1612, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "", "", 1),
(@GO_BURIED_DEBRIS, 3, 49, "Buried Debris", "", "Collecting", "", 0, 4, 1, 46702, 0, 0, 0, 0, 0, 43, 195055, 0, 1, 0, 0, 0, 0, 13918, 0, 0, 0, 0, 0, 19676, 0, 0, 0, 0, 0, 0, 0, 0, 0, "", "", 13596);
DELETE FROM `gameobject_loot_template` WHERE `item` = @ITEM_ANCIENT_DEVICE_FRAGMENT;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(@GO_BURIED_DEBRIS, @ITEM_ANCIENT_DEVICE_FRAGMENT, 100, 1, 0, 1, 1);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (@SPELL_PING_ARTIFACT, @SPELL_PING_BACK);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `Comment`) VALUES
(13, 0, @SPELL_PING_ARTIFACT, 0, 18, 1, @ENTRY_BUNNY, 0, 0, "Ping for Artifact targets Buried Treasure Bunny"),
(13, 0, @SPELL_PING_BACK, 0, 18, 0, @GO_BURIED_DEBRIS, 0, 0, "Artifact Pings Back targets Buried Debris");
UPDATE `gameobject_template` SET `AIName` = "" WHERE `entry` = @GO_BURIED_DEBRIS;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @GO_BURIED_DEBRIS AND `source_type` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @ENTRY_BUNNY AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_BUNNY, 0, 0, 1, 8, 0, 100, 0, @SPELL_PING_ARTIFACT, 0, 30000, 30000, 11, @SPELL_PING_BACK, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Buried Treasure Bunny - On Spellhit - Cast Artifact Ping Back"),
(@ENTRY_BUNNY, 0, 1, 2, 61, 0, 100, 0, @SPELL_PING_ARTIFACT, 0, 0, 0, 11, @SPELL_SUMMON_BURIED_TREASURE_PILE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Buried Treasure Bunny - On Spellhit - Cast Summon Buried Treasure Pile"),
(@ENTRY_BUNNY, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Buried Treasure Bunny - On Spellhit - Despawn");
DELETE FROM `gameobject` WHERE `id` IN (@GO_SPELLFOCUS_OLD, @GO_BURIED_DEBRIS, @GO_SPELLFOCUS);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(@OGUID+0, @GO_SPELLFOCUS, 1, 1, 1, 4734.15, 658.093, -0.430774, 1.48974, 0, 0, 0.677875, 0.735177, 90, 0, 1, 2078),
(@OGUID+1, @GO_SPELLFOCUS, 1, 1, 1, 4735.96, 674.175, -0.228428, 2.17303, 0, 0, 0.885011, 0.465571, 90, 0, 1, 2078),
(@OGUID+2, @GO_SPELLFOCUS, 1, 1, 1, 4718.64, 691.426, -0.242242, 2.40473, 0, 0, 0.932893, 0.360154, 90, 0, 1, 2078),
(@OGUID+3, @GO_SPELLFOCUS, 1, 1, 1, 4677.85, 716.337, -0.385536, 3.06446, 0, 0, 0.999256, 0.0385567, 90, 0, 1, 2078),
(@OGUID+4, @GO_SPELLFOCUS, 1, 1, 1, 4668, 715.883, -0.526959, 3.59068, 0, 0, 0.974896, -0.22266, 90, 0, 1, 2078),
(@OGUID+5, @GO_SPELLFOCUS, 1, 1, 1, 4639.71, 719.412, -0.296998, 3.25688, 0, 0, 0.998339, -0.0576131, 90, 0, 1, 2078),
(@OGUID+6, @GO_SPELLFOCUS, 1, 1, 1, 4614.03, 715.526, -0.475033, 3.4336, 0, 0, 0.989361, -0.145484, 90, 0, 1, 2078),
(@OGUID+7, @GO_SPELLFOCUS, 1, 1, 1, 4581.42, 714.529, -0.240747, 3.62209, 0, 0, 0.971278, -0.237946, 90, 0, 1, 2078),
(@OGUID+8, @GO_SPELLFOCUS, 1, 1, 1, 4561.01, 708.354, -0.493454, 3.45323, 0, 0, 0.987885, -0.15519, 90, 0, 1, 2078);