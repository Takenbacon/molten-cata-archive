-- Enable The Mechanar instance (commented out)
-- DELETE FROM `disables` WHERE (`sourceType`='2') AND (`entry`='554');

-- Bosses texts
DELETE FROM `creature_text` WHERE `entry` = '19219';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('19219', '0', '0', 'You should split while you can.', '14', '0', '100', '0', '0', '11162', 'Mechano-Lord Capacitus - Aggro'),
('19219', '1', '0', 'Go ahead, gimme your best shot. I can take it!', '14', '0', '100', '0', '0', '11166', 'Mechano-Lord Capacitus - Yells'),
('19219', '2', '0', 'Think you can hurt me, huh? Think I\'m afraid a\' you?', '14', '0', '100', '0', '0', '11165', 'Mechano-Lord Capacitus - Yells'),
('19219', '3', '0', 'Can\'t say I didn\'t warn you!', '14', '0', '100', '0', '0', '11163', 'Mechano-Lord Capacitus - Killing a player'),
('19219', '3', '1', 'Damn, I\'m good!', '14', '0', '100', '0', '0', '11164', 'Mechano-Lord Capacitus - Killing a player'),
('19219', '4', '0', 'Bully!', '14', '0', '100', '0', '0', '11167', 'Mechano-Lord Capacitus - Death');

DELETE FROM `creature_text` WHERE `entry` = '19221';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('19221', '0', '0', 'Don\'t value your life very much, do you?', '14', '0', '100', '0', '0', '11186', 'sepethrea SAY_AGGRO'),
('19221', '1', '0', 'I am not alone.', '14', '0', '100', '0', '0', '11191', 'sepethrea SAY_SUMMON'),
('19221', '2', '0', 'Think you can take the heat?', '14', '0', '100', '0', '0', '11189', 'sepethrea SAY_DRAGONS_BREATH_1'),
('19221', '2', '1', 'Anar\'endal dracon!', '14', '0', '100', '0', '0', '11190', 'sepethrea SAY_DRAGONS_BREATH_2'),
('19221', '3', '0', 'And don\'t come back!', '14', '0', '100', '0', '0', '11187', 'sepethrea SAY_SLAY1'),
('19221', '3', '1', 'En\'dala finel el\'dal', '14', '0', '100', '0', '0', '11188', 'sepethrea SAY_SLAY2'),
('19221', '4', '0', 'Anu... bala belore...alon.', '14', '0', '100', '0', '0', '11192', 'sepethrea SAY_DEATH');

DELETE FROM `creature_text` WHERE `entry` = '19220';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('19220', '0', '0', 'We are on a strict timetable. You will not interfere!', '14', '0', '100', '0', '0', '11193', 'pathaleon SAY_AGGRO'),
('19220', '1', '0', 'I\'m looking for a team player...', '14', '0', '100', '0', '0', '11197', 'pathaleon SAY_DOMINATION_1'),
('19220', '1', '1', 'You work for me now!', '14', '0', '100', '0', '0', '11198', 'pathaleon SAY_DOMINATION_2'),
('19220', '2', '0', 'Time to supplement my work force.', '14', '0', '100', '0', '0', '11196', 'pathaleon SAY_SUMMON'),
('19220', '3', '0', 'I prefeer to be hands-on...', '14', '0', '100', '0', '0', '11199', 'pathaleon SAY_ENRAGE'),
('19220', '4', '0', 'A minor inconvenience.', '14', '0', '100', '0', '0', '11194', 'pathaleon SAY_SLAY_1'),
('19220', '4', '1', 'Looks like you lose.', '14', '0', '100', '0', '0', '11195', 'pathaleon SAY_SLAY_2'),
('19220', '5', '0', 'The project will... continue.', '14', '0', '100', '0', '0', '11200', 'pathaleon SAY_DEATH');

