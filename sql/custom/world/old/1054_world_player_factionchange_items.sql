-- [SQL-335 port] Factionchange - Inherited Insignia of the Alliance will now change to the opposing faction counterpart
REPLACE INTO `player_factionchange_items` (`race_A`, `alliance_id`, `commentA`, `race_H`, `horde_id`, `commentH`) VALUES
('0','44098','Inherited Insignia of the Alliance','0','44097','Inherited Insignia of the Horde');