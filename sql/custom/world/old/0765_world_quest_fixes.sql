-- A Map to Where?
DELETE FROM `gameobject_questender` WHERE `quest` = '9550';
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES ('181756', '9550');

-- Saving Princess Stillpine
UPDATE `gameobject_template` SET `data2`='30000', `ScriptName`='go_princess_stillpine_cage' WHERE (`entry`='181928');

DELETE FROM `creature_text` WHERE `entry` = '17682';
INSERT INTO `creature_text` (`entry`, `text`, `type`, `probability`, `comment`) VALUES ('17682', 'Thank you for saving me, $N! My father will be delighted!', '12', '100', 'Raufen - Saving Princess Stillpine free');


-- Raze Direhorn Post! (Alliance and Horde)
DELETE FROM `quest_template_addon` WHERE `Id` IN('27296', '27429');
INSERT INTO `quest_template_addon` (`Id`, `RequiredSpellCast1`, `RequiredSpellCast2`, `RequiredSpellCast3`, `Comment`) VALUES
('27296', '42356', '42356', '42356', 'Raze Direhorn Post! - Horde'),
('27429', '42356', '42356', '42356', 'Raze Direhorn Post! - Alliance');
UPDATE `gameobject` SET `position_z` = '37.2' WHERE `id`='300150';

-- Prisoners of the Grimtotems
UPDATE `gameobject_template` SET `data2`='30000' WHERE (`entry`='186287');

