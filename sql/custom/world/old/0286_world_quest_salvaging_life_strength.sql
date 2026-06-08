-- [SQL] [Kaer's report] Quests - Salvaging Life's Strength fixed
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '17' AND `SourceEntry` = '54191';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('17','0','54191','0','0','31','1','3','29124','0','0','0','0','',"Lifeblood Dummy targets Lifeblood Elemental"),
('17','0','54191','0','0','36','1','0','0','0','1','0','0','',"Lifeblood Dummy targets dead Lifeblood Elemental");
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = '29303';
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = '29303';