-- [SQL] [Ed's report, research by Blue] [14491] Instances - Random Hour of Twilight will now award 150 Valor Points for the first run and 70 Justice Points for subsequents
UPDATE `lfg_dungeon_rewards` SET `firstQuestId` = 30177 WHERE `dungeonId` = 434;
UPDATE `quest_template` SET `RewardCurrencyCount1` = 150 WHERE `Id` = 30177;