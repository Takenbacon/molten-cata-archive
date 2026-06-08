-- Faces of Evil
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='79513');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '79513', '31', '3', '42704', 'Raufen - Tiki Torch - Require Tiki Mask bunny');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='42704');

UPDATE `quest_template` SET `Method`='2', `Flags`='8' WHERE (`Id`='26521');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '42704';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('42704', '0', '0', '0', '8', '0', '100', '0', '79513', '0', '0', '0', '33', '42704', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Give KC'),
('42704', '0', '1', '0', '8', '0', '100', '0', '79513', '0', '0', '0', '50', '181915', '180000', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Summon Blaze (Fire)'),
('42704', '0', '2', '0', '8', '0', '100', '0', '79513', '0', '0', '0', '41', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spell Hit - Force Despawn');

-- Hah... You're Not So Big Now!
UPDATE `creature_template` SET `AIName`='' WHERE (`entry`='25434');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='25434') AND (`source_type`='0');

-- Nolkai's Words
DELETE FROM `gameobject_questender` WHERE `quest` = '9561';
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES ('181758', '9561');

-- Blood Theory
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='68290');

-- Tanrir's Overcharged Totem
UPDATE `conditions` SET `SourceGroup`='0', `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='1') AND (`SourceEntry`='91647');

-- A Heap of Delicious Worg
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='89776');
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='9697');
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = '9697';
DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '9697';
INSERT INTO `smart_scripts` (`entryorguid`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('9697', '7000', '11000', '15000', '18000', '11', '13443', '2', 'Raufen - Giant Ember Worg - In Combat - Cast Rend');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `target_type`, `comment`) VALUES ('9697', '1', '8', '89776', '41', '1', 'Raufen - On Spell Hit - Force Despawn');

-- Studies in Lethality
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='89752');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='48319');
DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '48319';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('48319', '8', '89756', '33', '48290', '7', 'Raufen - On Spell Hit - Give KC');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('48319', '1', '8', '89752', '41', '6000', '1', 'Raufen - On Spell Hit - Force Despawn');

-- I Am the Law and I Am the Lash
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='89562');

-- Relief for the Fallen
UPDATE `creature_ai_scripts` SET `action1_type`='22', `action1_param1`='1', `action1_param2`='0', `action2_type`='0', `action2_param1`='0' WHERE (`id`='77770865');

-- Power Over the Tides
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='62517');
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='32890');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '32890';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('32890', '8', '62518', '33', '32937', '7', 'Raufen - On Spell Hit - Give KC');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('32890', '1', '8', '62518', '41', '0', '1', 'Raufen - On Spell Hit - Force Despawn');

-- Refleshification
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='67362');
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='35257');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '35257';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('35257', '8', '67362', '33', '35375', '7', 'Raufen - On Spell Hit - Give KC');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('35257', '1', '8', '67362', '28', '67021', '1', 'Raufen - On Spell Hit - Remove Aura'),
('35257', '2', '8', '67362', '28', '67023', '1', 'Raufen - On Spell Hit - Remove Aura'),
('35257', '3', '8', '67362', '28', '67024', '1', 'Raufen - On Spell Hit - Remove Aura'),
('35257', '4', '8', '67362', '41', '3000', '1', 'Raufen - On Spell Hit - Force Despawn');

-- Battlefront Triage
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='80987');

UPDATE `smart_scripts` SET `action_param1`='2000' WHERE (`entryorguid`='43229') AND (`source_type`='0') AND (`id`='0') AND (`link`='0');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='43229') AND (`source_type`='0') AND (`id`='1') AND (`link`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('43229', '1', '8', '80987', '33', '43229', '7', 'Raufen - On Spell Hit - Give KC');

-- Portals of the Legion
UPDATE `gameobject_template` SET `ScriptName`='go_demon_portal', `data3`='30000' WHERE `name` = 'Demon Portal';

-- Leader of the Deranged
DELETE FROM `creature` WHERE `id` = '24048';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('117', '24048', '571', '1', '3', '0', '1', '1742.08', '-3339.34', '79.994', '2.516', '120', '20', '0', '1', '0', '1', '0', '0', '0', '0');

-- Rotgill's Trident
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='24546') AND (`item`='34035');

-- Breaking Through Jin'Alai
UPDATE `quest_template_addon` SET `RequiredNpcOrGo1`='-190618' WHERE (`Id`='12627');

-- Seek the Wind Serpent Goddess
DELETE FROM `creature` WHERE `id` = '28030';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('1921', '28030', '571', '1', '2', '0', '0', '5717.11', '-4364.71', '385.885', '1.5708', '300', '0', '0', '1', '0', '0', '0', '0', '0');

-- The Frost Wyrm and its Master
DELETE FROM `creature` WHERE `id` = '24029';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('590', '24029', '571', '1', '1', '0', '0', '2823.65', '-3603.02', '245.679', '3.55425', '600', '0', '0', '9291', '3231', '0', '0');

-- This Just In: Fire Still Hot!
SET @ENTRY := 29692;
UPDATE `creature_template` SET `AIName`= 'SmartAI',`ScriptName`= '' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,1,0,100,0,1000,1000,59000,59000,11,55049,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Hut Fire - OOC - Cast Torch on Self'),
(@ENTRY,0,1,0,8,0,100,0,55037,0,0,0,33,@ENTRY,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Hut Fire - On Spell Hit - Despawn'),
(@ENTRY,0,2,0,8,0,100,0,55037,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Hut Fire - On Spell Hit - Despawn');

-- Aiding the Injured
UPDATE `creature_template` SET `unit_flags`='32768', `AIName`='' WHERE (`entry`='16971');
UPDATE `quest_template` SET `RequiredRaces`='2098253' WHERE (`Id`='26970');

-- The Power of the Elements
UPDATE `creature_template` SET `ScriptName`='' WHERE (`entry`='24601');

DELETE FROM `smart_scripts` WHERE `entryorguid`=24601 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('24601', '0', '0', '0', '11', '0', '100', '0', '0', '0', '0', '0', '11', '36151', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On spawn - Cast Cosmetic: Steam Aura on self'),
('24601', '0', '1', '0', '0', '0', '100', '0', '4000', '8000', '11000', '14000', '11', '50375', '1', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Combat - Cast Steam Blast on victim'),
(24601, 0, 2, 0, 6, 0, 100, 0, 0, 0, 0, 0, 33, 25987, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Death - Kill Credit');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=22 AND `SourceEntry` =24601;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(22,3,24601,0,0,1,1,46374,0,0,0,0,'','Windsoul Totem Credit only if aura present at death');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=46374;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13,1,46374,0,0,31,0,3,24601,0,0,0,0,'','Windsoul Totem Aura targets only Steam Rager'),
(13,1,46374,0,0,36,0,0,0,0,0,0,0,'','Windsoul Totem Aura targets only alive units');

-- Karuk's Oath
UPDATE `quest_template` SET `NextQuestId`='0' WHERE (`Id`='12141');
UPDATE `quest_template` SET `PrevQuestId`='0' WHERE (`Id`='11613');

-- The Dead Rise!
UPDATE `quest_template` SET `NextQuestId`='0', `NextQuestIdChain`='11504' WHERE (`Id`='11573');

-- What We Don't Know...
UPDATE `quest_template` SET `SourceSpellId`='31609' WHERE (`Id`='9756');
-- Captured Sunhawk Agent SAI
SET @ENTRY := 17824;
UPDATE `creature_template` SET `gossip_menu_id`=7531, `AIName`='SmartAI', `ScriptName`= '' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,7533,0,0,0,33,17974,0,0,0,0,0,7,0,0,0,0,0,0,0,"Captured Sunhawk Agent - On Gossip Option - Kill Credit"),
(@ENTRY,0,1,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0,"Captured Sunhawk Agent - On Gossip Option - Close Gossip");

-- Add missing gossip for Captured Sunhawk Agent
DELETE FROM `gossip_menu` WHERE `entry` IN (7531,7533,7534,7535,7536,7537);
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES
(7531,9134),(7531,9136),(7533,9141),(7534,9140),(7535,9139),(7536,9138),(7537,9137);
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (7531,7537,7536,7535,7534,7533);
INSERT INTO `gossip_menu_option` (menu_id, id, option_icon, option_text, option_id, npc_option_npcflag, action_menu_id, action_poi_id, box_coded, box_money, box_text) VALUES
(7531,0,0, 'I''m a prisoner, what does it look like? The draenei filth captured me as I exited the sun gate. They killed our portal controllers and destroyed the gate. The Sun King will be most displeased with this turn of events.',1,1,7537,0,0,0, ''),
(7537,0,0, 'Ah yes, Sironas. I had nearly forgotten that Sironas was here. I served under Sironas back on Outland. I hadn''t heard of this abomination, though; those damnable draenei captured me before I even fully materialized on this world.',1,1,7536,0,0,0, ''),
(7536,0,0, 'Incredible. How did Sironas accomplish such a thing?',1,1,7535,0,0,0, ''),
(7535,0,0, 'Sironas is an eredar... I mean, yes, obviously.',1,1,7534,0,0,0, ''),
(7534,0,0, 'The Vector Coil is massive. I hope we have more than one abomination guarding the numerous weak points.',1,1,7533,0,0,0, ''),
(7533,0,0, 'I did and you believed me. Thank you for the information, blood elf. You have helped us more than you could know.',1,1,0,0,0,0, '');

-- Add Conditions for Captured Sunhawk Agent gossip option
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=7531;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15,7531,0,0,0,9,0,9756,0,0,0,0,0, '', 'Gossip Option - Show Option if Quest 9756 is taken'),
(15,7531,0,0,1,1,0,31609,0,0,0,0,0, '', 'Gossip Option - Show Option if player has aura 31609');

-- Add Conditions for Captured Sunhawk Agent gossip text
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=14 AND `SourceGroup`=7531;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(14,7531,9136,0,0,9,0,9756,0,0,0,0,0, '', 'Gossip Option - Show text if Quest 9756 is taken');

DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry`='25841');
UPDATE `creature_template` SET `gossip_menu_id`='21248' WHERE (`entry`='25841');

