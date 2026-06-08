-- Enable Gundarak instance (commented out)
-- DELETE FROM `disables` WHERE (`sourceType`='2') AND (`entry`='604');

-- Bosses texts
DELETE FROM `creature_text` WHERE `entry` = '29304';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('29304', '0', '0', '%s begins to transform!', '41', '0', '100', '0', '0', '0', 'Slad\'ran EMOTE_TRANSFORM'),
('29304', '1', '0', 'Ye not breathin\'! Good.', '12', '0', '100', '0', '0', '14446', 'Slad\'ran SAY_SLAY_1'),
('29304', '1', '1', 'You ssscared now?', '12', '0', '100', '0', '0', '14447', 'Slad\'ran SAY_SLAY_2'),
('29304', '1', '2', 'I\'ll eat you next, mon!', '12', '0', '100', '0', '0', '14448', 'Slad\'ran SAY_SLAY_3'),
('29304', '2', '0', 'I sssee now... Ssscourge wasss not... our greatessst enemy...', '12', '0', '100', '0', '0', '14449', 'Slad\'ran SAY_DEATH'),
('29304', '3', '0', 'Minionsss of the scale, heed my call!', '12', '0', '100', '0', '0', '14444', 'Slad\'ran SAY_SUMMON_SNAKES'),
('29304', '4', '0', 'A thousssand fangs gonna rend your flesh!', '12', '0', '100', '0', '0', '14445', 'Slad\'ran SAY_SUMMON_CONSTRICTORS'),
('29304', '5', '0', '%s begins to cast Poison Nova!', '41', '0', '100', '0', '0', '0', 'Slad\'ran - EMOTE_NOVA');

DELETE FROM `creature_text` WHERE `entry` = '29305';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('29305', '0', '0', 'We fought back da Scourge. What chance joo be thinkin\' JOO got?', '14', '0', '100', '0', '0', '14721', 'moorabi SAY_AGGRO'),
('29305', '1', '0', 'Who gonna stop me; you? ', '14', '0', '100', '0', '0', '14726', 'moorabi SAY_SLAY_1'),
('29305', '1', '1', 'Not so tough now.', '14', '0', '100', '0', '0', '14727', 'moorabi SAY_SLAY_2'),
('29305', '1', '2', 'I crush you, cockroaches!', '14', '0', '100', '0', '0', '14725', 'moorabi - SAY_SLAY_3'),
('29305', '2', '0', 'If our gods can die... den so can we... ', '14', '0', '100', '0', '0', '14728', 'moorabi SAY_DEATH'),
('29305', '3', '0', 'Get ready for somethin\'... much... BIGGAH! ', '14', '0', '100', '0', '0', '14722', 'moorabi SAY_TRANSFORM'),
('29305', '4', '0', 'Da ground gonna swallow you up', '14', '0', '100', '0', '0', '14723', 'moorabi SAY_QUAKE'),
('29305', '5', '0', '%s begins to transform!', '41', '0', '100', '0', '0', '0', 'moorabi EMOTE_TRANSFORM');

DELETE FROM `creature_text` WHERE `entry` = '29306';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES ('29306', '0', '0', 'I\'m gonna spill your guts, mon!', '14', '0', '100', '0', '0', '14430', 'Gal\'darah SAY_AGGRO'),
('29306', '1', '0', 'What a rush!', '14', '0', '100', '0', '0', '14436', 'Gal\'darah SAY_SLAY_1'),
('29306', '1', '1', 'Who needs gods when we ARE gods?', '14', '0', '100', '0', '0', '14437', 'Gal\'darah SAY_SLAY_2'),
('29306', '1', '2', 'I told ya so!', '14', '0', '100', '0', '0', '14438', 'Gal\'darah SAY_SLAY_3'),
('29306', '2', '0', 'Even the mighty... can fall.', '14', '0', '100', '0', '0', '14439', 'Gal\'darah SAY_DEATH'),
('29306', '3', '0', 'Gut them! Impale them!', '14', '0', '100', '0', '0', '14433', 'Gal\'darah SAY_SUMMON_RHINO_1'),
('29306', '3', '1', 'KILL THEM ALL!', '14', '0', '100', '0', '0', '14434', 'Gal\'darah SAY_SUMMON_RHINO_2'),
('29306', '3', '2', 'Say hello to my BIG friend!', '14', '0', '100', '0', '0', '14435', 'Gal\'darah SAY_SUMMON_RHINO_3'),
('29306', '4', '0', 'Ain\'t gonna be nottin\' left after this!', '14', '0', '100', '0', '0', '14431', 'Gal\'darah SAY_TRANSFORM_1'),
('29306', '5', '0', 'You wanna see power? I\'m gonna show you power!', '14', '0', '100', '0', '0', '14432', 'Gal\'darah SAY_TRANSFORM_2');

-- Achievement: Snakes. Why'd It Have To Be Snakes?
DELETE FROM `disables` WHERE (`sourceType`='4') AND (`entry`='7363');
UPDATE `achievement_criteria_template` SET `ScriptName`='achievement_snakes_whyd_it_have_to_be_snakes' WHERE (`id`='7363');

-- Achievement: Less-rabi
DELETE FROM `disables` WHERE (`sourceType`='4') AND (`entry`='7319');
UPDATE `achievement_criteria_template` SET `ScriptName`='achievement_less_rabi' WHERE (`id`='7319');

-- Achievement: Share The Love
DELETE FROM `disables` WHERE (`sourceType`='4') AND (`entry`='7583');
UPDATE `achievement_criteria_template` SET `ScriptName`='achievement_share_the_love' WHERE (`id`='7583');

-- Wrong Movements
UPDATE `creature` SET `spawndist`='5' WHERE `guid` IN('127079', '127078', '127077', '1270796');

UPDATE `creature` SET `spawndist`='0', `MovementType`='0' WHERE `guid` IN('127075', '127074', '127073', '127072', '127071', '127046');

-- Living Mojo properly spawned @ heroic
UPDATE `creature` SET `spawnMask`='3' WHERE (`id`='29830');
