-- Burn It Up... For the Horde!
DELETE FROM `gameobject` WHERE `id` IN ('183122', '185122');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
('130022', '183122', '530', '1', '1', '-308.108', '2393.24', '45.728', '0.732589', '0', '0', '0.358158', '0.933661', '300', '0', '1'),
('130023', '185122', '530', '1', '1', '-367.842', '2700.72', '34.9069', '0.657984', '0', '0', '0.323089', '0.946369', '300', '0', '1');

UPDATE `gameobject_template` SET `displayId`='299' WHERE `entry` IN ('183122', '185122');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('18849', '19008');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('18849', '19008');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('18849', '8', '33067', '33', '18849', '7', 'Raufen - On Spell Hit - Give KC'),
('19008', '8', '33067', '33', '19008', '7', 'Raufen - On Spell Hit - Give KC');

-- The Eyes of Grillok
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='22177');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '22177';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('22177', '8', '38530', '33', '22177', '7', 'Raufen - On Spell Hit - Give KC');

-- Blessing of Incineratus
UPDATE `smart_scripts` SET `event_flags`='0', `event_param3`='20000', `event_param4`='20000' WHERE (`entryorguid`='18110') AND (`source_type`='0') AND (`id`='0') AND (`link`='1');
UPDATE `smart_scripts` SET `event_flags`='0', `event_param3`='20000', `event_param4`='20000' WHERE (`entryorguid`='18142') AND (`source_type`='0') AND (`id`='0') AND (`link`='1');
UPDATE `smart_scripts` SET `event_flags`='0', `event_param3`='20000', `event_param4`='20000' WHERE (`entryorguid`='18143') AND (`source_type`='0') AND (`id`='0') AND (`link`='1');
UPDATE `smart_scripts` SET `event_flags`='0', `event_param3`='20000', `event_param4`='20000' WHERE (`entryorguid`='18144') AND (`source_type`='0') AND (`id`='0') AND (`link`='1');

-- The Darkness Beneath, Vordrassil's Fall reqs Attack on Silverbrook
UPDATE `quest_template` SET `PrevQuestId`='12413' WHERE `Id` IN('12207', '12213');

-- Vordrassil's Seeds, Destroy the Sapling reqs A Possible Link
UPDATE `quest_template` SET `PrevQuestId`='12229' WHERE `Id` IN('12241', '12242');

-- The Darkness Beneath
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('27263', '27264', '27265');

DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN('27263', '27264', '27265');
DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('27263', '27264', '27265');

INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('27263', '8', '48218', '33', '27263', '7', 'Raufen - On Spell Hit - Give KC'),
('27264', '8', '48218', '33', '27264', '7', 'Raufen - On Spell Hit - Give KC'),
('27265', '8', '48218', '33', '27265', '7', 'Raufen - On Spell Hit - Give KC');

-- Rallying the Troops
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='26261');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '26261';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('26261', '8', '47394', '60000', '60000', '33', '26261', '7', 'Raufen - On Spell Hit - Give KC');

