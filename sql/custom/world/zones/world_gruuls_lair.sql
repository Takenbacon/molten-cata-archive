-- High King Maulgar
DELETE FROM `creature_text` WHERE `entry` = '18831';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('18831', '0', '0', 'Gronn are the real power in Outland!', '14', '0', '100', '0', '0', '11367', 'maulgar SAY_AGGRO'),
('18831', '1', '0', 'You will not defeat the hand of Gruul!', '14', '0', '100', '0', '0', '11368', 'maulgar SAY_ENRAGE'),
('18831', '2', '0', 'You won\'t kill next one so easy.', '14', '0', '100', '0', '0', '11369', 'maulgar SAY_OGRE_DEATH1'),
('18831', '2', '1', 'Pah! Does not prove anything!', '14', '0', '100', '0', '0', '11370', 'maulgar SAY_OGRE_DEATH2'),
('18831', '2', '2', 'I\'m not afraid of you!', '14', '0', '100', '0', '0', '11371', 'maulgar SAY_OGRE_DEATH3'),
('18831', '2', '3', 'Good, now you fight me!', '14', '0', '100', '0', '0', '11372', 'maulgar SAY_OGRE_DEATH4'),
('18831', '3', '0', 'You not so tough after all!', '14', '0', '100', '0', '0', '11373', 'maulgar SAY_SLAY1'),
('18831', '3', '1', '%s laughs.', '14', '0', '100', '0', '0', '11374', 'maulgar SAY_SLAY2'),
('18831', '3', '2', 'Maulgar is king!', '14', '0', '100', '0', '0', '11375', 'maulgar SAY_SLAY3'),
('18831', '4', '0', 'Gruul... will crush you.', '14', '0', '100', '0', '0', '11376', 'maulgar SAY_DEATH');

-- Gruul
DELETE FROM `creature_text` WHERE `entry` = '19044';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('19044', '0', '0', 'Come.... and die.', '14', '0', '100', '0', '0', '11355', 'gruul SAY_AGGRO'),
('19044', '1', '0', 'Scurry.', '14', '0', '100', '0', '0', '11356', 'gruul SAY_SLAM1'),
('19044', '1', '1', 'No escape.', '14', '0', '100', '0', '0', '11357', 'gruul SAY_SLAM2'),
('19044', '2', '0', 'Stay.', '14', '0', '100', '0', '0', '11358', 'gruul SAY_SHATTER1'),
('19044', '2', '1', 'Beg for life.', '14', '0', '100', '0', '0', '11359', 'gruul SAY_SHATTER2'),
('19044', '3', '0', 'No more.', '14', '0', '100', '0', '0', '11360', 'gruul SAY_SLAY1'),
('19044', '3', '1', 'Unworthy.', '14', '0', '100', '0', '0', '11361', 'gruul SAY_SLAY2'),
('19044', '3', '2', 'Die.', '14', '0', '100', '0', '0', '11362', 'gruul SAY_SLAY3'),
('19044', '4', '0', 'Aaargh...', '14', '0', '100', '0', '0', '11363', 'gruul SAY_DEATH'),
('19044', '5', '0', '%s grows in size!', '16', '0', '100', '0', '0', '0', 'gruul EMOTE_GROW');
