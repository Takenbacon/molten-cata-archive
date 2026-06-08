-- Getting close to the cannon at Faldir's Cove (areaID 327) will make a trigger cast Cannon Ball (spellID 4170) on the player which instantly kills him

UPDATE `gameobject_template` SET `data5` = 5 WHERE `entry` = 113529;

DELETE FROM `conditions` WHERE `SourceEntry` = 4170 AND `SourceTypeOrReferenceId` = 13;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 4170, 0, 0, 31, 0, 3, 0, 0, 0, 0, 0, '', "Cannon Ball - Only Target Creatures");