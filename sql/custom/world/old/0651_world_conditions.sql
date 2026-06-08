-- [SQL] [Kysio's report] Exploits - Sturdy Crates can now only be used in Ice Heart Cavern
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 47431;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 47431, 0, 0, 23, 0, 4195, 0, 0, 0, 172, 21, "", "Capture Jormungar Spawn can only be used in Ice Heart Cavern");