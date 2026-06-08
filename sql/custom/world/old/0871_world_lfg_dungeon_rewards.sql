-- [SQL] [Green's request] [12115] Dungeon Finder - Zul'Gurub and Zul'Aman random heroic dungeons will now award Valor Points for the first run, and Justice points for subsequents
DELETE FROM `lfg_dungeon_rewards` WHERE `dungeonId` IN (334, 340, 416, 417, 434, 448);
INSERT INTO `lfg_dungeon_rewards` (`dungeonId`, `maxLevel`, `firstQuestId`, `otherQuestId`) VALUES
(334, 85, 28905, 28906), -- Zul'Gurub H - Daily Heroic Random (1st) (Cataclysm) tier 1, Daily Heroic Random (Nth)
(340, 85, 28905, 28906), -- Zul'Aman H - Daily Heroic Random (1st) (Cataclysm) tier 1, Daily Heroic Random (Nth)
(434, 85, 28905, 28906), -- Random Hour of Twilight Raid H - Daily Heroic Random (1st) (Cataclysm) tier 1, Daily Heroic Random (Nth)
(416, 85, 30110, 30111), -- The Siege of Wyrmrest Temple Raid H - Raid Finder (1st), Raid Finder (Nth)
(417, 85, 30110, 30111), -- Fall of Deathwing Raid H - Raid Finder (1st), Raid Finder (Nth)
(448, 85, 30110, 30111); -- Dragon Soul Raid H - Raid Finder (1st), Raid Finder (Nth)