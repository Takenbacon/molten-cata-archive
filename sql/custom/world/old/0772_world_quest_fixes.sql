-- Schemin' That Sabotage
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '13' AND `SourceEntry` = '77585';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '77585', '31', '3', '41475', 'Raufen - Schemin\' That Sabotage - target pump');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='41475');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='41475') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('41475', '0', '0', '0', '8', '0', '100', '0', '77585', '0', '0', '0', '33', '41475', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Pump Controller - Give KC'),
('41475', '0', '1', '0', '8', '0', '100', '0', '77585', '0', '0', '0', '11', '77587', '4', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Oil Pump cast explode oil'),
('41475', '0', '2', '0', '8', '0', '100', '0', '77585', '0', '0', '0', '41', '5000', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Oil Pump despawn');

-- Preparations for the Future
DELETE FROM `creature_loot_template` WHERE `item` = '55280';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('4005', '55280', '-100'),
('4006', '55280', '-100'),
('4007', '55280', '-100'),
('41185', '55280', '-100');

-- The Fate of Kagrosh
DELETE FROM `creature` WHERE `id` = '21725';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('86869', '21725', '530', '1', '1', '0', '0', '-3421.36', '2289.39', '33.6348', '3.87463', '1560', '0', '0', '6986', '0', '0', '0', '0', '0');
UPDATE `creature_template` SET `faction_A`='29', `faction_H`='29' WHERE (`entry`='21725');

-- For Science!
UPDATE `creature_template` SET `unit_flags`='32768' WHERE (`entry`='47861');

-- Can You Smell What the Lok'tar is Cooking?
DELETE FROM `creature` WHERE `id` = '48218';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('3548', '48218', '0', '1', '1', '35625', '0', '-928.592', '-582.609', '1.55523', '3.36848', '300', '0', '0', '30951', '0', '0', '0');

-- The Heart of the Matter
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-80' WHERE (`entry`='48628') AND (`item`='64380');
DELETE FROM `creature_loot_template` WHERE `entry` = '2248' AND '64380';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('2248', '64380', '-76');

-- Pelt Collection (12606)
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-85' WHERE (`entry`='15652') AND (`item`='20772');
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-65' WHERE (`entry`='15651') AND (`item`='20772');

-- HELP!, Corki's Gone Missing Again!, Cho'war the Pillager (12543)
UPDATE gameobject_template SET `ScriptName` = 'go_corkis_prison' WHERE `name` = 'Corki\'s Prison';

UPDATE `creature_template` SET `ScriptName`='npc_corki' WHERE `entry` IN('18369', '18445', '20812');

DELETE FROM `creature_text` WHERE `entry` IN('18445', '20812', '18369');
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('18445', '0', '0', 'Thanks, $C! I\'m sure my dad will reward you greatly! Bye!', '12', '0', '100', '0', '0', '0', 'corki NPC_CORKI'),
('20812', '0', '0', 'This is the last time I get caught!I promise! Bye!', '12', '0', '100', '0', '0', '0', 'corki NPC_CORKI_2'),
('18369', '0', '0', 'Thank you for saving me again!', '12', '0', '100', '0', '0', '0', 'corki NPC_CORKI_3');

-- The Karnitol Shipwreck (12769)
DELETE FROM `gameobject_questender` WHERE `quest` = '1454';
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES ('35251', '1454');

-- Breaking the Keystone (11822)
DELETE FROM `gameobject_questender` WHERE `quest` = '26042';
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES ('2688', '26042');


-- Atop the Woodlands
DELETE FROM `creature` WHERE `id` = '26831';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('4000', '26831', '571', '1', '1', '0', '0', '2896.58', '1817.61', '132.334', '1.61517', '10', '0', '0', '1', '0', '0', '0');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='26831');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='26831') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES ('26831', '0', '0', '0', '8', '0', '100', '0', '47469', '0', '1000', '1000', '11', '47472', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - The Focus on the Atop the Woodlands Credit Bunny - On Spellhit - KC q12083,q12084');

-- The End of the Line
DELETE FROM `creature` WHERE `id` = '26887';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('4001', '26887', '571', '1', '1', '0', '0', '3050.61', '1383.59', '111.477', '0.663455', '10', '0', '0', '1', '0', '0', '0');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='26887');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='26887') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES ('26887', '0', '0', '0', '8', '0', '100', '0', '47634', '0', '1000', '1000', '11', '47635', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen-The End of the Line Ley Line Focus Kill Credit Bunny - On Spellhit - KC q12107,q12110');

DELETE FROM `areatrigger_scripts` WHERE `entry` = '4956';
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES ('4956', 'at_azure_dragonshrine');


-- Defending The Wyrmrest Temple
UPDATE `creature_template` SET `ScriptName`='npc_wyrmrest_defender' WHERE (`entry`='27629');

DELETE FROM `creature_template_aura` WHERE `entry` = '27629';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('27629', '50069');

DELETE FROM `creature_text` WHERE `entry` = '27629';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(27629, 0, 0, 'Are you ready for battle, $c?', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 0, 1, 'Take us into battle, $n!', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 0, 2, 'Shall we destabilize the shrine first or disable the enemy?', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 0, 3, 'We\'ve been expecting you, $n. Now we have the upper hand.', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 0, 4, 'I can\'t believe the blues would attack us. Let\'s give some of it back!', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 0, 5, 'Let\'s defend the temple!', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 0, 6, 'Where to first?', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 0, 7, 'Your reputation precedes you, $n. This should be interesting.', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 1, 0, 'I never thought that I\'d be riding into battle with a $r on my back.', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 1, 1, 'Another blue down. We make a great team!', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 1, 2, 'With you and I working together, this battle will be over in no time.', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 1, 3, 'Malygos has clearly gone insane.', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 1, 4, 'Nice one, kid.', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 1, 5, 'I\'ve never seen anything like this before. I\'m glad that you\'re here.', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 1, 6, 'I\'m glad you saw that one!', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 1, 7, 'Just hang on. We\'ll get through this.', 15, 0, 100, 0, 0, 0, 'Wyrmrest Defender'),
(27629, 2, 0, 'We should get out of here. I need to heal!', 42, 0, 100, 0, 3000, 0, 'Wyrmrest Defender');

DELETE FROM conditions WHERE SourceTypeOrReferenceId = 16 AND ConditionTypeOrReference = 23 AND SourceEntry = 27629;
INSERT INTO conditions (SourceTypeOrReferenceId, SourceGroup, SourceEntry, ElseGroup, ConditionTypeOrReference, ConditionValue1, ConditionValue2, ConditionValue3, ErrorTextId, ScriptName, Comment) VALUES
('16','0','27629','0','23','4161','0','0','0','','Nepenthe-Dismount player from Wyrmrest Defender when not in Wyrmrest Temple area'),
('16','0','27629','1','23','4254','0','0','0','','Nepenthe-Dismount player from Wyrmrest Defender when not in the Dragon Wastes area'),
('16','0','27629','2','23','4183','0','0','0','','Nepenthe-Dismount player from Wyrmrest Defender when not in Azure Dragonshrine area'),
('16','0','27629','3','23','4184','0','0','0','','Nepenthe-Dismount player from Wyrmrest Defender when not in the Path of the Titans area'),
('16','0','27629','4','23','4176','0','0','0','','Nepenthe-Dismount player from Wyrmrest Defender when not in the Mirror of Dawn area');

-- Soothing the Elements
DELETE FROM `gameobject` WHERE `id` = '301012';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('2000', '301012', '1', '1', '1', '5523.86', '447.862', '35.656', '0.523', '0', '0', '0.25834', '0.966054', '300', '0', '1', '0');

UPDATE `creature_template` SET `minlevel`='15', `maxlevel`='15', `flags_extra`='66', `ScriptName`='npc_energized_soothing_totem_q12053' WHERE (`entry`='34367');

UPDATE `creature_template` SET `faction_A`='16', `faction_H`='16', `mindmg`='10', `maxdmg`='20', `baseattacktime`='2000' WHERE (`entry`='34368');
UPDATE `creature_template` SET `faction_A`='16', `faction_H`='16', `mindmg`='15', `maxdmg`='35', `baseattacktime`='2000' WHERE (`entry`='34370');

DELETE FROM `creature_text` WHERE `entry` = '34367';
INSERT INTO `creature_text` (`entry`, `text`, `type`, `probability`, `comment`) VALUES ('34367', 'The ritual of soothing has begun. Defend the totem at all costs!', '41', '100', 'Raufen - Soothing the Elements - TALK_EVENT_START');
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES ('34367', '1', 'The ritual of soothing has completed.', '41', '100', 'Raufen - Sothing the Elements TALK_EVENT_COMPLETED');

-- Shaggy Black Bear for quest A Mighty Hunger
DELETE FROM `creature` WHERE `id` = '44473';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(4002, 44473, 0, 1, 1, 0, 0, 1644.66, -849.059, 64.97, 1.5542, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4003, 44473, 0, 1, 1, 0, 0, 1679.69, -866.146, 70.148, 1.64549, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4006, 44473, 0, 1, 1, 0, 0, 1748.57, -951.305, 73.2711, 0.257485, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4009, 44473, 0, 1, 1, 0, 0, 1794.09, -884.894, 75.3192, 3.63139, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4010, 44473, 0, 1, 1, 0, 0, 1786.56, -863.923, 65.8205, 4.68925, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4011, 44473, 0, 1, 1, 0, 0, 1743.79, -865.13, 63.6436, 1.64736, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4012, 44473, 0, 1, 1, 0, 0, 1775.92, -908.631, 68.3871, 0.435683, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4013, 44473, 0, 1, 1, 0, 0, 1751.3, -979.323, 75.9172, 0.377968, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4015, 44473, 0, 1, 1, 0, 0, 1778.95, -988.052, 79.0462, 3.59432, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4016, 44473, 0, 1, 1, 0, 0, 1810.89, -952.533, 77.3974, 4.4404, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4017, 44473, 0, 1, 1, 0, 0, 1577.58, -976.689, 65.8871, 4.39415, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4018, 44473, 0, 1, 1, 0, 0, 1618.29, -951.081, 71.4343, 2.42322, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4019, 44473, 0, 1, 1, 0, 0, 1592.06, -848.317, 78.5411, 4.36276, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4020, 44473, 0, 1, 1, 0, 0, 1580.02, -924.393, 65.1699, 5.41685, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4021, 44473, 0, 1, 1, 0, 0, 1638.69, -925.177, 67.6349, 2.18078, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4022, 44473, 0, 1, 1, 0, 0, 1510.87, -978.486, 64.5508, 0.98265, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4023, 44473, 0, 1, 1, 0, 0, 1511.35, -909.06, 69.8535, 3.2991, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4024, 44473, 0, 1, 1, 0, 0, 1326.42, -917.042, 62.8506, 2.11574, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4025, 44473, 0, 1, 1, 0, 0, 1323.27, -947.063, 63.0521, 5.82514, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4026, 44473, 0, 1, 1, 0, 0, 1285.42, -931.25, 71.9316, 6.23825, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4027, 44473, 0, 1, 1, 0, 0, 1249.63, -1020.32, 65.0269, 2.39142, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4028, 44473, 0, 1, 1, 0, 0, 1288.22, -979.01, 61.0055, 0.226506, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4029, 44473, 0, 1, 1, 0, 0, 1302.78, -1019.39, 68.3878, 6.20541, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4030, 44473, 0, 1, 1, 0, 0, 1543.79, -1022.58, 71.8928, 4.83576, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4031, 44473, 0, 1, 1, 0, 0, 1613.67, -1026.22, 83.7533, 5.7071, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4032, 44473, 0, 1, 1, 0, 0, 1800.73, -1017.54, 94.2508, 3.22914, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4033, 44473, 0, 1, 1, 0, 0, 1688.94, -1060.39, 68.2851, 0.481113, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4034, 44473, 0, 1, 1, 0, 0, 1584.48, -1058.6, 70.2627, 1.65686, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4035, 44473, 0, 1, 1, 0, 0, 1473.15, -1060.8, 72.5022, 4.05366, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4036, 44473, 0, 1, 1, 0, 0, 1170.62, -1092.16, 72.8511, 4.74168, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4037, 44473, 0, 1, 1, 0, 0, 1247.28, -1079.9, 61.7606, 3.79193, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4038, 44473, 0, 1, 1, 0, 0, 1210.73, -1116.31, 64.2991, 5.02409, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4039, 44473, 0, 1, 1, 0, 0, 1184.52, -1030.73, 86.4104, 0.388788, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4040, 44473, 0, 1, 1, 0, 0, 1154.5, -1047.65, 86.5957, 2.10787, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4041, 44473, 0, 1, 1, 0, 0, 1216.65, -1051.19, 74.4609, 5.4667, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4042, 44473, 0, 1, 1, 0, 0, 1551.93, -1095.5, 73.893, 5.95804, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4043, 44473, 0, 1, 1, 0, 0, 1652.13, -1097.11, 63.2226, 4.5019, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4044, 44473, 0, 1, 1, 0, 0, 1578.16, -1119.33, 69.3066, 4.91716, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4045, 44473, 0, 1, 1, 0, 0, 1583.54, -1178.68, 72.4959, 0.00976531, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4046, 44473, 0, 1, 1, 0, 0, 1466.47, -1114.7, 72.8488, 0, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4047, 44473, 0, 1, 1, 0, 0, 1509.66, -1134.52, 76.3622, 1.14584, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4048, 44473, 0, 1, 1, 0, 0, 1418.75, -1152.08, 66.2629, 2.43305, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4049, 44473, 0, 1, 1, 0, 0, 1114.19, -1090.57, 79.0589, 5.77761, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4050, 44473, 0, 1, 1, 0, 0, 1090.37, -1120.85, 77.9293, 4.50817, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4051, 44473, 0, 1, 1, 0, 0, 1143.75, -1106.25, 72.2299, 2.46235, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4052, 44473, 0, 1, 1, 0, 0, 1022.91, -1162.84, 89.1429, 1.75938, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4053, 44473, 0, 1, 1, 0, 0, 1060.75, -1144.96, 81.5877, 1.13986, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4054, 44473, 0, 1, 1, 0, 0, 1073.55, -1168.59, 77.0213, 1.47966, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4055, 44473, 0, 1, 1, 0, 0, 1044.19, -1181.8, 80.0331, 4.95784, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4056, 44473, 0, 1, 1, 0, 0, 1009.76, -1208.58, 67.8866, 5.54681, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4057, 44473, 0, 1, 1, 0, 0, 1049.77, -1239.72, 66.5432, 0.650337, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4058, 44473, 0, 1, 1, 0, 0, 1125.74, -1258.52, 66.3247, 5.1418, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4059, 44473, 0, 1, 1, 0, 0, 1126.55, -1206.59, 72.0025, 3.15722, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4060, 44473, 0, 1, 1, 0, 0, 1614.05, -1210.19, 65.4673, 3.98639, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4061, 44473, 0, 1, 1, 0, 0, 1049.1, -1274.67, 64.3406, 1.54698, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4062, 44473, 0, 1, 1, 0, 0, 982.397, -1249.01, 69.8844, 2.12007, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4063, 44473, 0, 1, 1, 0, 0, 1109.33, -1284.32, 62.255, 2.13977, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4064, 44473, 0, 1, 1, 0, 0, 1071.22, -1327.08, 61.6764, 2.72131, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4065, 44473, 0, 1, 1, 0, 0, 1038.28, -1317.01, 66.6558, 0.386663, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4066, 44473, 0, 1, 1, 0, 0, 983.652, -1369.23, 82.8921, 4.87849, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4067, 44473, 0, 1, 1, 0, 0, 1036.21, -1383.7, 68.6714, 6.28249, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4068, 44473, 0, 1, 1, 0, 0, 1092.44, -1403.58, 69.352, 5.22768, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4069, 44473, 0, 1, 1, 0, 0, 1010.41, -1385.89, 73.3878, 4.17384, 120, 0, 0, 1, 0, 0, 0, 0, 0);

-- Live Bait
DELETE FROM `areatrigger_scripts` WHERE `entry` = '6854';
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES ('6854', 'at_helms_bed_lake');

UPDATE `creature_template` SET `npcflag`='83', `ScriptName`='npc_cook_ghilm' WHERE (`entry`='1355');

-- Ample Inspiration
UPDATE `gameobject_template` SET `AIName`='SmartGameObjectAI' WHERE (`entry`='191553');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='191553') AND (`source_type`='1');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('191553', '1', '0', '1', '62', '0', '100', '0', '10211', '0', '0', '0', '72', '0', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'On gossip  - Close gossip'),
('191553', '1', '1', '0', '61', '0', '100', '0', '0', '0', '0', '0', '85', '54576', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'On link  - Cast Forceitem U.D.E.D.');

