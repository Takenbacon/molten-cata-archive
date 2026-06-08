-- [SQL] [Kysio's report] Exploits - Spells - Administer Antidote will now only work on Hulking Helboar
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 34665;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 34665, 0, 0, 31, 1, 3, 16880, 0, 0, 0, 0, "", "Administer Antidote targets Hulking Helboar");