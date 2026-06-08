-- [SQL] Exploits - Shattered Sun Banner will only work on Emissary of Hate's corpse
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 45030;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 3, 45030, 0, 0, 31, 0, 3, 25003, 0, 0, 0, 0, "", "Impale Emissary targets Emissary of Hate"),
(13, 3, 45030, 0, 0, 36, 0, 0, 0, 0, 1, 0, 0, "", "Impale Emissary targets Emissary of Hate dead");