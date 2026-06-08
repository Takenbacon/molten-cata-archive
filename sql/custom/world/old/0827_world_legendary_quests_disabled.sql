-- [SQL] [11894] Quests - Your Time Has Come [a,h] fixed
-- [SQL] Quests - A Legendary Engagement [a,h] fixed
-- [SQL] [11932] Quests - A Wrinkle in Time fixed
-- [SQL] [11892] Quests - All-Seeing Eye fixed
-- [SQL] Quests - Through a Glass, Darkly is now available
-- [SQL] Quests - Actionable Intelligence fixed
-- [SQL] Quests - Delegation fixed
-- [SQL] Quests - Nordrassil's Bough fixed
-- [SQL] Quests - Emergency Extraction fixed
-- [SQL] Quests - At One fixed
-- [SQL] Quests - Time Grows Short fixed
-- [SQL] Quests - Alignment fixed
-- [SQL] Quests - Heart of Flame [a,h] fixed
DELETE FROM `disables` WHERE `entry` IN (29129, 29132, 29134, 29135, 29193, 29194, 29225, 29234, 29239, 29240, 29269, 29270, 29285, 29307, 29452, 29453);
-- [SQL] [Gackt's report] Quests - A Wrinkle in Time quest linking fixed
UPDATE `quest_template` SET `NextQuestId` = 29134 WHERE `Id` IN (29129, 29132);
UPDATE `quest_template` SET `NextQuestId` = 29129 WHERE `Id` = 29452;
UPDATE `quest_template` SET `NextQuestId` = 29132 WHERE `Id` = 29453;