UPDATE `creature_template` SET `unit_flags`='33554944', `flags_extra`='0' WHERE `entry` IN('25471', '25472', '25473');

-- The Mosshide Job
UPDATE `creature_template` SET `minlevel`='22', `maxlevel`='22', `faction_A`='61', `faction_H`='61', `mindmg`='25', `maxdmg`='38', `baseattacktime`='2000', `unit_class`='2' WHERE (`entry`='41391');
UPDATE `creature_template` SET `minlevel`='22', `maxlevel`='22', `faction_A`='61', `faction_H`='61', `mindmg`='30', `maxdmg`='42', `baseattacktime`='2000' WHERE (`entry`='41390');

-- Into the Black Tooth Hovel
DELETE FROM `spell_script_names` WHERE `spell_id` = '89261';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('89261', 'spell_blackrock_disguse');

-- Asghar's Totem
DELETE FROM `pool_creature` WHERE (`pool_entry`='231');

-- Felsworn Gas Mask and Deceive thy Enemy
DELETE FROM `gameobject_questender` WHERE `id` = '185165';
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
('185165', '10819'),
('185165', '10820');

-- Soar Hawkfury will now have questgiver flag
UPDATE `creature_template` SET `npcflag` = `npcflag` | 2 WHERE (`entry`='26504');

-- The Good Doctor... will be now started by Soar Hawkfury
DELETE FROM `creature_queststarter` WHERE `quest` = '12101';
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES ('26504', '12101');

-- Return to Soar will be now finished by Soar Hawkfury
DELETE FROM `creature_questender` WHERE `quest` = '12104';
INSERT INTO `creature_questender` (`id`, `quest`) VALUES ('26504', '12104');

-- Avenge this Atrocity! and End Arcanimus
UPDATE `quest_template` SET `RequiredRaces`='0' WHERE `Id` IN('12006', '12013');

-- Entombed in Ice
UPDATE `creature` SET `position_z` = `position_z` + 1 WHERE `id` = '41768';

-- Pool of Tears
UPDATE `gameobject_template` SET `data0`='57', `data1`='30854' WHERE `entry` IN('30855', '30856');

-- And That's Why They Call Them Peons...
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '41989';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('41989', '78269', '2');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='41989') AND (`SourceEntry`='78269');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('18', '41989', '78269', '8', '26047', '1', 'Raufen - Require quest for spellclick');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '41989', '78269', '9', '26047', 'Raufen - Require quest for spellclick');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='41989');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '41989';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `target_type`, `comment`) VALUES ('41989', '8', '78269', '1', '1', 'Raufen - On Spellhit - Talk');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('41989', '1', '8', '78269', '41', '3000', '1', 'Raufen - On Spell Hit - Forced Despawn');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES ('41989', '0', '2', '0', '8', '0', '100', '0', '78269', '0', '0', '0', '83', '16777216', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Spellhit - Remove Spellclick NpcFlag');

DELETE FROM `creature_text` WHERE `entry` = '41989';
INSERT INTO `creature_text` (`entry`, `id`, `text`, `type`, `probability`, `comment`) VALUES
('41989', '0', 'Oof! You touch naughty spot!', '12', '100', 'Raufen - Frightened Peon on spellclick'),
('41989', '1', 'Thanks!', '12', '100', 'Raufen - Frightened Peon on spellclick'),
('41989', '2', 'Which way to go???', '12', '100', 'Raufen - Frightened Peon on spellclick'),
('41989', '3', 'Why dis happen???', '12', '100', 'Raufen - Frightened Peon on spellclick'),
('41989', '4', 'You is friend. Thanks!', '12', '100', 'Raufen - Frightened Peon on spellclick');

-- Into the Raptor's Den
UPDATE `creature_template` SET `AIName`='SmartAI', `flags_extra`='128' WHERE `entry` IN('34962', '34963', '34964');

DELETE FROM `smart_scripts` WHERE (`source_type`='0') AND (`id`='0') AND `entryorguid` IN('34962', '34963', '34964');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('34962', '8', '5316', '33', '34962', '7', 'Raufen - On Spellhit - Give KC'),
('34963', '8', '5316', '33', '34963', '7', 'Raufen - On Spellhit - Give KC'),
('34964', '8', '5316', '33', '34964', '7', 'Raufen - On Spellhit - Give KC');

DELETE FROM `creature` WHERE `id` IN('34962', '34963', '34964');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
('34501', '34962', '1', '1', '1', '0', '0', '-1106.43', '-2557.152', '118.278', '3.483', '300', '0', '0', '42', '0', '0', '0', '0', '0', '0'),
('34502', '34963', '1', '1', '1', '0', '0', '-1056.766', '-2588.239', '92.176', '3.482', '300', '0', '0', '42', '0', '0', '0', '33554432', '0', '0'),
('34503', '34964', '1', '1', '1', '0', '0', '-1068.555', '-2651.933', '92.344', '4.982', '300', '0', '0', '42', '0', '0', '0', '33554432', '0', '0');

-- Simmer Down Now
DELETE FROM `areatrigger_involvedrelation` WHERE (`id`='2926');

-- Is That Your Goblin?
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE (`entry`='30154');

-- Coward Delivery... Under 30 Minutes or it's Free
UPDATE `gameobject_template` SET `displayId`='299' WHERE (`entry`='300178');

DELETE FROM `gameobject` WHERE `id` = '300178';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('1047', '300178', '571', '1', '1', '2944.28', '5382.93', '60.5831', '2.15382', '0', '0', '0.880497', '0.474051', '-1200', '0', '1');

DELETE FROM `spell_target_position` WHERE `id` = '45956';
INSERT INTO `spell_target_position` (`id`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES ('45956', '571', '2917.41', '5350.59', '62.2352', '0.98781');

DELETE FROM `spell_scripts` WHERE (`id`='45958');
INSERT INTO `spell_scripts` (`id`, `effIndex`, `delay`, `command`, `datalong`) VALUES ('45958', '1', '1', '15', '45956');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='25759');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '25759';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('25759', '0', '0', '0', '1', '0', '100', '0', '3000', '3000', '10000', '10000', '1', '0', '0', '0', '0', '0', '0', '21', '50', '0', '0', '0', '0', '0', '0', 'Raufen - On Update - talk'),
('25759', '0', '1', '0', '1', '0', '100', '0', '1000', '1000', '10000', '10000', '46', '20', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Move forward'),
('25759', '0', '2', '0', '1', '0', '100', '0', '5000', '5000', '1', '1', '11', '45981', '0', '0', '0', '0', '0', '21', '50', '0', '0', '0', '0', '0', '0', 'Raufen - Complete quest'),
('25759', '0', '3', '0', '1', '0', '100', '0', '6000', '6000', '1000', '1000', '41', '0', '0', '0', '0', '0', '0', '19', '25361', '0', '0', '0', '0', '0', '0', 'Raufen - Despawn Alliance Deserter'),
('25759', '0', '4', '0', '1', '0', '100', '0', '7000', '7000', '1000', '1000', '41', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Despawn Self');

DELETE FROM `creature_text` WHERE `entry` = '25759';
INSERT INTO `creature_text` (`entry`, `text`, `type`, `probability`, `comment`) VALUES ('25759', 'Thank you, $C. I will take this miserable cur from you now.', '12', '100', 'Raufen - Text on quest complete');
