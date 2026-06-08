-- [SQL] [Kaer's report] Quests - Marauders of Darrowshire fixed
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = '100' WHERE `item` = '13157';
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '1' AND `SourceEntry` = '13157';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('1', '8529', '13157', '0', '9', '27389', '0', '0', '0', '',"Scourge Champion drops Fetid Skull when player has quest");