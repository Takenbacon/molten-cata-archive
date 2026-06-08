-- [SQL] [Kysio's report] Factionchange - Items: Vicious Gladiator's Medallion of Cruelty will now be converted to the opposite faction counterpart upon faction change
REPLACE INTO `player_factionchange_items` (`race_A`, `alliance_id`, `commentA`, `race_H`, `horde_id`, `commentH`) VALUES
(0, 60794, "Vicious Gladiator's Medallion of Cruelty", 0, 60801, "Vicious Gladiator's Medallion of Cruelty");