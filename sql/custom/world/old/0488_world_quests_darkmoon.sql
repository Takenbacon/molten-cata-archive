-- [SQL] Quests - Darkmoon: Test Your Strength, The Master Strategist, Tools of Divination, A Curious Crystal, An Exotic Egg, An Intriguing Grimoire, A Wondrous Weapon, A Captured Banner, The Enemy's Insignia and The Captured Journal will now be considered Monthly
-- Add specialflags for monthly quests
UPDATE `quest_template` SET `SpecialFlags` = `SpecialFlags`|'1'|'16' WHERE `Id` IN ('29506', '29451', '29464', '29443', '29444', '29445', '29446', '29456', '29457', '29458', '29433');

-- [SQL] Quests - Darkmoon Monthly: Test Your Strength scripted
DELETE FROM `spell_proc_event` WHERE `entry` = 100775;
INSERT INTO `spell_proc_event` (`entry`, `procFlags`) VALUES
(100775, 2);

-- [SQL] Darkmoon - Npcs: Darkmoon Faire Greeter will no have an AI and a gossip to provide a Darkmoon Adventurer's Guide if lost
SET @ENTRY_DARKMOON_GREETER_A := 54345;
SET @ENTRY_DARKMOON_GREETER_H := 55396;
SET @GOSSIP := 13075;
SET @CGUID1 := 48760;
SET @CGUID2 := 503152;
SET @EVENT_DARKMOON := 75;
SET @ITEM_GUIDE := 71634;
SET @SPELL_REPLACE_GUIDE := 103413;
UPDATE `creature_template` SET `speed_walk` = 1, `speed_run` = 1.14286, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `AIName` = "SmartAI" WHERE `entry` IN (@ENTRY_DARKMOON_GREETER_A, @ENTRY_DARKMOON_GREETER_H);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY_DARKMOON_GREETER_A, @ENTRY_DARKMOON_GREETER_H) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_DARKMOON_GREETER_A, 0, 0, 0, 10, 0, 100, 0, 1, 10, 40000, 50000, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Darkmoon Faire Greeter alliance - On Friendly LoS - Say Line 0"),
(@ENTRY_DARKMOON_GREETER_A, 0, 1, 0, 62, 0, 100, 0, @GOSSIP, 0, 0, 0, 11, @SPELL_REPLACE_GUIDE, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Darkmoon Faire Greeter alliance - On Gossip option 0 Select - Cast Replace Darkmoon Adventurer's Guide"),
(@ENTRY_DARKMOON_GREETER_A, 0, 2, 3, 62, 0, 100, 0, @GOSSIP, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Darkmoon Faire Greeter alliance - On Gossip option 0 Select - Close Gossip"),
(@ENTRY_DARKMOON_GREETER_A, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Darkmoon Faire Greeter alliance - On Gossip option 0 Select - Say Line 1"),
(@ENTRY_DARKMOON_GREETER_H, 0, 0, 0, 10, 0, 100, 0, 1, 10, 40000, 50000, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Darkmoon Faire Greeter horde - On Friendly LoS - Say Line 0"),
(@ENTRY_DARKMOON_GREETER_H, 0, 1, 0, 62, 0, 100, 0, @GOSSIP, 0, 0, 0, 11, @SPELL_REPLACE_GUIDE, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Darkmoon Faire Greeter horde - On Gossip option 0 Select - Cast Replace Darkmoon Adventurer's Guide"),
(@ENTRY_DARKMOON_GREETER_H, 0, 2, 3, 62, 0, 100, 0, @GOSSIP, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Darkmoon Faire Greeter horde - On Gossip option 0 Select - Close Gossip"),
(@ENTRY_DARKMOON_GREETER_H, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Darkmoon Faire Greeter horde - On Gossip option 0 Select - Say Line 1");
DELETE FROM `creature_text` WHERE `entry` IN (@ENTRY_DARKMOON_GREETER_A, @ENTRY_DARKMOON_GREETER_H);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY_DARKMOON_GREETER_A,0,0,"Welcome to the Darkmoon Faire, $c!",12,0,100,3,0,0,"Darkmoon Faire Greeter alliance"),
(@ENTRY_DARKMOON_GREETER_A,1,0,"Mysteries and wonders surround us every day, not just at the faire. Weve compiled a list of some of the wonders you may encounter in your every day business. The Darkmoon Adventurer's Guide will help you navigate the wonders of the world.$B$BWith the guide in your possession, you may come across items you never knew existed. Items you may have taken for granted in the past are now treasures that others long for.$B$BKeep the guide with you, and keep your eyes open for mystery.$B$BIf you happen to loose your guide, seek us out and we will replace it for free.",12,0,100,0,0,0,"Darkmoon Faire Greeter alliance"),
(@ENTRY_DARKMOON_GREETER_H,0,0,"Welcome to the Darkmoon Faire, $c!",12,0,100,3,0,0,"Darkmoon Faire Greeter horde"),
(@ENTRY_DARKMOON_GREETER_H,1,0,"Mysteries and wonders surround us every day, not just at the faire. Weve compiled a list of some of the wonders you may encounter in your every day business. The Darkmoon Adventurer's Guide will help you navigate the wonders of the world.$B$BWith the guide in your possession, you may come across items you never knew existed. Items you may have taken for granted in the past are now treasures that others long for.$B$BKeep the guide with you, and keep your eyes open for mystery.$B$BIf you happen to loose your guide, seek us out and we will replace it for free.",12,0,100,0,0,0,"Darkmoon Faire Greeter horde");
-- make room for new Darkmoon Event
UPDATE `game_event` SET `eventEntry` = 77 WHERE `eventEntry` = 74 AND `description` LIKE "%Twin Peaks%";
UPDATE `game_event` SET `eventEntry` = 76 WHERE `eventEntry` = 75 AND `description` LIKE "%Battle for Gilneas%";
DELETE FROM `game_event` WHERE `eventEntry` = @EVENT_DARKMOON;
INSERT INTO `game_event` (`eventEntry`, `start_time`, `end_time`, `occurence`, `length`, `holiday`, `description`, `world_event`) VALUES
(@EVENT_DARKMOON,"2013-02-03 00:01:00","2020-12-30 19:00:00",43680,8639,479,"Darkmoon Faire",0);
DELETE FROM `creature` WHERE `id` IN (@ENTRY_DARKMOON_GREETER_A, @ENTRY_DARKMOON_GREETER_H);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@CGUID1, 54345, 0, 1, 1, 0, 1, -9537.92, 76.434, 58.9648, 1.02974, 120, 0, 0, 61992, 19394, 0, 0, 0, 0),
(@CGUID2, 55396, 1, 1, 1, 0, 1, -1457.24, 194.587, -7.704, 1.937, 120, 0, 0, 61992, 19394, 0, 0, 0, 0);
DELETE FROM `game_event_creature` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` IN (@ENTRY_DARKMOON_GREETER_A, @ENTRY_DARKMOON_GREETER_H));
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(@EVENT_DARKMOON, @CGUID1),
(@EVENT_DARKMOON, @CGUID2);
DELETE FROM `gossip_menu_option` WHERE `menu_id` = @GOSSIP;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(@GOSSIP,0,0,"Darkmoon Adventurer's Guide?",0,0,0,0,0,0,"");
-- (@GOSSIP,1,0,"What can I purchase?",0,0,0,0,0,0,""),
-- (@GOSSIP,2,0,"Darkmoon Faire Prize Tickets?",0,0,0,0,0,0,""),
-- (@GOSSIP,3,0,"Darkmoon Cards?",0,0,0,0,0,0,""),
-- (@GOSSIP,4,0,"Attractions?",0,0,0,0,0,0,"");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = @GOSSIP;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15,@GOSSIP,0,0,0,2,0,@ITEM_GUIDE,1,1,1,0,0,"","Show gossip if doesn't have item");

-- [SQL] Quests - Darkmoon Monthly: A Curious Crystal fixed
DELETE FROM `creature_loot_template` WHERE `item` = 71635;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(3977,71635,30,31,0,1,1),
(4832,71635,30,31,0,1,1),
(9018,71635,30,31,0,1,1),
(10264,71635,30,31,0,1,1),
(10508,71635,30,31,0,1,1),
(10813,71635,30,31,0,1,1),
(11496,71635,30,31,0,1,1),
(11520,71635,30,31,0,1,1),
(12201,71635,30,31,0,1,1),
(12258,71635,30,31,0,1,1),
(17377,71635,30,31,0,1,1),
(17977,71635,30,31,0,1,1),
(18344,71635,30,31,0,1,1),
(24664,71635,30,31,0,1,1),
(26794,71635,30,31,0,1,1),
(28923,71635,30,31,0,1,1),
(36658,71635,30,31,0,1,1),
(39732,71635,30,31,0,1,1);
DELETE FROM `gameobject_loot_template` WHERE `item` = 71635;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(191349,71635,30,31,0,1,1),
(210025,71635,30,31,0,1,1);

-- [SQL] Quests - Darkmoon Monthly: An Exotic Egg fixed
DELETE FROM `creature_loot_template` WHERE `item` = 71636;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(3654,71636,30,31,0,1,1),
(4829,71636,30,31,0,1,1),
(7273,71636,30,31,0,1,1),
(7355,71636,30,31,0,1,1),
(9156,71636,30,31,0,1,1),
(10437,71636,30,31,0,1,1),
(10596,71636,30,31,0,1,1),
(13596,71636,30,31,0,1,1),
(17881,71636,30,31,0,1,1),
(18096,71636,30,31,0,1,1),
(18105,71636,30,31,0,1,1),
(20912,71636,30,31,0,1,1),
(26693,71636,30,31,0,1,1),
(26723,71636,30,31,0,1,1),
(27483,71636,30,31,0,1,1),
(29120,71636,30,31,0,1,1),
(31134,71636,30,31,0,1,1),
(40586,71636,30,31,0,1,1),
(43614,71636,30,31,0,1,1);
DELETE FROM `gameobject_loot_template` WHERE `item` = 71636;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(185168,71636,30,31,0,1,1),
(209547,71636,30,31,0,1,1);
DELETE FROM `creature_involvedrelation` WHERE `quest` = 29444;
INSERT INTO `creature_involvedrelation` (`id`, `quest`) VALUES
(14829, 29444);
UPDATE `creature_template` SET `npcflag` = `npcflag`|2 WHERE `entry` = 14829;

-- [SQL] Quests - Darkmoon Monthly: An Intriguing Grimoire fixed
DELETE FROM `creature_loot_template` WHERE `item` = 71637;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(1853,71637,30,31,0,1,1),
(3671,71637,30,31,0,1,1),
(4421,71637,30,31,0,1,1),
(4543,71637,30,31,0,1,1),
(5710,71637,30,31,0,1,1),
(6487,71637,30,31,0,1,1),
(7795,71637,30,31,0,1,1),
(9019,71637,30,31,0,1,1),
(18373,71637,30,31,0,1,1),
(18732,71637,30,31,0,1,1),
(19220,71637,30,31,0,1,1),
(26530,71637,30,31,0,1,1),
(26631,71637,30,31,0,1,1),
(29310,71637,30,31,0,1,1),
(39425,71637,30,31,0,1,1),
(46964,71637,30,31,0,1,1),
(54938,71637,30,31,0,1,1);
DELETE FROM `creature_involvedrelation` WHERE `quest` = 29445;
INSERT INTO `creature_involvedrelation` (`id`, `quest`) VALUES
(14822, 29445);
UPDATE `creature_template` SET `npcflag` = `npcflag`|2 WHERE `entry` = 14822;

-- [SQL] Quests - Darkmoon Monthly: A Wondrous Weapon fixed
DELETE FROM `creature_loot_template` WHERE `item` = 71638;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(2748,71638,30,31,0,1,1),
(3975,71638,30,31,0,1,1),
(4420,71638,30,31,0,1,1),
(7800,71638,30,31,0,1,1),
(9568,71638,30,31,0,1,1),
(10363,71638,30,31,0,1,1),
(11486,71638,30,31,0,1,1),
(12236,71638,30,31,0,1,1),
(27975,71638,30,31,0,1,1),
(29306,71638,30,31,0,1,1),
(29308,71638,30,31,0,1,1),
(39698,71638,30,31,0,1,1),
(40177,71638,30,31,0,1,1),
(44577,71638,30,31,0,1,1),
(45412,71638,30,31,0,1,1),
(46383,71638,30,31,0,1,1),
(54968,71638,30,31,0,1,1);
DELETE FROM `gameobject_loot_template` WHERE `item` = 71638;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(201710,71638,30,31,0,1,1),
(209547,71638,30,31,0,1,1),
(142184,71638,30,31,0,1,1),
(209541,71638,30,31,0,1,1);

-- [SQL] Quests - Darkmoon Monthly: The Master Strategist fixed
DELETE FROM `creature_loot_template` WHERE `item` = 71715;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(4278,71715,8,31,0,1,1),
(39625,71715,8,31,0,1,1),
(40765,71715,8,31,0,1,1),
(43214,71715,8,31,0,1,1),
(43612,71715,8,31,0,1,1),
(43878,71715,8,31,0,1,1),
(54938,71715,8,31,0,1,1);
DELETE FROM `gameobject_loot_template` WHERE `item` IN (71715, 71716, 71951, 71952, 71953);
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(209541,71715,8,31,0,1,1),
(209547,71715,8,31,0,1,1);
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = 14847;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 14847 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(14847, 0, 0, 0, 1, 0, 100, 0, 2000, 7000, 40000, 50000, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Professor Thaddeus Paleo - OOC - Say Random Line 0");
DELETE FROM `creature_text` WHERE `entry` = 14847;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(14847,0,0,"Come speak with me if you have any Darkmoon Faire Cards.",12,0,100,0,0,0,"Professor Thaddeus Paleo"),
(14847,0,1,"Darkmoon decks! Turn them in here!",12,0,100,0,0,0,"Professor Thaddeus Paleo"),
(14847,0,2,"Have you any Darkmoon Faire cards? Come speak with me to learn more about them if you dare!",12,0,100,0,0,0,"Professor Thaddeus Paleo");
DELETE FROM `creature` WHERE `id` = 14847 AND `map` = 974;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(48761, 14847, 974, 1, 0, 0, 1, -4078.16, 6304.44, 13.202, 0.785398, 120, 0, 0, 2440, 0, 0, 0, 0, 0);
DELETE FROM `game_event_creature` WHERE `guid` = 48761;
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(75, 48761);

-- [SQL] Quests - Darkmoon Monthly: Tools of Divination fixed
DELETE FROM `creature_loot_template` WHERE `item` = 71716;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(53691,71716,100,31,0,1,1),
(53979,71716,100,31,0,1,1),
(54079,71716,100,31,0,1,1),
(54080,71716,100,31,0,1,1),
(55265,71716,100,31,0,1,1),
(57409,71716,100,31,0,1,1),
(57771,71716,100,31,0,1,1),
(57772,71716,100,31,0,1,1);

-- [SQL] Quests - Darkmoon PvP Monthly: A Captured Banner fixed
DELETE FROM `creature_loot_template` WHERE `item` = 71951;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(1,71951,1,31,0,1,1);

-- [SQL] Quests - Darkmoon PvP Monthly: The Enemy's Insignia fixed
DELETE FROM `creature_loot_template` WHERE `item` = 71952;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(1,71952,1,31,0,1,1);

-- [SQL] Quests - Darkmoon PvP Monthly: A Captured Banner fixed
-- [SQL] Achievements - Darkmoon Despoiler fixed
-- [SQL] PvP Achievements - Darkmoon Defender fixed
DELETE FROM `creature_loot_template` WHERE `item` = 71953;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(1,71953,1,31,0,1,1);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 1 AND `SourceEntry` IN (71951, 71952, 71953);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(1,1,71951,0,0,2,0,71634,1,0,0,0,0,"","Darkmoon PvP Monthly quest loot from BG corpses requires Darkmoon Adventurer's Guide"),
(1,1,71952,0,0,2,0,71634,1,0,0,0,0,"","Darkmoon PvP Monthly quest loot from BG corpses requires Darkmoon Adventurer's Guide"),
(1,1,71953,0,0,2,0,71634,1,0,0,0,0,"","Darkmoon PvP Monthly quest loot from BG corpses requires Darkmoon Adventurer's Guide");