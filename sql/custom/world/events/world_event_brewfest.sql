DELETE FROM `spell_script_names` WHERE `spell_id` IN (42924, 42992, 42993, 42994, 43052, 43259, 43260, 43261, 43262, 43310, 43332, 43450, 43714, 43876);
INSERT INTO `spell_script_names` VALUES
(42924, "spell_brewfest_giddyup"),
(42992, "spell_brewfest_ram"),
(42993, "spell_brewfest_ram"),
(42994, "spell_brewfest_ram"),
(43052, "spell_brewfest_ram_fatigue"),
(43259, "spell_brewfest_barker_bunny"),
(43260, "spell_brewfest_barker_bunny"),
(43261, "spell_brewfest_barker_bunny"),
(43262, "spell_brewfest_barker_bunny"),
(43310, "spell_brewfest_ram"),
(43332, "spell_brewfest_exhausted_ram"),
(43450, "spell_brewfest_apple_trap"),
(43714, "spell_brewfest_relay_race_intro_force_player_to_throw"),
(43876, "spell_brewfest_dismount_ram");

DELETE FROM `npc_vendor` WHERE `entry` IN (27806, 27478, 27489, 27820) AND `item` IN (37488, 37489, 37490, 37491, 37492, 37493, 37494, 37495, 37496, 37497, 37498, 35720);

SET @GUID1 = (SELECT `guid` FROM `creature` WHERE `id` = 27806 LIMIT 1);
SET @GUID2 = (SELECT `guid` FROM `creature` WHERE `id` = 27478 LIMIT 1);
SET @GUID3 = (SELECT `guid` FROM `creature` WHERE `id` = 27489 LIMIT 1);
SET @GUID4 = (SELECT `guid` FROM `creature` WHERE `id` = 27820 LIMIT 1);

DELETE FROM `game_event_npc_vendor` WHERE `item` IN (37488, 37489, 37490, 37491, 37492, 37493, 37494, 37495, 37496, 37497, 37498, 35720);
INSERT INTO `game_event_npc_vendor` (`eventEntry`, `guid`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(37, @GUID1, 0, 37488, 0, 0, 0),
(37, @GUID2, 0, 37488, 0, 0, 0),
(37, @GUID3, 0, 37488, 0, 0, 0),
(37, @GUID4, 0, 37488, 0, 0, 0),
(38, @GUID1, 0, 37489, 0, 0, 0),
(38, @GUID2, 0, 37489, 0, 0, 0),
(38, @GUID3, 0, 37489, 0, 0, 0),
(38, @GUID4, 0, 37489, 0, 0, 0),
(39, @GUID1, 0, 37490, 0, 0, 0),
(39, @GUID2, 0, 37490, 0, 0, 0),
(39, @GUID3, 0, 37490, 0, 0, 0),
(39, @GUID4, 0, 37490, 0, 0, 0),
(40, @GUID1, 0, 37491, 0, 0, 0),
(40, @GUID2, 0, 37491, 0, 0, 0),
(40, @GUID3, 0, 37491, 0, 0, 0),
(40, @GUID4, 0, 37491, 0, 0, 0),
(41, @GUID1, 0, 37492, 0, 0, 0),
(41, @GUID2, 0, 37492, 0, 0, 0),
(41, @GUID3, 0, 37492, 0, 0, 0),
(41, @GUID4, 0, 37492, 0, 0, 0),
(42, @GUID1, 0, 37493, 0, 0, 0),
(42, @GUID2, 0, 37493, 0, 0, 0),
(42, @GUID3, 0, 37493, 0, 0, 0),
(42, @GUID4, 0, 37493, 0, 0, 0),
(43, @GUID1, 0, 37494, 0, 0, 0),
(43, @GUID2, 0, 37494, 0, 0, 0),
(43, @GUID3, 0, 37494, 0, 0, 0),
(43, @GUID4, 0, 37494, 0, 0, 0),
(44, @GUID1, 0, 37495, 0, 0, 0),
(44, @GUID2, 0, 37495, 0, 0, 0),
(44, @GUID3, 0, 37495, 0, 0, 0),
(44, @GUID4, 0, 37495, 0, 0, 0),
(45, @GUID1, 0, 37496, 0, 0, 0),
(45, @GUID2, 0, 37496, 0, 0, 0),
(45, @GUID3, 0, 37496, 0, 0, 0),
(45, @GUID4, 0, 37496, 0, 0, 0),
(34, @GUID1, 0, 37497, 0, 0, 0),
(34, @GUID2, 0, 37497, 0, 0, 0),
(34, @GUID3, 0, 37497, 0, 0, 0),
(34, @GUID4, 0, 37497, 0, 0, 0),
(35, @GUID1, 0, 37498, 0, 0, 0),
(35, @GUID2, 0, 37498, 0, 0, 0),
(35, @GUID3, 0, 37498, 0, 0, 0),
(35, @GUID4, 0, 37498, 0, 0, 0),
(36, @GUID1, 0, 35720, 0, 0, 0),
(36, @GUID2, 0, 35720, 0, 0, 0),
(36, @GUID3, 0, 35720, 0, 0, 0),
(36, @GUID4, 0, 35720, 0, 0, 0);

DELETE FROM `creature` WHERE `id` IN (23872, 23795, 26719);
DELETE FROM `game_event_creature` WHERE `guid` NOT IN (SELECT `guid` FROM `creature`);
SET @GUID = (SELECT MAX(`guid`) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID + 1, 23872, 230, 1584, 1584, 1, 1, 0, 0, 893.772, -128.235, -49.743, 5.252850, 86400, 0, 0, 0, 0, 2, 0, 0, 0),
(@GUID + 2, 23795, 230, 1584, 1584, 1, 1, 0, 0, 896.785, -130.704, -49.746, 3.029932, 86400, 0, 0, 0, 0, 0, 0, 0, 0),
(@GUID + 3, 23795, 230, 1584, 1584, 1, 1, 0, 0, 895.722, -132.180, -49.747, 2.335357, 86400, 0, 0, 0, 0, 0, 0, 0, 0),
(@GUID + 4, 23795, 230, 1584, 1584, 1, 1, 0, 0, 894.013, -133.375, -49.748, 2.603845, 86400, 0, 0, 0, 0, 0, 0, 0, 0);

INSERT INTO `game_event_creature` VALUES
(24, @GUID + 1),
(24, @GUID + 2),
(24, @GUID + 3),
(24, @GUID + 4);

DELETE FROM `waypoint_data` WHERE `id` = @GUID + 1;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@GUID + 1, 1, 888.499, -131.240, -49.743, 0, 0, 0, 0, 100),
(@GUID + 1, 2, 893.772, -128.235, -49.743, 5.252850, 0, 8000, 0, 100);