UPDATE `conditions` SET `ElseGroup`='0', `Comment`=' Raufen - U.D.E.D - target requrement' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='54577') AND (`SourceId`='0') AND (`ElseGroup`='206') AND (`ConditionTypeOrReference`='31') AND (`ConditionTarget`='1') AND (`ConditionValue1`='3') AND (`ConditionValue2`='29402') AND (`ConditionValue3`='0');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='29402');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '29402' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('29402', '0', '0', '0', '0', '0', '100', '0', '1000', '3000', '7000', '10000', '11', '56356', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Cast Ironwool Coat'),
('29402', '0', '1', '2', '8', '0', '100', '0', '54577', '0', '0', '0', '11', '54581', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'On spellhit - Cast Mammoth Explosion Spell Spawner'),
('29402', '0', '2', '0', '61', '0', '100', '0', '0', '0', '0', '0', '41', '500', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'On link - Despawn');

DELETE FROM `spell_script_names` WHERE `spell_id` = '54581';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('54581', 'spell_q12828_mammoth_explosion_spell_spawner');

UPDATE `gameobject_loot_template` SET `mincountOrRef`='4' WHERE (`entry`='192693') AND (`item`='40728');
UPDATE `gameobject_loot_template` SET `maxcount`='1' WHERE (`entry`='191567') AND (`item`='40728');


-- Torture the Torturer
UPDATE `creature_template` SET `ScriptName`='npc_torturer_lecraft' WHERE (`entry`='27209');

DELETE FROM `creature_text` WHERE `entry` = '27209' AND `groupid` > 0;
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES
('27209', '1', 'Ow! I\'ll tell you NOTHING, filthy $R', '15', '100', 'Torturer LeCraft SAY_1'),
('27209', '2', 'Wait... WAIT! What is it that you want to know? I know you\'re the $C named $N', '15', '100', 'Torturer LeCraft SAY_2'),
('27209', '3', 'OW...NO! We know that you\'ve been stealing our armor and weapons and horses!', '15', '100', 'Torturer LeCraft SAY_3'),
('27209', '4', 'We know... that you don\'t... know why we\'re immune... to your so-called blight. Grand Admiral Westwind somehow gave the high abbot that prayer. I beg you... no more... please?', '15', '100', 'Torturer LeCraft SAY_4'),
('27209', '5', 'AHHHHHHHHH! Please... we know... that you... have a spy... disguised as... one of us! There... that\'s all that I know. Please... mercy... STOP!', '15', '100', 'Torturer LeCraft SAY_5'),
('27209', '6', 'I TOLD YOU... I don\'t know... anything... else!', '15', '100', 'Torturer LeCraft_SAY_6'),
('27209', '7', 'Just... end it.', '15', '100', 'Torturer LeCraft_SAY_7');

INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `probability`, `comment`) VALUES
('27209', '7', '1', 'THIS IS TORTURE!', '15', '100', 'Torturer LeCraft SAY_7'),
('27209', '7', '2', 'They all... begged... for their... lives!', '15', '100', 'Torturer LeCraft SAY_7'),
('27209', '7', '3', 'Please... stop. I\'ll do... anything....', '15', '100', 'Torturer LeCraft SAY_7');

