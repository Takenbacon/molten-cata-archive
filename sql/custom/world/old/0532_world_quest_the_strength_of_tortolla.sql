-- [c++ 406 port, SQL] [Gackt's report] [10442] Quests - The Strength of Tortolla scripted
-- [SQL] Quests - The Strength of Tortolla: Garunda Mountainpeak will provide another turtle companion in case you lost it
-- [SQL] [Gackt's report] [11187] Quests - Finish Nemesis scripted
-- [SQL] Quests - Tortolla's Triumph fixed
-- [SQL] Quests - The Ancient are With Us fixed
-- [SQL] Quests - Commander Jarod Shadowsong fixed
-- [SQL] Quests - Signed in Blood fixed
-- [SQL] Quests - Your New Identity fixed
-- [SQL] Quests - In Bloom fixed
-- [SQL] Quests - Trial By Fire fixed
-- [SQL] Quests - Waste of Flesh fixed
-- [SQL] Quests - Twilight Training fixed
SET @ENTRY_GARUNDA_MOUNTAINPEAK := 41498;
SET @ENTRY_CHILD_OF_TORTOLLA_DEFAULT := 41557;
SET @ENTRY_CHILD_OF_TORTOLLA_SUMMON := 41581;
SET @ENTRY_NEMESIS := 41614;
SET @AT_NEMESIS_CRYSTAL := 5933;
SET @GO_NEMESIS_CRYSTAL := 203375;
SET @ENTRY_NEMESIS_CRYSTAL_GENERIC_BUNNY := 38821;
SET @SPELL_FORCE_PLAYER_TO_SUMMON_CHILD_OF_TORTOLLA := 77729;
SET @SPELL_SUMMON_CHILD_OF_TORTOLLA_BUFF := 77725;
SET @SPELL_TURTLE_POWER := 77736;
SET @SPELL_MOLTEN_FURY := 77777;
SET @SPELL_TURTLE_SHELL_PLAYER := 77770;
SET @SPELL_TURTLE_SHELL_CHILD_OF_TORTOLLA := 77775;
SET @SPELL_REMOVE_TURTLE_AURA := 77785;
SET @SPELL_NEMESIS_CRYSTAL_RED_GLOW_EFFECT := 77742;
SET @GOSSIP := 11528;
SET @QUEST_THE_STRENGTH_OF_TORTOLLA := 25915;
SET @QUEST_FINISH_NEMESIS := 25923;
SET @CGUID := 48039;
SET @GOGUID := 6604388;
SET @AREA_CRUCICLE := 5099;
UPDATE `creature_template` SET `minlevel` = 82, `maxlevel` = 82, `exp` = 3, `faction_A` = 2252, `faction_H` = 2252, `mindmg` = 452, `maxdmg` = 678, `attackpower` = 169, `baseattacktime` = 2000, `unit_flags` = 32768, `AIName` = "SmartAI" WHERE `entry` = @ENTRY_GARUNDA_MOUNTAINPEAK;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 3, `speed_run` = 0.992063, `mindmg` = 420, `maxdmg` = 630, `attackpower` = 157, `dmg_multiplier` = 7, `baseattacktime` = 2000, `unit_flags` = 33536, `WDBVerified` = 15595 WHERE `entry` = @ENTRY_CHILD_OF_TORTOLLA_DEFAULT;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 3, `speed_run` = 0.992063, `mindmg` = 420, `maxdmg` = 630, `attackpower` = 157, `dmg_multiplier` = 7, `baseattacktime` = 2000, `unit_flags` = 33048, `WDBVerified` = 15595, `ScriptName` = "npc_child_of_tortolla" WHERE `entry` = @ENTRY_CHILD_OF_TORTOLLA_SUMMON;
UPDATE `creature_template` SET `minlevel` = 81, `maxlevel` = 81, `exp` = 3, `faction_A` = 2147, `faction_H` = 2147, `speed_run` = 0.992063, `mindmg` = 436, `maxdmg` = 654, `attackpower` = 163, `dmg_multiplier` = 35, `baseattacktime` = 2000, `unit_flags` = 67108864, `skinloot` = @ENTRY_NEMESIS, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @ENTRY_NEMESIS;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY_GARUNDA_MOUNTAINPEAK, @ENTRY_NEMESIS) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_GARUNDA_MOUNTAINPEAK, 0, 0, 0, 19, 0, 100, 0, @QUEST_THE_STRENGTH_OF_TORTOLLA, 0, 0, 0, 85, @SPELL_FORCE_PLAYER_TO_SUMMON_CHILD_OF_TORTOLLA, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Garunda Mountainpeak - On Quest Accept - Player Cast Summon Child of Tortolla"),
(@ENTRY_GARUNDA_MOUNTAINPEAK, 0, 1, 0, 19, 0, 100, 0, @QUEST_FINISH_NEMESIS, 0, 0, 0, 85, @SPELL_FORCE_PLAYER_TO_SUMMON_CHILD_OF_TORTOLLA, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Garunda Mountainpeak - On Quest Accept - Player Cast Summon Child of Tortolla"),
(@ENTRY_GARUNDA_MOUNTAINPEAK, 0, 2, 0, 62, 0, 100, 0, @GOSSIP, 0, 0, 0, 85, @SPELL_FORCE_PLAYER_TO_SUMMON_CHILD_OF_TORTOLLA, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Garunda Mountainpeak - On Gossip Select - Player Cast Summon Child of Tortolla"),
(@ENTRY_GARUNDA_MOUNTAINPEAK, 0, 3, 0, 62, 0, 100, 0, @GOSSIP, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Garunda Mountainpeak - On Gossip Select - Close Gossip"),
(@ENTRY_GARUNDA_MOUNTAINPEAK, 0, 4, 0, 62, 0, 100, 0, @GOSSIP, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Garunda Mountainpeak - On Gossip Select - Say Line 0"),
(@ENTRY_GARUNDA_MOUNTAINPEAK, 0, 5, 0, 20, 0, 100, 0, @QUEST_FINISH_NEMESIS, 0, 0, 0, 11, @SPELL_REMOVE_TURTLE_AURA, 3, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Garunda Mountainpeak - On Quest Reward - Cast Remove Turtle Aura"),
(@ENTRY_NEMESIS, 0, 0, 1, 0, 0, 100, 0, 7000, 8000, 20000, 23000, 11, @SPELL_MOLTEN_FURY, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Nemesis - On Range - Cast Molten Fury"),
(@ENTRY_NEMESIS, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Nemesis - IC - Say Boss Emote 0"),
(@ENTRY_NEMESIS, 0, 2, 0, 5, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Nemesis - On Kill - Say Line 1"),
(@ENTRY_NEMESIS, 0, 3, 0, 6, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 11, @ENTRY_CHILD_OF_TORTOLLA_SUMMON, 50, 0, 0, 0, 0, 0, "Nepenthe-Nemesis - On Death - Set Data Child of Tortolla");
DELETE FROM `creature_text` WHERE `entry` IN (@ENTRY_GARUNDA_MOUNTAINPEAK, @ENTRY_NEMESIS);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@ENTRY_GARUNDA_MOUNTAINPEAK, 0, 0, "Of course, $N. You rescued these turtles from the Twilight's Hammer - they will follow you anywhere.", 12, 0, 100, 0, 0, 0, "Garunda Mountainpeak"),
(@ENTRY_NEMESIS, 0, 0, "Nemesis is about to erupt!", 41, 0, 100, 0, 0, 0, "Nemesis"),
(@ENTRY_NEMESIS, 1, 0, "Little $r. You are in MY realm now!", 12, 0, 100, 0, 0, 0, "Nemesis");
DELETE FROM `areatrigger_scripts` WHERE `entry` = @AT_NEMESIS_CRYSTAL;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(@AT_NEMESIS_CRYSTAL, "at_nemesis_crystal");
UPDATE `quest_template` SET `StartScript` = 0 WHERE `Id` = @QUEST_THE_STRENGTH_OF_TORTOLLA;
DELETE FROM `quest_start_scripts` WHERE `id` = @QUEST_THE_STRENGTH_OF_TORTOLLA;
DELETE FROM `creature_model_info` WHERE `modelid` = 35321;
INSERT INTO `creature_model_info` (`modelid`, `bounding_radius`, `combat_reach`, `gender`, `modelid_other_gender`) VALUES
(35321, 1.86, 18, 2, 0);
DELETE FROM `gameobject` WHERE `id` = @GO_NEMESIS_CRYSTAL;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@GOGUID+0, @GO_NEMESIS_CRYSTAL, 1, 1, 1, 4582.3, -3731.75, 674.666, 2.06245, 0, 0, 0.857928, 0.51377, 90, 0, 1);
DELETE FROM `creature` WHERE (`id` IN (@ENTRY_GARUNDA_MOUNTAINPEAK, @ENTRY_CHILD_OF_TORTOLLA_SUMMON, @ENTRY_CHILD_OF_TORTOLLA_DEFAULT, @ENTRY_NEMESIS)) OR (`id` = @ENTRY_NEMESIS_CRYSTAL_GENERIC_BUNNY AND (`guid` BETWEEN @CGUID+3 AND @CGUID+6));
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(3956, @ENTRY_GARUNDA_MOUNTAINPEAK, 1, 1, 1, 0, 0, 4678.29, -3657.86, 696.786, 5.53269, 60, 0, 0, 44679, 0, 0, 0, 0, 0),
(@CGUID+0, @ENTRY_NEMESIS, 1, 1, 1, 0, 0, 4432.73, -3587.82, 639.694, 4.62512, 120, 0, 0, 111561, 0, 0, 0, 0, 0),
(@CGUID+1, @ENTRY_CHILD_OF_TORTOLLA_DEFAULT, 1, 1, 1, 0, 0, 4678.49, -3654.13, 696.402, 0.349066, 60, 0, 0, 15476, 0, 0, 0, 0, 0),
(@CGUID+2, @ENTRY_CHILD_OF_TORTOLLA_DEFAULT, 1, 1, 1, 0, 0, 4674.86, -3657.76, 697.007, 4.67748, 60, 0, 0, 15476, 0, 0, 0, 0, 0),
(@CGUID+3, @ENTRY_NEMESIS_CRYSTAL_GENERIC_BUNNY, 1, 1, 1, 21072, 0, 4582.3, -3731.75, 674.666, 2.06245, 60, 0, 0, 42, 0, 0, 0, 0, 0);
DELETE FROM `creature_aura` WHERE `aura` = @SPELL_NEMESIS_CRYSTAL_RED_GLOW_EFFECT;
INSERT INTO `creature_aura` (`guid`, `aura`) VALUES
(@CGUID+3, @SPELL_NEMESIS_CRYSTAL_RED_GLOW_EFFECT);
DELETE FROM `skinning_loot_template` WHERE `entry` = @ENTRY_NEMESIS;
INSERT INTO `skinning_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(@ENTRY_NEMESIS,52976,75,1,0,1,7),
(@ENTRY_NEMESIS,52977,73,1,0,2,14);
DELETE FROM `gossip_menu_option` WHERE `menu_id` = @GOSSIP;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(@GOSSIP, 0, 0, "I lost my turtle companion. Can I have another?", 1, 1, 0, 0, 0, 0, "");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = @GOSSIP;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, @GOSSIP, 0, 0, 1, 1, 0, @SPELL_TURTLE_POWER, 0, 0, 1, 0, 0, "", "Show gossip if don't have aura"),
(15, @GOSSIP, 0, 0, 1, 9, 0, @QUEST_THE_STRENGTH_OF_TORTOLLA, 0, 0, 0, 0, 0, "", "Show gossip if on quest"),
(15, @GOSSIP, 0, 0, 2, 1, 0, @SPELL_TURTLE_POWER, 0, 0, 1, 0, 0, "", "Show gossip if don't have aura"),
(15, @GOSSIP, 0, 0, 2, 9, 0, @QUEST_FINISH_NEMESIS, 0, 0, 0, 0, 0, "", "Show gossip if on quest");
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` IN (@SPELL_TURTLE_SHELL_PLAYER, @SPELL_REMOVE_TURTLE_AURA, @SPELL_FORCE_PLAYER_TO_SUMMON_CHILD_OF_TORTOLLA, @SPELL_SUMMON_CHILD_OF_TORTOLLA_BUFF);
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(@SPELL_REMOVE_TURTLE_AURA, -@SPELL_TURTLE_POWER, 1, "Remove Turtle Aura removes Turtle Power"),
(@SPELL_TURTLE_SHELL_PLAYER, @SPELL_TURTLE_SHELL_CHILD_OF_TORTOLLA, 1, "Tortolla's Shell player - Tortolla's Shell Child of Tortolla"),
(@SPELL_FORCE_PLAYER_TO_SUMMON_CHILD_OF_TORTOLLA, @SPELL_TURTLE_POWER, 0, "Summon Child of Tortolla - Turtle Power");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` IN (@SPELL_TURTLE_SHELL_CHILD_OF_TORTOLLA, @SPELL_TURTLE_SHELL_PLAYER);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, @SPELL_TURTLE_SHELL_CHILD_OF_TORTOLLA, 0, 0, 31, 0, 3, @ENTRY_CHILD_OF_TORTOLLA_SUMMON, 0, 0, 0, "", "Tortolla's Shell targets Child of Tortolla"),
(17, 0, @SPELL_TURTLE_SHELL_PLAYER, 0, 0, 1, 0, @SPELL_TURTLE_POWER, 0, 0, 0, 0, "", "Tortolla's Shell player requires aura");
DELETE FROM `spell_area` WHERE `spell` = @SPELL_TURTLE_POWER;
INSERT INTO `spell_area` (`spell`, `area`, `gender`) VALUES
(@SPELL_TURTLE_POWER, @AREA_CRUCICLE, 2);