DELETE FROM `creature_path` WHERE `guid` = @GUID + 1;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@GUID + 1, @GUID + 1);

DELETE FROM `creature_text` WHERE `entry` IN (23872, 23795);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(23872, 0, 0, "This is an insult! An affront! They deny us participation in time-honored dwarven traditions!", 12, 0, 100, 1, 0, 0, 22376, 0, "Coren Direbrew"),
(23872, 1, 0, "Are we going to hide in our mountain and let those swill-peddlers have their little shindig without us?!", 12, 0, 100, 1, 0, 0, 22388, 0, "Coren Direbrew"),
(23872, 2, 0, "DAMN RIGHT! We'll show 'em why you don't cross the Dark Iron dwarves!", 12, 0, 100, 1, 0, 0, 22389, 0, "Coren Direbrew"),
(23795, 0, 0, "No way!", 12, 0, 100, 1, 0, 0, 22397, 0, "Dark Iron Antagonist"),
(23795, 0, 1, "Not on your life!", 12, 0, 100, 1, 0, 0, 22398, 0, "Dark Iron Antagonist"),
(23795, 0, 2, "NO!", 12, 0, 100, 1, 0, 0, 22399, 0, "Dark Iron Antagonist"),
(23795, 1, 0, "Yeah!", 12, 0, 100, 1, 0, 0, 22393, 0, "Dark Iron Antagonist"),
(23795, 1, 1, "Right!", 12, 0, 100, 1, 0, 0, 22394, 0, "Dark Iron Antagonist"),
(23795, 1, 2, "You said it!", 12, 0, 100, 1, 0, 0, 22395, 0, "Dark Iron Antagonist"),
(23795, 1, 3, "Damn straight!", 12, 0, 100, 1, 0, 0, 22396, 0, "Dark Iron Antagonist");

UPDATE `creature_template` SET `AIName` = '', `minlevel` = 85, `maxlevel` = 85, `ScriptName` = "npc_coren_direbrew", `unit_flags` = 512 WHERE `entry` = 23872;
UPDATE `creature_template` SET `AIName` = '', `minlevel` = 85, `maxlevel` = 85, `ScriptName` = "npc_direbrew_brewmaidens", `unit_flags` = 512 WHERE `entry` IN (26764, 26822);
UPDATE `creature_template` SET `faction` = 14, `minlevel` = 85, `maxlevel` = 85, `unit_flags` = 512 WHERE `entry` = 26776;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85,`unit_flags` = 512 WHERE `entry` = 23795;
UPDATE `gameobject_template` SET `ScriptName` = "go_mole_machine_minion_summoner" WHERE `entry` = 188508;

