DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '17' AND `SourceEntry` = '46432';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('17', '0', '46432', '0', '0', '31', '1', '3', '25752', '0', '0', '0', '0', '', 'Spell Power of the Storm can only be cast at Scavenge-bot 004-A8'),
('17', '0', '46432', '0', '1', '31', '1', '3', '25753', '0', '0', '0', '0', '', 'Spell Power of the Storm can only be cast at Sentry-bot 57-K'),
('17', '0', '46432', '0', '2', '31', '1', '3', '25758', '0', '0', '0', '0', '', 'Spell Power of the Storm can only be cast at Defendo-tank 66D'),
('17', '0', '46432', '0', '3', '31', '1', '3', '25792', '0', '0', '0', '0', '', 'Spell Power of the Storm can only be cast at Scavenge-bot 005-B6');
