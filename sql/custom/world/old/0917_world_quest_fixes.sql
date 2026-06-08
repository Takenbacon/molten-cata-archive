-- Forge Camp: Annihilated
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('19067', '19210');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('19067', '19210');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('19067', '0', '8', '33531', '33', '19067', '7', 'Raufen - On Spell Hit - Give KC'),
('19210', '0', '8', '33532', '33', '19210', '7', 'Raufen - On Spell Hit - Give KC'),
('19067', '1', '8', '33531', '37', '0', '1', 'Raufen - On Spell Hit - Die'),
('19210', '1', '8', '33532', '37', '0', '1', 'Raufen - On Spell Hit - Die');

-- Shattrath Auctioneers
UPDATE `creature_template` SET `npcflag`='2097152' WHERE `entry` IN('50145', '50143', '50139', '50140');

-- Some People Just Need Killing
DELETE FROM `creature` WHERE `id` = '41173';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('3139', '41173', '0', '1', '1', '32330', '0', '-10642.4', '-3114.52', '24.3005', '-1.13294', '300', '3', '0', '5228', '0', '1', '0');

UPDATE `creature_template` SET `minlevel`='55', `maxlevel`='56', `faction_A`='1575', `faction_H`='1575', `mindmg`='90', `maxdmg`='134', `attackpower`='124', `baseattacktime`='2000' WHERE (`entry`='41173');

-- Not On My Watch!
UPDATE `creature_template` SET `unit_flags`='0' WHERE (`entry`='18351');
UPDATE `smart_scripts` SET `event_param2`='3' WHERE (`entryorguid`='18351') AND (`source_type`='0') AND (`id`='2') AND (`link`='0');

-- Building a Perimeter
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('19866', '19867', '19868');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('19866', '19867', '19868');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('19866', '8', '34646', '33', '19866', '7', 'Raufen - On Spell Hit - Give KC'),
('19867', '8', '34646', '33', '19867', '7', 'Raufen - On Spell Hit - Give KC'),
('19868', '8', '34646', '33', '19868', '7', 'Raufen - On Spell Hit - Give KC');

-- Getting Down to Business
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('18877', '20332');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('18877', '20332');
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN('18877', '20332');

INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('18877', '0', '0', '0', '0', '0', '100', '1', '6000', '6000', '15000', '15000', '11', '36513', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Cast Intangible Presence'),
('18877', '0', '1', '0', '8', '0', '100', '0', '98592', '0', '0', '0', '33', '53236', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Give KC'),
('18877', '0', '2', '0', '8', '0', '100', '0', '98592', '0', '0', '0', '41', '1000', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Force Despawn'),
('20332', '0', '0', '0', '0', '0', '100', '1', '6000', '6000', '15000', '15000', '11', '36513', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Cast Intangible Presence'),
('20332', '0', '1', '0', '0', '0', '100', '1', '3500', '4500', '10000', '11000', '11', '36631', '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Cast Netherbreath'),
('20332', '0', '2', '0', '8', '0', '100', '0', '98592', '0', '0', '0', '33', '53236', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Give KC'),
('20332', '0', '3', '0', '8', '0', '100', '0', '98592', '0', '0', '0', '41', '1000', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Force Despawn');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '17' AND `SourceEntry` = '98592';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES
('17', '98592', '0', '31', '1', '3', '18877', 'Raufen - Target Nether Drake'),
('17', '98592', '1', '31', '1', '3', '20332', 'Raufen - Target Nether Drake');

-- Captain Tyralius
UPDATE `gameobject_template` SET `data2`='300000', `ScriptName`='go_captain_tyralius_prison' WHERE (`entry`='184588');

DELETE FROM `creature_text` WHERE `entry` = '20787';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES ('20787', '0', '0', 'You\'ve saved me, fleshling! Ameer will hear of this noble act.', '12', '0', '100', '0', '0', '0', 'Raufen - Captain Tyralius');

-- Wanted: James Clark
UPDATE `creature_template` SET `lootid`='13159' WHERE (`entry`='13159');
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='100' WHERE (`entry`='13159') AND (`item`='1307');

-- Wretched Hive of Scum and Villainy
UPDATE `creature_template` SET `faction_A`='1924', `faction_H`='1924' WHERE `entry` IN('8563', '8564', '8565');

-- Winterfall Activity
UPDATE `conditions` SET `ConditionTypeOrReference`='9' WHERE (`SourceTypeOrReferenceId`='1') AND (`SourceEntry`='21383') AND (`ConditionValue1`='28522');

-- Measuring Warp Energies
UPDATE `creature_template` SET AIName='SmartAI' WHERE `entry` IN (20333,20336,20337,20338);

DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN('20333', '20336', '20337', '20338');
DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN ('20333', '20336', '20337', '20338');
INSERT INTO `smart_scripts` VALUES
(20333,0,0,0,8,0,100,0,35113,0,0,0,33,20333,0,0,0,0,0,7,0,0,0,0,0,0,0,"Raufen - Northern Pipe Credit Marker - Spellhit - Credit"),
(20336,0,0,0,8,0,100,0,35113,0,0,0,33,20336,0,0,0,0,0,7,0,0,0,0,0,0,0,"Raufen - Eastern Pipe Credit Marker - Spellhit - Credit"),
(20337,0,0,0,8,0,100,0,35113,0,0,0,33,20337,0,0,0,0,0,7,0,0,0,0,0,0,0,"Raufen - Southern Pipe Credit Marker - Spellhit - Credit"),
(20338,0,0,0,8,0,100,0,35113,0,0,0,33,20338,0,0,0,0,0,7,0,0,0,0,0,0,0,"Raufen - Western Pipe Credit Marker - Spellhit - Credit");

-- Veil Skith: Darkstone of Terokk
DELETE FROM `disables` WHERE `sourceType` = '0' AND `entry` IN('38729', '38736');
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `comment`) VALUES
('0', '38729', '64', 'Raufen - Disable LOS'),
('0', '38736', '64', 'Raufen - Disable LOS');

UPDATE `conditions` SET `SourceGroup`='1' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='5') AND (`SourceEntry`='38729') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='31');

-- Core hacks to DB
DELETE FROM `disables` WHERE `sourceType` = '0' AND `entry` IN('35113', '48188', '32979', '96542', '96460');
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `comment`) VALUES
('0', '35113', '64', 'Raufen - Warp Measurement - Disable LOS'),
('0', '48188', '64', 'Raufen - Flask of Blight - Disable LOS'),
('0', '32979', '64', 'Raufen - Ignite Horde Siege Engine - Disable LOS'),
('0', '96542', '64', 'Raufen - Wave of Agony - Disable LOS'),
('0', '96460', '64', 'Raufen - Wave of Agony - Disable LOS');

-- Sealing the Dream
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='39834');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '39834';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('39834', '8', '74409', '33', '39834', '7', 'Raufen - On Spell Hit - Give KC');

-- Life or Death
UPDATE `creature_template` SET `ScriptName`='npc_wounded_skirmisher' WHERE (`entry`='27482');

DELETE FROM `creature_text` WHERE `entry` = '27482';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('27482', '0', '0', 'I\'d nearly given up.You\'ve given me new life!', '12', '0', '50', '0', '0', '0', 'Wounded Westfall Infantry say text'),
('27482', '0', '1', 'Bless you, friend.I nearly expired....', '12', '0', '50', '0', '0', '0', 'Wounded Westfall Infantry say text'),
('27482', '0', '2', 'Without your help, I surely would have died....', '12', '0', '50', '0', '0', '0', 'Wounded Westfall Infantry say text'),
('27482', '0', '3', 'Thank you $r.', '12', '0', '50', '0', '0', '0', 'Wounded Westfall Infantry say text');

-- We Can Rebuild It
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE (`entry`='24040');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '24040';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('24040', '0', '0', '3', '62', '0', '100', '0', '8991', '0', '0', '0', '11', '51221', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'McGoyver - On gossip option select - Spellcast Taxi to Explorers\' League Outpost'),
('24040', '0', '1', '3', '62', '0', '100', '0', '9023', '0', '0', '0', '11', '44280', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'McGoyver - On gossip option select - Spellcast Taxi to Explorers\' League Outpost'),
('24040', '0', '2', '3', '62', '0', '100', '0', '8991', '1', '0', '0', '11', '51221', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'McGoyver - On gossip option select - Spellcast Taxi to Explorers\' League Outpost'),
('24040', '0', '3', '0', '61', '0', '100', '0', '0', '0', '0', '0', '72', '0', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'McGoyver - On gossip option select - Close gossip'),
('24040', '0', '4', '0', '62', '0', '100', '0', '8991', '2', '0', '0', '11', '44512', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'McGoyver - On gossip option select - Spellcast Create Dark Iron Ingots');

-- Trust is Earned
-- UPDATE Hidalgo the Master Falconer "Add Excelsior to vehicle and add gossip flag"
UPDATE `creature_template` SET `npcflag`=`npcflag`|1 WHERE `entry` IN (24750,24752);
DELETE FROM `vehicle_accessory` WHERE `guid`=86930;
INSERT INTO `vehicle_accessory` (`guid`,`accessory_entry`,`seat_id`,`minion`,`description`) VALUES
(86930,24751,0,1, 'Excelsior rides Hidalgo the Master Falconer');
DELETE FROM `creature` WHERE `id`=24751;
-- add missing text to Hidalgo the Master Falconer and Rock Falcon
DELETE FROM `gossip_menu` WHERE `entry` IN (8998,9007) AND `text_id` IN (12153,12168);
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES
(8998,12153),(9007,12168);
-- Add gossip_menu condition for 8998 and 9007
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=14 AND `SourceGroup` IN (8998,9007);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=9007;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`) VALUES
(14,8998,12185,8,11460,0), -- Must have Quest 11460 rewarded
(14,9007,12168,9,11460,0), -- Must have quest 11460 taken not complete
(15,9007,0,2,34102,1), -- Must have at least 1 count of item 34102
(15,9007,0,9,11460,0); -- Must have quest 11460 taken not complete
-- Creature Gossip_menu_option Update
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (9007) AND `id` IN (0);
INSERT INTO `gossip_menu_option` (`menu_id`,`id`,`option_icon`,`option_text`,`option_id`,`npc_option_npcflag`,`action_menu_id`,`action_poi_id`,`action_script_id`,`box_coded`,`box_money`,`box_text`) VALUES
(9007,0,0, 'Feed the grub to the Rock Falcon.',1,1,0,0,0,0,0, '');
SET @ENTRY := 24752; -- Rock Falcon SAI
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,9007,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'On gossip option Close Gossip'), -- Player needs to cast this on self "not working"
(@ENTRY,0,1,0,61,0,100,0,100,100,100,100,86,44363,0,7,0,0,0,7,0,0,0,0,0,0,0,'Player selfcast spell');

-- Making Something Out Of Nothing
UPDATE `gameobject` SET `spawntimesecs`='180' WHERE `id` IN('191780', '191781', '191782', '191783');
UPDATE `gameobject_template` SET `data0`='1635', `data1`='191780' WHERE `entry` IN('191781', '191782', '191783');
