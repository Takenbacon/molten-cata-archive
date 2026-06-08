-- [SQL] [Blue's report] Items - Reins of the Golden King, Alliance Battle Standard, Battle Standard of Coordination, Mountain Horse, Swift Mountain Horse will now change to the opposite faction counterpart when you change faction
REPLACE INTO `player_factionchange_items` (`race_A`, `alliance_id`, `commentA`, `race_H`, `horde_id`, `commentH`) VALUES
(0, 62298, "Reins of the Golden King", 0, 67107, "Reins of the Kor'kron Annihilator"),
(0, 18606, "Alliance Battle Standard", 0, 18607, "Horde Battle Standard"),
(0, 73838, "Mountain Horse", 0, 62461, "Goblin Trike Key"),
(0, 73839, "Swift Mountain Horse", 0, 62462, "Goblin Turbo-Trike Key"),
(0, 64399, "Battle Standard of Coordination", 0, 64402, "Battle Standard of Coordination");
REPLACE INTO `player_factionchange_spells` (`alliance_id`, `horde_id`) VALUES
(90621, 93644),
(103195, 87090),
(103196, 87091);