-- [SQL] Quests - The Name Never Spoken fixed
UPDATE `quest_template` SET `SpecialFlags` = 0, `RequiredNpcOrGo1` = -202765, `RequiredNpcOrGo2` = -202764, `RequiredNpcOrGo3` = -202763, `RequiredNpcOrGoCount1` = 1, `RequiredNpcOrGoCount2` = 1, `RequiredNpcOrGoCount3` = 1 WHERE `Id` = 25412;
UPDATE `quest_template` SET `Flags` = 16520, `SpecialFlags` = 2 WHERE `Id` = 25443; -- deprecated version
DELETE FROM `creature_questrelation` WHERE `quest` = 25443;