-- Emergency Supplies and Emergency Protocol: Section 8.2, Paragraph C
SET @NPC    :=25841; -- Fizzcrank Recon Pilot
SET @Gossip :=21248;

DELETE FROM `gossip_menu_option` WHERE (`menu_id`=@Gossip AND `id`=1);
INSERT INTO `gossip_menu_option` (`menu_id`,`id`,`option_icon`,`option_text`,`option_id`,`npc_option_npcflag`,`action_menu_id`,`action_poi_id`,`box_coded`,`box_money`,`box_text`) VALUES
(@Gossip,1,0,"Search the body for the pilot's insignia.",1,1,0,0,0,0,'');

DELETE FROM `conditions` WHERE `SourceGroup`=21248;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(15,@Gossip,0,0,9,11887,0,0,0,'',''),
(15,@Gossip,1,0,9,11795,0,0,0,'','');

DELETE FROM `smart_scripts` WHERE `entryorguid`=@NPC AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@NPC,0,0,0,11,0,100,0,0,0,0,0,82,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Fizzcrank Recon Pilot - On spawn - set gossip flag'),
(@NPC,0,1,2,62,0,100,0,@Gossip,0,0,0,11,46362,2,0,0,0,0,7,0,0,0,0,0,0,0,'Fizzcrank Recon Pilot - On gossip option 0 select - cast spell'),
(@NPC,0,2,3,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0,'Fizzcrank Recon Pilot - close gossip'),
(@NPC,0,3,7,61,0,100,0,0,0,0,0,83,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Fizzcrank Recon Pilot - remove gossip flag'),
(@NPC,0,4,5,62,0,100,0,@Gossip,1,0,0,11,46166,2,0,0,0,0,7,0,0,0,0,0,0,0,'Fizzcrank Recon Pilot - On gossip option 1 select - cast spell'),
(@NPC,0,5,6,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0,'Fizzcrank Recon Pilot - close gossip'),
(@NPC,0,6,7,61,0,100,0,0,0,0,0,83,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Fizzcrank Recon Pilot - remove gossip flag'),
(@NPC,0,7,0,61,0,100,0,0,0,0,0,41,3000,0,0,0,0,0,1,0,0,0,0,0,0,0,'Fizzcrank Recon Pilot - Despawn');

-- [11796] Emergency Protocol: Section 8.2, Paragraph D
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry` IN(25845,25846,25847);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (25845,25846,25847);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(25845, 0, 0, 0, 8,  0, 100, 0, 46171, 0, 0, 0, 33, 25845   , 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Northwest Crash - On Spellhit - Kill Credit'),
(25846, 0, 0, 0, 8,  0, 100, 0, 46171, 0, 0, 0, 33, 25846   , 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'South Crash - On Spellhit - Kill Credit'),
(25847, 0, 0, 0, 8,  0, 100, 0, 46171, 0, 0, 0, 33, 25847   , 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'East Crash - On Spellhit - Kill Credit');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13  AND `SourceEntry`=46171;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13,1,46171,0,0,31,0,3,25845,0,0,0,0,'','Scuttle Wrecked Flying Machine targets Northwest Crash'),
(13,1,46171,0,1,31,0,3,25846,0,0,0,0,'','Scuttle Wrecked Flying Machine targets South Crash'),
(13,1,46171,0,2,31,0,3,25847,0,0,0,0,'','Scuttle Wrecked Flying Machine Flare targets East Crash');

DELETE FROM `disables` WHERE `sourceType`=0 AND `entry`=46171;
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES (0, 46171, 64, '', '', 'Ignore LOS on Scuttle Wrecked Flying Machine');

-- Feedin' Da Goolz
UPDATE `quest_template` SET `RequiredRaces`='0' WHERE (`Id`='12652');

-- Blast the Infernals
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=37056;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 37056, 0, 0, 31, 0, 3, 21316, 0, 0, 0, '','Kill Legion Hold Infernals Targets Deathforged Infernal');

UPDATE `creature_template` SET `ainame`='SmartAI' WHERE `entry`=21512;
DELETE FROM `smart_scripts` WHERE `entryorguid`=21512 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(21512,0,0,1,8,0,100,0,37055,0,300000,300000,33,21512,0,0,0,0,0,7,0,0,0,0,0,0,0,'Invis Legion Hold Glyph - On Spellhit (Destroy Legion Hold Infernals) - Give Kill Credit'),
(21512,0,1,0,61,0,100,0,37055,0,0,0,11,37056,0,0,0,0,0,1,0,0,0,0,0,0,0,'Invis Legion Hold Glyph - Linked with Previous Event - Cast Kill Legion Hold Infernals');

-- Butcherbot
DELETE FROM `creature_template_aura` WHERE (`entry`='5419') AND (`aura`='29266');
DELETE caura.* FROM creature_aura caura INNER JOIN creature c ON c.guid = caura.guid WHERE c.id = 5419;

UPDATE `creature_template` SET `ScriptName`='npc_butcherbot' WHERE (`entry`='39696');

DELETE FROM `creature_text` WHERE `entry` = '39696';
INSERT INTO `creature_text` (`entry`, `id`, `text`, `type`, `probability`, `comment`) VALUES
('39696', '0', 'Butcherbot will harvest meat, tra la la la la.', '12', '100', 'Raufen - Butcherbot Random text'),
('39696', '1', 'I want the arterieeeeeeeeees!', '12', '100', 'Raufen - Butcherbot Random text'),
('39696', '2', 'VWHHHHHRRRRRRRRRRRRRRRRHHHHHHMNNNGHHHGH', '12', '100', 'Raufen - Butcherbot Random text');

DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = '74175';
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `comment`) VALUES ('74175', '74176', 'Raufen - Summon Butcherbot on dummy');

-- Ashes to Ashes (26010)
UPDATE `gameobject_template` SET `flags`='16', `AIName`='SmartGameObjectAI' WHERE (`entry`='203431');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '203431' AND `source_type` = '1';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('203431', '1', '70', '2', '33', '41936', '7', 'Raufen - On activate - give KC');

-- Sunken Treasure (26051)
DELETE FROM `gameobject` WHERE `id` = '2712';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(2731, 2712, 0, 1, 1, -2278.120, -1764.000, -29.885, 0.349, 0, 0, 0.173648, 0.984808, 180, 100, 1, 0),
(2732, 2712, 0, 1, 1, -2294.670, -1563.630, -39.769, 2.409, 0, 0, 0.93358, 0.35837, 180, 100, 1, 0),
(2733, 2712, 0, 1, 1, -2346.700, -1622.400, -32.728, 0.297, 0, 0, 0.147809, 0.989016, 180, 100, 1, 0),
(2734, 2712, 0, 1, 1, -2311.440, -1775.690, -38.396, 2.880, 0, 0, 0.991445, 0.130528, 180, 100, 1, 0),
(2735, 2712, 0, 1, 1, -2347.720, -1690.610, -34.789, 2.304, 0, 0, 0.913544, 0.406739, 180, 100, 1, 0),
(2736, 2712, 0, 1, 1, -2292.400, -1676.400, -62.081, -1.396, 0, 0, -0.642786, 0.766046, 180, 100, 1, 0),
(2737, 2712, 0, 1, 1, -2298.330, -1623.970, -65.053, -2.007, 0, 0, -0.843392, 0.537299, 180, 100, 1, 0),
(2738, 2712, 0, 1, 1, -2164.480, -1571.800, -48.403, 1.623, 0, 0, 0.725376, 0.688353, 180, 100, 1, 0),
(2739, 2712, 0, 1, 1, -2165.820, -1741.980, -52.353, 2.810, 0, 0, 0.986285, 0.165053, 180, 100, 1, 0),
(2740, 2712, 0, 1, 1, -2224.820, -1608.230, -54.794, 2.339, 0, 0, 0.920505, 0.390732, 180, 100, 1, 0),
(2741, 2712, 0, 1, 1, -2263.770, -1499.150, -42.051, -0.262, 0, 0, -0.130525, 0.991445, 180, 100, 1, 0),
(2742, 2712, 0, 1, 1, -2208.790, -1749.480, -64.743, 0.855, 0, 0, 0.414693, 0.909961, 180, 100, 1, 0),
(2743, 2712, 0, 1, 1, -2298.330, -1623.970, -65.053, 0.000, 0, 0, -0.843391, 0.5373, 300, 100, 1, 0),
(2744, 2712, 0, 1, 1, -2278.120, -1764.000, -29.885, 0.000, 0, 0, 0.173648, 0.984808, 300, 100, 1, 0),
(2745, 2712, 0, 1, 1, -2164.480, -1571.800, -48.403, 0.000, 0, 0, 0.725374, 0.688355, 300, 100, 1, 0),
(2746, 2712, 0, 1, 1, -2347.720, -1690.610, -34.789, 0.000, 0, 0, 0.913545, 0.406738, 300, 100, 1, 0);

-- Elemental Power Extraction (10226)
-- Sundered Rumbler SAI
SET @ENTRY := 18881;
SET @SPELL_SUMMON_SUNDERED_SHARD := 35310;
SET @SPELL_CREATE_ELEMENTAL_POWER := 34525;
SET @SPELL_ELEMENTAL_POWERDER_EXTRACTOR := 34520;
UPDATE `creature_template` SET `AIName`='SmartAI',`dmgschool`=3 WHERE `entry`=@ENTRY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,8,0,100,1,@SPELL_ELEMENTAL_POWERDER_EXTRACTOR,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Sundered Rumbler - On Spellhit - Set Phase 1"),
(@ENTRY,0,1,0,6,1,100,0,0,0,0,0,11,@SPELL_CREATE_ELEMENTAL_POWER,2,0,0,0,0,1,0,0,0,0,0,0,0,"Sundered Rumbler - On Death - Cast Create Elemental Power"),
(@ENTRY,0,2,0,2,0,100,1,0,10,0,0,11,@SPELL_SUMMON_SUNDERED_SHARD,1,0,0,0,0,1,0,0,0,0,0,0,0,"Sundered Rumbler - At 10% HP - Cast Summon Sundered Shard");

-- Warp Aberration SAI
SET @ENTRY := 18865;
SET @SPELL_WARP_STORM := 36577;
SET @SPELL_ARCANE_SHIELD := 36640;
SET @SPELL_CREATE_ELEMENTAL_POWER := 34525;
SET @SPELL_ELEMENTAL_POWERDER_EXTRACTOR := 34520;
UPDATE `creature_template` SET `AIName`='SmartAI',`dmgschool`=6 WHERE `entry`=@ENTRY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,4,0,100,0,0,0,0,0,11,@SPELL_ARCANE_SHIELD,0,0,0,0,0,1,0,0,0,0,0,0,0,"Warp Aberration - On Aggro - Cast Arcane Shield"),
(@ENTRY,0,1,0,8,0,100,1,@SPELL_ELEMENTAL_POWERDER_EXTRACTOR,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Warp Aberration - On Spellhit - Set Phase 1"),
(@ENTRY,0,2,0,6,1,100,0,0,0,0,0,11,@SPELL_CREATE_ELEMENTAL_POWER,2,0,0,0,0,1,0,0,0,0,0,0,0,"Warp Aberration - On Death - Cast Create Elemental Power"),
(@ENTRY,0,3,0,0,0,100,0,2500,5000,30000,35000,11,@SPELL_WARP_STORM,0,0,0,0,0,2,0,0,0,0,0,0,0,"Warp Aberration - In Combat - Cast Warp Storm");

-- Warp Storm SAI
SET @ENTRY := 21322;
SET @SPELL_WARP_STORM := 36580;
UPDATE `creature_template` SET `AIName`='SmartAI',`modelid1`=18402,`unit_flags`=33554822 WHERE `entry`=@ENTRY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,54,0,100,1,1000,1000,1000,1000,21,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Warp Storm - On Just Summoned - Prevent Combat Movement"),
(@ENTRY,0,1,0,4,0,100,0,0,0,0,0,20,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Warp Storm - On Aggro - Stop Auto Attack"),
(@ENTRY,0,2,0,0,0,100,0,1000,2000,3000,5000,11,@SPELL_WARP_STORM,0,0,0,0,0,1,0,0,0,0,0,0,0,"Warp Storm - In Combat - Cast Warp Storm");

-- Conditions for quest item
DELETE FROM `conditions` WHERE `SourceEntry` IN (28547) AND `ConditionValue2` IN (18881,18865);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,0,28547,0,24,1,18881,0,0,"","Item Elemental Power Extractor can only be used if target is Sundered Rumbler"),
(18,0,28547,0,24,1,18865,0,0,"","Item Elemental Power Extractor can only be used if target is Warp Aberration");

-- There's Something Going On In Those Caves
DELETE FROM `smart_scripts` WHERE (`entryorguid`='25654') AND (`source_type`='0') AND (`id`='1') AND (`link`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('25654', '1', '8', '45835', '33', '25654', '7', 'Raufen - On Spell Hit - Give KC');

DELETE FROM `disables` WHERE (`sourceType`='0') AND (`entry`='45835');
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `comment`) VALUES ('0', '45835', '64', 'Raufen - Ignore LOS for 45835');

-- Go Blow that Horn
DELETE FROM `gameobject` WHERE `id` IN('138497', '203248');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('2747', '203248', '1', '1', '1', '-5344.97', '-4369.6', '124.575', '0.401425', '0', '0', '0', '1', '120', '255', '1');

UPDATE `gameobject_template` SET `AIName`='SmartGameObjectAI' WHERE (`entry`='203248');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '203248' AND `source_type` = '1';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `event_type`, `event_param1`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `target_type`, `target_param1`, `target_param2`, `comment`) VALUES ('203248', '1', '70', '2', '12', '41334', '1', '60000', '19', '23837', '30', 'Raufen - On activate - Summon Creature');

-- Astranaar's Burning!
DELETE FROM `creature_template_aura` WHERE (`entry`='34123') AND (`aura`='52855');
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('34123', '52855');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='64558');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '64558', '0', '31', '3', '34123', 'Raufen - Water bucket - Target Fire');

UPDATE `creature_template` SET `AIName`='SmartAI', `flags_extra`='128' WHERE (`entry`='34123');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '34123' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('34123', '0', '8', '64558', '33', '34123', '7', 'Raufen - On Spell Hit - Give KC'),
('34123', '1', '8', '64558', '41', '1000', '1', 'Raufen - On Spell Hit - Force Despawn');

DELETE FROM `creature` WHERE `id` = '34123';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(3140, 34123, 1, 1, 1, 0, 0, 2819.380, -317.431, 115.277, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3141, 34123, 1, 1, 1, 0, 0, 2811.240, -275.465, 130.418, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3142, 34123, 1, 1, 1, 0, 0, 2810.010, -275.840, 110.032, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3143, 34123, 1, 1, 1, 0, 0, 2808.410, -313.024, 119.026, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3144, 34123, 1, 1, 1, 0, 0, 2802.180, -325.010, 116.592, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3145, 34123, 1, 1, 1, 0, 0, 2800.410, -264.402, 132.852, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3146, 34123, 1, 1, 1, 0, 0, 2799.330, -349.537, 120.350, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3147, 34123, 1, 1, 1, 0, 0, 2792.980, -381.928, 114.588, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3148, 34123, 1, 1, 1, 0, 0, 2784.890, -424.233, 123.008, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3149, 34123, 1, 1, 1, 0, 0, 2779.940, -299.078, 119.446, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3150, 34123, 1, 1, 1, 0, 0, 2773.100, -408.986, 125.473, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3151, 34123, 1, 1, 1, 0, 0, 2771.310, -297.304, 126.154, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3152, 34123, 1, 1, 1, 0, 0, 2771.040, -291.716, 136.272, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3153, 34123, 1, 1, 1, 0, 0, 2771.000, -421.207, 132.041, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3154, 34123, 1, 1, 1, 0, 0, 2768.630, -310.858, 120.006, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3155, 34123, 1, 1, 1, 0, 0, 2764.690, -310.333, 131.989, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3156, 34123, 1, 1, 1, 0, 0, 2759.310, -397.641, 128.941, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3157, 34123, 1, 1, 1, 0, 0, 2754.530, -308.010, 128.327, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3158, 34123, 1, 1, 1, 0, 0, 2752.710, -452.756, 127.844, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3159, 34123, 1, 1, 1, 0, 0, 2750.400, -410.627, 134.145, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3160, 34123, 1, 1, 1, 0, 0, 2747.580, -383.599, 111.755, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3161, 34123, 1, 1, 1, 0, 0, 2746.700, -294.354, 133.234, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3162, 34123, 1, 1, 1, 0, 0, 2745.980, -452.087, 121.687, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3163, 34123, 1, 1, 1, 0, 0, 2742.620, -426.497, 132.557, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3164, 34123, 1, 1, 1, 0, 0, 2741.700, -441.704, 127.563, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3165, 34123, 1, 1, 1, 0, 0, 2740.820, -413.218, 121.900, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3166, 34123, 1, 1, 1, 0, 0, 2733.860, -297.445, 114.876, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3167, 34123, 1, 1, 1, 0, 0, 2729.700, -344.726, 119.650, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3168, 34123, 1, 1, 1, 0, 0, 2729.620, -309.025, 120.414, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3169, 34123, 1, 1, 1, 0, 0, 2723.580, -354.471, 121.815, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3170, 34123, 1, 1, 1, 0, 0, 2721.940, -362.297, 135.295, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3171, 34123, 1, 1, 1, 0, 0, 2720.460, -324.166, 119.021, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3172, 34123, 1, 1, 1, 0, 0, 2718.260, -341.896, 129.332, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3173, 34123, 1, 1, 1, 0, 0, 2717.860, -315.728, 124.487, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3174, 34123, 1, 1, 1, 0, 0, 2703.430, -366.877, 121.000, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3175, 34123, 1, 1, 1, 0, 0, 2692.700, -365.821, 113.233, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3176, 34123, 1, 1, 1, 0, 0, 2684.300, -360.988, 123.441, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3177, 34123, 1, 1, 1, 0, 0, 2682.710, -370.414, 120.242, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3178, 34123, 1, 1, 1, 0, 0, 2673.780, -370.516, 126.296, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3179, 34123, 1, 1, 1, 0, 0, 2672.170, -382.903, 120.905, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3180, 34123, 1, 1, 1, 0, 0, 2659.500, -406.681, 120.993, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3181, 34123, 1, 1, 1, 0, 0, 2656.260, -377.329, 121.357, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3182, 34123, 1, 1, 1, 0, 0, 2645.600, -454.238, 126.743, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3183, 34123, 1, 1, 1, 0, 0, 2640.940, -376.033, 107.311, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(3184, 34123, 1, 1, 1, 0, 0, 2639.450, -438.005, 124.045, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0);

-- Bathed in Light
DELETE FROM `gameobject` WHERE `id` = '301004';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('216183', '301004', '1', '1', '1', '3073.29', '614.129', '5.61695', '4.86668', '0', '0', '0.650509', '-0.759498', '300', '100', '1');

-- Of Their Own Design
UPDATE `gameobject_template` SET `flags`='0', `data0`='43', `data1`='194202', `data3`='1' WHERE (`entry`='194202');

DELETE FROM `gameobject_loot_template` WHERE `entry` = '194202';
INSERT INTO `gameobject_loot_template` (`entry`, `item`) VALUES ('194202', '44967');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='62506');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '62506', '0', '31', '3', '33183', 'Raufen - Wildfire - Target Corpse');

UPDATE `creature_template` SET `unit_flags`='537133568', `AIName`='SmartAI' WHERE (`entry`='33183');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '33183' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('33183', '0', '8', '62506', '33', '33183', '7', 'Raufen - On Spell Hit - Give KC'),
('33183', '1', '8', '62506', '41', '1000', '1', 'Raufen - On -- Spell Hit - Force Despawn');

-- Nine's Plan
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='36472');
UPDATE `creature_template` SET `minlevel`='14', `maxlevel`='14', `faction_A`='14', `faction_H`='14', `mindmg`='20', `maxdmg`='30' WHERE (`entry`='36156');

DELETE FROM `gossip_menu_option` WHERE (`menu_id`='10801') AND (`id`='0');
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`) VALUES ('10801', '0', '0', '<Ring the Buzzer>', '1', '1', '0', '0', '0', '0', '0');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '36472' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `target_type`, `comment`) VALUES ('36472', '62', '10801', '12', '36156', '1', '60000', '7', 'Raufen - On Gossip Select - Summon Creature');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='15') AND (`SourceGroup`='10801') AND (`SourceEntry`='0');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('15', '10801', '9', '14408', 'Raufen - Show option on quest');