-- Keepin' the Haggis Flowin'
DELETE FROM `npc_vendor` WHERE (`entry`='5124') AND (`item`='69984') AND (`ExtendedCost`='0') AND (`type`='1');
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`) VALUES ('5124', '13', '69984');

DELETE FROM `gameobject_loot_template` WHERE `item` = '69985';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES ('39788', '69985', '-100', '1', '0', '1', '1');

DELETE FROM `gameobject` WHERE `id` = '208870';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(130024, 208870, 0, 1, 1, -4662.210, -1011.290, 501.648, 5.952, 0, 0, 0, 1, 120, 255, 1, 0),
(130025, 208870, 0, 1, 1, -4802.540, -1017.050, 502.199, 5.655, 0, 0, 0, 1, 120, 255, 1, 0),
(130026, 208870, 0, 1, 1, -4726.810, -998.767, 501.418, 1.414, 0, 0, 0, 1, 120, 255, 1, 0),
(130027, 208870, 0, 1, 1, -4723.480, -1099.720, 502.219, 2.217, 0, 0, 0, 1, 120, 255, 1, 0),
(130028, 208870, 0, 1, 1, -4721.480, -1090.900, 502.212, 2.217, 0, 0, 0, 1, 120, 255, 1, 0),
(130029, 208870, 0, 1, 1, -4759.420, -1037.810, 502.211, 3.892, 0, 0, 0, 1, 120, 255, 1, 0),
(130030, 208870, 0, 1, 1, -4730.280, -1052.080, 502.193, 2.217, 0, 0, 0, 1, 120, 255, 1, 0),
(130031, 208870, 0, 1, 1, -4725.530, -1075.230, 503.835, 2.217, 0, 0, 0, 1, 120, 255, 1, 0),
(130032, 208870, 0, 1, 1, -4592.930, -990.913, 501.660, 3.229, 0, 0, 0, 1, 120, 255, 1, 0),
(130033, 208870, 0, 1, 1, -4601.770, -1007.070, 503.181, 0.995, 0, 0, 0, 1, 120, 255, 1, 0),
(130034, 208870, 0, 1, 1, -4814.980, -1178.880, 502.194, 2.217, 0, 0, 0, 1, 120, 255, 1, 0),
(130035, 208870, 0, 1, 1, -4787.400, -1182.010, 503.385, 2.217, 0, 0, 0, 1, 120, 255, 1, 0),
(130036, 208870, 0, 1, 1, -4962.820, -1293.860, 505.024, 1.658, 0, 0, 0, 1, 120, 255, 1, 0),
(130037, 208870, 0, 1, 1, -4933.000, -1284.730, 501.668, 2.653, 0, 0, 0, 1, 120, 255, 1, 0),
(130038, 208870, 0, 1, 1, -4966.570, -1276.290, 501.970, 2.217, 0, 0, 0, 1, 120, 255, 1, 0),
(130039, 208870, 0, 1, 1, -4967.960, -1275.360, 501.970, 4.398, 0, 0, 0, 1, 120, 255, 1, 0),
(130040, 208870, 0, 1, 1, -4976.960, -1262.710, 501.680, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(130041, 208870, 0, 1, 1, -4853.810, -1157.660, 502.191, 2.217, 0, 0, 0, 1, 120, 255, 1, 0),
(130042, 208870, 0, 1, 1, -4857.710, -1160.610, 502.196, 2.321, 0, 0, 0, 1, 120, 255, 1, 0),
(130043, 208870, 0, 1, 1, -4932.790, -1215.630, 501.634, 3.735, 0, 0, 0, 1, 120, 255, 1, 0),
(130044, 208870, 0, 1, 1, -4864.550, -1143.030, 502.167, 0.733, 0, 0, 0, 1, 120, 255, 1, 0),
(130045, 208870, 0, 1, 1, -4866.240, -1146.270, 502.162, 2.217, 0, 0, 0, 1, 120, 255, 1, 0),
(130046, 208870, 0, 1, 1, -4879.930, -1075.920, 502.214, 6.004, 0, 0, 0, 1, 120, 255, 1, 0),
(130047, 208870, 0, 1, 1, -4789.020, -911.052, 497.910, 0.471, 0, 0, 0, 1, 120, 255, 1, 0),
(130048, 208870, 0, 1, 1, -4891.540, -963.611, 502.545, 4.014, 0, 0, 0, 1, 120, 255, 1, 0),
(130049, 208870, 0, 1, 1, -4852.890, -915.017, 503.215, 0.838, 0, 0, 0, 1, 120, 255, 1, 0),
(130050, 208870, 0, 1, 1, -4841.890, -858.960, 502.782, 4.782, 0, 0, 0, 1, 120, 255, 1, 0),
(130051, 208870, 0, 1, 1, -4843.280, -859.214, 502.782, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(130052, 208870, 0, 1, 1, -4835.310, -869.745, 510.246, 3.473, 0, 0, 0, 1, 120, 255, 1, 0),
(130053, 208870, 0, 1, 1, -4663.190, -905.033, 501.649, 4.259, 0, 0, 0, 1, 120, 255, 1, 0),
(130054, 208870, 0, 1, 1, -4788.130, -875.118, 502.857, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(130055, 208870, 0, 1, 1, -4766.950, -909.281, 503.358, 2.042, 0, 0, 0, 1, 120, 255, 1, 0),
(130056, 208870, 0, 1, 1, -4684.680, -884.311, 501.670, 4.171, 0, 0, 0, 1, 120, 255, 1, 0),
(130057, 208870, 0, 1, 1, -5038.410, -1179.960, 502.741, 1.937, 0, 0, 0, 1, 120, 255, 1, 0),
(130058, 208870, 0, 1, 1, -4992.120, -1120.010, 503.168, 4.119, 0, 0, 0, 1, 120, 255, 1, 0),
(130059, 208870, 0, 1, 1, -4985.640, -1072.500, 497.898, 3.595, 0, 0, 0, 1, 120, 255, 1, 0),
(130060, 208870, 0, 1, 1, -5023.560, -1098.110, 501.701, 0.000, 0, 0, 0, 1, 120, 255, 1, 0),
(130061, 208870, 0, 1, 1, -5011.900, -1014.140, 501.659, 5.463, 0, 0, 0, 1, 120, 255, 1, 0),
(130062, 208870, 0, 1, 1, -4965.710, -1000.480, 501.659, 2.391, 0, 0, 0, 1, 120, 255, 1, 0),
(130063, 208870, 0, 1, 1, -4956.350, -929.938, 503.204, 1.920, 0, 0, 0, 1, 120, 255, 1, 0),
(130064, 208870, 0, 1, 1, -4968.160, -939.445, 502.718, 0.000, 0, 0, 0, 1, 120, 255, 1, 0);

-- Agility Training: Run Like Hell!
UPDATE `quest_template` SET `SourceSpellId`='75397' WHERE (`Id`='25499');

UPDATE `creature_template` SET `minlevel`='81', `maxlevel`='81', `exp`='3', `faction_A`='16', `faction_H`='16', `speed_walk`='0.8', `speed_run`='0.8', `mindmg`='4000', `maxdmg`='6000', `baseattacktime`='1500', `mechanic_immune_mask`='1073741823' WHERE (`entry`='40434');

-- Open Their Eyes
UPDATE `creature_template` SET `ScriptName`='npc_felwood_rainbow' WHERE (`entry`='48212');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='3') AND (`SourceEntry`='89620');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '3', '89620', '31', '3', '47369', 'Raufen - Require Jadefire Imp as target');

DELETE FROM `creature_text` WHERE `entry` = '47369';
INSERT INTO `creature_text` (`entry`, `id`, `text`, `type`, `probability`, `comment`) VALUES
('47369', '0', 'AAAAAAAAAAAAHHH!!', '14', '100', 'Raufen - Say on Rainbow hit'),
('47369', '1', 'Get it away!', '14', '100', 'Raufen - Say on Rainbow hit'),
('47369', '2', 'It burns! IT BURNS!', '14', '100', 'Raufen - Say on Rainbow hit'),
('47369', '3', 'It\'s so intense!', '14', '100', 'Raufen - Say on Rainbow hit'),
('47369', '4', 'It\'s too much!', '14', '100', 'Raufen - Say on Rainbow hit'),
('47369', '5', 'Make it stop! MAKE IT STOP!', '14', '100', 'Raufen - Say on Rainbow hit'),
('47369', '6', 'The colors! Nooooooooooooooo!', '14', '100', 'Raufen - Say on Rainbow hit'),
('47369', '7', 'What does it mean?!', '14', '100', 'Raufen - Say on Rainbow hit');

-- It's All Fun and Games
UPDATE `conditions` SET `SourceGroup`='0' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='1') AND (`SourceEntry`='30740');

-- Wanted! Otto and Falconcrest
DELETE FROM `creature_questender` WHERE `quest` = '685';
INSERT INTO `creature_questender` (`id`, `quest`) VALUES ('2700', '685');

-- Do the Imp-Possible
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='88354');

UPDATE `creature_template` SET `flags_extra`='128' WHERE (`entry`='47360');

UPDATE `creature_template` SET `ScriptName`='npc_impsy' WHERE (`entry`='47339');

DELETE FROM `spell_script_names` WHERE `spell_id` = '88330';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('88330', 'spell_impsy_captured_periodic');

DELETE FROM `creature_text` WHERE `entry` = '47360';
INSERT INTO `creature_text` (`entry`, `id`, `text`, `type`, `probability`, `comment`) VALUES
('47360', '0', 'Niby sold me out! HE SOLD ME OUT!', '12', '100', 'Raufen - Impsy talk on capture'),
('47360', '1', 'Let me out of here! It smells like ELVES!', '12', '100', 'Raufen - Impsy talk on capture'),
('47360', '2', 'It burns in here! Wait, that\'s just my feet.', '12', '100', 'Raufen - Impsy talk on capture'),
('47360', '3', 'I\'ll talk, I\'ll talk! Anything! Just keep that perfumed bag away from me!', '12', '100', 'Raufen - Impsy talk on capture'),
('47360', '4', 'Do you HAVE to flail around like such an idiot', '12', '100', 'Raufen - Impsy talk on capture');

-- Impsy
DELETE FROM `creature_template_aura` WHERE `entry` = '47366';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('47366', '49414');

DELETE FROM `creature` WHERE `id` = '47366';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('170029', '47366', '1', '1', '1', '16891', '0', '4329.05', '-740.825', '284.531', '5.0091', '300', '0', '0', '2956', '1534', '0', '0');

DELETE FROM `spell_area` WHERE (`spell`='49416') AND (`area`='2481') AND (`quest_start`='28000');
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES ('49416', '2481', '28000', '0', '0', '0', '2', '1', '64', '11');

-- Survey the Land
SET @GOSSIP := 52000;
SET @QUEST := 9991;

-- Altruis the Sufferer SAI
SET @ENTRY := 18417;
UPDATE `creature_template` SET `gossip_menu_id`=@GOSSIP+0,`AIName`="SmartAI",`ScriptName`='' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,62,0,100,0,@GOSSIP+1,0,0,0,26,@QUEST,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,"Altruis the Sufferer - On Gossip Select - Give Quest Credit"),
(@ENTRY,0,1,0,62,0,100,0,@GOSSIP+1,0,0,0,52,532,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,"Altruis the Sufferer - On Gossip Select - Activate Taxi Path");

-- Survey the Land
DELETE FROM `gossip_menu` WHERE `entry`=@GOSSIP+1 AND `text_id`=9427;
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES (@GOSSIP+1,9427);
-- Illidan&#039;s Pupil
DELETE FROM `gossip_menu` WHERE `entry`=@GOSSIP+11 AND `text_id`=10492;
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES (@GOSSIP+11,10492);
DELETE FROM `gossip_menu` WHERE `entry`=@GOSSIP+12 AND `text_id`=10493;
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES (@GOSSIP+12,10493);
DELETE FROM `gossip_menu` WHERE `entry`=@GOSSIP+13 AND `text_id`=10494;
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES (@GOSSIP+13,10494);
DELETE FROM `gossip_menu` WHERE `entry`=@GOSSIP+14 AND `text_id`=10495;
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES (@GOSSIP+14,10495);
DELETE FROM `gossip_menu` WHERE `entry`=@GOSSIP+15 AND `text_id`=10497;
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES (@GOSSIP+15,10497);

-- Insert menu options
DELETE FROM `gossip_menu_option` WHERE `menu_id` BETWEEN @GOSSIP+0 AND @GOSSIP+15;
INSERT INTO `gossip_menu_option` (`menu_id`,`id`,`option_icon`,`option_text`,`option_id`,`npc_option_npcflag`,`action_menu_id`,`action_poi_id`,`box_coded`,`box_money`,`box_text`) VALUES
-- Main menu
(@GOSSIP+0,0,0,"Well?",1,1,@GOSSIP+1,0,0,0,''),
(@GOSSIP+10,1,0,"Tell me about the demon hunter training grounds at the Ruins of Karabor.",1,1,@GOSSIP+11,0,0,0,''),
-- Options
(@GOSSIP+1,0,0,"Ok.",1,1,0,0,0,0,''),
(@GOSSIP+11,1,0,"I\'m listening.",1,1,@GOSSIP+12,0,0,0,''),
(@GOSSIP+12,2,0,"Go on, please.",1,1,@GOSSIP+13,0,0,0,''),
(@GOSSIP+13,3,0,"Interesting.",1,1,@GOSSIP+14,0,0,0,''),
(@GOSSIP+14,4,0,"That\'s quite a story.",1,1,@GOSSIP+15,0,0,0,''),
(@GOSSIP+15,5,0,"There was something else I wanted to ask you, Altruis.",1,1,@GOSSIP+10,0,0,0,''); -- Back to first page

-- Conditions for gossip menu of quest Survey the Land
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup` BETWEEN @GOSSIP+0 AND @GOSSIP+5;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(15,@GOSSIP+0,0,0,9,@QUEST,0,0,0,'Only show first gossip if player is on quest Survey the Land', '');