DELETE FROM `item_loot_template` WHERE `entry` = 54535;
INSERT INTO `item_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(54535, 49426, 0, 100, 0, 1, 1, 2, 2, ''),
(54535, 33977, 0, 3, 0, 1, 0, 1, 1, ''),
(54535, 37828, 0, 3, 0, 1, 0, 1, 1, ''),
(54535, 49120, 0, 1, 0, 1, 0, 1, 1, ''),
(54535, 37863, 0, 7, 0, 1, 0, 1, 1, ''),
(54535, 48663, 0, 1, 0, 1, 0, 1, 1, '');

UPDATE `item_template` SET `spellid_2` = 0, `spelltrigger_2` = 0 WHERE `entry` = 36748;

DELETE FROM `spell_script_names` WHERE `spell_id` IN (47333, 47339);
INSERT INTO `spell_script_names` VALUES
(47333, "spell_send_first_mug"),
(47339, "spell_send_second_mug");

-- Down With the Dark Iron
/*Dark Iron Attack

23808 - [DND] Brewfest Keg Move to Target
24766 - [DND] Brewfest Face Me Bunny
24109 - [DND] Brewfest Target Dummy Move To Target
23894 - [DND] Brewfest Dark Iron Spawn Bunny
23703 - [DND] Brewfest Dark Iron Event Generator

188508 - Dark Iron Mole Machine (Minion Summoner)

42676 - Holiday - Brewfest - Dark Iron Knockback Aura

Full horde video	http://www.wegame.com/watch/world-of-warcraft-brewfest-dailies-part-1-horde-dark-iron-attack-part-3/
Proof of despawn	http://www.wegame.com/watch/brewfest-after-a-dark-iron-dwarf-attack/

*/
-- -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
-- Misc.
DELETE FROM `gameobject` WHERE `id`=186881; -- Dark Iron Sabotage Plans were used for the event in 2007
UPDATE `creature_template` SET `unit_flags`=`unit_flags`|256 WHERE `entry`=23706; -- Gordok Festive Keg
UPDATE `creature_model_info` SET `BoundingRadius`=0.9,`CombatReach`=1.8,`Gender`=2 WHERE `DisplayID`=24860; -- Gordok Festive Keg
DELETE FROM `creature_template_bytes` WHERE `entry` IN (23702,23700,23706,24373,24372); -- Festive Kegs
DELETE FROM `creature_template_aura` WHERE `entry` IN (23702,23700,23706,24373,24372); -- Festive Kegs
DELETE FROM `creature_template_emote` WHERE `entry` IN (23702,23700,23706,24373,24372); -- Festive Kegs
DELETE FROM `creature_template_mount` WHERE `entry` IN (23702,23700,23706,24373,24372); -- Festive Kegs

-- Brewfest - Attack Keg can only target kegs
DELETE FROM `conditions` WHERE `SourceEntry` IN (42393) AND `ConditionValue2` IN (23702,23700,23706,24373,24372);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,42393,1,31,3,23702,0,0,'',"Spell Brewfest - Attack Keg can only be cast at Thunderbrew Festive Keg"),
(13,1,42393,2,31,3,23700,0,0,'',"Spell Brewfest - Attack Keg can only be cast at Barleybrew Festive Keg"),
(13,1,42393,3,31,3,23706,0,0,'',"Spell Brewfest - Attack Keg can only be cast at Gordok Festive Keg"),
(13,1,42393,4,31,3,24373,0,0,'',"Spell Brewfest - Attack Keg can only be cast at T'chalis's Festive Keg"),
(13,1,42393,5,31,3,24372,0,0,'',"Spell Brewfest - Attack Keg can only be cast at Drohn's Festive Keg");

-- Holiday - Brewfest - Dark Iron Knockback Target Test
-- DELETE FROM `spell_script_names` WHERE `spell_id`=42674;
-- INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
-- (42674,'spell_gen_dark_iron_knockback_test');

-- Brewfest - Dark Iron Knockback
DELETE FROM `conditions` WHERE `SourceEntry`=42299 AND `ConditionValue2`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,3,42299,0,31,4,0,0,0,'',"Spell Brewfest - Dark Iron Knockback can only be cast at players");

DELETE FROM `creature` WHERE `id` IN (23703, 24536, 23702, 23700, 23706, 24373, 24372);
SET @GUID = (SELECT MAX(`guid`) FROM `creature`) + 1;
-- Spawn [DND] Brewfest Dark Iron Event Generator and Dark Iron Herald
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@GUID+0,23703,0,1,1,1,1,0,0, -5152.3, -603.529, 398.356, 2.50732,300,0,0,37800,0,0,0,0,0),
(@GUID+2,24536,0,1,1,1,1,0,0, -5152.3, -603.529, 398.356, 2.50732,300,0,0,37800,0,0,0,0,0),
(@GUID+3,23703,1,14,1296,1,1,0,0, 1197.6, -4293.571, 21.243, 5.20232,300,0,0,37800,0,0,0,0,0),
(@GUID+1,24536,1,14,1296,1,1,0,0, 1197.6, -4293.571, 21.243, 5.20232,300,0,0,37800,0,0,0,0,0);

-- Fix the equipment templates of the brewers
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (23684,23683,23685,24493,24492);
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`) VALUES
(23684,1,33161,33161,0),
(23683,1,33161,33161,0),
(23685,1,33161,33161,0),
(24493,1,33161,33161,0),
(24492,1,33161,33161,0);

-- Update the templates for the Brewmaidens (the golden mugs)
UPDATE `creature` SET `equipment_id`=1 WHERE `id` IN (23684,23683,23685,24493,24492);

-- Make the Event Generator spawns only spawn if Brewfest is active
DELETE FROM `game_event_creature` WHERE `eventEntry` = 24 AND `guid` IN (@GUID+0, @GUID+1, @GUID+2, @GUID+3);
INSERT INTO `game_event_creature` (`eventEntry`,`guid`) VALUES
(24, @GUID+0),
(24, @GUID+2),
(24, @GUID+1),
(24, @GUID+3);

-- Make the Dark Iron Mole Machine Wreckage give the quests
DELETE FROM `gameobject_queststarter` WHERE `id` IN (189990,189989);
INSERT INTO `gameobject_queststarter` (`id`,`quest`) VALUES
(189990,12192), -- Horde
(189989,12020); -- Alliance

-- Add aura 'Brewfest - Dark Iron Attack - Keg Marker' to Thunderbrew/Barleybrew/Gordok/T'chalis's/Drohn's Festive Keg
INSERT INTO `creature_template_aura` VALUES
(23702,42761),
(23700,42761),
(23706,42761),
(24373,42761),
(24372,42761);

-- Brewfest Chick Chucks Mug should also add an Complimentary Brewfest Sampler
DELETE FROM `spell_linked_spell` WHERE `spell_trigger`=42535 AND `spell_effect`=42518;
INSERT INTO `spell_linked_spell` (`spell_trigger`,`spell_effect`,`type`,`comment`) VALUES
(42535,42518,1,'Brewfest Chick Chucks Mug should also add an Complimentary Brewfest Sampler');