-- Mechano-Lord Capacitus
UPDATE `creature_template` SET `AIName` = '',`ScriptName` = 'boss_mechano_lord_capacitus' WHERE `entry` =19219;
UPDATE `creature_template` SET `unit_flags`=`unit_flags` |2 |33554432 WHERE `entry` IN (20405,21534); -- Nether Charge

DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (19219,20405);
DELETE FROM `creature_ai_texts` WHERE `entry` BETWEEN -92 AND -87;

DELETE FROM `creature_template_aura` WHERE `entry` IN (20405,21534);
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
('20405','37670'),
('20405', '35150'), -- Nether Charge
('21534','37670'), -- Nether Charge (1)
('21534', '35150');

SET @ENTRY := 20405; -- Nether Charge

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,0,0,0,0,0,100,0,14000,14000,1000,1000,11,35151,0,0,0,0,0,0,0,0,0,0.0,0.0,0.0,0.0,"Nether Bomb - Nether Charge Pulse"),
(@ENTRY,0,1,0,0,0,100,0,0,0,0,0,20,0,0,0,0,0,0,0,0,0,0,0.0,0.0,0.0,0.0,"Nether Charge - No Melee"),
(@ENTRY,0,2,0,0,0,100,0,14000,14000,14000,14000,21,0,0,0,0,0,0,0,0,0,0,0.0,0.0,0.0,0.0,"Nether Charge - Prevent Combat Movement When Start...");

UPDATE `creature_template` SET `faction`='16' WHERE `entry` IN('20405', '21534');

UPDATE `creature_template` SET `AIName`='', `ScriptName`='boss_gatewatcher_gyrokill' WHERE (`entry`='19218');

UPDATE `gameobject_template` SET `flags`='0' WHERE (`entry`='184465');
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN('19218', '19710');
DELETE FROM `creature_text` WHERE `entry` IN('19218', '19710');
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(19218, 0, 0, 'I predict a painful death.', 14, 0, 100, 0, 0, 11101, 'Gatewatcher Gyro-Kill - Aggro'),
(19218, 1, 0, 'Your strategy was flawed.', 14, 0, 100, 0, 0, 11102, 'Gatewatcher Gyro-Kill - On Kill'),
(19218, 1, 1, 'Yes, the only logical outcome.', 14, 0, 100, 0, 0, 11103, 'Gatewatcher Gyro-Kill - On Kill'),
(19218, 2, 0, 'Measure twice; cut once.', 14, 0, 100, 0, 0, 11104, 'Gatewatcher Gyro-Kill - Sawblades'),
(19218, 2, 1, 'If my division is correct you should be quite dead.', 14, 0, 100, 0, 0, 11105, 'Gatewatcher Gyro-Kill - Sawblades'),
(19218, 3, 0, 'An unforeseen... contingency.', 14, 0, 100, 0, 0, 11106, 'Gatewatcher Gyro-Kill - On Death'),
(19710, 0, 0, 'You have approximately five seconds to live.', 14, 0, 100, 0, 0, 11109, 'ironhand SAY_AGGRO_1'),
(19710, 1, 0, 'With the precise angle and velocity...', 14, 0, 100, 0, 0, 11112, 'ironhand SAY_HAMMER_1'),
(19710, 1, 1, 'Low tech yet quiet effective!', 14, 0, 100, 0, 0, 11113, 'ironhand SAY_HAMMER_2'),
(19710, 2, 0, 'A foregone conclusion.', 14, 0, 100, 0, 0, 11110, 'ironhand SAY_SLAY_1'),
(19710, 2, 1, 'The processing will continue a schedule!', 14, 0, 100, 0, 0, 11111, 'ironhand SAY_SLAY_2'),
(19710, 3, 0, 'My calculations did not...', 14, 0, 100, 0, 0, 11114, 'ironhand SAY_DEATH_1'),
(19710, 4, 0, 'raises his hammer menacingly...', 41, 0, 100, 0, 0, 0, 'ironhand EMOTE_HAMMER');

DELETE FROM `creature_loot_template` WHERE `item` IN('30436', '30437');
