-- Rage Winterchill
DELETE FROM `creature_text` WHERE `entry` = '17767';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17767', '0', '0', 'You have won this battle, but not... the... war.', '14', '0', '100', '0', '0', '11026', 'Rage Winterchill - SAY_ONDEATH'),
('17767', '1', '0', 'All life must perish!', '14', '0', '100', '0', '0', '11025', 'Rage Winterchill - SAY_ONSLAY1'),
('17767', '1', '1', 'Victory to the Legion!', '14', '0', '100', '0', '0', '11057', 'Rage Winterchill - SAY_ONSLAY2'),
('17767', '2', '0', 'Crumble and rot!', '14', '0', '100', '0', '0', '11023', 'Rage Winterchill - SAY_DECAY1'),
('17767', '2', '1', 'Ashes to ashes, dust to dust!', '14', '0', '100', '0', '0', '11055', 'Rage Winterchill - SAY_DECAY2'),
('17767', '3', '0', 'Succumb to the icy chill... of death.', '14', '0', '100', '0', '0', '11024', 'Rage Winterchill - SAY_NOVA1'),
('17767', '3', '1', 'It will be much colder in your grave.', '14', '0', '100', '0', '0', '11058', 'Rage Winterchill - SAY_NOVA2'),
('17767', '4', '0', 'The Legion\'s final conquest has begun! Once again the subjugation of this world is within our grasp. Let none survive!', '14', '0', '100', '0', '0', '11022', 'Rage Winterchill - SAY_ONAGGRO');

-- Anetheron
DELETE FROM `creature_text` WHERE `entry` = '17808';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17808', '0', '0', 'The clock... is still... ticking.', '14', '0', '100', '0', '0', '10982', 'Anetheron - SAY_ONDEATH'),
('17808', '1', '0', 'Your hopes are lost!', '14', '0', '100', '0', '0', '10981', 'Anetheron - SAY_ONSLAY1'),
('17808', '1', '1', 'Scream for me.', '14', '0', '100', '0', '0', '11038', 'Anetheron - SAY_ONSLAY2'),
('17808', '1', '2', 'Pity, no time for a slow death!', '14', '0', '100', '0', '0', '11039', 'Anetheron - SAY_ONSLAY3'),
('17808', '2', '0', 'The swarm is eager to feed.', '14', '0', '100', '0', '0', '10979', 'Anetheron - SAY_SWARM1'),
('17808', '2', '1', 'Pestilence upon you!', '14', '0', '100', '0', '0', '11037', 'Anetheron - SAY_SWARM2'),
('17808', '3', '0', 'You look tired....', '14', '0', '100', '0', '0', '10978', 'Anetheron - SAY_SLEEP1'),
('17808', '3', '1', 'Sweet dreams.', '14', '0', '100', '0', '0', '11545', 'Anetheron - SAY_SLEEP2'),
('17808', '4', '0', 'Let fire rain from above!', '14', '0', '100', '0', '0', '10980', 'Anetheron - SAY_INFERNO1'),
('17808', '4', '1', 'Earth and sky shall burn!', '14', '0', '100', '0', '0', '11036', 'Anetheron - SAY_INFERNO2'),
('17808', '5', '0', 'You are defenders of a doomed world! Flee here, and perhaps you will prolong your pathetic lives!', '14', '0', '100', '0', '0', '10977', 'Anetheron - SAY_ONAGGRO');

-- Kaz'rogal
DELETE FROM `creature_text` WHERE `entry` = '17888';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17888', '0', '0', 'Shaza-kiel!', '14', '0', '100', '0', '0', '11017', 'Kazrogal - SAY_ONSLAY1'),
('17888', '0', '1', 'You are nothing!', '14', '0', '100', '0', '0', '11053', 'Kazrogal - SAY_ONSLAY2'),
('17888', '0', '2', 'Miserable nuisance!', '14', '0', '100', '0', '0', '11054', 'Kazrogal - SAY_ONSLAY3'),
('17888', '1', '0', 'Your death will be a painful one.', '14', '0', '100', '0', '0', '11016', 'Kazrogal - SAY_MARK1'),
('17888', '1', '1', 'You... are marked.', '14', '0', '100', '0', '0', '11052', 'Kazrogal - SAY_MARK2'),
('17888', '2', '0', 'Cry for mercy! Your meaningless lives will soon be forfeit!', '14', '0', '100', '0', '0', '11015', 'Kazrogal - SAY_ONAGGRO');

-- Azgalor
DELETE FROM `creature_text` WHERE `entry` = '17842';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17842', '0', '0', 'Your time is almost... up.', '14', '0', '100', '0', '0', '11002', 'Azgalor - SAY_ONDEATH'),
('17842', '1', '0', 'Reesh, hokta!', '14', '0', '100', '0', '0', '11001', 'Azgalor - SAY_ONSLAY1'),
('17842', '1', '1', 'Don\'t fight it.', '14', '0', '100', '0', '0', '11048', 'Azgalor - SAY_ONSLAY2'),
('17842', '1', '2', 'No one is going to save you.', '14', '0', '100', '0', '0', '11047', 'Azgalor - SAY_ONSLAY3'),
('17842', '2', '0', 'Just a taste... of what awaits you.', '14', '0', '100', '0', '0', '11046', 'Azgalor - SAY_DOOM1'),
('17842', '2', '1', 'Suffer, you despicable insect!', '14', '0', '100', '0', '0', '11000', 'Azgalor - SAY_DOOM2'),
('17842', '3', '0', 'Abandon all hope! The Legion has returned to finish what was begun so many years ago. This time, there will be no escape!', '14', '0', '100', '0', '0', '10999', 'Azgalor - SAY_ONAGGRO');

