-- [SQL] [Kysio's report] Exploits - Tag Murloc will no longer be usable on targets like pets
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 30877;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 30877, 0, 0, 31, 1, 3, 17326, 0, 0, 0, 0, "", "Tag Murloc targets Blacksilt Scout");