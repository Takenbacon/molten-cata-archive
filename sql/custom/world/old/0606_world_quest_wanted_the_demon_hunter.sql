-- [SQL] [Implex' report] [11573] Quests - Wanted: The Demon Hunter is now also available to Horde but will require Weeding the Lawn
-- [SQL] Quests - Nature and Nurture and Wanted: The Demon Hunter will now require Weeding the Lawn to be accepted
UPDATE `quest_template` SET `RequiredRaces` = 0, `PrevQuestId` = 28374 WHERE `Id` = 28217;
UPDATE `quest_template` SET `PrevQuestId` = 28374 WHERE `Id` = 28229;
-- unrelated misc
UPDATE `item_template` SET `Description` = '' WHERE `Description` = '0';