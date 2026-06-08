-- Enable The Botanica Instance (commented out)
-- DELETE FROM `disables` WHERE (`sourceType`='2') AND (`entry`='553');

UPDATE `instance_template` SET `script`='instance_the_botanica' WHERE (`map`='553');

-- Bosses texts
DELETE FROM `creature_text` WHERE `entry` = '17976';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17976', '0', '0', 'Step forward! I will see that you are properly welcomed.', '14', '0', '100', '0', '0', '11071', 'Commander Sarannis - On Aggro Say'),
('17976', '1', '0', 'Oh stop your whimpering.', '14', '0', '100', '0', '0', '11072', 'Commander Sarannis - On Player Death Say'),
('17976', '1', '1', 'Mission accomplished.', '14', '0', '100', '0', '0', '11073', 'Commander Sarannis - On Player Death Say'),
('17976', '2', '0', 'You are no longer dealing with some underling.', '14', '0', '100', '0', '0', '11076', 'Commander Sarannis - On Cast Arcane Resonance Say'),
('17976', '3', '0', 'Band\'or shorel\'aran!', '14', '0', '100', '0', '0', '11077', 'Commander Sarannis - On Cast Arcane Devastation Say'),
('17976', '4', '0', '%s calls for reinforcements.', '16', '0', '100', '0', '0', '0', 'Commander Sarannis - On HP@50% Summon emote'),
('17976', '5', '0', 'Guards! Come and kill these intruders!', '14', '0', '100', '0', '0', '11078', 'Commander Sarannis - On HP@50% Summon Say'),
('17976', '6', '0', 'I have not yet... begun to...', '14', '0', '100', '0', '0', '11079', 'Commander Sarannis - On Death Say');

DELETE FROM `creature_text` WHERE `entry` = '17975';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17975', '0', '0', 'What are you doing? These specimens are very delicate!', '14', '0', '100', '0', '0', '11144', 'High Botanist Freywinn - Aggro Say'),
('17975', '1', '0', 'Your lifecycle is now concluded!', '14', '0', '100', '0', '0', '11145', 'High Botanist Freywinn - Kill Plant as Bloodelf Say'),
('17975', '1', '1', 'You will feed the worms.', '14', '0', '100', '0', '0', '11146', 'High Botanist Freywinn - Shapeshifting Say'),
('17975', '2', '0', 'Endorel aluminor!', '14', '0', '100', '0', '0', '11147', 'High Botanist Freywinn - Shapeshifting Say'),
('17975', '3', '0', 'Nature bends to my will!', '14', '0', '100', '0', '0', '11148', 'High Botanist Freywinn - Summoning Plants Say'),
('17975', '4', '0', 'The specimens... must be... preserved.', '14', '0', '100', '0', '0', '11149', 'High Botanist Freywinn - Death Say'),
('17975', '5', '0', '...thorny vines...mumble...ouch!', '12', '0', '100', '0', '0', '0', 'High Botanist Freywinn - OOC Random Say'),
('17975', '5', '1', '...mumble mumble...', '12', '0', '100', '0', '0', '0', 'High Botanist Freywinn - OOC Random Say'),
('17975', '5', '2', '...mumble...Petals of Fire...mumble...', '12', '0', '100', '0', '0', '0', 'High Botanist Freywinn - OOC Random Say'),
('17975', '5', '3', '...with the right mixture, perhaps...', '12', '0', '100', '0', '0', '0', 'High Botanist Freywinn - OOC Random Say');

DELETE FROM `creature_text` WHERE `entry` = '17978';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17978', '0', '0', 'What aggravation is this? You will die!', '14', '0', '100', '0', '0', '11205', 'Thorngrin the Tender - Aggro Say'),
('17978', '1', '0', 'You seek a prize, eh? How about death?', '14', '0', '100', '0', '0', '11206', 'Thorngrin the Tender - 20% Health Say'),
('17978', '2', '0', 'I hate to say I told you so...', '14', '0', '100', '0', '0', '11207', 'Thorngrin the Tender - Player Death Say'),
('17978', '3', '0', 'Your life will be mine!', '14', '0', '100', '0', '0', '11208', 'Thorngrin the Tender - Cast Sacrifice Say'),
('17978', '4', '0', 'I revel in your pain!', '14', '0', '100', '0', '0', '11209', 'Thorngrin the Tender - 50% Health Say'),
('17978', '5', '0', 'I\'ll incinerate you!', '14', '0', '100', '0', '0', '11210', 'Thorngrin the Tender - Cast Hellfire Say'),
('17978', '5', '1', 'Scream while you burn!', '14', '0', '100', '0', '0', '11211', 'Thorngrin the Tender - Cast Hellfire Say'),
('17978', '6', '0', 'You won\'t... get far.', '14', '0', '100', '0', '0', '11212', 'Thorngrin the Tender - On Death Say'),
('17978', '7', '0', '%s becomes enraged!', '16', '0', '100', '0', '0', '0', 'Thorngrin the Tender - On Enrage Say');

DELETE FROM `creature_text` WHERE `entry` = '17977';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17977', '0', '0', 'Who disturbs this sanctuary?', '14', '0', '100', '0', '0', '11230', 'warp SAY_AGGRO'),
('17977', '1', '0', 'You must die! But wait: this does not-- No, no... you must die!', '14', '0', '100', '0', '0', '11231', 'warp SAY_SLAY_1'),
('17977', '1', '1', 'What am I doing? Why do I...', '14', '0', '100', '0', '0', '11232', 'warp SAY_SLAY_2'),
('17977', '2', '0', 'Children, come to me!', '14', '0', '100', '0', '0', '11233', 'warp SAY_SUMMON_1'),
('17977', '2', '1', 'Maybe this is not-- No, we fight! Come to my aid.', '14', '0', '100', '0', '0', '11234', 'warp SAY_SUMMON_2'),
('17977', '3', '0', 'So... confused. Do not... belong here!', '14', '0', '100', '0', '0', '11235', 'warp SAY_DEATH');

-- Wrong movement set for static creatures
UPDATE `creature` SET `spawndist`='0', `MovementType`='0' WHERE `guid` IN('83152', '83151', '83155', '83154', '82986', '82987', '82989', '83076', '82990');

-- Commander Sarannis
UPDATE `creature_template` SET `AIName`='', `ScriptName`='boss_commander_sarannis' WHERE (`entry`='17976');

DELETE FROM `creature_ai_texts` WHERE `entry` BETWEEN '-1282' AND '-1277';
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = '17976';

DELETE FROM `spell_script_names` WHERE `spell_id` = '34803';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('34803', 'spell_commander_sarannis_summon_reinforcements');

-- Warp Splinter's Sapling movement speed
UPDATE `creature_template` SET `speed_walk`='0.8', `speed_run`='0.8' WHERE (`entry`='19949');

-- Summoned Bloodwarder Mender
UPDATE `creature_template` SET `faction`='16' WHERE `entry` IN('21568', '20083');

-- Thorngrin the Tender
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = '17978';

UPDATE `creature_template` SET `AIName`='', `ScriptName`='thorngrin_the_tender' WHERE (`entry`='17978');