-- Raptor Captor
-- Bloodfen Raptor SAI
SET @ENTRY := 4351;
SET @SPELL_ROPE := 42325;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,8,0,100,0,@SPELL_ROPE,0,0,0,33,23727,0,0,0,0,0,7,0,0,0,0,0,0,0,"Bloodfen Raptor - On Spellhit - Quest Credit"),
(@ENTRY,0,1,0,2,0,100,1,0,20,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Bloodfen Raptor - At 20% HP - Say Line 0");

-- Bloodfen Screecher SAI
SET @ENTRY := 4352;
SET @SPELL_ROPE := 42325;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,8,0,100,0,@SPELL_ROPE,0,0,0,33,23727,0,0,0,0,0,7,0,0,0,0,0,0,0,"Bloodfen Screecher - On Spellhit - Quest Credit"),
(@ENTRY,0,1,0,2,0,100,1,0,20,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Bloodfen Screecher - At 20% HP - Say Line 0");

-- Texts
DELETE FROM `creature_text` WHERE `entry` IN (4351,4352);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(4351,0,0,"%s looks weak enough to capture.",16,0,100,0,0,0,"Bloodfen Raptor"),
(4352,0,0,"%s looks weak enough to capture.",16,0,100,0,0,0,"Bloodfen Screecher");

-- Challenge to the Black Flight
UPDATE `creature_template` SET `unit_flags`=`unit_flags`&~768 WHERE `entry`=23789;
DELETE FROM `gameobject` WHERE `id` = '300153';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('12009', '300153', '1', '1', '1', '-4698.88', '-3721.16', '50.8914', '3.76424', '0', '0', '0.951929', '-0.306319', '-180', '0', '1');

-- Nat's Bargain
DELETE FROM `areatrigger_scripts` WHERE `entry`=4752;
INSERT INTO `areatrigger_scripts` (`entry`,`ScriptName`) VALUES
(4752,'at_nats_landing');

-- Inspector Tarem
DELETE FROM `creature` WHERE `id` = '23567';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('5201', '23567', '1', '1', '1', '0', '0', '-3705.923', '-2537.361', '68.803', '0.526', '120', '0', '0', '1', '0', '0', '0', '0', '0', '0');

-- The Demon Prince, Twin Temptresses, Shadow Lord Fel'dan, Forces of Jaedenar
UPDATE quest_template set Flags = Flags & ~65536 WHERE `Id` IN('28129', '28131', '28153', '28155', '28121');

-- Competition Schmompetition
DELETE FROM `creature_loot_template` WHERE `item` = '68820';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(3282, 68820, -13.9636, 0, 1, 1, 0),
(3284, 68820, -15.4439, 0, 1, 1, 0),
(3285, 68820, -4.5768, 0, 1, 1, 0),
(52356, 68820, -32.9848, 0, 1, 1, 0),
(52357, 68820, -36.2343, 0, 1, 1, 0);

-- Shark Weak
DELETE FROM `gameobject_loot_template` WHERE `item` = '55212';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES ('203170', '55212', '-100', '0', '1', '1', '0');

-- Eric "The Swift" spawned
DELETE FROM `creature` WHERE `id` = '46852';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('1900', '46852', '0', '1', '1', '5708', '0', '-7001.57', '-2533.98', '241.796', '2.86234', '300', '0', '0', '1990', '0', '0', '0');

-- Free Our Sisters
UPDATE gameobject_template SET `ScriptName` = 'go_horde_cage', data2 = '30000' WHERE `name` = 'Horde Cage' AND data1 = 1875;

DELETE FROM `creature_text` WHERE `entry` = '41070';
INSERT INTO `creature_text` (`entry`, `id`, `text`, `type`, `probability`, `comment`) VALUES
('41070', '0', 'Elune watch over you, $N', '12', '100', 'Raufen - Free Our Sisters On Free'),
('41070', '1', 'Your kindness will not be forgotten!', '12', '100', 'Raufen - Free Our Sisters On Free'),
('41070', '2', 'Curse the wretched Horde! I would have died without you!', '12', '100', 'Raufen - Free Our Sisters On Free'),
('41070', '3', 'I am eternally grateful, $N!', '12', '100', 'Raufen - Free Our Sisters On Free');

-- Gnoll Escape
UPDATE `gameobject_template` SET `ScriptName`='go_gnoll_cage' WHERE (`entry`='203282');

DELETE FROM `creature` WHERE `id` = '41410';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(911, 41410, 0, 1, 1, 0, 0, -3042.15, -2154.46, 10.709, 4.01426, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(912, 41410, 0, 1, 1, 0, 0, -3045.39, -2169.64, 9.73003, 1.51844, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(913, 41410, 0, 1, 1, 0, 0, -3021.49, -2230.35, 10.3659, 1.46608, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(914, 41410, 0, 1, 1, 0, 0, -3096.06, -2191.79, 9.47795, 5.0091, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(915, 41410, 0, 1, 1, 0, 0, -3108.64, -2202.42, 9.27477, 6.23082, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(916, 41410, 0, 1, 1, 0, 0, -3020.6, -2257.35, 9.29921, 4.32842, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(917, 41410, 0, 1, 1, 0, 0, -3033.41, -2250.3, 9.53732, 3.97935, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(918, 41410, 0, 1, 1, 0, 0, -3097.83, -2263.86, 10.4199, 2.63545, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(919, 41410, 0, 1, 1, 0, 0, -3092.32, -2281.28, 9.79711, 3.38594, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(920, 41410, 0, 1, 1, 0, 0, -3111.32, -2268.18, 10.5756, 2.87979, 120, 0, 0, 1, 0, 0, 0, 0, 0);

 DELETE FROM `gameobject` WHERE `id` = '203282';
 INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
 (700, 203282, 0, 1, 1, -3045.670, -2168.970, 8.857, 6.231, 0, 0, 0, 1, 120, 255, 1, 0),
 (701, 203282, 0, 1, 1, -3042.250, -2154.600, 9.907, 4.102, 0, 0, 0, 1, 120, 255, 1, 0),
 (702, 203282, 0, 1, 1, -3021.500, -2230.510, 10.277, 6.144, 0, 0, 0, 1, 120, 255, 1, 0),
 (703, 203282, 0, 1, 1, -3096.020, -2191.630, 8.815, 3.421, 0, 0, 0, 1, 120, 255, 1, 0),
 (704, 203282, 0, 1, 1, -3108.630, -2202.350, 8.536, 4.538, 0, 0, 0, 1, 120, 255, 1, 0),
 (705, 203282, 0, 1, 1, -3033.420, -2250.340, 9.195, 2.426, 0, 0, 0, 1, 120, 255, 1, 0),
 (706, 203282, 0, 1, 1, -3020.520, -2257.390, 8.799, 2.583, 0, 0, 0, 1, 120, 255, 1, 0),
 (707, 203282, 0, 1, 1, -3097.890, -2263.900, 10.107, 0.908, 0, 0, 0, 1, 120, 255, 1, 0),
 (708, 203282, 0, 1, 1, -3091.940, -2281.110, 9.318, 1.710, 0, 0, 0, 1, 120, 255, 1, 0),
 (709, 203282, 0, 1, 1, -3111.330, -2268.170, 10.149, 1.222, 0, 0, 0, 1, 120, 255, 1, 0);

-- Pro-liberation
UPDATE `gameobject_template` SET `data3`='30000', `ScriptName`='go_twilight_cage' WHERE (`entry`='197332');

-- Befriending Giants
UPDATE `creature_template` SET `ScriptName`='npc_gormungan' WHERE (`entry`='36297');

-- Finding Beak
DELETE FROM `areatrigger_scripts` WHERE `entry` IN('6334', '6335', '6336');
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
('6334', 'at_finding_beak'),
('6335', 'at_finding_beak'),
('6336', 'at_finding_beak');

-- Samophalange
DELETE FROM `quest_template_addon` WHERE (`Id`='29022');
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredSpellCast1`, `RequiredSpellCast2`, `RequiredSpellCast3`, `RequiredSpellCast4`, `Comment`) VALUES ('29022', '-4072', '-61936', '-61935', '0', '1', '1', '1', '0', '0', '0', '0', '0', 'Samophlange');

-- Those That Couldn't Let Go
UPDATE `smart_scripts` SET `target_type`='7' WHERE (`entryorguid`='45166') AND (`source_type`='0') AND (`id`='5') AND (`link`='6');

-- A Carver and a Croaker
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='26503');

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '26048';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('26503', '76309', '0');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='26503') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES ('26503', '73', '56', '35803', '1', '7', 'Raufen - A Carver and a Croaker - Add Item');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `target_type`, `comment`) VALUES ('26503', '1', '73', '41', '1', 'Raufen - A Carver and a Croaker - Despawn Frog');

-- Powering our Defenses
UPDATE `creature_template` SET `faction_A`='495', `faction_H`='495' WHERE (`entry`='16364');

-- The Yeti Next Door
UPDATE `smart_scripts` SET `action_param2`='0' WHERE (`entryorguid`='24178') AND (`source_type`='0') AND (`id`='3') AND (`link`='0');

-- Calming the Kodo
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='36079');
UPDATE `creature_template` SET `ScriptName`='npc_enraged_kodo' WHERE (`entry`='36094');
UPDATE `creature_template` SET `minlevel`='33', `maxlevel`='33' WHERE (`entry`='36113');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='36079') AND (`source_type`='0') AND (`id`='0') AND (`link`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('36079', '25', '11', '68324', '1', 'Raufen - Calming Kodo cast attract on spawn');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='68324');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '68324', '31', '3', '36094', 'Raufen - target Enraged Codo');

-- Wisp-napping
UPDATE `creature_template` SET `ScriptName`='npc_talonbranch_wisp' WHERE (`entry`='48454');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '13' AND `SourceEntry` = '90114';
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '13' AND `SourceEntry` = '90156';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '90114', '31', '3', '48454', 'Raufen - Wisp-napping capture Wisp');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '90156', '31', '3', '48454', 'Raufen - Wisp-napping capture Wisp');

-- Weeding the Lawn
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '47747';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('47747', '76309', '0');
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='47747');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '47747' AND `source_type` = '0';
DELETE FROM `smart_scripts` WHERE `entryorguid` = '4774700' AND `source_type` = '9';
DELETE FROM `smart_scripts` WHERE `entryorguid` = '4774701' AND `source_type` = '9';

INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `target_type`, `comment`) VALUES ('47747', '73', '87', '4774700', '4774700', '4774700', '4774701', '1', 'Raufen - Weeding the Lawn - Whisperwind Lasher');

INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('4774700', '9', '36', '48387', '1', 'Raufen - Whisperwind Lasher change to Corrupted Lasher');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('4774700', '9', '1', '33', '47747', '7', 'Raufen - Whisperwind Lasher give KC');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('4774701', '9', '33', '47747', '7', 'Raufen - Whisperwind Lasher give KC');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('4774701', '9', '1', '46', '10', '1', 'Raufen - Whisperwind Lasher move away');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('4774701', '9', '2', '41', '3000', '1', 'Raufen - Whisperwind Lasher despawn');

UPDATE `creature_template` SET `minlevel`='48', `maxlevel`='47', `faction_A`='16', `faction_H`='16', `mindmg`='79', `maxdmg`='105', `attackpower`='192', `baseattacktime`='1500' WHERE (`entry`='48387');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='47747') AND (`SourceEntry`='76309');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('18', '47747', '76309', '8', '28374', '1', 'Raufen - require quest');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '47747', '76309', '9', '28374', 'Raufen - require quest');

-- The Art of Persuasion
DELETE FROM `creature_text` WHERE `entry` = '25478';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(25478, 0, 0, 'Pathetic fool! A servant of Malygos would sooner die than aid an enemy...', 12, 0, 100, 0, 0, 0, 'imprisoned beryl sorcerer SAY_IMPRISIONED_BERYL_1'),
(25478, 1, 0, 'Aargh! Do your worst, $C ! I\'ll tell you NOTHING!', 12, 0, 100, 0, 0, 0, 'imprisoned beryl sorcerer SAY_IMPRISIONED_BERYL_2'),
(25478, 2, 0, 'Aahhhh! Release me! I am of no use to you. I swear it!', 12, 0, 100, 0, 0, 0, 'imprisoned beryl sorcerer SAY_IMPRISIONED_BERYL_3'),
(25478, 3, 0, 'Stop! I beg you, please stop. Please...', 12, 0, 100, 0, 0, 0, 'imprisoned beryl sorcerer SAY_IMPRISIONED_BERYL_4'),
(25478, 4, 0, 'Alright! I am beaten. Your previous archmage is held in a prison, elevated and sealed. Even if you manage to reach her, Salrand herself holds the key. Your mission is folly!', 12, 0, 100, 0, 0, 0, 'imprisoned beryl sorcerer SAY_IMPRISIONED_BERYL_5'),
(25478, 5, 0, 'I\'ve given you the information, $C ! You\'re wasting your time....', 12, 0, 100, 0, 0, 0, 'imprisoned beryl sorcerer SAY_IMPRISIONED_BERYL_6'),
(25478, 6, 0, 'Noooo! This torture is inhumane! You have what you want... why don\'t you just kill me?', 12, 0, 100, 0, 0, 0, 'imprisoned beryl sorcerer SAY_IMPRISIONED_BERYL_7');

-- The Mechagnomes
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE (`entry`='25590');
UPDATE `smart_scripts` SET `event_param1`='9182' WHERE (`entryorguid`='25590') AND (`source_type`='0') AND (`id`='0') AND (`link`='1');