-- A Flare Fight
UPDATE `creature_template` SET `faction_A`='14', `faction_H`='14', `mindmg`='77', `maxdmg`='102' WHERE (`entry`='48311');

DELETE FROM `creature_template_aura` WHERE (`entry`='48311') AND (`aura`='89812');
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('48311', '89812');

DELETE FROM `creature` WHERE `id` = '48311';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
('3185', '48311', '1', '1', '1', '36102', '0', '6624.85', '-1246.25', '450.841', '0.006', '300', '3', '0', '2062', '0', '0', '0', '0', '0', '0'),
('3186', '48311', '1', '1', '1', '36102', '0', '6647.4', '-1239.6', '456.793', '0.287', '300', '3', '0', '2062', '0', '0', '0', '0', '0', '0'),
('3187', '48311', '1', '1', '1', '36102', '0', '6641.68', '-1272.2', '455.046', '1.139', '300', '3', '0', '2062', '0', '0', '0', '0', '0', '0'),
('3188', '48311', '1', '1', '1', '36102', '0', '6550.45', '-1350.92', '438.099', '4.546', '300', '3', '0', '2062', '0', '0', '0', '0', '0', '0'),
('3189', '48311', '1', '1', '1', '36102', '0', '6634.92', '-1380.8', '462.624', '2.239', '300', '3', '0', '2062', '0', '0', '0', '0', '0', '0'),
('3190', '48311', '1', '1', '1', '36102', '0', '6521.58', '-1448.15', '438.164', '0.465', '300', '0', '0', '2062', '0', '0', '0', '0', '0', '0'),
('3191', '48311', '1', '1', '1', '36102', '0', '6628.13', '-1318.1', '455.42', '3.708', '300', '3', '0', '2062', '0', '0', '0', '0', '0', '0'),
('3192', '48311', '1', '1', '1', '36102', '0', '6650.98', '-1313.56', '459.867', '3.628', '300', '3', '0', '2062', '0', '0', '0', '0', '0', '0');

