-- Enable Magisters Terrace instance (commented out)
-- DELETE FROM `disables` WHERE (`sourceType`='2') AND (`entry`='585')

-- Bosses texts
DELETE FROM `creature_text` WHERE `entry` = '24723';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('24723', '0', '0', 'You only waste my time!', '14', '0', '100', '0', '0', '12378', 'selin SAY_AGGRO'),
('24723', '1', '0', 'My hunger knows no bounds!', '14', '0', '100', '0', '0', '12381', 'selin SAY_ENERGY'),
('24723', '2', '0', 'Yes! I am a god!', '14', '0', '100', '0', '0', '12382', 'selin SAY_EMPOWERED'),
('24723', '3', '0', 'Enough distractions!', '14', '0', '100', '0', '0', '12388', 'selin SAY_KILL_1'),
('24723', '3', '1', 'I am invincible!', '14', '0', '100', '0', '0', '12385', 'selin SAY_KILL_2'),
('24723', '4', '0', 'No! More... I must have more!', '14', '0', '100', '0', '0', '12383', 'selin SAY_DEATH'),
('24723', '5', '0', '%s begins to channel from the nearby Fel Crystal...', '41', '0', '100', '0', '0', '0', 'selin EMOTE_CRYSTAL');

DELETE FROM `creature_text` WHERE `entry` = '24744';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('24744', '0', '0', 'Drain...life!', '14', '0', '100', '0', '0', '12389', 'vexallus SAY_AGGRO'),
('24744', '1', '0', 'Un...con...tainable.', '14', '0', '100', '0', '0', '12392', 'vexallus SAY_ENERGY'),
('24744', '2', '0', 'Un...leash...', '14', '0', '100', '0', '0', '12390', 'vexallus SAY_OVERLOAD'),
('24744', '3', '0', 'Con...sume.', '14', '0', '100', '0', '0', '12393', 'vexallus SAY_KILL'),
('24744', '4', '0', '%s discharges pure energy!', '41', '0', '100', '0', '0', '0', 'vexallus EMOTE_DISCHARGE_ENERGY');

DELETE FROM `creature_text` WHERE `entry` = '24560';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('24560', '0', '0', 'Annihilate them!', '14', '0', '100', '0', '0', '12395', 'delrissa SAY_AGGRO'),
('24560', '1', '0', 'Oh, the horror.', '14', '0', '100', '0', '0', '12398', 'delrissa LackeyDeath1'),
('24560', '2', '0', 'Well, aren\'t you lucky?', '14', '0', '100', '0', '0', '12400', 'delrissa LackeyDeath2'),
('24560', '3', '0', 'Now I\'m getting annoyed.', '14', '0', '100', '0', '0', '12401', 'delrissa LackeyDeath3'),
('24560', '4', '0', 'Lackies be damned! I\'ll finish you myself!', '14', '0', '100', '0', '0', '12403', 'delrissa LackeyDeath4'),
('24560', '5', '0', 'I call that a good start.', '14', '0', '100', '0', '0', '12405', 'delrissa PlayerDeath1'),
('24560', '6', '0', 'I could have sworn there were more of you.', '14', '0', '100', '0', '0', '12407', 'delrissa PlayerDeath2'),
('24560', '7', '0', 'Not really much of a group, anymore, is it?', '14', '0', '100', '0', '0', '12409', 'delrissa PlayerDeath3'),
('24560', '8', '0', 'One is such a lonely number.', '14', '0', '100', '0', '0', '12410', 'delrissa PlayerDeath4'),
('24560', '9', '0', 'It\'s been a kick, really.', '14', '0', '100', '0', '0', '12411', 'delrissa PlayerDeath5'),
('24560', '10', '0', 'Not what I had... planned...', '14', '0', '100', '0', '0', '12397', 'delrissa SAY_DEATH');

DELETE FROM `creature_text` WHERE `entry` = '24664';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('24664', '0', '0', 'Don\'t look so smug! I know what you\'re thinking, but Tempest Keep was merely a set back. Did you honestly believe I would trust the future to some blind, half-night elf mongrel? Oh no, he was merely an instrument, a stepping stone to a much larger plan! It has all led to this, and this time, you will not interfere!', '14', '0', '100', '0', '0', '12413', 'kaelthas MT SAY_AGGRO'),
('24664', '1', '0', 'Vengeance burns!', '14', '0', '100', '0', '0', '12415', 'kaelthas MT SAY_PHOENIX'),
('24664', '2', '0', 'Felomin ashal!', '14', '0', '100', '0', '0', '12417', 'kaelthas MT SAY_FLAMESTRIKE'),
('24664', '3', '0', 'I\'ll turn your world... upside... down...', '14', '0', '100', '0', '0', '12418', 'kaelthas MT SAY_GRAVITY_LAPSE'),
('24664', '4', '0', 'Master... grant me strength.', '14', '0', '100', '0', '0', '12419', 'kaelthas MT SAY_TIRED'),
('24664', '5', '0', 'Do not... get too comfortable.', '14', '0', '100', '0', '0', '12420', 'kaelthas MT SAY_RECAST_GRAVITY'),
('24664', '6', '0', 'My demise accomplishes nothing! The Master will have you! You will drown in your own blood! This world shall burn! Aaaghh!', '14', '0', '100', '0', '0', '12421', 'kaelthas MT SAY_DEATH');

-- Selin Fireheart Crystal Draining
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='3') AND (`SourceEntry`='44320') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='31') AND (`ConditionTarget`='0') AND (`ConditionValue1`='3') AND (`ConditionValue2`='24722');

-- Wrong movement
UPDATE `creature` SET `spawndist`='0', `MovementType`='0' WHERE (`guid`='96875');

UPDATE `creature` SET `spawndist`='0', `MovementType`='0' WHERE (`id`='24722');

-- Vexallus pure energy
UPDATE `creature_template` SET `flags_extra`='0' WHERE (`entry`='24745');
DELETE FROM `creature_template_aura` WHERE `entry` = '24745';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('24745', '44326');

-- Heroic mode haven't quest requirement anymore
UPDATE `access_requirement` SET `quest_done_A`='0', `quest_done_H`='0' WHERE (`mapId`='585') AND (`difficulty`='1');
