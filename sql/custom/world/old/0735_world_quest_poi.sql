-- [SQL] [Gackt's report] Quests - Rolling with my Homies quest directions have been corrected (to see this change you must delete your WDB cache)
DELETE FROM `quest_poi` WHERE `questId` = 14071;
INSERT INTO `quest_poi` (`questId`, `id`, `objIndex`, `mapid`, `WorldMapAreaId`, `FloorId`, `unk3`, `unk4`) VALUES
(14071, 0, 0, 648, 605, 0, 0, 7),
(14071, 1, 1, 648, 605, 0, 1, 7),
(14071, 2, 2, 648, 605, 0, 1, 7),
(14071, 3, 3, 648, 605, 0, 1, 7),
(14071, 4, -1, 648, 605, 0, 0, 7);
DELETE FROM `quest_poi_points` WHERE `questId` = 14071;
INSERT INTO `quest_poi_points` (`questId`, `id`, `idx`, `x`, `y`) VALUES
(14071, 0, 0, -8407, 1337),
(14071, 1, 0, -8504, 1345),
(14071, 2, 0, -8074, 1483),
(14071, 3, 0, -8175, 1313),
(14071, 4, 0, -8406, 1337);
UPDATE `quest_template` SET `RequiredNpcOrGo2` = 34890, `RequiredNpcOrGo3` = 34892, `RequiredNpcOrGo4` = 34954, `ObjectiveText2` = "Izzy picked up", `ObjectiveText3` = "Ace picked up", `ObjectiveText4` = "Gobber picked up" WHERE `Id` = 14071;