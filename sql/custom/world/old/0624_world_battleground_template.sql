-- PvP - Battlegrounds: Chance to have Alterac Valley as Random Battleground has been decreased
-- PvP - Battlegrounds: Added preparation maximum leash distance for Strand of Ancients, Twin Peaks and The Battle for Gilneas
SET FOREIGN_KEY_CHECKS = 0;
DELETE FROM `battleground_template`;
INSERT INTO `battleground_template` (`id`, `MinPlayersPerTeam`, `MaxPlayersPerTeam`, `MinLvl`, `MaxLvl`, `AllianceStartLoc`, `AllianceStartO`, `HordeStartLoc`, `HordeStartO`, `StartMaxDist`, `Weight`, `ScriptName`, `Comment`) VALUES
(1, 20, 40, 45, 85, 611, 3.6, 610, 1.24, 95, 1, "", "Alterac Valley"),
(2, 5, 10, 10, 85, 769, 3.14159, 770, 0, 45, 2, "", "Warsong Gulch"),
(3, 8, 15, 20, 85, 890, 3.40156, 889, 0.263892, 75, 2, "", "Arathi Basin"),
(4, 1, 5, 10, 85, 929, 5.21, 936, 2.06, 15, 1, "", "Nagrand Arena"),
(5, 1, 5, 10, 85, 939, 4, 940, 0.903205, 15, 1, "", "Blades's Edge Arena"),
(6, 1, 5, 10, 85, 0, 0, 0, 0, 0, 1, "", "All Arena"),
(7, 8, 15, 35, 85, 1103, 3.40156, 1104, 0.263892, 30, 2, "", "Eye of The Storm"),
(8, 1, 5, 10, 85, 1258, 4.83, 1259, 1.7, 15, 1, "", "Ruins of Lordaeron"),
(9, 7, 15, 65, 85, 1367, 0, 1368, 0, 75, 2, "", "Strand of the Ancients"),
(10, 1, 5, 10, 85, 1362, 0, 1363, 3.14, 15, 1, "", "Dalaran Sewers"),
(11, 1, 5, 10, 85, 1364, 4.72, 1365, 1.6, 15, 1, "", "The Ring of Valor"),
(30, 20, 40, 75, 85, 1485, 0, 1486, 3.14159, 160, 2, "", "Isle of Conquest"),
(32, 5, 40, 10, 85, 0, 0, 0, 0, 0, 1, "", "Random Battleground"),
(100, 10, 10, 85, 85, 0, 0, 0, 0, 0, 1, "", "Rated Battleground"),
(108, 5, 10, 85, 85, 1726, 2.61799, 1727, 0, 75, 2, "", "Twin Peaks"),
(120, 5, 10, 85, 85, 1740, 5.93412, 1739, 3.06305, 75, 2, "", "The Battle for Gilneas");
SET FOREIGN_KEY_CHECKS = 1;