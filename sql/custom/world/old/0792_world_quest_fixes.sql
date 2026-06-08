-- Murder Was The Case That They Gave Me
UPDATE `creature_template` SET `npcflag`='1', `ScriptName`='npc_homeless_stormwind_citizen' WHERE `entry` IN('42384', '42386');

DELETE FROM `creature_text` WHERE `entry` IN ('42384', '42386');

INSERT INTO `creature_text` (`entry`, `text`, `type`, `probability`) VALUES ('42386', 'Listen, pal. I don\'t want any trouble, ok? I didn\'t see who murdered \'em, but I sure heard it! Lots of yelling. Human voices... you dig? Now get out of here before I change my mind about beating you up and takin\' your shoes.', '12', '100');
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`) VALUES
('42386', '1', 'I didn\'t see who killed \'m, bub/sis, but I got a whiff. Smelled rich, kinda like you. Damn shame too. Furlbrows were a fixture around here. Nice people, always willin\' to share a meal or a patch of dirt.', '12', '100'),
('42386', '2', 'Who killed the Furlbrows? I\'ll tell you who killed the Furlbrows: KING VARIAN WRYNN. THAT\'S WHO! And he\'s killin\' the rest of us too. One bum at a time. The only thing I can tell you is that I saw some gnolls leavin\' the place a few hours before the law arrived.', '12', '100'),
('42386', '3', 'Between you, me, and the tree, murlocs killed the Furlbrows. Yep, saw \'em with my own two eyes. Think they\'d been casin\' the joint for days, maybe months. They left in a hurry once they got wind of \"Johnny Law\" and the idiot brigade over there...', '12', '100');

INSERT INTO `creature_text` (`entry`, `text`, `type`, `probability`) VALUES ('42384', 'Listen, pal. I don\'t want any trouble, ok? I didn\'t see who murdered \'em, but I sure heard it! Lots of yelling. Human voices... you dig? Now get out of here before I change my mind about beating you up and takin\' your shoes.', '12', '100');
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`) VALUES
('42384', '1', 'I didn\'t see who killed \'m, bub/sis, but I got a whiff. Smelled rich, kinda like you. Damn shame too. Furlbrows were a fixture around here. Nice people, always willin\' to share a meal or a patch of dirt.', '12', '100'),
('42384', '2', 'Who killed the Furlbrows? I\'ll tell you who killed the Furlbrows: KING VARIAN WRYNN. THAT\'S WHO! And he\'s killin\' the rest of us too. One bum at a time. The only thing I can tell you is that I saw some gnolls leavin\' the place a few hours before the law arrived.', '12', '100'),
('42384', '3', 'Between you, me, and the tree, murlocs killed the Furlbrows. Yep, saw \'em with my own two eyes. Think they\'d been casin\' the joint for days, maybe months. They left in a hurry once they got wind of \"Johnny Law\" and the idiot brigade over there...', '12', '100');

-- Speech Writing for Dummies
UPDATE `creature_template` SET `faction_A`='190', `faction_H`='190' WHERE (`entry`='40922');

-- Get Kraken!
DELETE FROM `smart_scripts` WHERE `entryorguid` = '34925' AND `source_type` = '0' AND `id` = '1';
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('34925', '1', '8', '66588', '33', '35009', '7', 'Raufen - give KC on spellhit');

-- Morta'gya the Keeper
UPDATE `creature_template` SET `faction_A`='795', `faction_H`='795', `mindmg`='39', `maxdmg`='60' WHERE (`entry`='42877');