-- Arcane Legacy
DELETE FROM `spell_script_names` WHERE `spell_id` = '77307';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('77307', 'spell_q25766_highborne_prison');

DELETE FROM `creature_text` WHERE `entry` = '41232';
INSERT INTO `creature_text` (`entry`, `text`, `type`, `probability`, `comment`) VALUES ('41232', 'I... I have no control. Bound by your infernal contraption.', '12', '100', 'Bounded Spirit SAY_SPAWN');
INSERT INTO `creature_text` (`entry`, `id`, `text`, `type`, `probability`, `comment`) VALUES ('41232', '1', 'You will regret your actions!', '12', '100', 'Bounded Spirit SAY_SPAWN');
INSERT INTO `creature_text` (`entry`, `id`, `text`, `type`, `probability`, `comment`) VALUES ('41232', '2', 'I... What sorcery is this?', '12', '100', 'Bounded Spirit SAY_SPAWN');

UPDATE `creature_template` SET `minlevel`='26', `maxlevel`='27', `faction_A`='16', `faction_H`='16', `mindmg`='40', `maxdmg`='120', `dmg_multiplier`='1', `baseattacktime`='2000' WHERE (`entry`='41231');

-- It's About Time!
UPDATE `creature_template` SET `ScriptName`='npc_hearthglen_trainee' WHERE (`entry`='45162');

