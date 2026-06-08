DELETE FROM `gameobject` WHERE `id` = '208828';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(80000, 208828, 0, 1, 1, 1778.970, 215.503, 59.707, 0.052, 0, 0, 0, 1, 120, 255, 1, 0),
(80001, 208828, 0, 1, 1, 1779.200, 219.873, 59.505, 0.140, 0, 0, 0, 1, 120, 255, 1, 0),
(80002, 208828, 0, 1, 1, 1778.000, 223.073, 59.477, 0.367, 0, 0, 0, 1, 120, 255, 1, 0),
(80003, 208828, 0, 1, 1, 1776.820, 229.517, 59.843, 0.105, 0, 0, 0, 1, 120, 255, 1, 0),
(80004, 208828, 0, 1, 1, 1781.940, 229.694, 59.584, 6.266, 0, 0, 0, 1, 120, 255, 1, 0),
(80005, 208828, 0, 1, 1, 1778.150, 249.927, 59.836, 6.109, 0, 0, 0, 1, 120, 255, 1, 0),
(80006, 208828, 0, 1, 1, 1779.150, 252.946, 59.626, 5.794, 0, 0, 0, 1, 120, 255, 1, 0),
(80007, 208828, 0, 1, 1, 1779.830, 257.587, 59.280, 6.266, 0, 0, 0, 1, 120, 255, 1, 0),
(80008, 208828, 0, 1, 1, 1780.670, 260.639, 59.439, 0.122, 0, 0, 0, 1, 120, 255, 1, 0);

DELETE FROM `gameobject_loot_template` WHERE `item` = '69907';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES ('39770', '69907', '-100', '1', '0', '1', '1');

DELETE FROM `fishing_loot_template` WHERE `entry` = 162 AND `item` = 69909;
INSERT INTO `fishing_loot_template` VALUES (162, 69909, -40, 1, 0, 1, 1);
DELETE FROM `conditions` WHERE `SourceEntry` = 69909;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('3','162','69909','0','0','1','0','99315','0','0','0','0','0','','Corpse-Fed Pike can only be fished if player has been buffed by Corpse Worm Bait spell');
