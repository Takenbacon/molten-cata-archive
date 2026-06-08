DELETE FROM `creature_text` WHERE `entry` = '3983';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('3983', '0', '0', 'Tell me... tell me everything!', '14', '0', '100', '0', '0', '5847', 'vishas SAY_AGGRO'),
('3983', '1', '0', 'Naughty secrets!', '14', '0', '100', '0', '0', '5849', 'vishas SAY_HEALTH1'),
('3983', '2', '0', 'I\'ll rip the secrets from your flesh!', '14', '0', '100', '0', '0', '5850', 'vishas SAY_HEALTH2'),
('3983', '3', '0', 'Purged by pain!', '14', '0', '100', '0', '0', '5848', 'vishas SAY_KILL');

DELETE FROM `creature_text` WHERE `entry` = '4543';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('4543', '0', '0', 'We hunger for vengeance.', '14', '0', '100', '0', '0', '5844', 'thalnos SAY_AGGRO'),
('4543', '1', '0', 'No rest, for the angry dead.', '14', '0', '100', '0', '0', '5846', 'thalnos SAY_HEALTH'),
('4543', '2', '0', 'More... More souls.', '14', '0', '100', '0', '0', '5845', 'thalnos SAY_KILL');

DELETE FROM `creature_text` WHERE `entry` = '3977';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('3977', '0', '0', 'What, Mograine has fallen? You shall pay for this treachery!', '14', '0', '100', '0', '0', '5838', 'whitemane SAY_WH_INTRO'),
('3977', '1', '0', 'The Light has spoken!', '14', '0', '100', '0', '0', '5839', 'whitemane SAY_WH_KILL'),
('3977', '2', '0', 'Arise, my champion!', '14', '0', '100', '0', '0', '5840', 'whitemane SAY_WH_RESSURECT');

DELETE FROM `creature_text` WHERE `entry` = '3976';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('3976', '0', '0', 'Infidels! They must be purified!', '14', '0', '100', '0', '0', '5835', 'mograine SAY_MO_AGGRO'),
('3976', '1', '0', 'Unworthy!', '14', '0', '100', '0', '0', '5836', 'mograine SAY_MO_KILL'),
('3976', '2', '0', 'At your side, milady!', '14', '0', '100', '0', '0', '5837', 'mograine SAY_MO_RESSURECTED');

DELETE FROM `creature_text` WHERE `entry` = '3974';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('3974', '0', '0', 'Release the hounds!', '14', '0', '100', '0', '0', '5841', 'loksey SAY_AGGRO');

DELETE FROM `creature_text` WHERE `entry` = '3975';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('3975', '0', '0', 'Ah, I have been waiting for a real challenge!', '14', '0', '100', '0', '0', '5830', 'herod SAY_AGGRO'),
('3975', '1', '0', 'Blades of Light!', '14', '0', '100', '0', '0', '5832', 'herod SAY_WHIRLWIND'),
('3975', '2', '0', 'Light, give me strength!', '14', '0', '100', '0', '0', '5833', 'herod SAY_ENRAGE'),
('3975', '3', '0', 'Hah, is that all?', '14', '0', '100', '0', '0', '5831', 'herod SAY_KILL'),
('3975', '4', '0', '%s becomes enraged!', '16', '0', '100', '0', '0', '0', 'herod EMOTE_ENRAGE');

DELETE FROM `creature_text` WHERE `entry` = '6487';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('6487', '0', '0', 'You will not defile these mysteries!', '14', '0', '100', '0', '0', '5842', 'doan SAY_AGGRO'),
('6487', '1', '0', 'Burn in righteous fire!', '14', '0', '100', '0', '0', '5843', 'doan SAY_SPECIALAE');

DELETE FROM `creature_text` WHERE `entry` = '3981';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('3981', '0', '0', 'The monster got what he deserved.', '12', '0', '100', '0', '0', '0', 'vishas SAY_TRIGGER_VORREL');

UPDATE `creature_template` SET `minlevel`='36', `maxlevel`='39' WHERE (`entry`='4540');

-- Spawn missing quest-givers
DELETE FROM `creature` WHERE `id` IN('44746', '44805', '44728', '44741', '44738');
SET @GUID = (SELECT max(guid) FROM creature);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(@GUID +1, '44746', '189', '1', '1', '2460', '1', '934.095', '1400.697', '18.341', '3.143', '300', '0', '0', '252', '0', '0', '0', '0', '0', '0'),
(@GUID +2, '44805', '189', '1', '1', '0', '1', '974.896', '1398.953', '27.136', '3.151', '300', '0', '0', '126', '0', '0', '0', '0', '0', '0'),
(@GUID +3, '44728', '189', '1', '1', '2460', '1', '1693.197', '1098.122', '6.82', '0.029', '300', '0', '0', '252', '0', '0', '0', '0', '0', '0'),
(@GUID +4, '44741', '189', '1', '1', '2460', '1', '1624.607', '-349.833', '18.008', '1.602', '300', '0', '0', '252', '0', '0', '0', '0', '0', '0'),
(@GUID +5, '44738', '189', '1', '1', '2460', '1', '281.041', '-228.224', '18.531', '3.137', '300', '0', '0', '252', '0', '0', '0', '0', '0', '0');
