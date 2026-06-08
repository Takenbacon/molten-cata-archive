/*----------------------------------------------------------------------------------
----------------------------------- Molten Core ------------------------------------
----------------------------------------------------------------------------------*/

-- Lava Spawn

SET @npc	:= 12265;

DELETE FROM `smart_scripts`  WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 63, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 20, 0, 0, 0, 0, 0, 0, "Lava Spawn - On Just Created - Attack Nearest Player"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 1000, 1000, 3000, 3000, 11, 19391, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Lava Spawn - In Combat - Cast 'Fireball'"),
(@npc, 0, 2, 0, 0, 0, 100, 0, 12000, 12000, 12000, 12000, 11, 19569, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Lava Spawn - In Combat - Cast 'Split'");

-- Flamewalker Protector

DELETE FROM `creature_path` WHERE `guid` IN (56606, 56607);

DELETE FROM `creature_formations` WHERE `leaderGUID` = 56605;

INSERT INTO `creature_formations`
(`leaderGUID`, `memberGUID`, `dist`, `angle`, `groupAI`, `turnaroundType`)
VALUES
(56605, 56606, 6, 45, 2, 0),
(56605, 56607, 6, 315, 2, 0),
(56605, 56605, 0, 0, 2, 0);

-- Core Hound

UPDATE `creature_template` SET `ScriptName` = "npc_magmadar_core_hound", `AIName` = '' WHERE `entry` = 	11671;

-- Magmadar

-- -- Lava Bomb (Spell)

DELETE FROM `spell_script_names` WHERE `spell_id` = 19411;

INSERT INTO `spell_script_names`
(`spell_id`, `ScriptName`)
VALUES
(19411, "spell_magmadar_lava_bomb");

-- Garr loot
UPDATE `creature_template` SET `lootid`=12057 WHERE `entry`=12057;
DELETE FROM `creature_loot_template` WHERE `entry`=12057;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES 
(12057, 7076, 0, 100, 0, 1, 0, 1, 2, NULL),
(12057, 17011, 0, 100, 0, 1, 0, 1, 1, NULL),
(12057, 7075, 0, 95, 0, 1, 0, 2, 3, NULL),
(12057, 8150, 0, 95, 0, 1, 0, 6, 12, NULL),
(12057, 16813, 0, 22, 0, 1, 0, 1, 1, NULL),
(12057, 16795, 0, 21, 0, 1, 0, 1, 1, NULL),
(12057, 17105, 0, 21, 0, 1, 0, 1, 1, NULL),
(12057, 18832, 0, 21, 0, 1, 0, 1, 1, NULL),
(12057, 16808, 0, 21, 0, 1, 0, 1, 1, NULL),
(12057, 17071, 0, 21, 0, 1, 0, 1, 1, NULL),
(12057, 16821, 0, 21, 0, 1, 0, 1, 1, NULL),
(12057, 16834, 0, 18, 0, 1, 0, 1, 1, NULL),
(12057, 17066, 0, 18, 0, 1, 0, 1, 1, NULL),
(12057, 16842, 0, 18, 0, 1, 0, 1, 1, NULL),
(12057, 16846, 0, 18, 0, 1, 0, 1, 1, NULL),
(12057, 16866, 0, 18, 0, 1, 0, 1, 1, NULL),
(12057, 16854, 0, 18, 0, 1, 0, 1, 1, NULL),
(12057, 18823, 0, 6, 0, 1, 0, 1, 1, NULL),
(12057, 18829, 0, 6, 0, 1, 0, 1, 1, NULL),
(12057, 19142, 0, 6, 0, 1, 0, 1, 1, NULL),
(12057, 19143, 0, 6, 0, 1, 0, 1, 1, NULL),
(12057, 18861, 0, 6, 0, 1, 0, 1, 1, NULL),
(12057, 18824, 0, 6, 0, 1, 0, 1, 1, NULL),
(12057, 19136, 0, 6, 0, 1, 0, 1, 1, NULL),
(12057, 18822, 0, 6, 0, 1, 0, 1, 1, NULL),
(12057, 18821, 0, 6, 0, 1, 0, 1, 1, NULL),
(12057, 19144, 0, 6, 0, 1, 0, 1, 1, NULL),
(12057, 18820, 0, 6, 0, 1, 0, 1, 1, NULL),
(12057, 18564, 0, 4, 0, 1, 0, 1, 1, NULL),
(12057, 18259, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(12057, 18264, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(12057, 18260, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(12057, 18252, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(12057, 21371, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(12057, 18265, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(12057, 18257, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(12057, 18290, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(12057, 18292, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(12057, 18291, 0, 1.2, 0, 1, 0, 1, 1, NULL);

-- Baron Geddon

-- -- Inferno

DELETE FROM `spell_script_names` WHERE `spell_id` = 19695;

INSERT INTO `spell_script_names`
(`spell_id`, `ScriptName`)
VALUES
(19695, "spell_geddon_inferno");

-- Golemagg the Incinerator

-- -- Golemagg's Trust (Spell)

DELETE FROM `conditions` WHERE `SourceEntry` = 20553 AND `SourceTypeOrReferenceId` = 13;

INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
(13, 7, 20553, 0, 0, 31, 0, 3, 11672, 0, 0, 0, 0, '', "Golemagg's Trust Target Entry Condition");

-- -- Core Ragers Aggro

SET @golemguid	:= (SELECT `guid` FROM `creature` WHERE `id` = 11988 LIMIT 1);

DELETE FROM `creature_formations` WHERE `leaderGUID` = @golemguid;

INSERT INTO `creature_formations`
(`leaderGUID`, `memberGUID`, `dist`, `angle`, `groupAI`, `turnaroundType`)
VALUES
(@golemguid, 56685, 0, 0, 2, 0),
(@golemguid, 56699, 0, 0, 2, 0);

-- Majordomo Executus

-- -- Teleport (Spell)

DELETE FROM `spell_target_position` WHERE `ID` = 20618;

INSERT INTO `spell_target_position`
(`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`)
VALUES
(20618, 0, 409, 735.442627, -1176.108887, -119.167542, 5.851014);

-- -- Quotes

DELETE FROM `creature_text` WHERE `entry` = 12018 AND `groupid` IN (7, 8, 9, 10);

INSERT INTO `creature_text`
(`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`)
VALUES
(12018, 7, 0, "Brashly, you have come to wrest the secrets of the Living Flame! You will soon regret the recklessness of your quest.", 14, 0, 100, 0, 0, 0, 7567, 0, "Majordomo Executus - Special"),
(12018, 8, 0, "I go now to summon the lord whose house this is. Should you seek an audience with him, your paltry lives will surely be forfeit! Nevertheless, seek out his lair, if you dare!", 14, 0, 100, 0, 0, 0, 7568, 0, "Majordomo Executus - Special"),
(12018, 9, 0, "Very well, $n.", 12, 0, 100, 0, 0, 0, 7649, 0, "Majordomo Executus - Special"),
(12018, 10, 0, "Impudent whelps! You've rushed headlong to your own deaths! See now, the master stirs!", 14, 0, 100, 0, 0, 0, 7655, 0, "Majordomo Executus - Special");

-- -- Flamewaker Elite

DELETE FROM `smart_scripts`  WHERE `entryorguid` = 11664 AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(11664, 0, 0, 0, 0, 0, 85, 2, 1000, 1000, 8000, 8000, 11, 36711, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Flamewaker Elite - In Combat - Cast 'Fireball' (Normal Dungeon)"),
(11664, 0, 1, 0, 0, 0, 100, 2, 12000, 12000, 12000, 12000, 11, 20229, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Flamewaker Elite - In Combat - Cast 'Blast Wave' (Normal Dungeon)"),
(11664, 0, 2, 0, 0, 0, 80, 2, 5000, 5000, 15000, 15000, 11, 20623, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Flamewaker Elite - In Combat - Cast 'Fire Blast' (Normal Dungeon)"),
(11664, 0, 3, 0, 4, 0, 100, 2, 0, 0, 0, 0, 39, 30, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Flamewaker Elite - On Aggro - Call for Help (Normal Dungeon)");

-- Flamewaker Healer

DELETE FROM `smart_scripts`  WHERE `entryorguid` = 11663 AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(11663, 0, 0, 0, 0, 0, 100, 2, 9000, 9000, 9000, 9000, 11, 20603, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Flamewaker Healer - In Combat - Cast 'Shadow Shock' (Normal Dungeon)"),
(11663, 0, 1, 0, 0, 0, 100, 2, 2000, 2000, 2000, 2000, 11, 22677, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Flamewaker Healer - In Combat - Cast 'Shadow Bolt' (Normal Dungeon)"),
(11663, 0, 2, 0, 4, 0, 100, 2, 0, 0, 0, 0, 39, 30, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Flamewaker Elite - On Aggro - Call for Help (Normal Dungeon)");

-- Ragnaros

-- -- Hit Box

DELETE FROM `creature_model_info` WHERE `DisplayID` = 11121;

INSERT INTO `creature_model_info`
(`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`)
VALUES
(11121, 1, 20, 0, 0);

-- -- Ignores Pathfinding (as he's stationary anyway)

UPDATE `creature_template` SET `flags_extra` = 536870913 WHERE `entry` = 11502;

-- -- Elemental Fire should have only one possible target, Majordomo Executus

DELETE FROM `conditions` WHERE `SourceEntry` = 19773 AND `SourceTypeOrReferenceId` = 13;

INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
(13, 7, 19773, 0, 0, 31, 0, 3, 12018, 0, 0, 0, 0, '', "Ragnaros Elemental Fire Target Entry Condition");

-- -- Lava Splash

UPDATE `gameobject_template` SET `data2` = 70, `data5` = 0 WHERE `entry` = 178088;

-- Geddon and Garr gold drop

UPDATE `creature_template` SET `mingold`=300000, `maxgold`=500000 WHERE `entry` IN (12057, 12056);

-- Executus Gold Drop (Cache of the Firelord)

DELETE FROM `gameobject_template_addon` WHERE `entry` = 179703;

INSERT INTO `gameobject_template_addon`
(`entry`, `invisibilityType`, `invisibilityValue`, `mingold`, `maxgold`)
VALUES
(179703, 0, 0, 300000, 500000);

-- Salfauron Adds

UPDATE `creature_template` SET `lootid` = 0 WHERE `entry` = 11662;