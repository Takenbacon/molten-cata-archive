-- [SQL] [Leona's report] Death Knight - Scourgestone will now only be usable while in Ebon Hold
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 54403;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 54403, 1, 22, 609, 0, 0, 20002, "", "Death Knight Scourgestone only works in Ebon Hold");
DELETE FROM `trinity_string` WHERE `entry` = 20002;
INSERT INTO `trinity_string` (`entry`, `content_default`) VALUES
(20002, "You must be in Ebon Hold.");