-- Free the Pridelings
DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry`='47481') AND (`spell_id`='88532');
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('47481', '88532', '1');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='47481') AND (`SourceEntry`='88532');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '47481', '88532', '9', '28086', 'Raufen - Require quest for spellclick');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='2') AND (`SourceEntry`='88532');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '2', '88532', '31', '3', '47481', 'Raufen - Target unit');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='47481');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '47481' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('47481', '0', '8', '88532', '33', '47481', '7', 'Raufen - On Spell Hit - Give KC'),
('47481', '1', '8', '88532', '41', '0', '1', 'Raufen - On Spell Hit - Force Despawn');

-- Forces of Nature: Faerie Dragons prequest
UPDATE `quest_template` SET `PrevQuestId`='25410' WHERE (`Id`='25468');

-- Forces of Nature: Mountain Giants and Forces of Nature: Hippogryphs
UPDATE `creature_template` SET `faction_A`='84', `faction_H`='84' WHERE `entry` IN('5300', '5304', '40026');
UPDATE `creature_template` SET `faction_A`='7', `faction_H`='7', `AIName`='SmartAI' WHERE (`entry`='7584');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('5300', '5304', '40026');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('5300', '5304', '40026', '7584');

INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('5304', '0', '8', '74674', '33', '40072', '7', 'Raufen - On Spell Hit - Give KC'),
('5304', '1', '8', '74674', '41', '1000', '1', 'Raufen - On Spell Hit - Force Despawn'),
('5300', '0', '8', '74674', '33', '40072', '7', 'Raufen - On Spell Hit - Give KC'),
('5300', '1', '8', '74674', '41', '1000', '1', 'Raufen - On Spell Hit - Force Despawn'),
('40026', '0', '8', '80995', '33', '43347', '7', 'Raufen - On Spell Hit - Give KC'),
('40026', '1', '8', '80995', '41', '1000', '1', 'Raufen - On Spell Hit - Force Despawn'),
('7584', '0', '8', '74756', '33', '40090', '7', 'Raufen - On Spell Hit - Give KC'),
('7584', '1', '8', '74756', '41', '1000', '1', 'Raufen - On Spell Hit - Force Despawn');

-- Torgos!
SET @TRACHELA := 21515;
SET @TORGOS := 18707;
DELETE FROM `creature` WHERE `id`=@TORGOS; -- Torgos must to appear only by quest
UPDATE `creature_template` SET `unit_flags`=`unit_flags`&~256 WHERE `entry`=@TORGOS; -- removing OOC
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (@TORGOS,@TRACHELA);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@TORGOS,@TRACHELA);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@TORGOS,@TRACHELA);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@TRACHELA,0,0,0,0,0,100,0,5000,8000,10000,14000,11,32903,1,0,0,0,0,5,0,0,0,0,0,0,0, 'Trachela - On combat - Cast Fevered Disease'),
(@TORGOS,0,0,0,0,0,100,0,2000,5000,12000,20000,11,32022,1,0,0,0,0,2,0,0,0,0,0,0,0, 'Torgos - On combat - Cast Gut Rip'),
(@TORGOS,0,1,0,0,0,100,0,8000,10000,20000,25000,11,13579,1,0,0,0,0,3,0,0,0,0,0,0,0, 'Torgos - On combat - Cast Gouge'),
(@TORGOS,0,2,0,0,0,100,0,5000,8000,10000,14000,11,32903,1,0,0,0,0,5,0,0,0,0,0,0,0, 'Torgos - On combat - Cast Fevered Disease');

-- Toxin Gland (Cave Medicine)
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-20' WHERE (`item`='42927');

-- Find OOX-09/HL!
DELETE FROM `creature` WHERE `id` = '7806';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('3193', '7806', '0', '1', '1', '0', '0', '500.159', '-3475.07', '116.513', '3.36848', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- All Hail Roanauk!
UPDATE `creature_template` SET `ScriptName`='npc_roanauk_icemist' WHERE (`entry`='26810');

DELETE FROM `creature_text` WHERE `entry` IN('26810', '26652');
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES
('26810', '0', 'Gather, brothers and sisters.', '12', '100', 'Raufen - Roanuk event'),
('26810', '1', 'Roanuk Icemist reads from the scroll as the other Taunka gather around him.', '16', '100', 'Raufen - Roanuk event'),
('26810', '2', 'I give my flesh and blood freely to the Warchief. I am the instrument of my Warchief\'s desire. I am a weapon of my Warchief\'s command.', '12', '100', 'Raufen - Roanuk event'),
('26810', '3', 'From this moment until the end of days I live and die - For the Horde!', '12', '100', 'Raufen - Roanuk event'),
('26810', '4', 'For my Taunka brothers and sisters! FOR THE HORDE!', '14', '100', 'Raufen - Roanuk event'),
('26652', '0', 'We will retake Icemist. The Anub\'ar will be expelled from our city.', '12', '100', 'Raufen - Roanuk event');

-- The Power to Destroy
UPDATE `quest_template` SET `SourceSpellId`='47740' WHERE (`Id`='12132');

-- Lifting the Siege
UPDATE `creature_template` SET `unit_flags`='0', `AIName`='SmartAI', `flags_extra`='128' WHERE `entry` IN('38818', '38820');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('38818', '38820');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `link`, `event_type`, `event_param1`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('38818', '0', '1', '8', '72940', '60000', '60000', '33', '38818', '7', 'Raufen - On Spell Hit - Give KC'),
('38818', '1', '0', '61', '0', '0', '0', '11', '34386', '1', 'Raufen - On Link - Summon fire'),
('38820', '0', '1', '8', '72940', '60000', '60000', '33', '38820', '7', 'Raufen - On Spell Hit - Give KC'),
('38820', '1', '0', '61', '0', '0', '0', '11', '34386', '1', 'Raufen - On Link - Summon fire');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='72940');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES
('13', '1', '72940', '0', '31', '3', '38818', 'Raufen - Torch require target'),
('13', '1', '72940', '1', '31', '3', '38820', 'Raufen - Torch require target');

-- Twilight of the Dawn Runner
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='17119');

DELETE FROM `waypoints` WHERE `entry` = '17119';
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
('17119', '1', '-2873.96', '-3424.76', '39.35', 'Ithania - Tower Entrance'),
('17119', '2', '-2833.36', '-3415.22', '33.77', 'Ithania - Road');

DELETE FROM `creature_text` WHERE `entry` = '17119';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES ('17119', '0', '0', 'I think I can make it to Brackenwall on my own. They\'ve got the cargo at the top of the tower. Be careful!', '12', '0', '0', '0', '0', '0', 'Ithania - Escape');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '17119' AND `source_type` = '0';
DELETE FROM `smart_scripts` WHERE `entryorguid` = '1711900' AND `source_type` = '9';

INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('17119', '0', '0', '0', '62', '0', '0', '0', '7371', '0', '0', '0', '80', '1711900', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Ithania - On gossip select - run timed action list'),
('17119', '0', '1', '0', '40', '0', '0', '0', '2', '17119', '0', '0', '33', '17119', '0', '0', '0', '0', '0', '18', '60', '0', '0', '0', '0', '0', '0', 'Ithania - 5 - Give killcredit (adjust timer)'),
('17119', '0', '2', '0', '40', '0', '0', '0', '2', '17119', '0', '0', '41', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Ithania - 6 - Despawn'),
('1711900', '9', '0', '0', '0', '0', '0', '0', '500', '500', '0', '0', '91', '8', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Ithania - 0 - Remove kneeling'),
('1711900', '9', '1', '0', '0', '0', '0', '0', '0', '0', '0', '0', '83', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Ithania - 1 - Remove gossip flag'),
('1711900', '9', '2', '0', '0', '0', '0', '0', '500', '500', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', 'Ithania - 2 - Say'),
('1711900', '9', '3', '0', '0', '0', '0', '0', '1500', '1500', '0', '0', '53', '1', '17119', '0', '0', '0', '2', '1', '0', '0', '0', '0', '0', '0', '0', 'Ithania - 3 - Start waypoint');

-- Mangletooth
DELETE FROM `creature` WHERE `id` = '37940';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('3194', '37940', '1', '1', '1', '0', '0', '-3825.93', '-1439.7', '133.845', '4.03171', '120', '0', '0', '1', '0', '0', '0', '0', '0');

UPDATE `creature_template` SET `minlevel`='35', `maxlevel`='35', `faction_A`='109', `faction_H`='109', `mindmg`='55', `maxdmg`='72', `attackpower`='118', `baseattacktime`='2000' WHERE (`entry`='37940');

-- The Underground Menace
UPDATE `creature_template` SET `unit_flags`='32768' WHERE (`entry`='28083');

-- The Forest Heart
DELETE FROM `gameobject` WHERE `id` IN('194549', '194575');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('76903', '194549', '1', '1', '1', '1820.61', '-2654.7', '55.1313', '3.59538', '0', '0', '0', '1', '120', '255', '1');

DELETE FROM `creature_loot_template` WHERE `item` = '45571';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('3799', '45571', '27'),
('3803', '45571', '27');

DELETE FROM `gameobject_loot_template` WHERE `entry` = '194549';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('194549', '45573', '-100');

-- Taking Part
UPDATE `gameobject_template` SET `data3`='10000' WHERE (`entry`='195687');

-- Runes of Compulsion
UPDATE `creature_template` SET `ScriptName`='npc_directional_rune' WHERE (`entry`='26785');

-- The Cursed Crew
UPDATE `creature_template` SET `minlevel`='22', `maxlevel`='23', `faction_A`='21', `faction_H`='21', `mindmg`='37', `maxdmg`='50', `baseattacktime`='2000' WHERE `entry` IN('41427', '41428');

DELETE FROM `creature` WHERE `id` IN('41427', '41428');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(2350, 41427, 0, 1, 1, 0, 0, -2987.280, -882.364, -12.754, 3.154, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2351, 41427, 0, 1, 1, 0, 0, -2920.190, -868.559, -11.736, 4.677, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2352, 41427, 0, 1, 1, 0, 0, -2876.780, -880.751, -8.947, 6.183, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2353, 41427, 0, 1, 1, 0, 0, -2812.280, -990.906, -13.157, 1.169, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2354, 41427, 0, 1, 1, 0, 0, -2843.630, -906.273, -8.728, 5.429, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2355, 41427, 0, 1, 1, 0, 0, -2826.200, -937.232, -9.306, 4.629, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2356, 41427, 0, 1, 1, 0, 0, -2878.520, -914.045, -12.026, 0.882, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2357, 41427, 0, 1, 1, 0, 0, -2909.910, -907.949, -11.882, 1.551, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2358, 41427, 0, 1, 1, 0, 0, -2951.620, -890.067, -11.416, 1.028, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2359, 41427, 0, 1, 1, 0, 0, -2951.310, -925.024, -7.514, 1.398, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2360, 41427, 0, 1, 1, 0, 0, -3013.540, -914.837, -7.675, 0.538, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2361, 41427, 0, 1, 1, 0, 0, -2885.970, -951.999, -11.631, 3.043, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2362, 41427, 0, 1, 1, 0, 0, -2940.030, -978.947, 1.009, 5.152, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2363, 41427, 0, 1, 1, 0, 0, -2942.710, -961.459, -7.000, 4.712, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2364, 41427, 0, 1, 1, 0, 0, -2787.010, -951.702, -13.015, 0.946, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2365, 41427, 0, 1, 1, 0, 0, -2853.390, -958.158, -12.974, 1.773, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2366, 41427, 0, 1, 1, 0, 0, -2751.860, -948.007, -13.567, 5.006, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2367, 41427, 0, 1, 1, 0, 0, -2773.690, -989.408, -13.586, 0.807, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2368, 41427, 0, 1, 1, 0, 0, -2812.800, -993.099, -8.554, 0.068, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2369, 41427, 0, 1, 1, 0, 0, -2817.220, -972.285, -9.615, 0.523, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2370, 41427, 0, 1, 1, 0, 0, -2737.420, -981.206, -13.515, 5.455, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2371, 41427, 0, 1, 1, 0, 0, -2796.940, -1005.380, -5.091, 1.910, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2372, 41427, 0, 1, 1, 0, 0, -2875.130, -1004.950, -12.989, 0.068, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2373, 41427, 0, 1, 1, 0, 0, -2844.540, -996.258, -13.814, 4.424, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2374, 41427, 0, 1, 1, 0, 0, -2794.760, -1025.460, -2.651, 4.241, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2375, 41427, 0, 1, 1, 0, 0, -2806.200, -1039.490, -12.786, 2.015, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2376, 41427, 0, 1, 1, 0, 0, -2793.180, -1030.240, -9.638, 4.950, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2377, 41427, 0, 1, 1, 0, 0, -2719.120, -1022.230, -13.533, 1.423, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2378, 41427, 0, 1, 1, 0, 0, -2755.470, -1108.060, -11.009, 5.399, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2379, 41428, 0, 1, 1, 0, 0, -2790.970, -915.979, -13.663, 3.168, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2380, 41428, 0, 1, 1, 0, 0, -2977.650, -915.680, -4.764, 1.504, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2381, 41428, 0, 1, 1, 0, 0, -2979.680, -948.408, 7.247, 1.339, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2382, 41428, 0, 1, 1, 0, 0, -3006.070, -943.618, -2.651, 1.566, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2383, 41428, 0, 1, 1, 0, 0, -2994.770, -960.526, 14.336, 2.372, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2384, 41428, 0, 1, 1, 0, 0, -2991.420, -951.845, 4.058, 3.130, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2385, 41428, 0, 1, 1, 0, 0, -2909.300, -988.038, -12.785, 5.491, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2386, 41428, 0, 1, 1, 0, 0, -2917.650, -951.571, -10.662, 1.079, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2387, 41428, 0, 1, 1, 0, 0, -2972.120, -977.129, 7.895, 5.443, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2388, 41428, 0, 1, 1, 0, 0, -2955.180, -961.954, 2.448, 3.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2389, 41428, 0, 1, 1, 0, 0, -2983.220, -971.432, 2.983, 4.864, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2390, 41428, 0, 1, 1, 0, 0, -2970.190, -956.757, -3.430, 1.170, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2391, 41428, 0, 1, 1, 0, 0, -2944.700, -969.869, -7.506, 1.203, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2392, 41428, 0, 1, 1, 0, 0, -2983.800, -963.677, -6.662, 3.394, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2393, 41428, 0, 1, 1, 0, 0, -2800.090, -991.412, 0.771, 4.986, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2394, 41428, 0, 1, 1, 0, 0, -2809.030, -979.687, -8.510, 1.260, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2395, 41428, 0, 1, 1, 0, 0, -2823.190, -983.349, -2.497, 4.062, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2396, 41428, 0, 1, 1, 0, 0, -2846.720, -1040.090, -12.355, 0.799, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2397, 41428, 0, 1, 1, 0, 0, -2770.830, -1054.170, -13.000, 0.745, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2398, 41428, 0, 1, 1, 0, 0, -2794.280, -1029.680, 8.380, 4.922, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2399, 41428, 0, 1, 1, 0, 0, -2757.960, -1040.080, -13.369, 5.218, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(2400, 41428, 0, 1, 1, 0, 0, -2728.050, -1070.220, -13.318, 4.547, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0);

-- Meet the New Boss
DELETE FROM `creature` WHERE `guid` = '2401' AND `id` = '37679';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('2401', '37679', '1', '1', '1', '0', '1', '-3246.02', '-1730.14', '92.197', '5.376', '120', '0', '0', '1', '0', '0', '0', '0', '0', '0');

DELETE FROM `creature_template_aura` WHERE (`entry`='37679') AND (`aura`='49414');
DELETE FROM `creature_aura` WHERE (`guid`='2401') AND (`aura`='49414');
INSERT INTO `creature_aura` (`guid`, `aura`) VALUES ('2401', '49414');

-- Fires Over Skettis
SET @TRIGGER :=  22991;
SET @Script := 2299100;
SET @EGG :=     185549;
SET @SKYBLAST := 39844;
SET @SUMMEGG :=  39843;
-- Adds SAI support for Monstrous Kaliri Egg Trigger and the GO
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@TRIGGER;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@TRIGGER AND `source_type`=0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@Script AND `source_type`=9;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@TRIGGER,0,0,0,25,0,100,0,0,0,0,0,11,@SUMMEGG,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Monstrous Kaliri Egg Trigger - On spawn/reset - Summon Monstrous Kaliri Egg (object wild)'),
(@TRIGGER,0,1,2,8,0,100,0,@SKYBLAST,0,0,0,33,@TRIGGER,0,0,0,0,0,16,0,0,0,0,0,0,0, 'Monstrous Kaliri Egg Trigger - On Skyguard Blasting Charge hit - Give kill credit to invoker party'),
(@TRIGGER,0,2,3,61,0,100,0,0,0,0,0,45,0,1,0,0,0,0,20,@EGG,1,0,0,0,0,0, 'Monstrous Kaliri Egg Trigger - Linked with previous event - Despawn'),
(@TRIGGER,0,3,0,61,0,100,0,0,0,0,0,80,@Script,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Monstrous Kaliri Egg Trigger - Linked with previous event - Start script 0'),
-- Script 0
(@Script,9,0,0,0,0,100,0,44000,44000,0,0,11,@SUMMEGG,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Monstrous Kaliri Egg Trigger /On actionlist/ - Action 0 - Cast Summon Monstrous Kaliri Egg');
-- Add SAI for Cannonball Stack
UPDATE `gameobject_template` SET `AIName`='SmartGameObjectAI' WHERE `entry`=@EGG;
DELETE FROM `smart_scripts` WHERE `source_type`=1 AND `entryorguid`=@EGG;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@EGG,1,0,0,38,0,100,0,0,1,0,0,70,45,0,0,0,0,0,1,0,0,0,0,0,0,0,' Monstrous Kaliri Egg - On data set 0 1 - Respawn object /make it reappear after 45 secs/');
-- Remove achievement from disabled
DELETE FROM `disables` WHERE  `sourceType`=4 AND `entry`=3922;
-- Insert GO spawns taken directly from already spawned triggers coordinates = no need to sniff them

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceEntry`='39844');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('13', '1', '39844', '0', '0', '31', '0', '3', '22991', '0', '0', '0', '0', '', 'Skyguard Blasting Charge can hit only Monstrous Kaliri Egg Trigger'),
('13', '2', '39844', '0', '0', '31', '0', '5', '185549', '0', '0', '0', '0', '', 'Skyguard Blasting can hit only Monstrous Kaliri Egg');