-- Add Dark Iron Guzzler's equipment template (taken from sniff)
DELETE FROM `creature_equip_template` WHERE `CreatureID`=23709;
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`) VALUES
(23709,1,33125,0,0);

-- Add aura 'Holiday - Brewfest - Dark Iron Knockback Target Test' to Dark Iron Guzzler
DELETE FROM `creature_template_aura` WHERE `entry`=23709;
INSERT INTO `creature_template_aura` VALUES
(23709,42676);

-- Drunken Master & Dark Iron Retreat
DELETE FROM `conditions` WHERE `SourceEntry` IN (42695,42794,42341,43563, 42696) AND `SourceTypeOrReferenceId` IN (13);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,3,42695,0,31,3,23709,0,0,'',"Spell Holiday - Brewfest - Dark Iron Knock-down Power-up can only be cast at Dark Iron Guzzler"),
(13,1,42794,0,31,3,23709,0,0,'',"Spell Holiday - Brewfest - Random Mug Fling can only be cast at Dark Iron Guzzler"),
(13,1,42341,0,31,3,23709,0,0,'',"Spell Dark Iron Retreat can only be cast at Dark Iron Guzzler"),
(13,3,43563,0,31,4,0,0,0,'',"Mole Machine Spawn can only be cast at Players"),
(13,3,42696,0,31,4,0,0,0,'',"Drunken Master can only be cast at Players");

-- Insert missing object template for spell Drunken Master
DELETE FROM `gameobject_template` WHERE `entry` = 186471;
INSERT INTO `gameobject_template` (`entry`,`type`,`displayId`,`name`,`IconName`,`castBarCaption`,`unk1`,`faction`,`flags`,`size`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`data0`,`data1`,`data2`,`data3`,`data4`,`data5`,`data6`,`data7`,`data8`,`data9`,`data10`,`data11`,`data12`,`data13`,`data14`,`data15`,`data16`,`data17`,`data18`,`data19`,`data20`,`data21`,`data22`,`data23`,`AIName`,`ScriptName`) VALUES
(186471,6,6371,'Super Brew Stein','','','',35,0,3,0,0,0,0,0,0,0,0,8,42696,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','go_brewfest_super_brew_stein');

-- Insert missing triggered objectsummons - they dissapear through another object which makes the despawn animation
DELETE FROM `gameobject_template` WHERE `entry` IN (202401,186462);
INSERT INTO `gameobject_template` (`entry`,`type`,`displayId`,`name`,`IconName`,`castBarCaption`,`unk1`,`faction`,`flags`,`size`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`data0`,`data1`,`data2`,`data3`,`data4`,`data5`,`data6`,`data7`,`data8`,`data9`,`data10`,`data11`,`data12`,`data13`,`data14`,`data15`,`data16`,`data17`,`data18`,`data19`,`data20`,`data21`,`data22`,`data23`,`AIName`,`ScriptName`) VALUES
(202401,1,7510,'Dark Iron Mole Machine','','','',0,0,1,0,0,0,0,0,0,1,95,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','go_brewfest_mole_machine'), -- Retreat and big version
(186462,1,7510,'Dark Iron Mole Machine','','','',0,0,0.6,0,0,0,0,0,0,1,95,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','go_brewfest_mole_machine');
UPDATE `gameobject_template` SET `ScriptName` = "go_brewfest_mole_machine" WHERE `entry` IN (186685);

-- [Q] [A/H] This One Time, When I Was Drunk...
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `id` = 12020;

-- [DND] Brewfest Dark Iron Event Generator
SET @ENTRY := 23703;
UPDATE `creature_template` SET `AIName` = '', `flags_extra` = `flags_extra` | 128, `ScriptName` = "npc_dark_iron_event_generator" WHERE `entry` = @ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-(@GUID+0),-(@GUID+3),@ENTRY*100,@ENTRY*100+1,@ENTRY*100+2,@ENTRY*100+3);

-- [DND] Brewfest Dark Iron Spawn Bunny
UPDATE `creature_template` SET `faction` = 14, `AIName` = '', `flags_extra` = `flags_extra` | 128 WHERE `entry` = 23894;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (23894,23894100);

-- Dark Iron Herald
UPDATE `creature_template` SET `AIName`= '', `modelid1`= 16925, `flags_extra` = `flags_extra` | 128 WHERE `entry` = 24536;

-- Text
DELETE FROM `creature_text` WHERE `entry`=@ENTRY;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY,0,0,"No one expects the Dark Iron dwarves!",14,0,100,0,0,11832,"Dark Iron Herald"), -- This is where we play the sound

(@ENTRY,1,0,"We'll drink yer stout and lager,$BDrain all the pints and kegs!$BWe'll drink and brawl and brawl and drink,$B'til we can't feel our legs!",12,0,100,0,0,0,"Dark Iron Herald"),
(@ENTRY,1,1,"So lift a mug to Coren,$BAnd Hurley Blackbreath too!$BThis drink is weak, without much kick,$BBut oi! At least it's brew!",12,0,100,0,0,0,"Dark Iron Herald"),
(@ENTRY,1,2,"And when the brew's all missin'$BTa Shadowforge we'll hop,$BA bitter toast ta Ragnaros...$B... but bring him not a drop!",12,0,100,0,0,0,"Dark Iron Herald"),
(@ENTRY,1,3,"Oh, we're from Blackrock Mountain,$BWe've come ta drink yer brew!$BDark Iron dwarves, they do not lie,$BAnd so yeh know it's true!",12,0,100,0,0,0,"Dark Iron Herald"),
(@ENTRY,1,4,"Yeh will not try our bitter,$BYeh will not serve our ale!$BBut have Brewfest without our lot?$BJust try it, and ye'll fail!",12,0,100,0,0,0,"Dark Iron Herald"),
(@ENTRY,2,0,"RETREAT! We've taken a beating and had 0 casualties! We can't keep taking these losses! FALL BACK!!",14,0,100,0,0,0,"Dark Iron Herald"),
(@ENTRY,3,0,"We did it boys! Now back to the Grim Guzzler and we'll drink to the 0 that were injured!!",14,0,100,0,0,0,"Dark Iron Herald");

-- Dark Iron Guzzler
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_dark_iron_guzzler', `unit_flags` = 33024 WHERE `entry` = 23709;
-- Text
DELETE FROM `creature_text` WHERE `entry` = 23709;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(23709,0,0,"Did someone say 'Free Brew'?",12,0,20,0,0,0,"Dark Iron Guzzler"),
(23709,0,1,"DRINK! BRAWL! DRINK! BRAWL!",12,0,100,0,0,0,"Dark Iron Guzzler"),
(23709,0,2,"Drink it all boys!",12,0,50,0,0,0,"Dark Iron Guzzler"),
(23709,0,3,"It's not a party without some crashers!",12,0,30,0,0,0,"Dark Iron Guzzler");

-- Festive Keg (creatures)
-- The unit_flags are taken from sniffs
SET @ENTRY1 := 23702; -- Thunderbrew Festive Keg
SET @ENTRY2 := 23700; -- Barleybrew Festive Keg
SET @ENTRY3 := 23706; -- Gordok Festive Keg
SET @ENTRY4 := 24373; -- T'chalis's Festive Keg
SET @ENTRY5 := 24372; -- Drohn's Festive Keg
UPDATE `creature_template` SET `AIName` = '', `unit_flags` = `unit_flags` | 256, `RegenHealth` = 0 WHERE `entry` IN (@ENTRY1, @ENTRY2, @ENTRY3, @ENTRY4, @ENTRY5);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY1, @ENTRY2, @ENTRY3, @ENTRY4, @ENTRY5);

-- Festive Keg SAI (gameobjects)
SET @ENTRY1 := 186184;
SET @ENTRY2 := 186189;
SET @ENTRY3 := 186185;
SET @ENTRY4 := 186187;
SET @ENTRY5 := 186186;
UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` IN (@ENTRY1, @ENTRY2, @ENTRY3, @ENTRY4, @ENTRY5);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY1, @ENTRY2, @ENTRY3, @ENTRY4, @ENTRY5);

