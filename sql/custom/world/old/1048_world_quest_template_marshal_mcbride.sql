-- [SQL] Quests - Marshal McBride quests requirements corrected (Feedback #5004)
UPDATE `quest_template` SET `RequiredClasses` = 0, `RequiredRaces` = 0 WHERE `Id` IN (26389, 26390, 26910, 29080);
UPDATE `quest_template` SET `RequiredClasses` = 1, `RequiredRaces` = 0 WHERE `Id` = 26913;
UPDATE `quest_template` SET `RequiredClasses` = 2, `RequiredRaces` = 0 WHERE `Id` = 26918;
UPDATE `quest_template` SET `RequiredClasses` = 4, `RequiredRaces` = 0 WHERE `Id` = 26917;
UPDATE `quest_template` SET `RequiredClasses` = 16, `RequiredRaces` = 0 WHERE `Id` = 26919;
UPDATE `quest_template` SET `RequiredClasses` = 128, `RequiredRaces` = 0 WHERE `Id` = 26916;
UPDATE `quest_template` SET `RequiredClasses` = 256, `RequiredRaces` = 0 WHERE `Id` = 26914;
UPDATE `quest_template` SET `RequiredClasses` = 1, `RequiredRaces` = 1 WHERE `Id` IN (3100, 28766, 28774);
UPDATE `quest_template` SET `RequiredClasses` = 2, `RequiredRaces` = 1 WHERE `Id` IN (3101, 28762, 28770);
UPDATE `quest_template` SET `RequiredClasses` = 4, `RequiredRaces` = 1 WHERE `Id` IN (28759, 28767);
UPDATE `quest_template` SET `RequiredClasses` = 8, `RequiredRaces` = 1 WHERE `Id` IN (28764, 28772);
UPDATE `quest_template` SET `RequiredClasses` = 16, `RequiredRaces` = 1 WHERE `Id` IN (3103, 28763, 28771);
UPDATE `quest_template` SET `RequiredClasses` = 128, `RequiredRaces` = 1 WHERE `Id` IN (3104, 28757, 28769);
UPDATE `quest_template` SET `RequiredClasses` = 256, `RequiredRaces` = 1 WHERE `Id` IN (3105, 28765, 28773);
UPDATE `quest_template` SET `RequiredClasses` = 0, `RequiredRaces` = 1100 WHERE `Id` IN (29078, 29079);
UPDATE `quest_template` SET `RequiredClasses` = 0, `RequiredRaces` = 1101 WHERE `Id` = 54;
UPDATE `quest_template` SET `RequiredClasses` = 1, `RequiredRaces` = 1101 WHERE `Id` = 28789;
UPDATE `quest_template` SET `RequiredClasses` = 2, `RequiredRaces` = 1101 WHERE `Id` = 28785;
UPDATE `quest_template` SET `RequiredClasses` = 4, `RequiredRaces` = 1101 WHERE `Id` = 28780;
UPDATE `quest_template` SET `RequiredClasses` = 16, `RequiredRaces` = 1101 WHERE `Id` = 28786;
UPDATE `quest_template` SET `RequiredClasses` = 128, `RequiredRaces` = 1101 WHERE `Id` = 28784;
UPDATE `quest_template` SET `RequiredClasses` = 256, `RequiredRaces` = 1101 WHERE `Id` = 28788;
UPDATE `quest_template` SET `RequiredClasses` = 8, `RequiredRaces` = 2097152 WHERE `Id` IN (3102, 26915, 28787);
-- some orphan tables
DROP TABLE `creature_questrelation`;
DROP TABLE `creature_involvedrelation`;
DROP TABLE `gameobject_questrelation`;
DROP TABLE `gameobject_involvedrelation`;