-- Grim(oire) Business
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('22911', '23040');
UPDATE `creature_template` SET `npcflag`='0', `unit_flags`='33554944', `flags_extra`='0' WHERE (`entry`='23040');

DELETE FROM `creature` WHERE `id` = '23040';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
('2402', '23040', '530', '1', '1', '11686', '0', '3292.61', '4619.95', '217.272', '2.129', '300', '0', '0', '25', '0', '0', '0', '0', '0', '0'),
('2403', '23040', '530', '1', '1', '11686', '0', '3279.39', '4664.33', '216.778', '4.765', '300', '0', '0', '25', '0', '0', '0', '0', '0', '0'),
('2404', '23040', '530', '1', '1', '11686', '0', '3304.42', '4643.83', '217.281', '3.281', '300', '0', '0', '25', '0', '0', '0', '0', '0', '0'),
('2405', '23040', '530', '1', '1', '11686', '0', '3257.33', '4653.79', '216.73', '5.76', '300', '0', '0', '25', '0', '0', '0', '0', '0', '0'),
('2406', '23040', '530', '1', '1', '11686', '0', '3261.86', '4625.63', '216.751', '0.681', '300', '0', '0', '25', '0', '0', '0', '0', '0', '0');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('22911', '23040');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('22911', '0', '0', '0', '6', '0', '100', '0', '0', '0', '0', '0', '11', '39862', '2', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Death - Spawn Object'),
('23040', '0', '0', '0', '10', '0', '100', '0', '1', '5', '0', '0', '12', '22911', '1', '120000', '0', '0', '0', '8', '0', '0', '0', '3279.7', '4640.5', '216.5', '5.9', 'Raufen - On LOS - Summon Creature');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='22') AND (`SourceGroup`='1') AND (`SourceEntry`='23040');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES ('22', '1', '23040', '29', '22911', '30', '1', 'Raufen - SAI - Summon creature only if noone spawned');

