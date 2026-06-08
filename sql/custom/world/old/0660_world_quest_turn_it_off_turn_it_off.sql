-- [SQL] Quests - Turn It Off! Turn It Off! fixed
DELETE FROM `gameobject_questender` WHERE `quest` = 28335;
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(207104, 28335);