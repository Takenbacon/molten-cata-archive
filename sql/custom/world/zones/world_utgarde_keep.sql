-- Wrong movement set for static creatures
UPDATE `creature` SET `spawndist`='0', `MovementType`='0' WHERE `guid` IN('126047', '126048', '125895', '125906', '125894', '125899', '125900', '125907', '125908', '125904', '125898', '125910', '125905', '125902', '125901', '126032', '126041', '126042', '126046', '126031', '126030', '126040');

-- Wrong trigger spawned
DELETE FROM `creature` WHERE `guid` = '126049';

-- Prince Keselth texts
DELETE FROM `creature_text` WHERE `entry` = '23953';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('23953', '1', '0', 'Your blood is mine!', '14', '0', '0', '7', '0', '13221', 'Prince Keleseth - SAY_START_COMBAT'),
('23953', '2', '0', 'Aranal, ledel! Their fate shall be yours!', '14', '0', '0', '0', '0', '13224', 'Prince Keleseth - SAY_SUMMON_SKELETONS'),
('23953', '3', '0', 'Not so fast.', '14', '0', '0', '0', '0', '13222', 'Prince Keleseth - SAY_FROST_TOMB'),
('23953', '4', '0', '%s casts Frost Tomb on $n.', '41', '0', '0', '0', '0', '0', 'Prince Keleseth - SAY_FROST_TOMB_EMOTE'),
('23953', '5', '0', 'I join... the night.', '14', '0', '0', '0', '0', '13225', 'Prince Keleseth - SAY_DEATH');

-- Wrong Frenzied Geists spawned
DELETE FROM `creature` WHERE `guid` IN('125874', '125876', '125875');

-- Wrong Savage Worg spawned
DELETE FROM `creature` WHERE `guid` = '125995';

-- Wrong movement set for static creatures (next rooms)
UPDATE `creature` SET `spawndist`='0', `MovementType`='0' WHERE `guid` IN('126034', '126043', '126027', '126044', '126035', '126028', '126037', '126029', '126036', '126045');

-- Skarvald the Constructor and Dalronn the Controller texts
DELETE FROM `creature_text` WHERE `entry` IN('24200', '24201');
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES ('24201', '0', '0', 'By all means, don\'t assess the situation, you halfwit! Just jump into the fray!', '14', '0', '100', '0', '0', '13199', 'dalronn YELL_DALRONN_AGGRO'),
('24201', '1', '0', 'See... you... soon.', '14', '0', '100', '0', '0', '13200', 'dalronn YELL_DALRONN_SKA_DIED'),
('24201', '2', '0', 'There\'s no... greater... glory.', '14', '0', '100', '0', '0', '13201', 'dalronn YELL_DALRONN_DAL_DIEDFIRST'),
('24201', '3', '0', 'You may serve me yet.', '14', '0', '100', '0', '0', '13202', 'dalronn YELL_DALRONN_KILL'),
('24201', '4', '0', 'Skarvald, you incompetent slug! Return and make yourself useful!', '14', '0', '100', '0', '0', '13203', 'dalronn YELL_DALRONN_SKA_DIEDFIRST'),
('24200', '0', '0', 'Dalronn! See if you can muster the nerve to join my attack!', '14', '0', '100', '0', '0', '13229', 'skarvald YELL_SKARVALD_AGGRO'),
('24200', '1', '0', 'Not... over... yet.', '14', '0', '100', '0', '0', '13230', 'skarvald YELL_SKARVALD_DAL_DIED'),
('24200', '2', '0', 'A warrior\'s death.', '14', '0', '100', '0', '0', '13231', 'skarvald YELL_SKARVALD_SKA_DIEDFIRST'),
('24200', '3', '0', 'Jarggn olkt!', '14', '0', '100', '0', '0', '13232', 'skarvald YELL_SKARVALD_KILL'),
('24200', '4', '0', 'Pagh! What sort of necromancer lets death stop him? I knew you were worthless!', '14', '0', '100', '0', '0', '13233', 'skarvald YELL_SKARVALD_DAL_DIEDFIRST');

-- Ingvar the Plunderer texts
DELETE FROM `creature_text` WHERE `entry` = '23954';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES ('23954', '0', '0', 'I\'ll paint my face with your blood!', '14', '0', '0', '0', '0', '13207', 'ingvar SAY_AGGRO_FIRST'),
('23954', '1', '0', 'Mjul orm agn gjor!', '14', '0', '0', '0', '0', '13212', 'ingvar SAY_KILL_FIRST'),
('23954', '2', '0', 'My life for the... death god!', '14', '0', '0', '0', '0', '13213', 'ingvar SAY_DEATH_FIRST');

-- Unattackable flag for Annhylde the Caller
UPDATE `creature_template` SET `unit_flags`='2', `InhabitType`='7' WHERE `entry` IN('24068', '31655');

-- Annhylde the Caller text
DELETE FROM `creature_text` WHERE `entry` = '24068';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES ('24068', '0', '0', 'Ingvar! Your pathetic failure will serve as a warning to all... you are damned! Arise and carry out the master\'s will!', '14', '0', '100', '0', '0', '13754', 'Annhylde the Caller to Ingvar the Plunderer');

-- Achievement On The Rocks
UPDATE `achievement_criteria_template` SET `ScriptName`='achievement_on_the_rocks' WHERE (`id`='7231');
DELETE FROM `disables` WHERE (`sourceType`='4') AND (`entry`='7231');

-- Ingvar the Plunderer counting for achievement
UPDATE `creature_template` SET `KillCredit1`='23980' WHERE (`entry`='23954');
UPDATE `creature_template` SET `KillCredit2`='23980' WHERE (`entry`='31673');