-- The Root of All Evil
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='15623');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='15623') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('15623', '0', '0', '0', '11', '0', '100', '0', '0', '0', '0', '0', '11', '25818', '2', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Respawn - Cast Aura'),
('15623', '0', '1', '0', '6', '0', '100', '0', '0', '0', '0', '0', '11', '25791', '2', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Death - Cast Summon Object'),
('15623', '0', '2', '0', '0', '0', '100', '0', '5000', '6000', '15000', '20000', '11', '16046', '2', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - In Combat - Cast Blast Wave');

UPDATE `gameobject_template` SET `displayId`='299' WHERE (`entry`='300141');
DELETE FROM `gameobject` WHERE `id` = '300141';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('36754', '300141', '1', '1', '1', '6723.67', '-5271.68', '778', '0', '0', '0', '0', '1', '180', '0', '1');

DELETE FROM `creature_loot_template` WHERE (`entry`='15623') AND (`item`='21145');
DELETE FROM `creature_ai_scripts` WHERE (`creature_id`='15623');

-- Alpha Worg
DELETE FROM `creature` WHERE `id` = '24277';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('4207', '24277', '571', '1', '1', '0', '0', '2764.15', '-3097.29', '110.051', '3.31568', '600', '0', '0', '13936', '0', '0', '0');

DELETE FROM `creature_template_aura` WHERE (`entry`='24277') AND (`aura`='49415');
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('24277', '49415');

-- Land's End
DELETE FROM `creature` WHERE `id` = '39059';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('4208', '39059', '1', '1', '1', '0', '0', '-9758.17', '-3672.51', '10.865', '1.36335', '300', '0', '0', '6645', '0', '0', '0');

-- Avruu's Orb
UPDATE `quest_template` SET `RequiredRaces`='0' WHERE (`Id`='9418');

UPDATE `gameobject_template` SET `AIName`='SmartGameObjectAI', `ScriptName`='' WHERE (`entry`='181606');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '181606' AND `source_type` = '1';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES ('181606', '1', '0', '0', '64', '0', '100', '0', '0', '0', '0', '0', '12', '17085', '4', '60000', '0', '0', '0', '8', '0', '0', '0', '-1321.79', '4043.8', '116.24', '1.25', 'Haaleshi Altar - On gossip hello - Summon Aeranas');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='22') AND (`SourceGroup`='1') AND (`SourceEntry`='181606');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('22', '1', '181606', '1', '0', '29', '1', '17085', '50', '0', '1', '0', '0', '', 'Haaleshi Altar - Only summon Aeranas if there is not already one in range'),
('22', '1', '181606', '1', '0', '28', '0', '9418', '0', '0', '0', '0', '0', '', 'Haaleshi Altar - Only summon Aeranas if invoker has completed quest Avruus Orb (Is auto-completed)');

DELETE FROM `creature_text` WHERE `entry` = '17085';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17085', '0', '0', 'Avruu\'s magic... it still controls me. You must fight me, mortal. It\'s the only way to break the spell!', '12', '0', '100', '0', '0', '0', 'aeranas SAY_SUMMON'),
('17085', '1', '0', 'Avruu\'s magic is broken! I\'m free once again!', '12', '0', '100', '0', '0', '0', 'aeranas SAY_FREE');

-- What Came First, the Drake or the Egg?
DELETE FROM `spell_dbc` WHERE `id` = '37639';
INSERT INTO `spell_dbc` (`id`, `castingTimeIndex`, `durationIndex`, `rangeIndex`, `spellIconId`) VALUES ('37639', '1', '0', '1', '1');

DELETE FROM `spelleffect_dbc` WHERE `effectSpellId` = '37639';
INSERT INTO `spelleffect_dbc` (`id`, `effect`, `effectApplyAuraName`, `effectBasePoints`, `effectTriggerSpell`, `effectImplicitTargetA`, `effectImplicitTargetB`, `effectSpellId`, `effectIndex`) VALUES ('300015', '64', '0', '0', '36326', '1', '0', '37639', '0');

-- Livin' the Life
UPDATE `creature_template` SET `VehicleId`='899', `ScriptName`='npc_two_shoed_lous_old_house' WHERE (`entry`='42500');

DELETE FROM `gameobject` WHERE `id` = '301065';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('217388', '301065', '0', '1', '1', '-9853.338', '1386.086', '37.903', '0.844', '0', '0', '0.409445', '0.912335', '300', '0', '1', '0');

DELETE FROM `spell_target_position` WHERE `id` IN('79263', '79265');
INSERT INTO `spell_target_position` (`id`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
('79263', '-9842.98', '1397.25', '37.25', '0.63'),
('79265', '-9838.45', '1401.96', '37.6', '3.82');

DELETE FROM `creature_text` WHERE `entry` IN('42492', '42515');
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES
('42492', '0', 'What little humie want? Why you call Glubtok?', '12', '100', 'Raufen - Glubtok event'),
('42515', '0', 'Sad... Is this the life that you had hoped for, Glubtok? Running two-bit extortion operations out of a cave?', '12', '100', 'Raufen - Glubtok event'),
('42492', '1', 'Glubtok crush you!', '12', '100', 'Raufen - Glubtok event'),
('42515', '1', 'Oh will you? Do you dare cross that line and risk your life?', '12', '100', 'Raufen - Glubtok event'),
('42515', '2', 'You may attempt to kill me - and fail - or you may take option two.', '12', '100', 'Raufen - Glubtok event'),
('42492', '2', 'What option two?', '12', '100', 'Raufen - Glubtok event'),
('42515', '3', 'You join me and I shower wealth and power upon you.', '12', '100', 'Raufen - Glubtok event'),
('42492', '3', 'So Glubtok have two choices: die or be rich and powerful?', '12', '100', 'Raufen - Glubtok event'),
('42492', '4', 'Glubtok take choice two.', '12', '100', 'Raufen - Glubtok event'),
('42515', '4', 'I thought you\'d see it my way.', '12', '100', 'Raufen - Glubtok event'),
('42515', '5', 'I will call for you when the dawning is upon us.', '12', '100', 'Raufen - Glubtok event');

UPDATE `creature_text` SET `emote`='1' WHERE `entry` IN('42492', '42515');