-- The Charred Granite of the Dark Portal
UPDATE `gameobject_template` SET `flags`='0' WHERE (`entry`='203224');

-- Buried Blades
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='85252') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='31');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='85252') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='1');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('17', '85252', '1', '1', '85252', '1', 'Raufen - Bury Blade - can\'t be burried already');

-- Is That Your Goblin? script improved
SET @NPC_AGNETTA_TYRSDOTTAR := 30154;
SET @NPC_ZEEV_FIZZLESPARK := 29525;
SET @OGUID := 75529;
UPDATE `creature_template` SET `gossip_menu_id`=9874, `npcflag`=1 WHERE `entry`=@NPC_AGNETTA_TYRSDOTTAR;
DELETE FROM `gossip_menu_option` WHERE `menu_id`=9874;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`) VALUES
(9874, 0, 0, "Skip the warmup, sister... or are you too scared to face someone your own size?", 1, 1, 0, 0, 0, 0);
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE  `entry` IN (@NPC_ZEEV_FIZZLESPARK, @NPC_AGNETTA_TYRSDOTTAR);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (@NPC_ZEEV_FIZZLESPARK, @NPC_AGNETTA_TYRSDOTTAR);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_AGNETTA_TYRSDOTTAR, 0, 0, 1, 62, 0, 100, 0, 9874, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Agnetta Tyrsdottar - On Gossip Option Select - Close Gossip Window"),
(@NPC_AGNETTA_TYRSDOTTAR, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 2, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Agnetta Tyrsdottar - On Gossip Option Select - Set Faction"),
(@NPC_AGNETTA_TYRSDOTTAR, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Agnetta Tyrsdottar - On Gossip Option Select - Say 0"),
(@NPC_AGNETTA_TYRSDOTTAR, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Agnetta Tyrsdottar - On Gossip Option Select - Attack Envoker"),
(@NPC_AGNETTA_TYRSDOTTAR, 0, 4, 0, 25, 0, 100, 0, 0, 0, 0, 0, 2, 2109, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Agnetta Tyrsdottar - On Reset - Set faction"),
(@NPC_AGNETTA_TYRSDOTTAR, 0, 5, 0, 6, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 103591, @NPC_ZEEV_FIZZLESPARK, 0, 0, 0, 0, 0, "Agnetta Tyrsdottar - On Death - Set Data to Zeev Fizzlespark"),
(@NPC_ZEEV_FIZZLESPARK, 0, 0, 0, 38, 0, 100, 0, 1, 1, 0, 0, 1, 0, 5000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Zeev Fizzlespark - On Data Set - Say Line"),
(@NPC_ZEEV_FIZZLESPARK, 0, 1, 0, 52, 0, 100, 0, 0, @NPC_ZEEV_FIZZLESPARK, 0, 0, 53, 1, @NPC_ZEEV_FIZZLESPARK, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Zeev Fizzlespark - On Data Set - Say Line"),
(@NPC_ZEEV_FIZZLESPARK, 0, 2, 0, 40, 0, 100, 0, 8, @NPC_ZEEV_FIZZLESPARK, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Zeev Fizzlespark - On Reached WP8 - Despawn");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_ZEEV_FIZZLESPARK, @NPC_AGNETTA_TYRSDOTTAR);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_AGNETTA_TYRSDOTTAR, 0, 0, "I'm not afraid of anything -- bring it on!", 12, 0, 100, 0, 0, 0, "Agnetta Tyrsdottar"),
(@NPC_ZEEV_FIZZLESPARK, 0, 0, "Thank you, thank you!  Time to get away from these crazy blue women!", 12, 0, 100, 0, 0, 0, "Zeev Fizzlespark");
DELETE FROM `waypoints` WHERE `entry` =@NPC_ZEEV_FIZZLESPARK;
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(@NPC_ZEEV_FIZZLESPARK, 1,6887.515, -1586.146, 821.6108, "Zeev Fizzlespark"),
(@NPC_ZEEV_FIZZLESPARK, 2,6879.559, -1576.52, 822.1594, "Zeev Fizzlespark"),
(@NPC_ZEEV_FIZZLESPARK, 3,6864.559, -1565.27, 821.4094, "Zeev Fizzlespark"),
(@NPC_ZEEV_FIZZLESPARK, 4,6864.395, -1565.045, 821.4877, "Zeev Fizzlespark"),
(@NPC_ZEEV_FIZZLESPARK, 5,6859.145, -1561.045, 821.4877, "Zeev Fizzlespark"),
(@NPC_ZEEV_FIZZLESPARK, 6,6847.645, -1552.295, 820.9877, "Zeev Fizzlespark"),
(@NPC_ZEEV_FIZZLESPARK, 7,6844.395, -1549.795, 820.2377, "Zeev Fizzlespark"),
(@NPC_ZEEV_FIZZLESPARK, 8,6839.645, -1546.045, 819.7377, "Zeev Fizzlespark");
DELETE FROM `gameobject` WHERE `id` IN (191844,191845);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@OGUID+0, 191844, 571, 1, 1, 8535.68, -496.9023, 823.1414, 0.4014249, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+1, 191844, 571, 1, 1, 8546.7, -263.9755, 807.7084, 4.886924, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+2, 191845, 571, 1, 1, 8637.927, -217.2614, 570.3714, 0.5759573, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+3, 191844, 571, 1, 1, 8573.364, -92.22021, 673.306, 4.782203, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+4, 191845, 571, 1, 1, 8560.149, -62.62316, 702.3484, 2.740162, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+5, 191845, 571, 1, 1, 8626.088, 33.92166, 572.9097, 5.497789, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+6, 191845, 571, 1, 1, 8614.603, 88.68297, 637.397, 1.832595, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+7, 191844, 571, 1, 1, 8747.084, 9.606879, 296.9369, 2.932139, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+8, 191845, 571, 1, 1, 8579.567, 82.29688, 692.7102, 5.881761, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+9, 191845, 571, 1, 1, 8547.95, -10.12207, 741.0126, 0.06981169, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+10, 191844, 571, 1, 1, 8595.69, 112.1224, 662.7746, 1.727875, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+11, 191844, 571, 1, 1, 8607.703, 209.4077, 665.7949, 4.258607, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+12, 191844, 571, 1, 1, 8611.642, 271.6101, 615.5172, 6.248279, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+13, 191844, 571, 1, 1, 8748.884, 312.8568, 299.133, 6.073746, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+14, 191845, 571, 1, 1, 8621.576, 330.7877, 541.5576, 5.393069, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+15, 191845, 571, 1, 1, 8605.192, 312.1095, 579.5255, 2.251473, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+16, 191844, 571, 1, 1, 8684.777, 359.4482, 428.7368, 4.956738, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+17, 191844, 571, 1, 1, 8789.41, 71.40159, 293.1991, 3.787367, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+18, 191844, 571, 1, 1, 8763.857, -67.66808, 138.1753, 4.677484, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+19, 191844, 571, 1, 1, 8774.313, -173.6759, 149.9866, 1.06465, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+20, 191845, 571, 1, 1, 8789.631, -235.4283, 51.76108, 1.640607, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+21, 191844, 571, 1, 1, 8804.998, -172.7898, 84.4473, 3.47321, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+22, 191844, 571, 1, 1, 8699.403, -518.3983, 548.7347, 2.740162, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+23, 191844, 571, 1, 1, 8576.837, -359.9985, 752.7386, 5.67232, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+24, 191844, 571, 1, 1, 8814.698, 129.815, 148.0139, 3.543024, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+25, 191845, 571, 1, 1, 8843.197, 133.3464, 85.0244, 6.126106, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+26, 191844, 571, 1, 1, 8804.185, 280.4642, 290.4794, 0.4363316, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+27, 191844, 571, 1, 1, 8626.088, 33.92166, 572.9097, 5.497789, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+28, 191845, 571, 1, 1, 8670.649, -96.9744, 480.4034, 4.76475, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+29, 191844, 571, 1, 1, 8532.542, 68.41764, 725.706, 0.2094394, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+30, 191845, 571, 1, 1, 8533.337, -67.05301, 737.9224, 3.769912, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+31, 191845, 571, 1, 1, 8578.229, 145.1865, 697.3944, 0.9773831, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+32, 191844, 571, 1, 1, 8549.121, 307.6241, 663.9405, 0.5759573, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+33, 191845, 571, 1, 1, 8562.427, 317.5042, 614.5561, 6.248279, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+34, 191844, 571, 1, 1, 8518.978, 314.5187, 762.0441, 0.5061446, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+35, 191844, 571, 1, 1, 8748.884, 312.8568, 299.133, 6.073746, 0, 0, 0, 1, 120, 255, 1), -- 191844 (Area: 67)
(@OGUID+36, 191845, 571, 1, 1, 8632.458, -147.1184, 579.8124, 3.665196, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+37, 191845, 571, 1, 1, 8685.321, -255.6193, 550.6371, 4.415683, 0, 0, 0, 1, 120, 255, 1), -- 191845 (Area: 67)
(@OGUID+38, 191844, 571, 1, 1, 8558.689, -286.8528, 704.2544, 2.146753, 0, 0, 0, 1, 120, 255, 1); -- 191844 (Area: 67)

-- Scrapped Golems
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='7039');

DELETE FROM `creature_ai_scripts` WHERE `creature_id` = '7039';
DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '7039';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES ('7039', '0', '0', '0', '0', '0', '100', '0', '2000', '9500', '10900', '20400', '11', '3391', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'War Reaver - In Combat - Cast Thrash');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES ('7039', '0', '1', '0', '0', '0', '100', '0', '11700', '25800', '18400', '30300', '11', '10966', '1', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', 'War Reaver - In Combat - Cast Uppercut');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `target_type`, `comment`) VALUES ('7039', '2', '6', '87', '703900', '703901', '703902', '703903', '1', 'Raufen - Spawn War Reaver Part on death');

DELETE FROM `smart_scripts` WHERE `source_type` = '9' AND `entryorguid` IN('703900', '703901', '703902', '703903');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('703900', '9', '11', '89413', '1', 'Raufen - Linked - Spawn War Reaver Part'),
('703901', '9', '11', '89416', '1', 'Raufen - Linked - Spawn War Reaver Part'),
('703902', '9', '11', '89417', '1', 'Raufen - Linked - Spawn War Reaver Part'),
('703903', '9', '11', '89418', '1', 'Raufen - Linked - Spawn War Reaver Part');

UPDATE `gameobject_template` SET `AIName`='SmartGameObjectAI' WHERE `entry` IN('206971', '206972', '206973', '206974');

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN('12382', '12383', '12384', '12385');
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_text`, `option_id`) VALUES
('12382', '0', 'Salvage the Obsidian Piston', '1'),
('12382', '1', 'Salvage the Flux Exhaust Sieve', '1'),
('12383', '0', 'Salvage the Obisidan Piston', '1'),
('12383', '1', 'Salvage the Thorium Gearshaft', '1'),
('12384', '0', 'Salvage the Obsidian Piston', '1'),
('12384', '1', 'Salvage the Stone Power Core', '1'),
('12385', '0', 'Salvage the Flux Exhaust Sieve', '1'),
('12385', '1', 'Salvage the Thorium Gearshaft', '1');

