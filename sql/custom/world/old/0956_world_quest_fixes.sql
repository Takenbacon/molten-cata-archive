-- To Feralas, To Felwood will be now started by Hero's Call Board
DELETE FROM `gameobject_queststarter` WHERE `quest` IN('28511', '28543');
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
('207321', '28511'),
('207322', '28511'),
('206111', '28511'),
('207321', '28543'),
('207322', '28543'),
('206111', '28543');

-- (9569) Andorhal Force-Commander for Ashes to Ashes
UPDATE `creature_template` SET `faction_A`='2202', `faction_H`='2202' WHERE (`entry`='44450');

-- Nathaniel Dumah for Northridge Lumber Mill
UPDATE `creature_template` SET `faction_A`='2070', `faction_H`='2070' WHERE (`entry`='11616');

-- (13321) Pick-a-Part
DELETE FROM `gameobject` WHERE `id` = '202477';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(7003, 202477, 1, 1, 1, -3388.09, -1961.92, 93.8481, 0, 0, 0, -0.182235, 0.983255, 300, 100, 1),
(7004, 202477, 1, 1, 1, -3365.25, -1903.29, 100.849, 0, 0, 0, -0.66262, 0.748956, 300, 100, 1),
(7005, 202477, 1, 1, 1, -3268.58, -1944.44, 94.8829, 0, 0, 0, 0.953716, 0.300708, 300, 100, 1),
(7006, 202477, 1, 1, 1, -3106.54, -1999.77, 102.179, 0, 0, 0, 0.96363, 0.267241, 300, 100, 1),
(7007, 202477, 1, 1, 1, -3165.16, -2015.49, 92.3847, 0, 0, 0, 0.615661, 0.788011, 300, 100, 1),
(7008, 202477, 1, 1, 1, -3135.51, -2051.93, 89.491, 0, 0, 0, -0.754709, 0.656059, 300, 100, 1),
(7009, 202477, 1, 1, 1, -3151.7, -1993.22, 92.7663, 0, 0, 0, -0.887011, 0.461749, 300, 100, 1),
(7010, 202477, 1, 1, 1, -3214.67, -1998.09, 88.0731, 0, 0, 0, -0.809016, 0.587786, 300, 100, 1),
(7011, 202477, 1, 1, 1, -3272.62, -2041.85, 92.1015, 0, 0, 0, -0.754709, 0.656059, 300, 100, 1),
(7012, 202477, 1, 1, 1, -3301.48, -1988.86, 89.2121, 0, 0, 0, -0.961261, 0.27564, 300, 100, 1),
(7013, 202477, 1, 1, 1, -3295, -2012.46, 89.1325, 0, 0, 0, -0.113203, 0.993572, 300, 100, 1),
(7014, 202477, 1, 1, 1, -3265.96, -1978.83, 90.4064, 0, 0, 0, 0.507538, 0.861629, 300, 100, 1),
(7015, 202477, 1, 1, 1, -3223.27, -1975.93, 83.5454, 0, 0, 0, -0.970295, 0.241925, 300, 100, 1),
(7016, 202477, 1, 1, 1, -3322.68, -1957.91, 82.9883, 0, 0, 0, -0.43051, 0.902586, 300, 100, 1);

-- (14033) Adding Injury to Insult
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='43315') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='31') AND (`ConditionTarget`='0') AND (`ConditionValue1`='3') AND (`ConditionValue2`='24238') AND (`ConditionValue3`='0');

DELETE FROM `spell_area` WHERE (`spell`='43315') AND (`area`='4001') AND (`quest_start`='12481') AND (`aura_spell`='0') AND (`racemask`='690') AND (`gender`='2');

--  (14049) Standards and Practices
UPDATE `gameobject_template` SET `data0`='1393' WHERE `entry` IN('182261', '182262', '182263', '182264');

-- (10713) Black Blood of Yogg-Saron
UPDATE `gameobject_template` SET `data0`='1771', `data1`='188432' WHERE (`entry`='188432');
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='188432') AND (`item`='36725');

UPDATE `gameobject` SET `spawntimesecs`='300' WHERE (`id`='188432');

