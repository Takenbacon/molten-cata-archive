-- [SQL] [Blue's report] Exploits - Capture Female Kaliri Hatchling target fixed
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 29435;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 29435, 0, 0, 31, 1, 3, 17034, 0, 0, 0, 0, "", "Capture Female Kaliri Hatchling targets Female Kaliri Hatchling");
/*
51592 still despawns

Do not despawn but are usable on everything: 52267, 15998, 25952, 51910? (gives no error at all but no efects either by the looks), 52267
*/