DELETE FROM `smart_scripts` WHERE `source_type` = '1' AND `entryorguid` IN('206971', '206972', '206973', '206974');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(206971, 1, 0, 0, 62, 0, 100, 0, 12382, 0, 0, 0, 56, 63333, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Give Item'),
(206971, 1, 1, 0, 62, 0, 100, 0, 12382, 1, 0, 0, 56, 63336, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Give Item'),
(206971, 1, 2, 0, 62, 0, 100, 0, 12382, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Despawn'),
(206971, 1, 3, 0, 62, 0, 100, 0, 12382, 1, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Despawn'),
(206972, 1, 0, 0, 62, 0, 100, 0, 12383, 0, 0, 0, 56, 63333, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Give Item'),
(206972, 1, 1, 0, 62, 0, 100, 0, 12383, 1, 0, 0, 56, 63335, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Give Item'),
(206972, 1, 2, 0, 62, 0, 100, 0, 12383, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Despawn'),
(206972, 1, 3, 0, 62, 0, 100, 0, 12383, 1, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Despawn'),
(206973, 1, 0, 0, 62, 0, 100, 0, 12384, 0, 0, 0, 56, 63333, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Give Item'),
(206973, 1, 1, 0, 62, 0, 100, 0, 12384, 1, 0, 0, 56, 63334, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Give Item'),
(206973, 1, 2, 0, 62, 0, 100, 0, 12384, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Despawn'),
(206973, 1, 3, 0, 62, 0, 100, 0, 12384, 1, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Despawn'),
(206974, 1, 0, 0, 62, 0, 100, 0, 12385, 0, 0, 0, 56, 63336, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Give Item'),
(206974, 1, 1, 0, 62, 0, 100, 0, 12385, 1, 0, 0, 56, 63335, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Give Item'),
(206974, 1, 2, 0, 62, 0, 100, 0, 12385, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Despawn'),
(206974, 1, 3, 0, 62, 0, 100, 0, 12385, 1, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Raufen - On Gossip - Despawn');

-- Fel Spirits
DELETE FROM `creature_ai_scripts` WHERE (`creature_id`='16878');
DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '16878';

INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('16878', '0', '0', '0', '4', '0', '100', '0', '0', '0', '0', '0', '11', '35570', '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', 'Shattered Hand Berserker - On Aggro - Cast Charge'),
('16878', '0', '1', '0', '8', '0', '100', '0', '39184', '0', '0', '0', '22', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Shattered Hand Berserker - On Spellhit - Set Phase 1'),
('16878', '0', '2', '0', '6', '1', '100', '0', '0', '0', '0', '0', '11', '39206', '2', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Shattered Hand Berserker - On Death (P1) - Cast Summon Fel Spirit'),
('16878', '0', '3', '4', '2', '0', '100', '1', '0', '30', '0', '0', '11', '8599', '1', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Shattered Hand Berserker - At 30% HP - Cast Enrage'),
('16878', '0', '4', '0', '61', '0', '100', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', 'Shattered Hand Berserker - At 30% HP - Say Line 0');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='39184');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '39184', '31', '3', '16878', 'Raufen - Require Shattered Hand Berserker target');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='16878');

DELETE FROM `creature_template_aura` WHERE `entry` = '22444';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('22444', '39184');

-- The Mosshide Job
DELETE FROM `creature` WHERE `id` IN(41390, 41391);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(170030, 41390, 0, 1, 1, 0, 0, -2975.680, -1595.020, 9.396, 5.264, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170031, 41390, 0, 1, 1, 0, 0, -3051.520, -1583.580, 9.618, 3.609, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170032, 41390, 0, 1, 1, 0, 0, -2981.970, -1621.970, 9.572, 1.129, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170033, 41390, 0, 1, 1, 0, 0, -3012.550, -1627.550, 9.609, 4.658, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170034, 41390, 0, 1, 1, 0, 0, -2874.660, -1695.090, 10.692, 5.022, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170035, 41390, 0, 1, 1, 0, 0, -2940.010, -1675.630, 9.747, 0.500, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170036, 41390, 0, 1, 1, 0, 0, -2924.530, -1707.780, 8.356, 5.634, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170037, 41390, 0, 1, 1, 0, 0, -3008.250, -1717.950, 9.534, 5.532, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170038, 41390, 0, 1, 1, 0, 0, -3050.430, -1717.790, 9.410, 0.840, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170039, 41390, 0, 1, 1, 0, 0, -3101.430, -1723.470, 9.169, 0.049, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170040, 41390, 0, 1, 1, 0, 0, -3151.060, -1721.070, 10.582, 3.347, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170041, 41390, 0, 1, 1, 0, 0, -2874.080, -1739.190, 10.072, 6.212, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170042, 41390, 0, 1, 1, 0, 0, -2876.980, -1772.420, 9.213, 5.262, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170043, 41390, 0, 1, 1, 0, 0, -2915.050, -1748.240, 9.338, 3.076, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170044, 41390, 0, 1, 1, 0, 0, -3010.180, -1753.270, 9.383, 0.321, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170045, 41390, 0, 1, 1, 0, 0, -2960.200, -1786.700, 8.163, 3.135, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170046, 41390, 0, 1, 1, 0, 0, -3004.330, -1785.650, 9.082, 6.249, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170047, 41390, 0, 1, 1, 0, 0, -3053.920, -1754.080, 9.213, 2.214, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170048, 41390, 0, 1, 1, 0, 0, -3041.830, -1789.180, 9.180, 6.232, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170049, 41390, 0, 1, 1, 0, 0, -3084.740, -1741.550, 10.694, 1.381, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170050, 41390, 0, 1, 1, 0, 0, -3127.740, -1751.360, 10.784, 0.081, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170051, 41390, 0, 1, 1, 0, 0, -3074.890, -1805.140, 9.076, 1.443, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170052, 41390, 0, 1, 1, 0, 0, -2987.030, -1820.470, 9.730, 3.857, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170053, 41390, 0, 1, 1, 0, 0, -2893.700, -1878.450, 8.743, 2.185, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170054, 41390, 0, 1, 1, 0, 0, -2971.110, -1844.280, 9.213, 0.239, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170055, 41390, 0, 1, 1, 0, 0, -2960.940, -1869.790, 10.275, 1.462, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170056, 41390, 0, 1, 1, 0, 0, -3028.890, -1817.550, 9.213, 0.274, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170057, 41390, 0, 1, 1, 0, 0, -3037.290, -1849.300, 10.526, 5.653, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170058, 41390, 0, 1, 1, 0, 0, -3095.710, -1846.690, 9.340, 5.617, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170059, 41390, 0, 1, 1, 0, 0, -3110.850, -1816.820, 10.007, 4.934, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170060, 41390, 0, 1, 1, 0, 0, -3112.020, -1881.530, 9.616, 4.936, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170061, 41390, 0, 1, 1, 0, 0, -2975.530, -1908.430, 9.338, 1.472, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170062, 41390, 0, 1, 1, 0, 0, -2920.970, -1951.770, 9.408, 4.835, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170063, 41390, 0, 1, 1, 0, 0, -2964.370, -1937.150, 9.538, 5.672, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170064, 41390, 0, 1, 1, 0, 0, -3027.950, -1923.490, 10.463, 3.314, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170065, 41390, 0, 1, 1, 0, 0, -3000.190, -1959.420, 9.307, 5.411, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170066, 41390, 0, 1, 1, 0, 0, -3110.200, -1915.470, 10.140, 4.649, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170067, 41390, 0, 1, 1, 0, 0, -3093.070, -1941.020, 9.071, 4.657, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170068, 41390, 0, 1, 1, 0, 0, -3071.670, -1965.840, 8.146, 5.236, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170069, 41390, 0, 1, 1, 0, 0, -2965.750, -1988.860, 9.955, 4.835, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170070, 41390, 0, 1, 1, 0, 0, -2982.430, -2013.950, 9.625, 5.288, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170071, 41390, 0, 1, 1, 0, 0, -3035.770, -2043.510, 9.443, 5.376, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170072, 41390, 0, 1, 1, 0, 0, -2990.550, -2045.820, 9.118, 2.234, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170073, 41390, 0, 1, 1, 0, 0, -3029.230, -2071.100, 9.615, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170074, 41390, 0, 1, 1, 0, 0, -3007.150, -2092.010, 9.599, 5.463, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170075, 41391, 0, 1, 1, 0, 0, -3010.600, -1589.990, 10.843, 4.625, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170076, 41391, 0, 1, 1, 0, 0, -3075.640, -1641.270, 9.730, 0.049, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170077, 41391, 0, 1, 1, 0, 0, -3081.560, -1607.520, 11.046, 4.389, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170078, 41391, 0, 1, 1, 0, 0, -2952.320, -1646.050, 10.653, 2.995, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170079, 41391, 0, 1, 1, 0, 0, -2966.330, -1686.400, 9.525, 4.346, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170080, 41391, 0, 1, 1, 0, 0, -3008.570, -1677.540, 9.780, 1.205, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170081, 41391, 0, 1, 1, 0, 0, -3049.900, -1683.190, 9.376, 3.508, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170082, 41391, 0, 1, 1, 0, 0, -2977.010, -1731.160, 10.566, 0.734, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170083, 41391, 0, 1, 1, 0, 0, -3111.590, -1782.460, 10.216, 4.690, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170084, 41391, 0, 1, 1, 0, 0, -2894.680, -1804.590, 10.375, 6.227, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170085, 41391, 0, 1, 1, 0, 0, -2904.520, -1837.490, 9.526, 4.695, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170086, 41391, 0, 1, 1, 0, 0, -3082.970, -1881.650, 8.762, 4.765, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170087, 41391, 0, 1, 1, 0, 0, -3017.320, -1877.280, 9.838, 1.619, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170088, 41391, 0, 1, 1, 0, 0, -3053.800, -1891.800, 8.058, 1.290, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170089, 41391, 0, 1, 1, 0, 0, -2922.480, -1915.990, 8.704, 1.034, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170090, 41391, 0, 1, 1, 0, 0, -2941.090, -1972.920, 9.720, 4.014, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170091, 41391, 0, 1, 1, 0, 0, -2965.760, -1959.340, 9.354, 4.259, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170092, 41391, 0, 1, 1, 0, 0, -3033.920, -1955.940, 10.418, 4.765, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170093, 41391, 0, 1, 1, 0, 0, -3029.140, -1990.800, 8.462, 4.049, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170094, 41391, 0, 1, 1, 0, 0, -3093.900, -1986.300, 9.385, 1.518, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170095, 41391, 0, 1, 1, 0, 0, -2997.950, -1987.950, 9.235, 5.515, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170096, 41391, 0, 1, 1, 0, 0, -3018.660, -2016.250, 7.863, 4.765, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170097, 41391, 0, 1, 1, 0, 0, -3079.270, -2003.710, 8.378, 5.969, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170098, 41391, 0, 1, 1, 0, 0, -3061.800, -2033.820, 8.931, 4.067, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170099, 41391, 0, 1, 1, 0, 0, -2975.480, -2060.680, 9.000, 0.436, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170100, 41391, 0, 1, 1, 0, 0, -2990.390, -2070.830, 10.344, 4.817, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170101, 41391, 0, 1, 1, 0, 0, -3023.590, -2107.260, 8.606, 3.892, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0);

-- The Eyes of Skettis
DELETE FROM `gameobject_loot_template` WHERE `item` IN('25638', '25642');
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
('19346', '25642', '-100', '1', '0', '1', '1'),
('19347', '25638', '-100', '1', '0', '1', '1');

UPDATE `gameobject_template` SET `data0`='57', `data1`='19347' WHERE (`entry`='185200');
UPDATE `gameobject_template` SET `data0`='57', `data1`='19346' WHERE (`entry`='185201');

-- For Peat's Sake
DELETE FROM `creature_template_aura` WHERE `entry` = '41628';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('41628', '77789');

DELETE FROM `creature` WHERE `id` = '41628';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(170102, 41628, 0, 1, 1, 0, 0, -3043.250, -2747.940, 17.859, 2.304, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170103, 41628, 0, 1, 1, 0, 0, -2923.030, -2722.450, 25.267, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170104, 41628, 0, 1, 1, 0, 0, -2932.410, -2738.030, 23.822, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170105, 41628, 0, 1, 1, 0, 0, -2843.960, -2735.570, 41.718, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170106, 41628, 0, 1, 1, 0, 0, -2887.010, -2738.610, 32.567, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170107, 41628, 0, 1, 1, 0, 0, -2810.730, -2757.400, 46.796, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170108, 41628, 0, 1, 1, 0, 0, -2804.500, -2810.780, 46.204, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170109, 41628, 0, 1, 1, 0, 0, -2814.580, -2787.380, 46.166, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170110, 41628, 0, 1, 1, 0, 0, -2854.020, -2775.970, 38.451, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170111, 41628, 0, 1, 1, 0, 0, -2883.800, -2799.680, 34.045, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170112, 41628, 0, 1, 1, 0, 0, -2944.690, -2762.140, 22.189, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170113, 41628, 0, 1, 1, 0, 0, -2943.360, -2799.730, 24.843, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170114, 41628, 0, 1, 1, 0, 0, -2987.360, -2752.520, 20.250, 1.571, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170115, 41628, 0, 1, 1, 0, 0, -2996.020, -2775.150, 23.275, 0.279, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170116, 41628, 0, 1, 1, 0, 0, -3037.320, -2791.270, 23.620, 1.693, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170117, 41628, 0, 1, 1, 0, 0, -3096.040, -2774.910, 23.070, 4.503, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170118, 41628, 0, 1, 1, 0, 0, -3119.540, -2806.290, 25.759, 2.304, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170119, 41628, 0, 1, 1, 0, 0, -3046.980, -2816.330, 27.021, 3.787, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170120, 41628, 0, 1, 1, 0, 0, -3081.410, -2821.760, 26.282, 2.304, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170121, 41628, 0, 1, 1, 0, 0, -3081.510, -2855.170, 25.558, 2.339, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170122, 41628, 0, 1, 1, 0, 0, -3115.020, -2856.580, 25.300, 3.072, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170123, 41628, 0, 1, 1, 0, 0, -3060.100, -2849.000, 25.704, 5.480, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170124, 41628, 0, 1, 1, 0, 0, -3015.050, -2820.870, 24.117, 2.007, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170125, 41628, 0, 1, 1, 0, 0, -2983.440, -2819.310, 25.202, 5.969, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170126, 41628, 0, 1, 1, 0, 0, -3021.980, -2860.340, 27.986, 1.815, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170127, 41628, 0, 1, 1, 0, 0, -2977.930, -2853.600, 28.532, 2.897, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170128, 41628, 0, 1, 1, 0, 0, -2788.870, -2854.360, 43.006, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170129, 41628, 0, 1, 1, 0, 0, -2842.790, -2813.540, 39.091, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170130, 41628, 0, 1, 1, 0, 0, -2927.940, -2826.860, 27.530, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170131, 41628, 0, 1, 1, 0, 0, -2942.490, -2843.580, 30.360, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170132, 41628, 0, 1, 1, 0, 0, -2879.360, -2834.690, 31.440, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170133, 41628, 0, 1, 1, 0, 0, -2949.560, -2869.730, 30.463, 2.304, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170134, 41628, 0, 1, 1, 0, 0, -2826.020, -2863.500, 33.984, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170135, 41628, 0, 1, 1, 0, 0, -2834.910, -2859.430, 33.347, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170136, 41628, 0, 1, 1, 0, 0, -2904.540, -2853.080, 31.370, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170137, 41628, 0, 1, 1, 0, 0, -2855.470, -2867.900, 33.494, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170138, 41628, 0, 1, 1, 0, 0, -2885.400, -2877.290, 29.650, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170139, 41628, 0, 1, 1, 0, 0, -2782.890, -2884.460, 36.766, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170140, 41628, 0, 1, 1, 0, 0, -2809.890, -2907.380, 34.795, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170141, 41628, 0, 1, 1, 0, 0, -2819.120, -2879.620, 33.688, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170142, 41628, 0, 1, 1, 0, 0, -3078.040, -2889.600, 24.666, 3.019, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170143, 41628, 0, 1, 1, 0, 0, -3128.260, -2921.510, 22.111, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170144, 41628, 0, 1, 1, 0, 0, -3153.780, -2914.740, 19.892, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170145, 41628, 0, 1, 1, 0, 0, -3049.000, -2882.980, 25.889, 2.199, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170146, 41628, 0, 1, 1, 0, 0, -3016.980, -2916.540, 28.503, 2.251, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170147, 41628, 0, 1, 1, 0, 0, -3046.070, -2913.090, 24.968, 2.304, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170148, 41628, 0, 1, 1, 0, 0, -2991.070, -2874.450, 29.360, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170149, 41628, 0, 1, 1, 0, 0, -3010.730, -2888.860, 28.862, 0.000, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170150, 41628, 0, 1, 1, 0, 0, -2954.840, -2906.310, 32.848, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170151, 41628, 0, 1, 1, 0, 0, -2983.180, -2906.440, 31.350, 5.986, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170152, 41628, 0, 1, 1, 0, 0, -3081.840, -2929.570, 26.060, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170153, 41628, 0, 1, 1, 0, 0, -3017.610, -2937.290, 30.237, 4.747, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170154, 41628, 0, 1, 1, 0, 0, -2983.190, -2956.550, 31.006, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170155, 41628, 0, 1, 1, 0, 0, -2921.650, -2899.980, 31.880, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170156, 41628, 0, 1, 1, 0, 0, -2847.530, -2932.390, 33.865, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170157, 41628, 0, 1, 1, 0, 0, -2881.760, -2907.280, 32.747, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170158, 41628, 0, 1, 1, 0, 0, -2851.610, -2898.130, 31.382, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170159, 41628, 0, 1, 1, 0, 0, -2916.800, -2928.100, 33.575, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170160, 41628, 0, 1, 1, 0, 0, -2898.360, -2964.540, 35.126, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170161, 41628, 0, 1, 1, 0, 0, -2879.010, -2958.840, 35.008, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170162, 41628, 0, 1, 1, 0, 0, -2918.650, -2964.850, 30.918, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170163, 41628, 0, 1, 1, 0, 0, -2864.340, -2950.390, 35.057, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170164, 41628, 0, 1, 1, 0, 0, -2880.070, -2942.830, 35.829, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170165, 41628, 0, 1, 1, 0, 0, -2948.060, -2938.560, 32.301, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170166, 41628, 0, 1, 1, 0, 0, -2897.790, -3014.780, 44.286, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170167, 41628, 0, 1, 1, 0, 0, -2932.980, -2974.440, 34.179, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170168, 41628, 0, 1, 1, 0, 0, -2920.110, -2972.440, 34.372, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170169, 41628, 0, 1, 1, 0, 0, -2965.550, -2986.300, 35.874, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170170, 41628, 0, 1, 1, 0, 0, -2944.080, -3032.710, 44.314, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170171, 41628, 0, 1, 1, 0, 0, -3023.980, -2987.780, 37.663, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170172, 41628, 0, 1, 1, 0, 0, -3002.620, -3005.690, 38.491, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170173, 41628, 0, 1, 1, 0, 0, -3059.670, -3016.900, 34.073, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170174, 41628, 0, 1, 1, 0, 0, -3094.700, -2986.020, 31.452, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170175, 41628, 0, 1, 1, 0, 0, -3119.790, -3019.210, 29.499, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170176, 41628, 0, 1, 1, 0, 0, -3143.280, -2965.460, 25.244, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170177, 41628, 0, 1, 1, 0, 0, -3146.650, -3048.470, 23.550, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170178, 41628, 0, 1, 1, 0, 0, -3169.170, -2998.310, 22.678, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0),
(170179, 41628, 0, 1, 1, 0, 0, -3170.990, -3054.370, 22.424, 5.061, 120, 0, 0, 1, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `AIName`='SmartAI', `flags_extra`='128' WHERE (`entry`='41628');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='77571');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '77571', '31', '3', '41628', 'Raufen - Require Marsh Bunny as target');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='41628') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('41628', '8', '77571', '33', '41628', '7', 'Raufen - On Spell Hit - Give KC');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('41628', '1', '8', '77571', '41', '1000', '1', 'Raufen - On Spell Hit - Force Despawn');

-- Looks Like a Tauren Pirate to Me
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='43505');

DELETE FROM `gossip_menu_option` WHERE `menu_id` IN('11741', '11742');
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`) VALUES
('11741', '0', '0', 'Bossy, I need to ask something great of you.  I need to cut off your head to prove my loyalty to the Bloodsail Buccaneers, so they will allow me to infiltrate their ranks and hopefully discover their true intentions.\n\nBooty Bay needs you, Bossy... now more than ever.\n\n', '1', '1', '0', '0', '0', '0', '0'),
('11741', '1', '0', 'Moo.', '1', '1', '0', '0', '0', '0', '0'),
('11742', '0', '0', 'Do the deed.', '1', '1', '0', '0', '0', '0', '0'),
('11742', '1', '0', 'Chicken out.', '1', '1', '0', '0', '0', '0', '0');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '43505';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('43505', '0', '0', '0', '62', '0', '100', '0', '11741', '0', '0', '0', '98', '11742', '16439', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Gossip Select - Send Gossip'),
('43505', '0', '1', '0', '62', '0', '100', '0', '11741', '1', '0', '0', '98', '11742', '16439', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Gossip Select - Send Gossip'),
('43505', '0', '2', '0', '62', '0', '100', '0', '11742', '0', '0', '0', '11', '81311', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Gossip Select - Cast Spell'),
('43505', '0', '3', '0', '62', '0', '100', '0', '11742', '1', '0', '0', '72', '0', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Gossip Select - Close Gossip');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='2663');

DELETE FROM `gossip_menu_option` WHERE (`menu_id`='11743');
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`, `box_text`) VALUES
('11743', '1', '1', 'I want to browse your goods.', '3', '128', '0', '0', '0', '0', '0', ''),
('11743', '0', '0', 'I need an extra-large pirate hat.  Seahorn\'s orders.', '1', '1', '0', '0', '0', '0', '0', '');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '2663';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('2663', '62', '11743', '0', '11', '81315', '7', 'Raufen - On Gossip Select - Cast Spell');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `target_type`, `comment`) VALUES ('2663', '1', '62', '11743', '72', '7', 'Raufen - On Gossip Select - Close Gossip');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='15') AND `SourceGroup` IN('11741', '11743', '11744');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
('15', '11743', '9', '26630', 'Raufen - show gossip on quest'),
('15', '11741', '9', '26630', 'Raufen - Show Gossip on quest');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('15', '11741', '1', '9', '26630', 'Raufen - Show gossip on quest');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES
('15', '11744', '2', '59148', '1', 'Raufen - Show gossip with item'),
('15', '11744', '2', '59147', '1', 'Raufen - Show gossip with item');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES ('15', '11744', '0', '0', '0', '9', '0', '26630', '0', '0', '0', '0', '0', '', 'Raufen - Show gossip if quest not completed yet');

DELETE FROM `gossip_menu_option` WHERE `menu_id` = '11744';
INSERT INTO `gossip_menu_option` (`menu_id`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES ('11744', 'Here\'s the head and the hat, Fleet Master.', '1', '1');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='2487');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '2487';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('2487', '62', '11744', '33', '2487', '7', 'Raufen - On Gossip Select - Give KC');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `target_type`, `comment`) VALUES ('2487', '1', '62', '11744', '72', '7', 'Raufen - On Gossip Select - Close Gossip');

-- Surveying the Ruins
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('20473', '20475', '20476');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('20473', '20475', '20476');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('20473', '8', '35246', '33', '20473', '7', 'Raufen - On Spell Hit - Give KC'),
('20475', '8', '35246', '33', '20475', '7', 'Raufen - On Spell Hit - Give KC'),
('20476', '8', '35246', '33', '20476', '7', 'Raufen - On Spell Hit - Give KC');

-- Proving Grounds
DELETE FROM `gameobject` WHERE `id` = '179025';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('130065', '179025', '30', '1', '1', '-1552.55', '-359.738', '66.948', '2.8875', '0', '0', '0.99194', '0.126705', '120', '100', '1');

-- In the Outhouse
DELETE FROM `gameobject` WHERE `id` = '301047';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('130066', '301047', '1', '1', '1', '-6168.596', '-3934.721', '-68.612', '2.264', '0', '0', '0.905163', '0.425065', '300', '0', '1', '0');

-- Summoning Shadra
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`IN('43067', '43068', '43069');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('43067', '43068', '43069');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('43067', '8', '80469', '33', '43067', '7', 'Raufen - On Spell Hit - Give KC'),
('43068', '8', '80469', '33', '43068', '7', 'Raufen - On Spell Hit - Give KC'),
('43069', '8', '80469', '33', '43069', '7', 'Raufen - On Spell Hit - Give KC');

-- The Seeds of Life
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '34306';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('34306', '65125', '11');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='34306') AND (`SourceEntry`='65125');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('18', '34306', '65125', '8', '13882', '1', 'Raufen - Require quest');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '34306', '65125', '9', '13882', 'Raufen - Require quest');

DELETE FROM `gossip_menu_option` WHERE `menu_id` = '10490';
INSERT INTO `gossip_menu_option` (`menu_id`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES ('10490', 'Ancient Onu, where may I find a Seed of the Earth', '1', '1');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='33072');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='33072') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES ('33072', '62', '10490', '11', '65154', '16', '7', 'Raufen - On Gossip Select - Cast Spell');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `target_type`, `comment`) VALUES ('33072', '1', '62', '10490', '72', '7', 'Raufen - On Gossip Select - Close Gossip');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='15') AND (`SourceGroup`='10490');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES ('15', '10490', '0', '0', '0', '9', '0', '13882', '0', '0', '0', '0', '0', '', 'Raufen - Show gossip if quest not completed yet');

-- City of Light
UPDATE `quest_template` SET `SourceSpellId`='34444' WHERE (`Id`='10211');

DELETE FROM `creature_text` WHERE `entry` = '19685';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(19685, 0, 0, 'Follow me, stranger. This won\'t take long.', 12, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_0'),
(19685, 1, 0, 'Shattrath was once the draenei capital of this world. Its name means \"dwelling of light.\"', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_1'),
(19685, 2, 0, 'When the Burning Legion turned the orcs against the draenei, the fiercest battle was fought here. The draenei fought tooth and nail, but in the end the city fell.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_2'),
(19685, 3, 0, 'The city was left in ruins and darkness... until the Sha\'tar arrived.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_3'),
(19685, 4, 0, 'Let us go into the Lower City. I will warn you that as one of the only safe havens in Outland, Shattrath has attracted droves of refugees from all wars, current and past.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_4'),
(19685, 5, 0, 'The Sha\'tar, or \"born from light\" are the naaru that came to Outland to fight the demons of the Burning Legion.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_5'),
(19685, 6, 0, 'They were drawn to the ruins of Shattrath City where a small remnant of the draenei priesthood conducted its rites inside a ruined temple on this very spot.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_6'),
(19685, 7, 0, 'The priesthood, known as the Aldor, quickly regained its strength as word spread that the naaru had returned and reconstruction soon began. The ruined temple is now used as an infirmary for injured refugees.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_7'),
(19685, 8, 0, 'It wouldn\'t be long, however, before the city came under attack once again. This time, the attack came from Illidan\'s armies. A large regiment of blood elves had been sent by Illidan\'s ally, Kael\'thas Sunstrider, to lay waste to the city.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_8'),
(19685, 9, 0, 'As the regiment of blood elves crossed this very bridge, the Aldor\'s exarchs and vindicators lined up to defend the Terrace of Light. But then the unexpected happened.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_9'),
(19685, 10, 0, 'The blood elves laid down their weapons in front of the city\'s defenders; their leader, a blood elf elder known as Voren\'thal, stormed into the Terrace of Light and demanded to speak to A\'dal.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_10'),
(19685, 11, 0, 'As the naaru approached him, Voren\'thal kneeled before him and uttered the following words: \"I\'ve seen you in a vision, naaru. My race\'s only hope for survival lies with you. My followers and I are here to serve you.\"', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_11'),
(19685, 12, 0, 'The defection of Voren\'thal and his followers was the largest loss ever incurred by Kael\'s forces. And these weren\'t just any blood elves. Many of the best and brightest amongst Kael\'s scholars and magisters had been swayed by Voren\'thal\'s influence.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_12'),
(19685, 13, 0, 'The naaru accepted the defectors, who would become known as the Scryers; their dwelling lies in the platform above. Only those initiated with the Scryers are allowed there.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_13'),
(19685, 14, 0, 'The Aldor are followers of the Light and forgiveness and redemption are values they understand. However, they found hard to forget the deeds of the blood elves while under Kael\'s command.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_14'),
(19685, 15, 0, 'Many of the priesthood had been slain by the same magisters who now vowed to serve the naaru. They were not happy to share the city with their former enemies.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_15'),
(19685, 16, 0, 'The Aldor\'s most holy temple and its surrounding dwellings lie on the terrace above. As a holy site, only the initiated are welcome inside.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_16'),
(19685, 17, 0, 'The attacks against Shattrath continued, but the city did not fall, as you can see. On the contrary, the naaru known as Xi\'ri led a successful incursion into Shadowmoon Valley - Illidan\'s doorstep.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_17'),
(19685, 18, 0, 'There he continues to wage war on Illidan with the assistance of the Aldor and the Scryers. The two factions have not given up on their old feuds, though.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_18'),
(19685, 19, 0, 'Such is their animosity that they vie for the honor of being sent to assist the naaru there. Each day, that decision is made here by A\'dal. The armies gather here to receive A\'dal\'s blessing before heading to Shadowmoon.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_19'),
(19685, 20, 0, 'Khadgar should be ready to see you again. Just remember that to serve the Sha\'tar you will most likely have to ally with the Aldor or the Scryers. And seeking the favor of one group will cause the others\' dislike.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_20'),
(19685, 21, 0, 'Good luck stranger, and welcome to Shattrath City.', 15, 0, 100, 0, 0, 0, 'kservant SAY_KHAD_SERV_21');

-- Blending In
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('25471', '25472', '25473');

DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN('25471', '25472', '25473');
DELETE FROM `smart_scripts` WHERE `entryorguid` IN('25471', '25472', '25473');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('25471', '0', '0', '0', '10', '0', '100', '0', '1', '20', '2000', '2000', '33', '25471', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Temple A - On LOS Out Of Combat - Quest Credit'),
('25472', '0', '0', '0', '10', '0', '100', '0', '1', '20', '2000', '2000', '33', '25472', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Temple B - On LOS Out Of Combat - Quest Credit'),
('25473', '0', '0', '0', '10', '0', '100', '0', '1', '20', '2000', '2000', '33', '25473', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Temple C - On LOS Out Of Combat - Quest Credit');

UPDATE `creature` SET `position_z`='131.75' WHERE (`id`='25472');

DELETE FROM `creature_aura` WHERE (`aura`='48358') AND `guid` IN('85121', '85206', '107628');
INSERT INTO `creature_aura` (`guid`, `aura`) VALUES
('85121', '48358'),
('85206', '48358'),
('107628', '48358');

-- Jack Likes His Drink
DELETE FROM `disables` WHERE (`sourceType`='1') AND (`entry`='11466');

-- The Lost Spirits
UPDATE `smart_scripts` SET `event_type`='25' WHERE (`entryorguid`='25321') AND (`source_type`='0') AND (`id`='0') AND (`link`='0');

DELETE FROM `gameobject_questender` WHERE `quest` = '11607';
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES ('187565', '11607');

-- Neutralizing the Cauldrons
UPDATE `gameobject_template` SET `displayId`='299' WHERE (`entry`='187690');

DELETE FROM `gameobject` WHERE `id` = '187690';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
('130067', '187690', '571', '1', '1', '4022.26', '3604.13', '104.033', '-0.436', '0', '0', '-0.216439', '0.976296', '300', '0', '1', '0'),
('130068', '187690', '571', '1', '1', '4125.65', '3637.9', '91.776', '-0.995', '0', '0', '-0.477158', '0.878817', '300', '0', '1', '0'),
('130069', '187690', '571', '1', '1', '3746.69', '3519.83', '69.342', '-1.955', '0', '0', '-0.829038', '0.559192', '300', '0', '1', '0');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('25490', '25492', '25493');

DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN('25490', '25492', '25493');
DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('25490', '25492', '25493');

INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('25490', '8', '45653', '33', '25490', '7', 'Raufen - On Spell Hit - Give KC'),
('25492', '8', '45653', '33', '25492', '7', 'Raufen - On Spell Hit - Give KC'),
('25493', '8', '45653', '33', '25493', '7', 'Raufen - On Spell Hit - Give KC');

INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('25490', '1', '8', '45653', '11', '45655', '1', 'Raufen - On Spell Hit - Cast Cosmetic'),
('25492', '1', '8', '45653', '11', '45655', '1', 'Raufen - On Spell Hit - Cast Cosmetic'),
('25493', '1', '8', '45653', '11', '45655', '1', 'Raufen - On Spell Hit - Cast Cosmetic');

-- Oh Noes, the Tadpoles!
UPDATE `gameobject` SET `spawntimesecs`='255' WHERE (`id`='187373');

-- Picking Up the Pieces and Leading the Ancestors Home
DELETE FROM `gameobject_questender` WHERE `quest` IN('11609', '11610');
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
('187565', '11609'),
('187565', '11610');

-- Leading the Ancestors Home
UPDATE `creature_template` SET `unit_flags`='0' WHERE (`entry`='25398');
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('25397', '25398', '25399');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('25397', '25398', '25399');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('25397', '8', '45536', '33', '25397', '7', 'Raufen - On Spell Hit - Give KC'),
('25398', '8', '45536', '33', '25398', '7', 'Raufen - On Spell Hit - Give KC'),
('25399', '8', '45536', '33', '25399', '7', 'Raufen - On Spell Hit - Give KC');

INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('25397', '1', '8', '45536', '46', '10', '1', 'Raufen - On Spell Hit - Move Forward'),
('25398', '1', '8', '45536', '46', '10', '1', 'Raufen - On Spell Hit - Move Forward'),
('25399', '1', '8', '45536', '46', '10', '1', 'Raufen - On Spell Hit - Move Forward'),
('25397', '2', '8', '45536', '41', '5000', '1', 'Raufen - On Spell Hit - Force Despawn'),
('25398', '2', '8', '45536', '41', '5000', '1', 'Raufen - On Spell Hit - Force Despawn'),
('25399', '2', '8', '45536', '41', '5000', '1', 'Raufen - On Spell Hit - Force Despawn');

UPDATE `creature` SET `modelid`='25978' WHERE (`id`='25397');