DELETE FROM `creature_text` WHERE `entry` = '45162';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `probability`, `comment`) VALUES
('45162', '0', '0', 'Fine. You want some of this?', '12', '100', 'Hearthglen Trainee SAY_START'),
('45162', '0', '1', 'Fine... but I won\'t hold back!', '12', '100', 'Hearthglen Trainee SAY_START'),
('45162', '0', '2', 'Get ready, \'cause here I come!', '12', '100', 'Hearthglen Trainee SAY_START'),
('45162', '1', '0', 'I suppose I need some more practice.', '12', '100', 'Hearthglen Trainee SAY_START'),
('45162', '1', '1', 'Mom was right... I\'ll NEVER make it into the Argent Crusade.', '12', '100', 'Hearthglen Trainee SAY_START'),
('45162', '1', '2', 'Well fought.', '12', '100', 'Hearthglen Trainee SAY_START'),
('45162', '1', '3', 'You win. This time.', '12', '100', 'Hearthglen Trainee SAY_START');

-- Drop It then Rock It!
UPDATE `creature_template` SET `ScriptName`='npc_alliance_banner_q11429' WHERE (`entry`='24640');

-- Working the Bugs Out and Silithissues
UPDATE `creature_template` SET `flags_extra`='128', `ScriptName`='npc_silithid_mound_bunny' WHERE (`entry`='38055');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '13' AND `SourceEntry` = '71030';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '71030', '31', '3', '38055', 'Raufen - Burning Pitch target Silithid Mound Bunny');

