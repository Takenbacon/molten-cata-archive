-- http://www.wowhead.com/quest=8346 (http://forum.molten-wow.com/bugtraq.php?do=view&vbug_id=6229)
DELETE FROM `smart_scripts` WHERE (`entryorguid`='15274') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('15274', '5000', '8000', '12000', '12000', '11', '25602', '2', 'Cast Faerie Fire');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES 
('15274', '1', '8', '80483', '27', '15274', '28730', '7', 'Raufen - Quest Credit for Casting Arcane Torrent (Quest 8346)'),
('15274', '2', '8', '25046', '27', '15274', '28730', '7', 'Raufen - Quest Credit for Casting Arcane Torrent (Quest 8346)'),
('15274', '3', '8', '50613', '27', '15274', '28730', '7', 'Raufen - Quest Credit for Casting Arcane Torrent (Quest 8346)'),
('15274', '4', '8', '69179', '27', '15274', '28730', '7', 'Raufen - Quest Credit for Casting Arcane Torrent (Quest 8346)');

-- www.wowhead.com/quest=11878
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='25809');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='25809') AND (`source_type`='0') AND (`id`='0') AND (`link`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES ('25809', '19', '11878', '11', '46233', '16', '7', 'Raufen - Help Those That Cannot Help Themselves - Summon mammoth on accept');

-- http://www.wowhead.com/quest=26310
-- http://www.wowhead.com/quest=26523
-- http://www.wowhead.com/quest=27939 (http://forum.molten-wow.com/bugtraq.php?do=view&vbug_id=3719)
-- http://www.wowhead.com/quest=24570 (http://forum.molten-wow.com/bugtraq.php?do=view&vbug_id=3373)

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceEntry`='79591');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceEntry`='87963');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceEntry`='70442');

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
('18', '42689', '79591', '1', '9', '26310', 'Raufen - Require quest for npc spellclick spell'),
('18', '42689', '79591', '2', '9', '26523', 'Raufen - Require quest for npc spellclick spell'),
('18', '47201', '87963', '0', '9', '27939', 'Raufen - Require quest for npc spellclick spell'),
('18', '37738', '70442', '0', '9', '24570', 'Raufen - Require quest for npc spellclick spell');

UPDATE `creature_template` SET `AIName`='' WHERE (`entry`='42689');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='42689') AND (`source_type`='0') ;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN('47201', '42689', '37738');
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES
('42689', '79591', '11'),
('47201', '87963', '11'),
('37738', '70442', '11');

-- http://www.wowhead.com/quest=26485
DELETE FROM `creature_loot_template` WHERE `item` = '58867';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('2505', '58867', '-60');

-- http://www.wowhead.com/quest=26693
DELETE FROM `creature_loot_template` WHERE `item` = '59522';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('703', '59522', '-100');


-- http://www.wowhead.com/quest=26535
-- http://www.wowhead.com/quest=26816
DELETE FROM `creature_loot_template` WHERE `item` = '58901';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('1490', '58901', '-70');

-- http://www.wowhead.com/quest=26214
UPDATE `quest_template` SET `Method`='2' WHERE (`Id`='26214');
DELETE FROM `creature_loot_template` WHERE `item` = '57756';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('515', '57756', '-35'),
('126', '57756', '-35');

-- http://www.wowhead.com/quest=25063
DELETE FROM `creature_loot_template` WHERE `item` = '52282';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('5431', '52282', '-80');

-- http://www.wowhead.com/quest=25042
DELETE FROM `creature_loot_template` WHERE `item` = '52198';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('3240', '52198', '-100');

-- http://www.wowhead.com/quest=24957
DELETE FROM `creature_loot_template` WHERE `item` = '52041';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `maxcount`) VALUES
('5455', '52041', '-100', '2'),
('5458', '52041', '-100', '2'),
('5460', '52041', '-100', '2'),
('5459', '52041', '-100', '2');

-- http://www.wowhead.com/quest=25021
DELETE FROM `creature_loot_template` WHERE `item` = '52064';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('5647', '52064', '-100'),
('5646', '52064', '-100'),
('5645', '52064', '-100');

-- http://www.wowhead.com/quest=24933
DELETE FROM `creature_loot_template` WHERE `item` = '51778';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('5427', '51778', '-60');

-- http://www.wowhead.com/quest=24475
DELETE FROM `creature_loot_template` WHERE `item` IN('49747', '49748');
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('708', '49747', '-60'),
('704', '49748', '-80'),
('705', '49748', '-80');

-- http://www.wowhead.com/quest=14251
DELETE FROM `creature_loot_template` WHERE `item` = '49026';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('4696', '49026', '-100');

-- http://www.wowhead.com/quest=14249
DELETE FROM `creature_loot_template` WHERE `item` = '49068';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `mincountOrRef`, `maxcount`) VALUES
('6377', '49068', '-100', '5', '12'),
('6375', '49068', '-100', '5', '12');

-- http://www.wowhead.com/quest=26569
DELETE FROM `creature_loot_template` WHERE `item` = '58952';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('615', '58952', '-100');

-- http://www.wowhead.com/quest=26743
DELETE FROM `creature_loot_template` WHERE `item` IN('60270', '60271', '60272');
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('702', '60270', '-25'),
('702', '60271', '-25'),
('702', '60272', '-25');

-- http://www.wowhead.com/quest=26730
DELETE FROM `creature_loot_template` WHERE `item` = '60274';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('4457', '60274', '-50'),
('4461', '60274', '-50'),
('4458', '60274', '-50'),
('4459', '60274', '-50'),
('4460', '60274', '-50');

-- http://www.wowhead.com/quest=26230
DELETE FROM `creature_loot_template` WHERE `item` = '57787';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('833', '57787', '-100'),
('834', '57787', '-100');

-- http://www.wowhead.com/quest=26213
DELETE FROM `creature_loot_template` WHERE `item` = '57755';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('500', '57755', '-40'),
('117', '57755', '-40');

-- http://www.wowhead.com/quest=26999
DELETE FROM `creature_loot_template` WHERE `item` IN('60760', '60761', '60763');
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('1824', '60760', '-100'),
('1822', '60761', '-100'),
('1817', '60763', '-100');
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='44482') AND (`item`='60762');

-- http://www.wowhead.com/quest=24931
DELETE FROM `creature_loot_template` WHERE `item` = '51793';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('5420', '51793', '-50');

-- http://www.wowhead.com/quest=27452
DELETE FROM `creature_loot_template` WHERE `item` IN('61280', '61281');
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('8551', '61280', '-50'),
('8548', '61280', '-50'),
('8551', '61281', '-50'),
('8548', '61281', '-50');

-- http://www.wowhead.com/quest=24691
DELETE FROM `creature_loot_template` WHERE `item` = '50371';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `mincountOrRef`, `maxcount`) VALUES
('6555', '50371', '-100', '6', '6'),
('6554', '50371', '-100', '6', '6'),
('6553', '50371', '-100', '6', '6'),
('6552', '50371', '-100', '6', '6'),
('6551', '50371', '-100', '6', '6'),
('6582', '50371', '-100', '6', '6');

-- http://www.wowhead.com/quest=28148
DELETE FROM `creature_loot_template` WHERE `item` = '63088';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('8959', '63088', '-100'),
('8956', '63088', '-100');

-- http://forum.molten-wow.com/bugtraq.php?do=view&vbug_id=6965
DELETE FROM `creature_loot_template` WHERE `item` IN('57786', '57788');
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('199', '57786', '-100'),
('1109', '57786', '-100'),
('154', '57786', '-100'),
('157', '57788', '-100');

-- http://forum.molten-wow.com/bugtraq.php?do=view&vbug_id=5943
UPDATE `creature_loot_template` SET `entry`='3415' WHERE (`entry`='3425') AND (`item`='5096');

-- http://forum.molten-wow.com/bugtraq.php?do=view&vbug_id=5949
DELETE FROM `creature_loot_template` WHERE `item` = '63522';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('9879', '63522', '-100');

-- http://forum.molten-wow.com/bugtraq.php?do=view&vbug_id=6784
DELETE FROM `creature_loot_template` WHERE `item` = '62809';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('5856', '62809', '-100');

-- http://www.wowhead.com/quest=26286
DELETE FROM `creature_loot_template` WHERE `item` = '58111';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('124', '58111', '-40'),
('452', '58111', '-35'),
('501', '58111', '-35'),
('54373', '58111', '-30'),
('54371', '58111', '-30'),
('54372', '58111', '-26');

-- http://www.wowhead.com/quest=86 (http://forum.molten-wow.com/bugtraq.php?do=view&vbug_id=5970)
DELETE FROM `creature_loot_template` WHERE `item` = '60401';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('119', '60401', '-100'),
('330', '60401', '-100'),
('524', '60401', '-100'),
('113', '60401', '-100');

-- http://www.wowhead.com/quest=26514
DELETE FROM `creature_loot_template` WHERE `item` = '58897';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('430', '58897', '-100'),
('446', '58897', '-100'),
('445', '58897', '-100'),
('580', '58897', '-100');

-- http://www.wowhead.com/quest=26733
DELETE FROM `creature_loot_template` WHERE `item` = '60213';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('689', '60213', '-80');

-- http://www.wowhead.com/quest=384
DELETE FROM `creature_loot_template` WHERE `item` = '60496';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('1125', '60496', '-100');

-- http://www.wowhead.com/quest=28394
-- http://www.wowhead.com/quest=28461
DELETE FROM `creature_loot_template` WHERE `item` IN('64303', '64304');
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('8983', '64303', '-100'),
('8906', '64304', '-100'),
('8907', '64304', '-100');

-- http://www.wowhead.com/quest=26860
DELETE FROM `creature_loot_template` WHERE `item` = '60497';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('1186', '60497', '-80');

-- http://www.wowhead.com/quest=28311
-- http://www.wowhead.com/quest=28443
DELETE FROM `creature_loot_template` WHERE `item` = '63421';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('7032', '63421', '-100');

-- http://www.wowhead.com/quest=28178
-- http://www.wowhead.com/quest=28420
DELETE FROM `creature_loot_template` WHERE `item` = '63136';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('9690', '63136', '-100'),
('9697', '63136', '-100');

-- http://www.wowhead.com/quest=28177
-- http://www.wowhead.com/quest=28419
DELETE FROM `creature_loot_template` WHERE `item` = '63135';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('9691', '63135', '-70');

-- http://www.wowhead.com/quest=28364
DELETE FROM `creature_loot_template` WHERE `item` = '63695';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('9462', '63695', '-100');

-- http://www.wowhead.com/quest=28049
DELETE FROM `creature_loot_template` WHERE `item` = '62918';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('7086', '62918', '-100');

-- http://www.wowhead.com/quest=27956
DELETE FROM `creature_loot_template` WHERE `item` = '62805';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `mincountOrRef`, `maxcount`) VALUES ('5853', '62805', '-100', '2', '4');

-- http://www.wowhead.com/quest=27962
DELETE FROM `creature_loot_template` WHERE `item` IN('10000', '10005');
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('5833', '10005', '-100');

-- http://www.wowhead.com/quest=27877
DELETE FROM `creature_loot_template` WHERE `item` = '62650';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('2743', '62650', '-100'),
('2742', '62650', '-100'),
('2739', '62650', '-100'),
('2740', '62650', '-100');

-- http://www.wowhead.com/quest=27592
DELETE FROM `creature_loot_template` WHERE `item` = '61356';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('922', '61356', '-100');

-- http://www.wowhead.com/quest=27479
DELETE FROM `creature_loot_template` WHERE `item` = '61313';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `mincountOrRef`, `maxcount`) VALUES ('8562', '61313', '-100', '2', '2'),
('8561', '61313', '-100', '2', '2'),
('8560', '61313', '-100', '2', '2'),
('12261', '61313', '-100', '2', '2'),
('10822', '61313', '-100', '2', '2');

-- http://www.wowhead.com/quest=27481
DELETE FROM `creature_loot_template` WHERE `item` = '61315';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('10822', '61315', '-100');

-- http://www.wowhead.com/quest=27372
DELETE FROM `creature_loot_template` WHERE `item` = '60986';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('8596', '60986', '-80'),
('8598', '60986', '-80');

-- http://www.wowhead.com/quest=27539
DELETE FROM `creature_loot_template` WHERE `item` = '61372';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('8523', '61372', '-100'),
('8524', '61372', '-100');

-- http://www.wowhead.com/quest=27368
DELETE FROM `creature_loot_template` WHERE `item` = '60983';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('8555', '60983', '-100'),
('8556', '60983', '-100'),
('8557', '60983', '-100'),
('8558', '60983', '-100');

-- http://www.wowhead.com/quest=27082
DELETE FROM `creature_loot_template` WHERE `item` = '60793';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('1797', '60793', '-100'),
('1766', '60793', '-100');

-- http://www.wowhead.com/quest=26995
DELETE FROM `creature_loot_template` WHERE `item` = '60742';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('1778', '60742', '-75'),
('1765', '60742', '-75');

-- http://www.wowhead.com/quest=26929
DELETE FROM `creature_loot_template` WHERE `item` = '57131';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('1693', '57131', '-70');

-- http://www.wowhead.com/quest=26060
DELETE FROM `creature_loot_template` WHERE `item` = '56796';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('4008', '56796', '-100');

-- http://www.wowhead.com/quest=14339
DELETE FROM `creature_loot_template` WHERE `item` = '49195';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('4701', '49195', '-65');

-- http://www.wowhead.com/quest=26449
DELETE FROM `creature_loot_template` WHERE `item` IN('45476', '45477');
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('6072', '45476', '-100'),
('17300', '45477', '-100');

-- http://forum.molten-wow.com/bugtraq.php?do=view&vbug_id=5084 (http://www.wowhead.com/quest=26778)
UPDATE `creature_template` SET `KillCredit1`='44032' WHERE `entry` IN('604', '3', '210', '948');

-- http://forum.molten-wow.com/bugtraq.php?do=view&vbug_id=5074 (http://www.wowhead.com/quest=25235)
UPDATE `creature_template` SET `KillCredit1`='43754' WHERE `entry` IN('1487', '891', '1251', '889', '212', '892');

-- http://forum.molten-wow.com/bugtraq.php?do=view&vbug_id=4299 (http://www.wowhead.com/quest=27198)
UPDATE `creature_template` SET `KillCredit1`='44447' WHERE (`entry`='44326');

-- Remove quest 310 - It is deprecated since 4.0.3
DELETE FROM `creature_questrelation` WHERE (`id`='1375') AND (`quest`='310');

-- http://www.wowhead.com/quest=12049
UPDATE `creature_template` SET `ScriptName`='npc_hulking_jormungar' WHERE (`entry`='26293');

-- http://www.wowhead.com/quest=27336
UPDATE `creature_template` SET `ScriptName`='npc_mottled_croco' WHERE (`entry`='4344');
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_mottled_croco' WHERE (`entry`='4345');
UPDATE `creature_template` SET `AIName`='NullCreatureAI', `Health_mod`='20' WHERE (`entry`='23811');
DELETE FROM `creature_template_aura` WHERE `entry` = '23811';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('23811', '42464');

-- http://www.wowhead.com/quest=26374
UPDATE `creature_template` SET `ScriptName`='npc_awol_grunt' WHERE (`entry`='42646');
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '42646';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('42646', '80017', '1');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='42646') AND (`SourceEntry`='80017');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '42646', '80017', '9', '26374', 'Raufen - require quest active');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('18', '42646', '80017', '8', '26374', '1', 'Raufen - forbid quest completed');

-- http://www.wowhead.com/quest=26337
DELETE FROM `gameobject_questrelation` WHERE `quest` = '26337';
INSERT INTO `gameobject_questrelation` (`id`, `quest`) VALUES ('204050', '26337');
UPDATE `creature_template` SET `ScriptName`='npc_bilgewater_foreman' WHERE (`entry`='42777');
UPDATE `creature_template` SET `exp`='3' WHERE (`entry`='42777');

-- http://www.wowhead.com/quest=24931
UPDATE `creature_template` SET `questItem1`='51793' WHERE (`entry`='5420');

-- http://www.wowhead.com/quest=26597
DELETE FROM `creature_questrelation` WHERE `quest` = '26598';
INSERT INTO `creature_questrelation` (`id`, `quest`) VALUES ('1449', '26598');
UPDATE `quest_end_scripts` SET `id` = '26598' WHERE `id` = '349';
UPDATE `quest_template` SET `Flags`='8192', `SpecialFlags`='1', `CompleteScript`='26598' WHERE (`Id`='26598');

-- http://www.wowhead.com/quest=26779
-- http://www.wowhead.com/quest=26405
UPDATE `creature_template` SET `KillCredit1`='43024' WHERE `entry` IN('781', '782', '783', '784', '669', '670' '672');

-- http://www.wowhead.com/quest=26489
UPDATE `quest_template` SET `RequiredRaces`='256' WHERE (`Id`='26489');

-- http://www.wowhead.com/quest=26280
UPDATE `creature_template` SET `KillCredit1`='42621' WHERE `entry` IN('4460', '4457', '4458', '4459', '4461');

-- http://www.wowhead.com/quest=24927
UPDATE `creature_template` SET `KillCredit1`='39026' WHERE `entry` IN('7856', '7855', '7858');

-- http://www.wowhead.com/quest=24932
UPDATE `creature_template` SET `KillCredit1`='39170' WHERE `entry` IN('5454', '5451', '5452', '5453');

-- http://www.wowhead.com/quest=9516
-- http://www.wowhead.com/quest=9534
UPDATE `creature_template` SET `KillCredit1`='11697' WHERE `entry` IN('6115', '6073');

-- Remove misplaced spawn of King Bangalash
DELETE FROM `creature` WHERE `id` = '731' AND `map` = '1';

-- http://www.wowhead.com/quest=26285
UPDATE `quest_template` SET `MaxLevel`='0' WHERE (`Id`='26285');

-- http://www.wowhead.com/quest=10368
UPDATE `gossip_menu_option` SET `action_script_id`='0' WHERE `menu_id` IN('8161', '8162', '8163');

DELETE FROM `creature_text` WHERE `entry` IN('20677', '20678', '20679');
INSERT INTO `creature_text` (`entry`, `text`, `probability`, `type`) VALUES
('20677', 'I\'m free!  The spirit of water returns to my people.  It will bring us the wisdom we need to survive in this harsh land.  I am in your debt, $N.', '100', '12'),
('20678', 'You\'ve freed me!  The winds speak to my people once again and grant us their strength.  I thank you, stranger.', '100', '12'),
('20679', 'I am free!  I will ask the spirit of fire to return to us so that my people may have the courage to fight their masters!  I thank you, $r', '100', '12');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='20677') AND (`source_type`='0') AND (`id`='2') AND (`link`='0');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='20678') AND (`source_type`='0') AND (`id`='2') AND (`link`='0');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='20679') AND (`source_type`='0') AND (`id`='2') AND (`link`='0');

INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `target_type`, `comment`) VALUES ('20677', '2', '62', '8162', '1', '7', 'Morod the Windstirrer - On Gossip option select - Send text');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `target_type`, `comment`) VALUES ('20678', '2', '62', '8163', '1', '7', 'Akoru the Firecaller - On Gossip option select - Send text');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `target_type`, `comment`) VALUES ('20679', '2', '62', '8161', '1', '7', 'Aylaan the Waterwalker - On Gossip option select - Send text');

-- http://www.wowhead.com/quest=12245
UPDATE `creature_template` SET `ScriptName`='npc_captured_prisoner' WHERE `entry` IN (27376,27378,27379,27381);

-- Fel Moss drop-rate
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='1988') AND (`item`='3297');
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='1989') AND (`item`='3297');

-- http://www.wowhead.com/quest=13945  - count on proper creatures
UPDATE `creature_template` SET `KillCredit1`='2010' WHERE `entry` IN('2011', '2009');

-- Fixed pre-quest requirement
UPDATE `quest_template` SET `PrevQuestId`='489' WHERE `Id` IN('13946', '932');
UPDATE `quest_template` SET `PrevQuestId`='918', `NextQuestId`='933' WHERE (`Id`='7383');
UPDATE `quest_template` SET `PrevQuestId`='7383', `NextQuestId`='14005', `NextQuestIdChain`='14005' WHERE (`Id`='933');
UPDATE `quest_template` SET `NextQuestIdChain`='935' WHERE (`Id`='14005');
UPDATE `quest_template` SET `PrevQuestId`='935' WHERE (`Id`='14039');

-- Priests and druids practice quests
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('44564', '42501', '44617', '16971', '45199', '47057', '44857', '44405', '44795'); 
DELETE FROM `smart_scripts` WHERE (`entryorguid` IN('44564', '42501', '44617', '16971', '45199', '47057', '44857', '44405', '44795')) AND `event_type` = '8';
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('44564', '0', '8', '2061', '6000', '6000', '33', '44175', '7', 'Raufen - Priests practice quest'),
('42501', '0', '8', '2061', '6000', '6000',  '33', '44175', '7', 'Raufen - Priests practice quest'),
('44617', '0', '8', '2061', '6000', '6000',  '33', '44175', '7', 'Raufen - Priests practice quest'),
('44617', '1', '8', '5185', '6000', '6000',  '33', '44175', '7', 'Raufen - Druids practice quest'),
('16971', '0', '8', '2061', '6000', '6000',  '33', '44175', '7', 'Raufen - Priests practice quest'),
('45199', '0', '8', '2061', '6000', '6000',  '33', '44175', '7', 'Raufen - Priests practice quest'),
('45199', '1', '8', '774', '6000', '6000',  '33', '44175', '7', 'Raufen - Druids practice quest'),
('47057', '0', '8', '2061', '6000', '6000',  '33', '47057', '7', 'Raufen - Priests practice quest'),
('47057', '1', '8', '774', '6000', '6000',  '33', '47057', '7', 'Raufen - Druids practice quest'),
('44857', '0', '8', '2061', '6000', '6000',  '33', '44857', '7', 'Raufen - Priests practice quest'),
('44405', '0', '8', '2061', '6000', '6000',  '33', '44405', '7', 'Raufen - Priests practice quest'),
('44795', '0', '8', '2061', '6000', '6000',  '33', '44795', '7', 'Raufen - Priests practice quest');

-- Crawler Mucus drop-rate
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-85' WHERE (`item`='4888');

-- The Battleboars and Last Rites, First Rites should not be auto-complete
UPDATE `quest_template` SET `Method`='2' WHERE (`Id`='14459');
UPDATE `quest_template` SET `Method`='2', `Flags`='8', `RequiredSpellCast1` = '0' WHERE (`Id`='24861');

DELETE FROM `gameobject_template` WHERE (`entry`=301041);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `faction`, `flags`, `size`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `data0`, `data1`, `data2`, `data3`, `data4`, `data5`, `data6`, `data7`, `data8`, `data9`, `data10`, `data11`, `data12`, `data13`, `data14`, `data15`, `data16`, `data17`, `data18`, `data19`, `data20`, `data21`, `data22`, `data23`, `ScriptName`) VALUES
(301041, 8, 299, 'TEMP Greatmother Hawkwind', '', '', '', 0, 0, 1, 0, 0, 0, 0, 0, 0, 1647, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '');

DELETE FROM `gameobject` WHERE `id` = '301041';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('6000050', '301041', '1', '1', '1', '-2904.83', '-253.976', '59.7346', '1.91039', '0', '0', '0.816426', '0.57745', '300', '0', '1', '0');

-- Chief Hawkwind SAI For Quest 24861 "Last Rites, First Rites" 4XX
SET @ENTRY   := 2981; -- NPC entry
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='', `gossip_menu_id`='11006' WHERE `entry`=@ENTRY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `source_type`=9 AND `entryorguid`=@ENTRY*100;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,19,0,100,0,24861,0,0,0,80,@ENTRY*100,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Chief Hawkwind - On Quest 24861 Accept - Run Script'),
(@ENTRY*100,9,0,0,0,0,100,0,1000,1000,1000,1000,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Chief Hawkwind - Script - say 0'),
(@ENTRY*100,9,1,0,0,0,100,0,6000,6000,6000,6000,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Chief Hawkwind - Script - say 1'),
(@ENTRY*100,9,2,0,0,0,100,0,8000,8000,8000,8000,1,2,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Chief Hawkwind - Script - say 2'),
(@ENTRY*100,9,3,0,0,0,100,0,7000,7000,7000,7000,1,3,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Chief Hawkwind - Script - say 3');
-- NPC talk text insert from sniff
DELETE FROM `creature_text` WHERE `entry`=2981;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(2981,0,0, 'Earth Mother, into your arms we give one of our own. She is Unaya Hawkwind, my mother, and Greatmother to us all; the wisest of our tribe.',12,0,100,1,0,0, 'Chief Hawkwind'), -- 18/11/2011 10:17:56 PM
(2981,1,0, 'May her spirit fly to you swiftly; may the winds carry her gently, and the grass whisper her name.',12,0,100,1,0,0, 'Chief Hawkwind'), -- 18/11/2011 10:18:03 PM
(2981,2,0, 'Watch over her as she has watched over us; let her look down on us with joy, through the eternal gaze of An''she and Mu''sha, until we too join her in death.',12,0,100,1,0,0, 'Chief Hawkwind'), -- 18/11/2011 10:18:11 PM
(2981,3,0, 'For we are all born of you, and shall all return to you.',12,0,100,1,0,0, 'Chief Hawkwind'); -- 18/11/2011 10:18:18 PM
-- Gossip Menu insert from sniff
DELETE FROM `gossip_menu` WHERE `entry`=11006 AND `text_id`=15309;
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES (11006,15309);

DELETE FROM `npc_text` WHERE `ID` = '15309';
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `lang0`, `prob0`) VALUES ('15309', 'We must not let our grief weaken us. Our people will stand strong against the invaders.', NULL, '0', '1');
