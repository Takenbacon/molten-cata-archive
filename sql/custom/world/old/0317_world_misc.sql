-- (9754)
DELETE FROM `gameobject_questrelation` WHERE (`id`='2076') AND (`quest`='586');

-- (9734)
UPDATE `creature_template` SET `mindmg`='24', `maxdmg`='36' WHERE (`entry`='41080');
UPDATE `creature_template` SET `mindmg`='21', `maxdmg`='32' WHERE (`entry`='42107');

-- (9642)
DELETE FROM `creature` WHERE `id` = '36398';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('7260939', '36398', '1', '1', '1', '4860', '0', '-1566.98', '983.529', '90.448', '2.67035', '300', '0', '0', '1220', '0', '0', '0');

-- (9727)
DELETE FROM `creature` WHERE `id` = '53528';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('7260940', '53528', '0', '1', '1', '38381', '0', '1650.62', '271.918', '-62.0944', '0.925025', '300', '0', '0', '1342', '0', '0', '0');

-- (9728)
DELETE FROM `creature` WHERE `id` = '52657';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('7260941', '52657', '1', '1', '1', '38010', '0', '-1225.76', '153.337', '133.357', '5.09636', '300', '0', '0', '955', '0', '0', '0');