DELETE FROM `creature` WHERE `id` = '38055';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(4070, 38055, 1, 1, 1, 0, 1, -3137.27, -2170.58, 102.943, 4.459, 15, 0, 0, 42, 0, 0, 0, 0, 0),
(4071, 38055, 1, 1, 1, 0, 1, -3125.95, -2172.98, 102.71, 2.929, 15, 0, 0, 42, 0, 0, 0, 0, 0),
(4072, 38055, 1, 1, 1, 0, 1, -3129.38, -2185.08, 100.973, 2.02, 15, 0, 0, 42, 0, 0, 0, 0, 0),
(4073, 38055, 1, 1, 1, 0, 1, -3173.41, -2214.51, 99.356, 4.098, 15, 0, 0, 42, 0, 0, 0, 0, 0),
(4074, 38055, 1, 1, 1, 0, 1, -3173.63, -2222.47, 99.976, 2.127, 15, 0, 0, 42, 0, 0, 0, 0, 0),
(4075, 38055, 1, 1, 1, 0, 1, -3178.61, -2231.85, 99.526, 1.009, 15, 0, 0, 42, 0, 0, 0, 0, 0),
(4076, 38055, 1, 1, 1, 0, 1, -3191.74, -2223.26, 98.39, 6.227, 15, 0, 0, 42, 0, 0, 0, 0, 0);

