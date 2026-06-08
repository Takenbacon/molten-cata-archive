UPDATE `creature_template` SET `modelid1` = 15251, `modelid2` = 15252, `modelid3` = 15253, `modelid4` = 15254 WHERE `entry` = 14991;

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (15251,15253);
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `gender`, `DisplayID_Other_Gender`) VALUES
(15251, 0.306, 1.5, 0, 0),
(15253, 0.208, 1.5, 1, 0);