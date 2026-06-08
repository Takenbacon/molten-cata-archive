-- [SQL] [Ed's report] Exploits - Stone Knife will now be only usable on Loramus The Defiled
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 77380;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 77380, 0, 0, 31, 1, 3, 41292, 0, 0, 0, "", "Spell Stone Knife targets Loramus The Defiled");