DELETE FROM `gameobject` WHERE `id` = '301036';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
('2001', '301036', '1', '1', '1', '-3125.627', '-2172.7', '102.688', '5.526', '0', '0', '0.369406', '-0.929268', '300', '0', '1', '0'),
('2002', '301036', '1', '1', '1', '-3138.539', '-2172.104', '102.942', '4.136', '0', '0', '0.87885', '-0.477098', '300', '0', '1', '0'),
('2003', '301036', '1', '1', '1', '-3172.469', '-2213.461', '100.007', '2.582', '0', '0', '0.961134', '0.276084', '300', '0', '1', '0');

-- Healing the Wounded (Blood Elf priest practice quest)
UPDATE `smart_scripts` SET `action_param1`='44175' WHERE (`entryorguid`='44857') AND (`source_type`='0') AND (`id`='0') AND (`link`='0');

-- Carried on the Waves
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='38202');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '13' AND `SourceEntry` = '71349';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '71349', '31', '3', '38202', 'Raufen - Capture Lasher Seed target Bloodpetal Seed');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '38202' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES ('38202', '8', '71349', '56', '50253', '1', '7', 'Raufen - Bloodpetal Seed give item on spellhit');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `target_type`, `comment`) VALUES ('38202', '1', '8', '71349', '41', '1', 'Raufen - Bloodpetal Seed - despawn on spellhit');

-- Turning the Earth
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='49177');

UPDATE `conditions` SET `SourceGroup`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='91647') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='31') AND (`ConditionTarget`='0') AND (`ConditionValue1`='3') AND (`ConditionValue2`='49177') AND (`ConditionValue3`='0');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='49177') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('49177', '8', '91647', '33', '49177', '7', 'Raufen - Winterfall Earth Totem - give KC on spellhit');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES ('49177', '1', '8', '91647', '11', '61362', '4', '1', 'Raufen - Winterfall Earth Totem unleash power on spellhit');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `target_type`, `comment`) VALUES ('49177', '2', '8', '91647', '41', '1', 'Raufen - Winterfall Earth Totem - despawn on spellhit');

