-- [SQL] [Kysio's report] Quests - Call of Duty (both factions) is no longer marked as Raid quest and therefore can be accepted
-- [SQL] Quests - Into The Abyss can now be accepted in case you abandoned To the Depths
-- [SQL] Quests - The Eye of the Storm objective text and level corrected
UPDATE `quest_template` SET `Level` = 80, `NextQuestId` = 0, `NextQuestIdChain` = 28827, `Title` = "The Eye of the Storm", `Objectives` = "Naraat the Earthspeaker wants you to look into the Waters of Farseeing.", `WDBVerified` = 15595 WHERE `Id` = 28826;
UPDATE `quest_template` SET `PrevQuestId` = 28826, `ExclusiveGroup` = 14481, `WDBVerified` = 15595 WHERE `Id` = 27727;
UPDATE `quest_template` SET `NextQuestIdChain` = 14482, `WDBVerified` = 15595 WHERE `Id` = 27724;
UPDATE `quest_template` SET `PrevQuestId` = 28826, `ExclusiveGroup` = 14481, `NextQuestId` = 0, `NextQuestIdChain` = 14482, `WDBVerified` = 15595 WHERE `Id` = 14481;
UPDATE `quest_template` SET `NextQuestIdChain` = 25924 WHERE `Id` = 27718;
DELETE FROM `creature_questrelation` WHERE `quest` = 14481;
INSERT INTO `creature_questrelation` (`id`, `quest`) VALUES
(36674, 14481);
DELETE FROM `creature_involvedrelation` WHERE `quest` = 14481;
INSERT INTO `creature_involvedrelation` (`id`, `quest`) VALUES
(36799, 14481);
UPDATE `creature_template` SET `npcflag`=`npcflag`|2 WHERE `entry` IN (36674, 36799);
UPDATE `quest_template` SET `Flags` = 140 WHERE `Id` = 14482;
UPDATE `quest_template` SET `Flags` = 140 WHERE `Id` = 25924;
-- [SQL] [Gackt's report] [11166] Quests - Call of Duty (both factions) quest requirements corrected
UPDATE `quest_template` SET `NextQuestId` = 0, `NextQuestIdChain` = 14482 WHERE `Id` = 28827;
UPDATE `quest_template` SET `NextQuestId` = 0, `NextQuestIdChain` = 25924 WHERE `Id` = 28816;