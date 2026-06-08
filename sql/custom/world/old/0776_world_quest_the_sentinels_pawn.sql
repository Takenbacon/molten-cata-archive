-- [SQL] [9613] Quests - The Sentinel's Pawn (both factions) fixed
-- [SQL] [9614] Quests - The Warden's Pawn (both factions) fixed
UPDATE `gameobject_template` SET `WDBVerified` = 15595 WHERE `entry` IN (206335, 206336);
DELETE FROM `gameobject_queststarter` WHERE `id` IN (206335, 206336);
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
(206335, 27693),
(206335, 27883),
(206335, 27885),
(206336, 27709),
(206336, 27884),
(206336, 27886);
DELETE FROM `gameobject_questender` WHERE `id` IN (206335, 206336);
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(206335, 27693),
(206335, 27796),
(206335, 27883),
(206336, 27797),
(206336, 27884);