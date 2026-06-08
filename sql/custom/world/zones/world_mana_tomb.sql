-- Enable Mana Tomb instance (commented out)
-- DELETE FROM `disables` WHERE (`sourceType`='2') AND (`entry`='557');

-- Bosses texts
DELETE FROM `creature_text` WHERE `entry` = '18341';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('18341', '0', '0', 'I will feed on your soul.', '14', '0', '100', '0', '0', '10561', 'pandemonius SAY_AGGRO_1'),
('18341', '0', '1', 'So... full of life!', '14', '0', '100', '0', '0', '10562', 'pandemonius SAY_AGGRO_2'),
('18341', '0', '2', 'Do not... resist.', '14', '0', '100', '0', '0', '10563', 'pandemonius SAY_AGGRO_3'),
('18341', '1', '0', 'Yes! I am... empowered!', '14', '0', '100', '0', '0', '10564', 'pandemonius SAY_KILL_1'),
('18341', '1', '1', 'More... I must have more!', '14', '0', '100', '0', '0', '10565', 'pandemonius SAY_KILL_2'),
('18341', '2', '0', 'To the void... once... more..', '14', '0', '100', '0', '0', '10566', 'pandemonius SAY_DEATH'),
('18341', '3', '0', '%s shifts into the void...', '41', '0', '100', '0', '0', '0', 'pandemonius EMOTE_DARK_SHELL');

DELETE FROM `creature_text` WHERE `entry` = '18344';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('18344', '0', '0', 'What is this? You must forgive me, but I was not expecting company. As you can see, we are somewhat preoccupied right now. But no matter. As I am a gracious host, I will tend to you... personally.', '14', '0', '100', '0', '0', '10539', 'shaffar SAY_INTRO'),
('18344', '1', '0', 'We have not yet been properly introduced.', '14', '0', '100', '0', '0', '10541', 'shaffar SAY_AGGRO_1'),
('18344', '1', '1', 'An epic battle. How exciting!', '14', '0', '100', '0', '0', '10542', 'shaffar SAY_AGGRO_2'),
('18344', '1', '2', 'I have longed for a good adventure.', '14', '0', '100', '0', '0', '10543', 'shaffar SAY_AGGRO_3'),
('18344', '2', '0', 'It has been... entertaining.', '14', '0', '100', '0', '0', '10544', 'shaffar SAY_SLAY_1'),
('18344', '2', '1', 'And now we part company.', '14', '0', '100', '0', '0', '10545', 'shaffar SAY_SLAY_2'),
('18344', '3', '0', 'I have such fascinating things to show you.', '14', '0', '100', '0', '0', '10540', 'shaffar SAY_SUMMON'),
('18344', '4', '0', 'I must bid you... farewell.', '14', '0', '100', '0', '0', '10546', 'shaffar SAY_DEAD');

-- Fixed damage of Pandemonius
UPDATE `creature_template` SET `DamageModifier`='4.6' WHERE (`entry`='18341');

-- Wrong movement
UPDATE `creature` SET `spawndist`='0', `MovementType`='0' WHERE (`guid`='91162');