-- (13031) Coaxing the Spirits
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN('10272', '10277', '10278', '10279');
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`) VALUES
('10272', '0', '0', 'Coax Thundris Windweaver\'s spirit.', '1', '1', '0', '0', '0', '0', '0'),
('10277', '0', '0', 'Coax the spirit out of Sentinel Elissa Starbreeze\'s corpse.', '1', '1', '0', '0', '0', '0', '0'),
('10278', '0', '0', 'Coax Taldan\'s corpse to give up its spirit.', '1', '1', '0', '0', '0', '0', '0'),
('10279', '0', '0', 'Coax the spirit out of Caylais Moonfeather\'s still corpse.', '1', '1', '0', '0', '0', '0', '0');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('33001', '33033', '33035', '33037');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('33001', '33033', '33035', '33037');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('33001', '0', '62', '10272', '33', '33001', '7', 'Raufen - On Gossip Select - Give KC'),
('33033', '0', '62', '10277', '33', '33033', '7', 'Raufen - On Gossip Select - Give KC'),
('33035', '0', '62', '10278', '33', '33035', '7', 'Raufen - On Gossip Select - Give KC'),
('33037', '0', '62', '10279', '33', '33037', '7', 'Raufen - On Gossip Select - Give KC'),
('33001', '1', '62', '10272', '72', '0', '7', 'Raufen - On Gossip Select - Close Gossip'),
('33033', '1', '62', '10277', '72', '0', '7', 'Raufen - On Gossip Select - Close Gossip'),
('33035', '1', '62', '10278', '72', '0', '7', 'Raufen - On Gossip Select - Close Gossip'),
('33037', '1', '62', '10279', '72', '0', '7', 'Raufen - On Gossip Select - Close Gossip');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '15' AND `SourceGroup` IN('10272', '10277', '10278', '10279');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
('15', '10272', '9', '13547', 'Raufen - Show Gossip on quest'),
('15', '10277', '9', '13547', 'Raufen - Show Gossip on quest'),
('15', '10278', '9', '13547', 'Raufen - Show Gossip on quest'),('15', '10279', '9', '13547', 'Raufen - Show Gossip on quest');

-- (11780) Shuttin Her Down
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='77416');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES
('13', '1', '77416', '0', '31', '3', '41314', 'Raufen - Target Support Beam trigger'),
('13', '1', '77416', '1', '31', '3', '41315', 'Raufen - Target Support Beam trigger'),
('13', '1', '77416', '2', '31', '3', '41316', 'Raufen - Target Support Beam trigger'),
('13', '1', '77416', '3', '31', '3', '41317', 'Raufen - Target Support Beam trigger');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('41314', '41315', '41316', '41317');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('41314', '41315', '41316', '41317');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('41314', '8', '77416', '33', '41314', '7', 'Raufen - On Spell Hit - Give KC'),
('41315', '8', '77416', '33', '41315', '7', 'Raufen - On Spell Hit - Give KC'),
('41316', '8', '77416', '33', '41316', '7', 'Raufen - On Spell Hit - Give KC'),
('41317', '8', '77416', '33', '41317', '7', 'Raufen - On Spell Hit - Give KC');

-- (11671) The Depths of Depravity
UPDATE `gameobject` SET `spawntimesecs`='240' WHERE `id` IN('186595', '186587');
UPDATE `gameobject_template` SET `data0`='43', `data1`='186595' WHERE (`entry`='186595');

-- Patience is a Virtue that We Don't Need
UPDATE `gameobject` SET `spawntimesecs`='300' WHERE `id` IN('187659', '187660', '187661');

-- Creature Comforts
UPDATE `gameobject` SET `spawntimesecs`='300' WHERE `id` IN('190541', '190542', '190543');

-- (12987) Equipment Recovery
UPDATE `gameobject` SET `spawntimesecs`='240' WHERE `id` = '191568';

-- (13027) Preparing for the Worst
UPDATE `gameobject` SET `spawntimesecs`='240' WHERE `id` = '188164';

-- The Wondrous Bloodspore
UPDATE `gameobject` SET `spawntimesecs`='240' WHERE `id` = '187902';

-- Hasty Preparations and Down to the Wire
UPDATE `gameobject` SET `spawntimesecs`='300' WHERE `id` = '186591';

-- Daggercap Divin'
UPDATE `gameobject` SET `spawntimesecs`='120' WHERE (`id`='186912');

-- The Dead Rise!
UPDATE `gameobject` SET `spawntimesecs`='360' WHERE `id` IN('187022', '187023', '187026', '187027');

-- Into the Fold
UPDATE `gameobject` SET `spawntimesecs`='180' WHERE `id` IN('188236', '188237', '188238');

-- (13887) From the Ground Up and Why Fabricate When You Can Appropriate?
UPDATE `gameobject_template` SET `flags`='4', `data0`='1691', `data1`='188502' WHERE (`entry`='188502');
UPDATE `gameobject_template` SET `flags`='4', `data0`='1691', `data1`='188503' WHERE (`entry`='188503');
UPDATE `gameobject` SET `spawntimesecs`='180' WHERE `id` IN('188501', '188502', '188503');

-- (10662) Super Strong Metal Plates!
UPDATE `gameobject_template` SET `flags`='4' WHERE `entry` IN('187684', '187685', '187686', '187687');
UPDATE `gameobject` SET `spawntimesecs`='180' WHERE `id` IN('187684', '187685', '187686', '187687');

-- My Pet Roc
UPDATE `gameobject` SET `spawntimesecs`='300' WHERE (`id`='190660');

-- Winterfin Commerce
UPDATE `gameobject` SET `spawntimesecs`='300' WHERE (`id`='187367');

-- Picking Up the Pieces
UPDATE `gameobject_template` SET `data0`='1691', `data1`='187671' WHERE (`entry`='187671');
UPDATE `gameobject` SET `spawntimesecs`='240' WHERE `id` IN('187670', '187671');

-- One Size Does Not Fit All
UPDATE `gameobject` SET `spawntimesecs`='300' WHERE (`id`='186427');

-- The Twin Ziggurats
UPDATE `gameobject` SET `spawntimesecs`='360' WHERE `id` IN('181238', '181239');

-- Emerald Dragon Tears
UPDATE `gameobject_template` SET `flags`='4', `data0`='93', `data1`='188650' WHERE (`entry`='188650');
UPDATE `gameobject` SET `spawntimesecs`='240' WHERE `id` IN('188646', '188650');

-- Scattered To The Wind
UPDATE `gameobject` SET `spawntimesecs`='180' WHERE (`id`='190032');

-- Relics of the Snow Leopard Goddess
UPDATE `gameobject` SET `spawntimesecs`='300' WHERE (`id`='190633');

-- Lifeblood of the Mosswalker Shrine
UPDATE `gameobject` SET `spawntimesecs`='300' WHERE (`id`='190702');

-- Cave Medicine
UPDATE `gameobject` SET `spawntimesecs`='180' WHERE (`id`='192556');

-- Mushroom Mixer
UPDATE `gameobject` SET `spawntimesecs`='300' WHERE (`id`='190399');

-- Pure Evil
UPDATE `gameobject` SET `spawntimesecs`='300' WHERE (`id`='190540');

-- The Artifacts of Steel Gate
UPDATE `gameobject` SET `spawntimesecs`='300' WHERE (`id`='186397');

-- (13266) A New Adornment
DELETE FROM `creature` WHERE `id` = '3696';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('178349', '3696', '1', '1', '1', '0', '1', '1612.51', '-1457.08', '156.712', '0.837758', '120', '0', '0', '1', '0', '0', '0', '0', '0');

-- (13127) Back in the Fight
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='38805');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '38805' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('38805', '0', '8', '72925', '20000', '20000', '33', '38805', '7', 'Raufen - On Spell Hit - Give KC'),
('38805', '1', '8', '72925', '0', '0', '41', '4000', '1', 'Raufen - On Spell Hit - Force Despawn'),
 ('38805', '2', '8', '72925', '0', '0', '1', '0', '1', 'Raufen - On Spell Hit - Talk'),
('38805', '3', '8', '72925', '0', '0', '91', '7', '1', 'Raufen - On Spell Hit - Stand up');

DELETE FROM `creature_text` WHERE `entry` = '38805';
INSERT INTO `creature_text` (`entry`, `id`, `text`, `type`, `probability`, `comment`) VALUES
('38805', '0', 'Can\'t ... give up...', '12', '100', 'Raufen - Say text on spellhit'),
('38805', '1', 'I think I can limp back to the fortress...', '12', '100', 'Raufen - Say text on spellhit'),
('38805', '2', 'Orcs and trolls! Everywhere!', '12', '100', 'Raufen - Say text on spellhit'),
('38805', '3', 'Thank you - this was turning into a massacre...', '12', '100', 'Raufen - Say text on spellhit'),
('38805', '4', 'These bandages reek! I guess I shouldn\'t complain.', '12', '100', 'Raufen - Say text on spellhit'),
('38805', '5', 'Why do these bandages smell like wet dog?', '12', '100', 'Raufen - Say text on spellhit');
