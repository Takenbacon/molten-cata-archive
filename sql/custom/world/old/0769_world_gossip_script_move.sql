-- 2177 menu ID not used

-- double option (handled in C++ script)
DELETE FROM `gossip_menu_option` WHERE (`menu_id`='3862') AND (`id`='1');

-- Quest deprecated
DELETE FROM `gossip_menu_option` WHERE (`menu_id`='5743');

-- The Platinum Discs
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE (`entry`='7172');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '7172' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('7172', '0', '0', '1', '62', '0', '100', '0', '576', '0', '0', '0', '72', '0', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Lore Keeper of Norgannon - On gossip option select - close gossip'),
('7172', '0', '1', '0', '61', '0', '100', '0', '0', '0', '0', '0', '26', '2278', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Lore Keeper of Norgannon - On gossip option select - give quest credit');

-- Parting Gifts
UPDATE `gameobject_template` SET `AIName`='SmartGameObjectAI' WHERE (`entry`='193058');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '193058' AND `source_type` = '1';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('193058', '1', '0', '1', '62', '0', '100', '0', '10028', '0', '0', '0', '85', '58524', '2', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'On Gossip Option Select - Cast Control Eidolon Watcher - Action Invoker'),
('193058', '1', '1', '2', '61', '0', '100', '0', '0', '0', '0', '0', '72', '0', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Eye of Dominion - On link - Close Gossip Option'),
('193058', '1', '2', '3', '61', '0', '100', '0', '0', '0', '0', '0', '85', '58122', '2', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Eye of Dominion - On link - Summon Player Mirror'),
('193058', '1', '3', '0', '61', '0', '100', '0', '0', '0', '0', '0', '15', '13168', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Eye of Dominion - On link - Complete quest');

-- The Broken Front
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='31304');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '31304' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(31304, 0, 0, 0, 62, 0, 100, 0, 10040, 0, 0, 0, 11, 58955, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dying Soldier - On Gossip Option Select - Cast Alliance Quest Aura on player'),
(31304, 0, 1, 2, 62, 0, 100, 0, 10040, 3, 0, 0, 81, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dying Soldier - On Gossip Option Select - Set npcflag'),
(31304, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dying Soldier - On Gossip Option Select - Close Gossip'),
(31304, 0, 3, 4, 62, 0, 100, 0, 10040, 1, 0, 0, 85, 59226, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dying Soldier - On Gossip Option Select - Player cast Finish It on npc'),
(31304, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dying Soldier - On Gossip Option Select - Close Gossip'),
(31304, 0, 6, 7, 8, 0, 100, 0, 59226, 0, 0, 0, 11, 3240, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dying Soldier - On Spellhit - Cast Bloody Explosion on self'),
(31304, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 31312, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Dying Soldier - On Gossip Option Select - Give Kill credit to player'),
(31304, 0, 8, 9, 25, 0, 100, 0, 0, 0, 0, 0, 81, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dying Soldier - On Spawn - Set npcflag'),
(31304, 0, 9, 0, 61, 0, 100, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dying Soldier - On Spawn - Set react state'),
(31304, 0, 10, 0, 19, 0, 100, 0, 13232, 0, 0, 0, 81, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Dying Soldier - On Quest accept - Set npcflag');


-- Catching up with Brann
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='29579');

DELETE FROM `gossip_menu_option` WHERE (`menu_id`='9853');
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`) VALUES ('9853', '0', '0', 'Do you understand me? We should be able to understand each other now.', '1', '1', '0', '0', '0', '0', '0'),
 ('9853', '1', '0', 'What kind of help do you require?', '1', '1', '10145', '0', '0', '0', '0');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='55578');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES ('13', '1', '55578', '0', '0', '31', '0', '3', '29579', '0', '0', '0', '0', '', 'Spell Brann Signal to Self targets Brann');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '29579' AND `source_type` = '0';
DELETE FROM `smart_scripts` WHERE `entryorguid` = '2957900' AND `source_type` = '9';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(29579, 0, 0, 1, 62, 0, 100, 0, 9853, 0, 0, 0, 11, 55579, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard - On gossip select - Spellcast Trigger Brann Signal'),
(29579, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard - On gossip select - Close gossip'),
(29579, 0, 2, 0, 8, 0, 100, 0, 55578, 0, 0, 0, 80, 2957900, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard - On spellhit Brann Signal to Self - Start script'),
(2957900, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Say text0'),
(2957900, 9, 1, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Say text0'),
(2957900, 9, 2, 0, 0, 0, 100, 0, 3100, 3100, 0, 0, 5, 25, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Play emote point'),
(2957900, 9, 3, 0, 0, 0, 100, 0, 3200, 3200, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Say text1'),
(2957900, 9, 4, 0, 0, 0, 100, 0, 5600, 5600, 0, 0, 84, 2, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Player say text2'),
(2957900, 9, 5, 0, 0, 0, 100, 0, 6300, 6300, 0, 0, 1, 3, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Say text3'),
(2957900, 9, 6, 0, 0, 0, 100, 0, 7200, 7200, 0, 0, 84, 4, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Player say text4'),
(2957900, 9, 7, 0, 0, 0, 100, 0, 6400, 6400, 0, 0, 1, 5, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Say text5'),
(2957900, 9, 8, 0, 0, 0, 100, 0, 7200, 7200, 0, 0, 1, 6, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Say text6'),
(2957900, 9, 9, 0, 0, 0, 100, 0, 7200, 7200, 0, 0, 1, 7, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Say text7'),
(2957900, 9, 10, 0, 0, 0, 100, 0, 7200, 7200, 0, 0, 1, 8, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Say text8'),
(2957900, 9, 11, 0, 0, 0, 100, 0, 7100, 7100, 0, 0, 1, 9, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Say text9'),
(2957900, 9, 12, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 33, 29579, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Brann Bronzebeard script - Quest credit');



DELETE FROM `creature_text` WHERE `entry` = '29579';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(29579, 0, 0, 'I... I can understand you now! Well, now that we can talk to each other, you have some explaining to do!', 12, 0, 100, 5, 0, 0, 'Brann Bronzebeard text0'),
(29579, 1, 0, 'How did you get my communicator from the Explorers League?', 12, 0, 100, 5, 0, 0, 'Brann Bronzebeard text1'),
(29579, 2, 0, 'If the Explorers League sent men, I didn\'t see any trace of them. I found your note buried in a camp overrun by iron dwarves.', 12, 0, 100, 0, 0, 0, 'Player text2'),
(29579, 3, 0, 'You have my thanks for dispatching the iron dwarves. But why would the Horde have an interest in me?', 12, 0, 100, 6, 0, 0, 'Brann Bronzebeard text3'),
(29579, 4, 0, 'A scout found the remains of your journal in Thor Modan. We\'ve been looking for you ever since.', 12, 0, 100, 0, 0, 0, 'Player text4'),
(29579, 5, 0, 'That wouldn\'t be Scout Vor\'takh, would it? Even I know of his reputation for ruthlessness. He means to abduct me, then?', 12, 0, 100, 5, 0, 0, 'Brann Bronzebeard text5'),
(29579, 6, 0, 'If you\'ve seen the journal, then you know what I\'ve been discovering. The titans\' own creations are at war with each other!', 12, 0, 100, 5, 0, 0, 'Brann Bronzebeard text6'),
(29579, 7, 0, 'Loken and his iron dwarf minions have ousted the Earthen from Ulduar and taken over the city.', 12, 0, 100, 5, 0, 0, 'Brann Bronzebeard text7'),
(29579, 8, 0, 'If we spend our time and strength fighting with each other, Loken will use Ulduar\'s resources to destroy both Horde and Alliance.', 12, 0, 100, 6, 0, 0, 'Brann Bronzebeard text8'),
(29579, 9, 0, 'Speak to the commander at your post, lad, and persuade him to abandon Vor\'takh\'s foolish plan.', 12, 0, 100, 6, 0, 0, 'Brann Bronzebeard Text10');
