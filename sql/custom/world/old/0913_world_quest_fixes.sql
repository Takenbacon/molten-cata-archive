-- The Amulet of Grol
DELETE FROM `gameobject` WHERE `id` = '203230';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('1048', '203230', '0', '1', '1', '-11450.5', '-3792.82', '-4.19', '5.288', '0', '0', '0', '1', '120', '255', '1', '0');

DELETE FROM `gameobject_loot_template` WHERE `entry` = '203230';
INSERT INTO `gameobject_loot_template` (`entry`, `item`) VALUES ('203230', '56007');

DELETE FROM `event_scripts` WHERE `id` = '24694';
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`) VALUES ('24694', '2', '15', '79049', '1');

UPDATE `creature_template` SET `minlevel`='56', `maxlevel`='56', `faction_A`='14', `faction_H`='14', `mindmg`='62', `maxdmg`='94', `attackpower`='96', `baseattacktime`='2000' WHERE (`entry`='41267');

-- The Amulet of Sevine
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='41265');

DELETE FROM `gossip_menu_option` WHERE `menu_id` = '11479';
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`, `box_text`) VALUES ('11479', '0', '0', 'Murloc, I know that you hold the Amulet of Sevine.  I need it.', '1', '1', '0', '0', '0', '0', '0', '');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '41265' AND `source_type`= '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('41265', '0', '0', '0', '62', '0', '100', '0', '11479', '0', '0', '0', '56', '10754', '1', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Gossip Select - Add Item'),
('41265', '0', '1', '0', '62', '0', '100', '0', '11479', '0', '0', '0', '72', '0', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Gossip Select - Close Gossip');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '15' AND `SourceGroup` = '11479';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('15', '11479', '0', '0', '0', '8', '0', '26168', '0', '0', '1', '0', '0', '', 'Raufen - Quest req for gossip'),
('15', '11479', '0', '0', '0', '9', '0', '26168', '0', '0', '0', '0', '0', '', 'Raufen - Quest req for gossip'),
('15', '11479', '0', '0', '1', '8', '0', '25698', '0', '0', '1', '0', '0', '', 'Raufen - Quest req for gossip'),
('15', '11479', '0', '0', '1', '9', '0', '25698', '0', '0', '0', '0', '0', '', 'Raufen - Quest req for gossip');

-- It's Ours Now
DELETE FROM `creature_template_aura` WHERE (`entry`='2647') AND (`aura`='29266');
DELETE FROM `creature_template_aura` WHERE (`entry`='2646') AND (`aura`='29266');

UPDATE `creature_template` SET `unit_flags`='0' WHERE `entry` IN('2647', '2646');

DELETE caura.* FROM creature_aura as caura INNER JOIN creature as c ON caura.guid = c.guid WHERE c.id IN('2646', '2647');

-- Honor the Dead
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '45197';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('45197', '76309', '0');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '18' AND `SourceGroup` = '45197' AND `SourceEntry` = '76309';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('18', '45197', '76309', '8', '27180', '1', 'Raufen - Require active quest');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '45197', '76309', '9', '27180', 'Raufen - Require active quest');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='45197');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '45197' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES ('45197', '73', '0', '56', '60862', '1', '7', 'Raufen - On Spellclick - Give item');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `target_type`, `comment`) VALUES ('45197', '1', '73', '41', '1', 'Raufen - On Spellclick - Force Despawn');

-- Shattrath Scryer and Aldor bank
DELETE FROM `creature` WHERE `id` IN('50143', '50140', '50139', '50145');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES
('3135', '50143', '530', '1', '1', '36970', '0', '-1704.78', '5468.11', '-7.92404', '2.19912', '300', '0', '0', '4979', '0', '0', '0'),
('3136', '50140', '530', '1', '1', '36971', '0', '-2017.04', '5393.97', '-7.49132', '4.83456', '300', '0', '0', '3484', '5751', '0', '0'),
('3137', '50139', '530', '1', '1', '36972', '0', '-2023.69', '5390.86', '-7.48286', '5.61996', '300', '0', '0', '3484', '5751', '0', '0'),
('3138', '50145', '530', '1', '1', '36969', '0', '-1712.45', '5464.11', '-7.93377', '1.85005', '300', '0', '0', '4979', '0', '0', '0');