-- Creatures of the Eco-Domes
DELETE FROM`smart_scripts` WHERE `entryorguid` = '2061000' AND `source_type` = '9';
DELETE FROM`smart_scripts` WHERE `entryorguid` = '2077700' AND `source_type` = '9';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2061000, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, 40347, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Talbuk Doe - Script - Give Killcredit'),
(2061000, 9, 1, 0, 0, 0, 100, 1, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Talbuk Doe - Script - Evade'),
(2061000, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 18, 386, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Talbuk Doe - Script - Set Unit Flag'),
(2061000, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, 42648, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Talbuk Doe - Script - Cast Sleeping Sleep'),
(2061000, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 41, 30000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Talbuk Doe - timed despawn'),
(2077700, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, 40347, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Talbuk Sire - Script - Give Killcredit'),
(2077700, 9, 1, 0, 0, 0, 100, 1, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Talbuk Sire - Script - Evade'),
(2077700, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 18, 386, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Talbuk Sire - Script - Set Unit Flag'),
(2077700, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, 42648, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Talbuk Sire - Script - Cast Sleeping Sleep'),
(2077700, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 41, 30000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Talbuk Doe - timed despawn');

-- A Hero's Headgear
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceEntry`='53145');

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES ('17', '0', '53145', '0', '0', '31', '1', '3', '28877', '0', '0', '0', '0', '', 'Target needs to be Stormwatcher'),
('17', '0', '53145', '0', '0', '36', '1', '0', '0', '0', '1', '0', '0', '', 'Target needs to be dead');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='28877') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('28877', '0', '0', '0', '0', '0', '100', '0', '3000', '5000', '3000', '5000', '11', '32018', '0', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '0', 'Stormwatcher - In combat - Cast Call Lightning'),
('28877', '0', '1', '2', '8', '0', '100', '0', '53145', '0', '0', '0', '11', '53162', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Stormwatcher - On spellhit - Summon Stormwatchers Head'),
('28877', '0', '2', '0', '61', '0', '100', '0', '0', '0', '0', '0', '41', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Stormwatcher - Linked with id 1 - Despawn');

-- Creature Comforts
DELETE FROM `gameobject_loot_template` WHERE (`item`='38563');
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES ('190541', '38563', '-100', '1', '0', '1', '3');

UPDATE `gameobject_template` SET `flags`='4', `data0`='1691', `data1`='190541' WHERE `entry` IN('190542', '190543');

-- The Final Code
UPDATE `gameobject_template` SET `AIName`='SmartGameObjectAI' WHERE (`entry`='184725');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='184725') AND (`source_type`='1');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('184725', '1', '70', '2', '33', '21039', '7', 'Raufen - give KC on activation');

-- Zen'Kiki, the Druid
UPDATE `creature_template` SET `ScriptName`='npc_adriene_towhide' WHERE (`entry`='44456');
UPDATE `creature_template` SET `ScriptName`='npc_zenkiki_the_druid' WHERE (`entry`='44269');
UPDATE `creature_template` SET `ScriptName`='npc_wpl_wildlife' WHERE `entry` IN('1817', '1824', '1822', '44482');

DELETE FROM `creature_text` WHERE `entry` = '44269';
INSERT INTO `creature_text` (`entry`, `text`, `type`, `probability`, `comment`) VALUES ('44269', 'Here come Zen\'Kiki!', '12', '100', 'Raufen - ZENKIKI_SAY_SPAWN');
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES ('44269', '1', 'De Cenarion Circle gonna getcha, mon!', '12', '50', 'Raufen - ZENKIKI_SAY_COMBAT');
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `probability`, `comment`) VALUES ('44269', '1', '1', 'Zen\'Kiki really tempted to shapeshift right now...', '12', '50', 'Raufen - ZENKIKI_SAY_COMBAT');
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES ('44269', '2', 'Back to de plaguelands!', '12', '100', 'Raufen - ZENKIK_SAY_DESPAWN');

-- I Ain't Sayin' You a Gourd-Digger...
UPDATE `creature_template` SET `faction_A`='16', `faction_H`='16' WHERE `entry` IN('44487', '44488', '44489');

-- Better Late Than Dead
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '17' AND `SourceEntry` = '75189';
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '13' AND `SourceEntry` = '75189';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '2', '75189', '31', '3', '75189', 'Raufen - Mount Sea Turtle target Speckled Sea Turtle');

-- Gimme Shelter!
DELETE FROM `areatrigger_scripts` WHERE `entry` IN('6315', '5877');
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES ('6315', 'at_smugglers_scar'),
('5877', 'at_smugglers_scar');

DELETE FROM `creature_text` WHERE `entry` = '46316';
INSERT INTO `creature_text` (`entry`, `text`, `type`, `probability`, `comment`) VALUES ('46316', 'Leave Smuggler\'s Hole to signal Adarrah', '41', '100', 'Raufen - Give cave information on arrive');

-- Frederick's Fish Fancy
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('45650', '45655', '45657');

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN('45650', '45655', '45657');
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES
('45650', '76309', '0'),
('45655', '76309', '0'),
('45657', '76309', '0');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('45650', '45655', '45657');

INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
('45650', '73', '56', '61292', '1', '7', 'Raufen - Give Plague Puffer on Spellclick'),
('45655', '73', '56', '61293', '1', '7', 'Raufen - Give Infectis Incher on Spellclick'),
('45657', '73', '56', '61294', '1', '7', 'Raufen - Give Infectis Scuttler on Spellclick');

INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `target_type`, `comment`) VALUES
('45650', '1', '73', '41', '1', 'Raufen - despawn on spellclick'),
('45655', '1', '73', '41', '1', 'Raufen - despawn on spellclick'),
('45657', '1', '73', '41', '1', 'Raufen - despawn on spellclick');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='45650') AND (`SourceEntry`='76309');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='45655') AND (`SourceEntry`='76309');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='45657') AND (`SourceEntry`='76309');

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES
('18', '45650', '76309', '8', '27450', '1', 'Raufen - Forbidden rewarded quest for spellclick'),
('18', '45655', '76309', '8', '27450', '1', 'Raufen - Forbidden rewarded quest for spellclick'),
('18', '45657', '76309', '8', '27450', '1', 'Raufen - Forbidden rewarded quest for spellclick');

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
('18', '45650', '76309', '9', '27450', 'Raufen - Required active quest for spellclick'),
('18', '45655', '76309', '9', '27450', 'Raufen - Required active quest for spellclick'),
('18', '45657', '76309', '9', '27450', 'Raufen - Required active quest for spellclick');

-- The Downfall of Marl Wormthorn
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='42334');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '13' AND `SourceEntry` = '78985';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '78985', '31', '3', '42334', 'Raufen - Break Marl\'s Trance\r\n - target Marl Wormthorn');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '42334' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('42334', '8', '78985', '28', '78986', '1', 'Raufen - Remove shield on spellhit');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('42334', '1', '8', '78985', '19', '768', '1', 'Raufen - Remove flags on spellhit');

-- Rhea Revealed
DELETE FROM `creature_text` WHERE (`entry`='46654') AND (`groupid`='2') AND (`id`='0');
DELETE FROM `creature_text` WHERE (`entry`='46654') AND (`groupid`='3') AND (`id`='0');

INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES ('46654', '2', '0', 'Deathwing\'s madness overcomes him, and we, the red dragonflight, must take this opportunity to steal his black dragons from beneath him. We will remake the black dragons as they are intended to be: the warders of the earth. ', '12', '0', '100', '0', '0', '0', 'Rhea - Rhea Revealed');
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES ('46654', '3', 'Rhea enters her true form, that of a fully grown red dragon, Rheastrasza! ', '16', '100', 'Rhea - Rhea Revealed');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='46654') AND (`source_type`='0') AND (`id`='8') AND (`link`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('46654', '8', '19', '27769', '80', '4665400', '1', 'Raufen - Rhea - Start event on Quest Accept');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='4665400') AND (`source_type`='9');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('4665400', '9', '1000', '1000', '1', '2', '1', 'Raufen - Rhea - Say Start');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('4665400', '9', '1', '6000', '6000', '1', '3', '1', 'Raufen - Rhea - Say transform');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('4665400', '9', '2', '1000', '1000', '36', '46655', '1', 'Raufen - Rhea - change template');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('4665400', '9', '3', '1000', '1000', '33', '46654', '7', 'Raufen - Rhea - give KC');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('4665400', '9', '4', '30000', '30000', '36', '46654', '1', 'Raufen - Rhea - Transform back');
