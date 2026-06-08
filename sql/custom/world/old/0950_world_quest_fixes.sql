-- (11957) Welcome to the Jungle no longer requires The Hunt
UPDATE `quest_template` SET `NextQuestId`='0' WHERE (`Id`='26741');
UPDATE `quest_template` SET `NextQuestId`='0', `NextQuestIdChain`='583' WHERE (`Id`='26340');

-- (13051) Furien spawned for quest Nothing Left for You Here
DELETE FROM `creature_template_aura` WHERE (`entry`='35286') AND (`aura`='49414');

-- (13747) Not Fireflies, Flameflies and SEVEN! YUP! quests
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '48671';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('48671', '90672', '9');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='48671') AND (`SourceEntry`='90672');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
('18', '48671', '90672', '0', '9', '28491', 'Raufen - Require active quest'),
('18', '48671', '90672', '1', '9', '28415', 'Raufen - Require active quest');

-- (13951) Lou's Parting Thoughts quest
UPDATE `creature_template` SET `flags_extra`='0', `ScriptName`='npc_lous_parting_thoughts_trigger' WHERE (`entry`='42562');

DELETE FROM `creature_text` WHERE `entry` = '42387';
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES
('42387', '0', 'Did you... Did you meet her?', '12', '100', 'Raufen - Thug - Event Talk'),
('42387', '1', 'Yep. She\'s for real.', '12', '100', 'Raufen - Thug - Event Talk'),
('42387', '2', 'She wanted me to tell you lugs that she appreciates the job that we did for her on the Furlbrows. gave me a pile o\' gold to split with you all. ', '12', '100', 'Raufen - Thug - Event Talk'),
('42387', '3', 'See her face? Is it really...?', '12', '100', 'Raufen - Thug - Event Talk'),
('42387', '4', 'Whoa, what do we have here? Looks like we have ourselves an eavesdropper, boys. ', '12', '100', 'Raufen - Thug - Event Talk'),
('42387', '5', 'Only one thing to do with a lousy, good-for-nothin eavesdropper. ', '12', '100', 'Raufen - Thug - Event Talk'),
('42387', '6', 'DIE!', '12', '100', 'Raufen - Thug - Event Talk');

-- (12402, 12038) Shred the Alliance and Shredder Repair quests
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=27354;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(27354,43671,1,0);

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='27354');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 27354, 43671, 1, 9, 0, 12244, 0, 0, 0, '', 'Raufen - Required quest active for spellclick'),
(18, 27354, 43671, 2, 9, 0, 12270, 0, 0, 0, '', 'Raufen - Required quest active for spellclick');

UPDATE `gameobject_template` SET `displayId`='299' WHERE (`entry`='300202');

DELETE FROM `gameobject` WHERE `id` = '300202';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
('1345', '300202', '571', '1', '1', '3994.14', '-3189.76', '281.938', '0.793321', '0', '0', '0.38634', '0.922356', '-25', '255', '1'),
('1346', '300202', '571', '1', '1', '4380.18', '-2917.09', '310.196', '3.35951', '0', '0', '0.99407', '-0.108742', '-25', '255', '1');

DELETE FROM `spell_script_names` WHERE `spell_id`=48610;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(48610, 'spell_shredder_delivery');

-- (11600) Explosives Shredding
DELETE FROM `quest_template_addon` WHERE `Id` = '13698';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`) VALUES ('13698', '-194482', '33709', '8', '1');

UPDATE `creature_template` SET `spell1`='63603', `spell2`='63602', `spell3`='63520', `VehicleId`='49' WHERE (`entry`='33706');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='33706');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 33706, 63517, 1, 9, 0, 13698, 0, 0, 0, '', 'Raufen - Required quest active for spellclick');

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '33706';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('33706', '63517', '1');

UPDATE `gameobject_template` SET `data3`='60000' WHERE (`entry`='194482');

DELETE FROM `spell_script_names` WHERE `spell_id` = '63520';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('63520', 'spell_warsong_shredder_blade');

UPDATE `creature_template` SET `ScriptName`='npc_sentinel_luciel_starwhisper' WHERE (`entry`='17287');

-- (9570, 9976) The Endless Flow
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='44360');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='44360') AND (`source_type`='0') AND (`id`='0') AND (`link`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('44360', '8', '83108', '113', '204966', '7', 'Raufen - On Spell Hit - Give GO Credit');

-- (13281) Hunting Brendol
DELETE FROM `creature_template_aura` WHERE (`entry`='36353') AND (`aura`='34189');
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('36353', '34189');

DELETE FROM `creature` WHERE `id` = '36353';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('2474', '36353', '1', '1', '1', '30079', '0', '-2010.08', '2902.41', '53.5823', '2.19729', '300', '0', '0', '1220', '0', '0', '0');

UPDATE `creature_template` SET `minlevel`='35', `maxlevel`='35', `faction_A`='68', `faction_H`='68', `mindmg`='45', `maxdmg`='68', `rangeattacktime`='1800' WHERE (`entry`='36353');

-- (10511) A Noble Brew
DELETE FROM `gameobject` WHERE `id` = '2084';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('77848', '2084', '0', '1', '1', '-4223.8', '-3068.66', '8.36556', '3.1416', '0', '0', '0', '1', '120', '255', '1');

-- (13030) Against the Wind
UPDATE `creature_template` SET `modelid2`='0' WHERE (`entry`='32985');
UPDATE `creature` SET `modelid`='0' WHERE `id` = '32985';

DELETE FROM `gameobject` WHERE `id` = '301001';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('1347', '301001', '1', '1', '1', '6408.362', '466.267', '17.045', '1.786', '0', '0', '0.779048', '0.626965', '300', '0', '1', '0');

-- Ferocitas the Dream Eater
UPDATE `creature_loot_template` SET `item`='8050' WHERE (`entry`='7234') AND (`item`='8049');

-- (12177) Breaking Waves of Change
DELETE FROM `creature_template_aura` WHERE (`entry`='32973') AND (`aura`='49414');

-- (13995) Oakenscowl
DELETE FROM `creature` WHERE `id` = '2166';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('2475', '2166', '1', '1', '1', '2567', '0', '10469.4', '1451.67', '1327.55', '0.128997', '300', '3', '0', '198', '0', '0', '1');