-- Archimonde
DELETE FROM `creature_text` WHERE `entry` = '17968';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17968', '1', '0', 'Your resistance is insignificant.', '14', '0', '100', '0', '0', '10987', 'Archimonde - SAY_AGGRO'),
('17968', '2', '0', 'This world will burn!', '14', '0', '100', '0', '0', '10990', 'Archimonde - SAY_DOOMFIRE1'),
('17968', '2', '1', 'Manach sheek-thrish!', '14', '0', '100', '0', '0', '11041', 'Archimonde - SAY_DOOMFIRE2'),
('17968', '3', '0', 'A-kreesh!', '14', '0', '100', '0', '0', '11041', 'Archimonde - SAY_AIR_BURST1'),
('17968', '3', '1', 'Away, vermin!', '14', '0', '100', '0', '0', '10989', 'Archimonde - SAY_AIR_BURST2'),
('17968', '4', '0', 'All creation will be devoured.', '14', '0', '100', '0', '0', '11044', 'Archimonde - SAY_SLAY1'),
('17968', '4', '1', 'Your soul will languish for eternity.', '14', '0', '100', '0', '0', '10991', 'Archimonde - SAY_SLAY12'),
('17968', '4', '2', 'I am the coming of the end!', '14', '0', '100', '0', '0', '11045', 'Archimonde - SAY_SLAY3'),
('17968', '5', '0', 'At last it is here! Mourn and lament the passing of all you have ever known, and all that would have been! Hach min corai!', '14', '0', '100', '0', '0', '10993', 'Archimonde - SAY_ENRAGE'),
('17968', '6', '0', 'No, it cannot be! Nooo!', '14', '0', '100', '0', '0', '10992', 'Archimonde - SAY_DEATH'),
('17968', '7', '0', 'You are mine now.', '14', '0', '100', '0', '0', '10988', 'Archimonde - SAY_SOUL_CHARGE1'),
('17968', '7', '1', 'Bow to my will.', '14', '0', '100', '0', '0', '11042', 'Archimonde - SAY_SOUL_CHARGE2');

-- Jaina
DELETE FROM `creature_text` WHERE `entry` = '17772';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17772', '0', '0', 'I\'m in jeopardy! Help me if you can!', '14', '0', '100', '0', '0', '11007', 'jaina hyjal ATTACKED 1'),
('17772', '0', '1', 'They\'ve broken through!', '14', '0', '100', '0', '0', '11049', 'jaina hyjal ATTACKED 2'),
('17772', '1', '0', 'Don\'t give up! We must prevail!', '14', '0', '100', '0', '0', '11006', 'jaina hyjal BEGIN'),
('17772', '2', '0', 'Stay alert! Another wave approaches.', '14', '0', '100', '0', '0', '11008', 'jaina hyjal INCOMING'),
('17772', '3', '0', 'Hold them back as long as possible!', '14', '0', '100', '0', '0', '11050', 'jaina hyjal RALLY 1'),
('17772', '3', '1', 'We must hold strong!', '14', '0', '100', '0', '0', '11051', 'jaina hyjal RALLY 2'),
('17772', '4', '0', 'We are lost! Fall back!', '14', '0', '100', '0', '0', '11009', 'jaina hyjal FAILURE'),
('17772', '5', '0', 'We have won valuable time. Now we must pull back.', '14', '0', '100', '0', '0', '11011', 'jaina hyjal SUCCESS'),
('17772', '6', '0', 'I did... my best.', '14', '0', '100', '0', '0', '11010', 'jaina hyjal DEATH');

-- Thrall
DELETE FROM `creature_text` WHERE `entry` = '17852';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17852', '0', '0', 'I will lay down for no one!', '14', '0', '100', '0', '0', '11031', 'thrall hyjal ATTACKED 1'),
('17852', '0', '1', 'Bring the fight to me and pay with your lives!', '14', '0', '100', '0', '0', '11061', 'thrall hyjal ATTACKED 2'),
('17852', '1', '0', 'Hold them back! Do not falter!', '14', '0', '100', '0', '0', '11030', 'thrall hyjal BEGIN'),
('17852', '2', '0', 'Make ready for another wave! LOK-TAR OGAR!', '14', '0', '100', '0', '0', '11032', 'thrall hyjal INCOMING'),
('17852', '3', '0', 'Victory or Death!', '14', '0', '100', '0', '0', '11059', 'thrall hyjal RALLY 1'),
('17852', '3', '1', 'Do not give an inch of ground!', '14', '0', '100', '0', '0', '11060', 'thrall hyjal RALLY 2'),
('17852', '4', '0', 'It is over! Withdraw! We have failed....', '14', '0', '100', '0', '0', '11033', 'thrall hyjal FAILURE'),
('17852', '5', '0', 'We have played our part, and done well at that. It is up to the others now.', '14', '0', '100', '0', '0', '11035', 'thrall hyjal SUCCESS'),
('17852', '6', '0', 'Uraaa...', '14', '0', '100', '0', '0', '11034', 'thrall hyjal DEATH');

