-- [SQL] [Kaer's report] Exploits - Ysondre's Tear can only be used on Dream Portal
DELETE FROM `conditions` WHERE `SourceEntry` = '74409' AND `SourceTypeOrReferenceId` = '13';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('13','1','74409','0','0','31','0','3','39834','0','0','0','0','',"Seal Dream Portal targets bunny");