-- Brewfest Reveler SAI
SET @ENTRY := 24484;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_brewfest_reveler" WHERE `entry`=@ENTRY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY,@ENTRY*100,@ENTRY*100+1); -- We are adding new lines so don't remove complete SAI
-- Text
DELETE FROM `creature_text` WHERE `entry`=@ENTRY;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY,0,0,"Dark Iron dwarves!",12,0,100,0,0,0,"Brewfest Reveler"),
(@ENTRY,0,1,"Run! It's the Dark Iron dwarves!",12,0,100,0,0,0,"Brewfest Reveler"),
(@ENTRY,0,2,"They're after the beer!",12,0,100,0,0,0,"Brewfest Reveler"),
(@ENTRY,0,3,"Someone has to save the beer!",12,0,100,0,0,0,"Brewfest Reveler"),
(@ENTRY,0,4,"If you value your beer, run for it!",12,0,100,0,0,0,"Brewfest Reveler");
-- Waypoints
DELETE FROM `waypoints` WHERE `entry` IN (@ENTRY,@ENTRY*10);

-- Gordok Brew Barker SAI
SET @ENTRY := 23685;
SET @SPELL_DRINK := 42518;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-88864,-88955,@ENTRY);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
-- Dun Morogh version
(-88864,0,0,0,22,0,100,0,101,5000,5000,0,11,@SPELL_DRINK,2,0,0,0,0,7,0,0,0,0,0,0,0,"Gordok Brew Barker - Emote Receive 'Wave' - Cast Create Complimentary Brewfest Sampler"),
(-88864,0,1,0,1,0,100,0,30000,45000,180000,240000,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"Gordok Brew Barker - Out of Combat - Yell Line 0 (random)"),
(-88864,0,2,0,38,0,100,0,3,3,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Gordok Brew Barker - On Data Set - Set Phase 1"),
(-88864,0,3,0,1,1,100,0,25000,45000,45000,50000,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"Gordok Brew Barker - Out of Combat - Say Line 2 (random) (P1)"),
(-88864,0,4,0,1,1,100,1,3,3,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Gordok Brew Barker - Out of Combat - Yell Line 1 (P1)"),
(-88864,0,5,0,52,1,100,0,1,@ENTRY,0,0,50,186471,15,0,0,0,0,8,0,0,0,-5149.791992,-590.198792,397.323730,4.39,"Gordok Brew Barker - On Text Over - Summon Super Brew Stein Trap (P1)"),
(-88864,0,6,0,38,0,100,0,4,4,0,0,22,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Gordok Brew Barker - On Data Set - Set Phase 0"), -- Event is over, so set phase 0

-- Durotar version
(-88955,0,0,0,22,0,100,0,101,5000,5000,0,11,@SPELL_DRINK,2,0,0,0,0,7,0,0,0,0,0,0,0,"Gordok Brew Barker - Emote Receive 'Wave' - Cast Create Complimentary Brewfest Sampler"),
(-88955,0,1,0,1,0,100,0,30000,45000,180000,240000,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"Gordok Brew Barker - Out of Combat - Yell Line 0 (random)"),
(-88955,0,2,0,38,0,100,0,3,3,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Gordok Brew Barker - On Data Set - Set Phase 1"),
(-88955,0,3,0,1,1,100,0,25000,45000,45000,50000,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"Gordok Brew Barker - Out of Combat - Say Line 2 (random) (P1)"),
(-88955,0,4,0,1,1,100,1,3,3,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Gordok Brew Barker - Out of Combat - Yell Line 1 (P1)"),
(-88955,0,5,0,52,1,100,0,1,@ENTRY,0,0,50,186471,15,0,0,0,0,8,0,0,0,1216.599976,-4284.270020,21.290300,3.787360,"Gordok Brew Barker - On Text Over - Summon Super Brew Stein Trap (P1)"),
(-88955,0,6,0,38,0,100,0,4,4,0,0,22,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Gordok Brew Barker - On Data Set - Set Phase 0"); -- Event is over, so set phase 0
-- Text
DELETE FROM `script_texts` WHERE `entry` BETWEEN -717 AND -719; -- Old entries used in EAI
DELETE FROM `creature_text` WHERE `entry`=@ENTRY;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY,0,0,"YOU TRY DA' BEST, NOW TRY DA' REST! OGRE BREW!",14,0,100,0,0,0,"Gordok Brew Barker"),
(@ENTRY,0,1,"HEY YOU! DRINK OGRE BREWS! MAKE YOU BIG AND STRONG!",14,0,100,0,0,0,"Gordok Brew Barker"),
(@ENTRY,0,2,"YOU WANT DRINK? WE GOT DRINK!",14,0,100,0,0,0,"Gordok Brew Barker"),

(@ENTRY,1,0,"SOMEONE TRY THIS SUPER BREW!",14,0,100,0,0,0,"Gordok Brew Barker");

-- Maeve Barleybrew SAI
SET @ENTRY := 23683;
SET @SPELL_DRINK := 42518;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,22,0,100,0,101,5000,5000,0,11,@SPELL_DRINK,2,0,0,0,0,7,0,0,0,0,0,0,0,"Maeve Barleybrew - Emote Receive 'Wave' - Cast Create Complimentary Brewfest Sampler"),
(@ENTRY,0,1,0,1,0,100,0,30000,45000,180000,240000,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"Maeve Barleybrew - Out of Combat - Yell Line 0 (random)"),

(@ENTRY,0,2,0,38,0,100,0,3,3,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Maeve Barleybrew - On Data Set - Set Phase 1"),
(@ENTRY,0,3,0,1,1,100,0,25000,45000,45000,50000,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"Maeve Barleybrew - Out of Combat - Say Line 2 (random) (P1)"),
(@ENTRY,0,4,0,1,1,100,1,3,3,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Maeve Barleybrew - Out of Combat - Yell Line 1 (P1)"),
(@ENTRY,0,5,0,52,1,100,0,1,@ENTRY,0,0,50,186471,15,0,0,0,0,8,0,0,0,-5161.600586,-611.307861,397.917419,2.39,"Maeve Barleybrew - On Text Over - Summon Super Brew Stein Trap (P1)"),
(@ENTRY,0,6,0,38,0,100,0,4,4,0,0,22,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Maeve Barleybrew - On Data Set - Set Phase 0"); -- Event is over, so set phase 0
-- Text
DELETE FROM `creature_text` WHERE `entry`=@ENTRY;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY,0,0,"Come try our Barleybrew Dark!",12,0,100,0,0,0,"Maeve Barleybrew"),
(@ENTRY,0,1,"Barleybrew, finest brewery in Azeroth!",12,0,100,0,0,0,"Maeve Barleybrew"),
(@ENTRY,0,2,"The Barleybrews have always been leaders in brewery innovation. Check out our newest creation, Barleybrew Clear!",12,0,100,0,0,0,"Maeve Barleybrew"),

(@ENTRY,1,0,"SOMEONE TRY THIS SUPER BREW!",14,0,100,0,0,0,"Maeve Barleybrew"),

(@ENTRY,2,0,"Chug and chuck! Chug and chuck!",12,0,100,0,0,0,"Maeve Barleybrew"),
(@ENTRY,2,1,"Down the free brew and pelt the Guzzlers with your mug!",12,0,100,0,0,0,"Maeve Barleybrew");

-- Ita Thunderbrew SAI
SET @ENTRY := 23684;
SET @SPELL_DRINK := 42518;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,22,0,100,0,101,5000,5000,0,11,@SPELL_DRINK,2,0,0,0,0,7,0,0,0,0,0,0,0,"Ita Thunderbrew - Emote Receive 'Wave' - Cast Create Complimentary Brewfest Sampler"),
(@ENTRY,0,1,0,1,0,100,0,30000,45000,180000,240000,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"Ita Thunderbrew - Out of Combat - Yell Line 0 (random)"),

(@ENTRY,0,2,0,38,0,100,0,3,3,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Ita Thunderbrew - On Data Set - Set Phase 1"),
(@ENTRY,0,3,0,1,1,100,0,10000,35000,45000,50000,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"Ita Thunderbrew - Out of Combat - Say Line 2 (random) (P1)"),
(@ENTRY,0,4,0,1,1,100,1,3,3,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Ita Thunderbrew - Out of Combat - Yell Line 1 (P1)"),
(@ENTRY,0,5,0,52,1,100,0,1,@ENTRY,0,0,50,186471,15,0,0,0,0,8,0,0,0,-5149.791992,-590.198792,397.323730,4.39,"Ita Thunderbrew - On Text Over - Summon Super Brew Stein Trap (P1)"),
(@ENTRY,0,6,0,38,0,100,0,4,4,0,0,22,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Ita Thunderbrew - On Data Set - Set Phase 0"); -- Event is over, so set phase 0
-- Text
DELETE FROM `creature_text` WHERE `entry`=@ENTRY;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY,0,0,"Thunderbrew, finest brewery in all the realms.",12,0,100,0,0,0,"Ita Thunderbrew"),
(@ENTRY,0,1,"THUNDER! THUNDER! THUNDER! THUNDERBREW, HO!",12,0,100,0,0,0,"Ita Thunderbrew"),
(@ENTRY,0,2,"You look like you could use a cold one. Thunderbrew's got ya covered!",12,0,100,0,0,0,"Ita Thunderbrew"),

(@ENTRY,1,0,"SOMEONE TRY THIS SUPER BREW!",14,0,100,0,0,0,"Ita Thunderbrew"),

(@ENTRY,2,0,"Chug and chuck! Chug and chuck!",12,0,100,0,0,0,"Ita Thunderbrew"),
(@ENTRY,2,1,"Down the free brew and pelt the Guzzlers with your mug!",12,0,100,0,0,0,"Ita Thunderbrew");

-- Drohn's Distillery Barker SAI
SET @ENTRY := 24492;
SET @SPELL_DRINK := 42518;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,22,0,100,0,101,5000,5000,0,11,@SPELL_DRINK,2,0,0,0,0,7,0,0,0,0,0,0,0,"Drohn's Distillery Barker - Emote Receive 'Wave' - Cast Create Complimentary Brewfest Sampler"),
(@ENTRY,0,1,0,1,0,100,0,30000,45000,180000,240000,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"Drohn's Distillery Barker - Out of Combat - Yell Line 0 (random)"),

(@ENTRY,0,2,0,38,0,100,0,3,3,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Drohn's Distillery Barker - On Data Set - Set Phase 1"),
(@ENTRY,0,3,0,1,1,100,0,25000,45000,45000,50000,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"Drohn's Distillery Barker - Out of Combat - Say Line 2 (random) (P1)"),
(@ENTRY,0,4,0,1,1,100,1,3,3,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Drohn's Distillery Barker - Out of Combat - Yell Line 1 (P1)"),
(@ENTRY,0,5,0,52,1,100,0,1,@ENTRY,0,0,50,186471,15,0,0,0,0,8,0,0,0,1191.014404,-4299.663574,21.381546,4.39,"Drohn's Distillery Barker - On Text Over - Summon Super Brew Stein Trap (P1)"),
(@ENTRY,0,6,0,38,0,100,0,4,4,0,0,22,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Drohn's Distillery Barker - On Data Set - Set Phase 0"); -- Event is over, so set phase 0
-- Text
DELETE FROM `creature_text` WHERE `entry`=@ENTRY;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY,0,0,"Drohn's brew is the stuff legends are made of! Come taste the legend!",12,0,100,0,0,0,"Drohn's Distillery Barker"),
(@ENTRY,0,1,"We drink for the Horde! Do you drink for the Horde? Come show us at Drohn's Distillery!",12,0,100,0,0,0,"Drohn's Distillery Barker"),
(@ENTRY,0,2,"Hey you, the tall one... Want to put some hair on your chest? Drohn's Distillery can help you out!",12,0,100,0,0,0,"Drohn's Distillery Barker"),
(@ENTRY,0,3,"Hey you! T'chali's Voodoo Brewers have got a brew that won't kill you! But they've also got a brew that might...",12,0,100,0,0,0,"Drohn's Distillery Barker"),

(@ENTRY,1,0,"SOMEONE TRY THIS SUPER BREW!",14,0,100,0,0,0,"Drohn's Distillery Barker"),

(@ENTRY,2,0,"Chug and chuck! Chug and chuck!",12,0,100,0,0,0,"Drohn's Distillery Barker"),
(@ENTRY,2,1,"Down the free brew and pelt the Guzzlers with your mug!",12,0,100,0,0,0,"Drohn's Distillery Barker");

-- T'chali's Voodoo Brewery Barker SAI
SET @ENTRY := 24493;
SET @SPELL_DRINK := 42518;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,22,0,100,0,101,5000,5000,0,11,@SPELL_DRINK,2,0,0,0,0,7,0,0,0,0,0,0,0,"T'chali's Voodoo Brewery Barker - Emote Receive 'Wave' - Cast Create Complimentary Brewfest Sampler"),
(@ENTRY,0,1,0,1,0,100,0,30000,45000,180000,240000,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"T'chali's Voodoo Brewery Barker - Out of Combat - Yell Line 0 (random)"),

(@ENTRY,0,2,0,38,0,100,0,3,3,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"T'chali's Voodoo Brewery Barker - On Data Set - Set Phase 1"),
(@ENTRY,0,3,0,1,1,100,0,25000,45000,45000,50000,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"T'chali's Voodoo Brewery Barker - Out of Combat - Say Line 2 (random) (P1)"),
(@ENTRY,0,4,0,1,1,100,1,0,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"T'chali's Voodoo Brewery Barker - Out of Combat - Yell Line 1 (P1)"),
(@ENTRY,0,5,0,52,1,100,0,1,@ENTRY,0,0,50,186471,15,0,0,0,0,8,0,0,0,1190.705688,-4285.604004,21.193674,4.39,"T'chali's Voodoo Brewery Barker - On Text Over - Summon Super Brew Stein Trap (P1)"),
(@ENTRY,0,6,0,38,0,100,0,4,4,0,0,22,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"T'chali's Voodoo Brewery Barker - On Data Set - Set Phase 0"); -- Event is over, so set phase 0
-- Text
DELETE FROM `creature_text` WHERE `entry`=@ENTRY;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY,0,0,"If you wanna live life to the fullest, you gotta try T'chali's Voodoo Brew!",12,0,100,0,0,0,"T'chali's Voodoo Brewery Barker"),
(@ENTRY,0,1,"T'chali's Voodoo Brews helps keep the party going! Check out the party at Brewfest!",12,0,100,0,0,0,"T'chali's Voodoo Brewery Barker"),
(@ENTRY,0,2,"Hey you! T'chali's Voodoo Brewers have got a brew that won't kill you! But they've also got a brew that might...",12,0,100,0,0,0,"T'chali's Voodoo Brewery Barker"),
(@ENTRY,0,3,"T'chali's Voodoo Brewery has the best brew you can find! They were voted 'Best Brew' by the Goblin Brew Weekly!",12,0,100,0,0,0,"T'chali's Voodoo Brewery Barker"),

(@ENTRY,1,0,"SOMEONE TRY THIS SUPER BREW!",14,0,100,0,0,0,"T'chali's Voodoo Brewery Barker"),

(@ENTRY,2,0,"Chug and chuck! Chug and chuck!",12,0,100,0,0,0,"T'chali's Voodoo Brewery Barker"),
(@ENTRY,2,1,"Down the free brew and pelt the Guzzlers with your mug!",12,0,100,0,0,0,"T'chali's Voodoo Brewery Barker");

-- Drunken Brewfest Reveler SAI
SET @ENTRY := 23698;
SET @SPELL_VOMIT := 67468;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-88896,-88960);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
-- Alliance
(-88896,0,0,0,1,0,100,0,10000,45000,180000,240000,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Drunken Brewfest Reveler - Out of Combat - Say Line 0 (random)"),
(-88896,0,1,0,1,0,100,0,10000,45000,180000,240000,11,@SPELL_VOMIT,2,0,0,0,0,1,0,0,0,0,0,0,0,"Drunken Brewfest Reveler - Out of Combat - Cast Drunken Vomit"),
-- Horde
(-88960,0,0,0,1,0,100,0,10000,45000,180000,240000,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Drunken Brewfest Reveler - Out of Combat - Say Line 1 (random)"),
(-88960,0,1,0,1,0,100,0,10000,45000,180000,240000,11,@SPELL_VOMIT,2,0,0,0,0,1,0,0,0,0,0,0,0,"Drunken Brewfest Reveler - Out of Combat - Cast Drunken Vomit");
-- Text
DELETE FROM `creature_text` WHERE `entry`=@ENTRY;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
-- Alliance
(@ENTRY,0,0,"Uh oh...",12,0,100,0,0,0,"Drunken Brewfest Reveler"),
(@ENTRY,0,1,"Good times! <hic>",12,0,100,0,0,0,"Drunken Brewfest Reveler"),
(@ENTRY,0,2,"What's all the fuss about here?",12,0,100,0,0,0,"Drunken Brewfest Reveler"),
(@ENTRY,0,3,"The besht part about drinking is pretending to be drunk... I'm jusht pretending guys.",12,0,100,0,0,0,"Drunken Brewfest Reveler"),
(@ENTRY,0,4,"Hey fellas! How's it going?",12,0,100,0,0,0,"Drunken Brewfest Reveler"),
(@ENTRY,0,5,"Hey! Anyone shee that cute blond dwarf? I shwear they were jusht here...",12,0,100,0,0,0,"Drunken Brewfest Reveler"),
(@ENTRY,0,6,"Hey! Lishten up! I've got... I have something important to talk about! Shee... Wait... What wash I shaying? Something aboutsh boats and floating... Yeah! Sho don't float on a boat... Thank you...",12,0,100,0,0,0,"Drunken Brewfest Reveler"),
-- Horde
(@ENTRY,1,0,"Uh oh...",12,0,100,0,0,0,"Drunken Brewfest Reveler"),
(@ENTRY,1,1,"Good times! <hic>",12,0,100,0,0,0,"Drunken Brewfest Reveler"),
(@ENTRY,1,2,"What's all the fuss about here?",12,0,100,0,0,0,"Drunken Brewfest Reveler"),
(@ENTRY,1,3,"The besht part about drinking is pretending to be drunk... I'm jusht pretending guys.",12,0,100,0,0,0,"Drunken Brewfest Reveler"),
(@ENTRY,1,4,"You guys have gotta try thish...",12,0,100,0,0,0,"Drunken Brewfest Reveler"),
(@ENTRY,1,5,"Hey! You for the Horde? <hic> I'm for the Horde!",12,0,100,0,0,0,"Drunken Brewfest Reveler");