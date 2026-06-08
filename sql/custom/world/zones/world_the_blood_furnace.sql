-- Enable The Blood Furnace instance (commented out)
-- DELETE FROM `disables` WHERE (`sourceType`='2') AND (`entry`='542');

-- Bosses texts
DELETE FROM `creature_text` WHERE `entry` = '17381';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17381', '0', '0', 'My work must not be interrupted.', '14', '0', '100', '0', '0', '10286', 'the maker SAY_AGGRO_1'),
('17381', '0', '1', 'Perhaps I can find a use for you.', '14', '0', '100', '0', '0', '10287', 'the maker SAY_AGGRO_2'),
('17381', '0', '2', 'Anger... Hate... These are tools I can use.', '14', '0', '100', '0', '0', '10288', 'the maker SAY_AGGRO_3'),
('17381', '1', '0', 'Let\'s see what I can make of you.', '14', '0', '100', '0', '0', '10289', 'the maker SAY_KILL_1'),
('17381', '1', '1', 'It is pointless to resist.', '14', '0', '100', '0', '0', '10290', 'the maker SAY_KILL_2'),
('17381', '2', '0', 'Stay away from... me.', '14', '0', '100', '0', '0', '10291', 'the maker SAY_DIE');

DELETE FROM `creature_text` WHERE `entry` = '17380';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES ('17380', '0', '0', 'Come intruders....', '14', '0', '100', '0', '0', '0', 'broggok SAY_AGGRO');

DELETE FROM `creature_text` WHERE `entry` = '17377';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17377', '0', '0', 'Who dares interrupt... What is this? What have you done? You ruin everything!', '14', '0', '100', '0', '0', '10164', 'kelidan SAY_WAKE'),
('17377', '1', '0', 'You mustn\'t let him loose!', '14', '0', '100', '0', '0', '10166', 'kelidan SAY_ADD_AGGRO_1'),
('17377', '1', '1', 'Ignorant whelps!', '14', '0', '100', '0', '0', '10167', 'kelidan SAY_ADD_AGGRO_2'),
('17377', '1', '2', 'You fools! He\'ll kill us all!', '14', '0', '100', '0', '0', '10168', 'kelidan SAY_ADD_AGGRO_3'),
('17377', '2', '0', 'Just as you deserve!', '14', '0', '100', '0', '0', '10169', 'kelidan SAY_KILL_1'),
('17377', '2', '1', 'Your friends will soon be joining you.', '14', '0', '100', '0', '0', '10170', 'kelidan SAY_KILL_2'),
('17377', '3', '0', 'Closer... Come closer.. and burn!', '14', '0', '100', '0', '0', '10165', 'kelidan SAY_NOVA'),
('17377', '4', '0', 'Good luck... you\'ll need it..', '14', '0', '100', '0', '0', '10171', 'kelidan SAY_DIE');

-- Broggok
UPDATE `gameobject_template` SET `ScriptName`='go_broggok_lever' WHERE (`entry`='181982');

-- Keli'dan the Breaker
DELETE FROM `creature` WHERE `id` = '17653';
