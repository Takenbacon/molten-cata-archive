-- Tauna Skychaser
DELETE FROM `creature` WHERE `id` = '37834';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('34511', '37834', '1', '1', '1', '0', '0', '-4011.8', '-1986.25', '92.746', '2.95', '120', '0', '0', '1', '0', '0', '0', '0', '0', '0');

-- Crador
UPDATE `creature_template` SET `minlevel`='85', `maxlevel`='85', `exp`='3', `faction_A`='1074', `faction_H`='1074', `npcflag`='8192' WHERE (`entry`='39330');

-- Quartermaster Dernhak
UPDATE `creature_template` SET `faction_A`='1074', `faction_H`='1074', `npcflag`='640' WHERE (`entry`='44300');

-- Jadrag the Slicer
DELETE FROM `creature` WHERE `id` = '50263';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('34512', '50263', '1', '1', '1', '0', '0', '5732.45', '-4796.55', '777.753', '4.712', '120', '0', '0', '1', '0', '0', '0', '0', '0', '0');

-- Kaldorei Spirit
DELETE FROM `creature` WHERE `id` = '48658';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('34513', '48658', '1', '1', '1', '36232', '0', '6543.91', '-4110.53', '663.446', '0.366519', '300', '0', '0', '1962', '1982', '0', '0');

-- Portal to Wildheart Point
UPDATE `gameobject_template` SET `AIName`='SmartGameObjectAI' WHERE (`entry`='206831');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='206831') AND (`source_type`='1');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `event_type`, `action_type`, `action_param1`, `action_param3`, `target_type`, `comment`) VALUES ('206831', '1', '64', '86', '88912', '7', '7', 'Raufen - On Gossip Hello - Player selfcast spell');

DELETE FROM `spell_target_position` WHERE `id` = '88912';
INSERT INTO `spell_target_position` (`id`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES ('88912', '1', '4736.134', '-872.905', '343.466', '1.425');

-- Bluescale Sigil
DELETE FROM `spell_target_position` WHERE `id` = '93445';
INSERT INTO `spell_target_position` (`id`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES ('93445', '1', '6183.226', '-4551.03', '713.345', '4.185');

-- Shalehide Basilisk skinning
UPDATE `creature_template` SET `skinloot`='43181' WHERE (`entry`='43181');

DELETE FROM `skinning_loot_template` WHERE `entry` = '43181';
INSERT INTO `skinning_loot_template` (`entry`, `item`, `maxcount`) VALUES ('43181', '52976', '6');

-- Starfall Village
UPDATE `creature_template` SET `faction_A`='35', `faction_H`='35' WHERE `entry` IN('11079', '2084', '2303', '3779');
