DELETE FROM `creature_template` WHERE `entry` IN (157000, 157001);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `modelid1`, `modelid2`, `modelid3`, `modelid4`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `rank`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `trainer_type`, `trainer_spell`, `trainer_class`, `trainer_race`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `resistance1`, `resistance2`, `resistance3`, `resistance4`, `resistance5`, `resistance6`, `spell1`, `spell2`, `spell3`, `spell4`, `spell5`, `spell6`, `spell7`, `spell8`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `InhabitType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `ExperienceModifier`, `RacialLeader`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `movementId`, `RegenHealth`, `mechanic_immune_mask`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(157000, 0, 0, 0, 0, 0, 13369, 0, 0, 0, "Bad Santa", '', '', 0, 88, 88, 3, 14, 0, 1.08, 1.4, 8, 3, 0, 1710, 1881, 1, 1, 1, 512, 2048, 0, 0, 0, 0, 0, 0, 7, 4, 157000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 3, 1, 1480, 1, 1, 80, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 646004735, 256 | 4194304, "boss_evil_santa", 0),
(157001, 0, 0, 0, 0, 0, 18802, 18803, 0, 0, "Enslaved Elf", '', '', 0, 85, 85, 3, 14, 0, 1.08, 1.14286, 0.5, 1, 0, 1710, 1881, 1, 1, 1, 512, 2048, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 3, 1, 200, 1, 1, 20, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 64, "npc_evil_santa_elf", 0);

DELETE FROM `creature_template_aura` WHERE `entry` = 157000;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(157000, 28531),
(157000, 61400);

DELETE FROM `creature_text` WHERE `entry` IN (157000, 157001);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(157000, 0, 0, "Time to open your presents.", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157000, 1, 0, "You must try harder than that, you barely touched me.", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157000, 2, 0, "Hohoho! Let it snow!", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157000, 3, 0, "It's cold.. Time to snuggle up!'", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157000, 4, 0, "I shall light my fireplace with your bones after we are done.", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157000, 5, 0, "Here goes my final present to you all.", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157000, 6, 0, "You need to chill!", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157000, 7, 0, "No presents to you.. All!", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157000, 8, 0, "Get to work!", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157000, 8, 1, "Send him his presents.", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157000, 8, 2, "Kill him, you lazy Elf.", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157000, 8, 3, "Kill them and you might live to see another winter!", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157000, 8, 4, "%s kicks the poor elf.", 16, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157001, 0, 0, "I'm not even getting paid for this!", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157001, 0, 1, "I should be in my workshop, not out here killing people!", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157001, 0, 2, "We do all the work and he takes all the credit!", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157001, 0, 3, "Find someone else to die for you, Santa!", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157001, 0, 4, "I'm so taking my reindeer and moving to Northrend!", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa"),
(157001, 0, 5, "And I thought staying over Christmas and making hats was bad!", 14, 0, 100, 0, 0, 0, 0, 0, "Bad Santa");

DELETE FROM `game_event` WHERE `eventEntry` = 99;
INSERT INTO `game_event` (`eventEntry`, `start_time`, `end_time`, `occurence`, `length`, `holiday`, `description`, `world_event`, `pvp_only`) VALUES
(99, "2016-12-19 00:00:00", "2017-01-02 23:59:59", 525600, 525600, 0, "Bad Santa", 0, 0);

DELETE FROM `game_event_creature` WHERE `eventEntry` = 99;

DELETE FROM `creature` WHERE `id` = 157000;
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 157000, 1, 1637, 1637, 1, 1, 0, 0, 1483.805, -4414.406, 24.76554, 0.029347, 14400, 0, 0, 18972, 0, 0, 0, 0, 0),
(@GUID + 2, 157000, 0, 1519, 1519, 1, 1, 0, 0, -8887.323, 574.019, 92.702, 0.6888, 14400, 0, 0, 18972, 0, 0, 0, 0, 0);

INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(99, @GUID + 1),
(99, @GUID + 2);

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 157000;
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(157000, 1, 1, 1522.939, -4414.452, 14.959),
(157000, 1, 2, 1562.504, -4426.195, 7.735),
(157000, 2, 1, -8831.797, 624.089, 93.872),
(157000, 2, 2, -8837.928, 634.455, 94.571);

DELETE FROM `creature_loot_template` WHERE `Entry` = 157000;
INSERT INTO `creature_loot_template` (`Entry`,`Item`,`Reference`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(157000, 3857, 0, 100, 0, 1, 0, 1, 1, "Bad Santa"),
(157000, 34087, 0, 20, 0, 1, 0, 1, 1, "Bad Santa"),
(157000, 21525, 0, 20, 0, 1, 0, 1, 1, "Bad Santa"),
(157000, 34085, 0, 20, 0, 1, 0, 1, 1, "Bad Santa"),
(157000, 21524, 0, 100, 0, 1, 0, 1, 1, "Bad Santa"),
(157000, 34086, 0, 20, 0, 1, 0, 1, 1, "Bad Santa"),
(157000, 49285, 0, 2, 0, 1, 0, 1, 1, "Bad Santa"),
(157000, 44151, 0, 2, 0, 1, 0, 1, 1, "Bad Santa"),
(157000, 37719, 0, 2, 0, 1, 0, 1, 1, "Bad Santa");
