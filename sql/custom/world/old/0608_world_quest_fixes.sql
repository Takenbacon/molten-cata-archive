-- (11521) Hunt the Keeper
DELETE FROM `creature` WHERE `id` = '42877';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`) VALUES ('510', '42877', '0', '1', '1', '33100', '0', '-748.397', '-3784.04', '231.696', '0.763574', '300', '3', '0', '1856', '963', '1');

-- (11518) Summoning Shadra (Alliance)
DELETE FROM `quest_template_addon` WHERE `Id` = '26531';
INSERT INTO `quest_template_addon` (`Id`, `RequiredSpellCast1`, `RequiredSpellCast2`, `RequiredSpellCast3`, `Comment`) VALUES ('26531', '80469', '80469', '80469', 'Summoning Shadra (Alliance)');
-- Summoning Shadra (Horde)
DELETE FROM `quest_template_addon` WHERE `Id` = '26558';
INSERT INTO `quest_template_addon` (`Id`, `RequiredSpellCast1`, `RequiredSpellCast2`, `RequiredSpellCast3`, `Comment`) VALUES ('26558', '80469', '80469', '80469', 'Summoning Shadra (Horde)');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='80469') AND (`SourceId`='0') AND (`ConditionTypeOrReference`='31');

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '80469', '31', '3', '43067', 'Raufen - Ritual of Shadra - target trigger');

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '80469', '1', '31', '3', '43069', 'Raufen - Ritual of Shadra - target trigger'),
('13', '1', '80469', '2', '31', '3', '43068', 'Raufen - Ritual of Shadra - target trigger');

-- (11519) Skulk Rock Supplies (Alliance)
DELETE FROM `quest_template_addon` WHERE `Id` = '26492';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo1`, `Comment`) VALUES ('26492', '-1', 'Skulk Rock Supplies (Alliance)');

-- (11646) Measuring Warp Energies
DELETE FROM `quest_template_addon` WHERE `Id` = '10313';
INSERT INTO `quest_template_addon` (`Id`, `RequiredSpellCast1`, `RequiredSpellCast2`, `RequiredSpellCast3`, `RequiredSpellCast4`, `Comment`) VALUES ('10313', '35113', '35113', '35113', '35113', 'Measuring Warp Energies');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='35113') AND (`SourceId`='0') AND (`ConditionTypeOrReference`='31');

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '35113', '31', '3', '20333', 'Raufen - Measuring Warp Energie - target trigger');

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES
('13', '1', '35113', '1', '31', '3', '20336', 'Raufen - Measuring Warp Energie - target trigger'),
('13', '1', '35113', '2', '31', '3', '20337', 'Raufen - Measuring Warp Energie - target trigger'),
('13', '1', '35113', '3', '31', '3', '20338', 'Raufen - Measuring Warp Energie - target trigger');

-- (11644) Searching for Evidence
DELETE FROM `gameobject_involvedrelation` WHERE `quest` = '10316';
INSERT INTO `gameobject_involvedrelation` (`id`, `quest`) VALUES ('184300', '10316');

-- (11643) The Archmage's Staff
DELETE FROM `gameobject` WHERE `id` = '184143';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('450', '184143', '530', '1', '1', '2760.63', '3204.53', '151.376', '3.93823', '0', '0', '0.921714', '-0.387869', '600', '0', '1');

-- (11602) Futile Resistance
DELETE FROM `creature` WHERE `id` = '38384';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`) VALUES ('512', '38384', '1', '1', '1', '31080', '0', '-134.939', '-1245.93', '79.1056', '2.32129', '300', '3', '0', '2012', '0', '1');
