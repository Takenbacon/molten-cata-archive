-- [Bug 8671] Exploits - Ebon Gargoyle Collar will only work onto a Provincial Minuteman
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN ('17', '13') AND `SourceEntry` IN ('84009', '83994');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('17','0','84009','0','31','3','44944','0','0','','Ebon Gargoyle Collar only onto a Provincial Minuteman');