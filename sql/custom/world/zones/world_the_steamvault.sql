DELETE FROM `creature_text` WHERE `entry` = '17797';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17797', '0', '0', 'Surge forth my pets!', '14', '0', '100', '0', '0', '10360', 'thespia SAY_SUMMON'),
('17797', '1', '0', 'The depths will consume you!', '14', '0', '100', '0', '0', '10361', 'thespia SAY_AGGRO_1'),
('17797', '1', '1', 'Meet your doom, surface dwellers!', '14', '0', '100', '0', '0', '10362', 'thespia SAY_AGGRO_2'),
('17797', '1', '2', 'You will drown in blood!', '14', '0', '100', '0', '0', '10363', 'thespia SAY_AGGRO_3'),
('17797', '2', '0', 'To the depths of oblivion with you!', '14', '0', '100', '0', '0', '10364', 'thespia SAY_SLAY_1'),
('17797', '2', '1', 'For my lady and master!', '14', '0', '100', '0', '0', '10365', 'thespia SAY_SLAY_2'),
('17797', '3', '0', 'Our matron will be.. the end of.. you..', '14', '0', '100', '0', '0', '10366', 'thespia SAY_DEAD');

DELETE FROM `creature_text` WHERE `entry` = '17796';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17796', '0', '0', 'I\'m bringin\' the pain!', '14', '0', '100', '0', '0', '10367', 'mekgineer SAY_MECHANICS'),
('17796', '1', '0', 'You\'re in for a world of hurt!', '14', '0', '100', '0', '0', '10368', 'mekgineer SAY_AGGRO_1'),
('17796', '1', '1', 'Eat hot metal, scumbag!', '14', '0', '100', '0', '0', '10369', 'mekgineer SAY_AGGRO_2'),
('17796', '1', '2', 'I\'ll come over there!', '14', '0', '100', '0', '0', '10370', 'mekgineer SAY_AGGRO_3'),
('17796', '1', '3', 'I\'m bringin\' the pain!', '14', '0', '100', '0', '0', '10371', 'mekgineer SAY_AGGRO_4'),
('17796', '2', '0', 'You just got served, punk!', '14', '0', '100', '0', '0', '10372', 'mekgineer SOUND_SLAY_1'),
('17796', '2', '1', 'I own you!', '14', '0', '100', '0', '0', '10373', 'mekgineer SOUND_SLAY_2'),
('17796', '2', '2', 'Have fun dyin\', cupcake!', '14', '0', '100', '0', '0', '10374', 'mekgineer SOUND_SLAY_3'),
('17796', '3', '0', 'Mommy!', '14', '0', '100', '0', '0', '10375', 'mekgineer SAY_DEATH');

DELETE FROM `creature_text` WHERE `entry` = '17798';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('17798', '0', '0', 'You deem yourselves worthy simply because you bested my guards? Our work here will not be compromised!', '14', '0', '100', '0', '0', '10390', 'kalithresh SAY_INTRO'),
('17798', '1', '0', 'This is not nearly over...', '14', '0', '100', '0', '0', '10391', 'kalithresh SAY_REGEN'),
('17798', '2', '0', 'Your head will roll!', '14', '0', '100', '0', '0', '10392', 'kalithresh SAY_AGGRO1'),
('17798', '2', '1', 'I despise all of your kind!', '14', '0', '100', '0', '0', '10393', 'kalithresh SAY_AGGRO2'),
('17798', '2', '2', 'Ba\'ahntha sol\'dorei!', '14', '0', '100', '0', '0', '10394', 'kalithresh SAY_AGGRO3'),
('17798', '3', '0', 'Scram, surface filth!', '14', '0', '100', '0', '0', '10395', 'kalithresh SAY_SLAY1'),
('17798', '3', '1', 'Ah ha ha ha ha ha ha!', '14', '0', '100', '0', '0', '10396', 'kalithresh SAY_SLAY2'),
('17798', '4', '0', 'For her Excellency... for... Vashj!', '14', '0', '100', '0', '0', '10397', 'kalithresh SAY_DEATH');
