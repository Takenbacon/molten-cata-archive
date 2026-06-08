DELETE FROM spell_script_names WHERE spell_id IN (80086, 78741, 79900, 91447, 91448, 91449);
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(80086, 'spell_poison_bomb'),
(78741, 'spell_omnotron_activated_dummy'),
(79900, 'spell_unstable_shield'),
(91447, 'spell_unstable_shield'),
(91448, 'spell_unstable_shield'),
(91449, 'spell_unstable_shield');

UPDATE creature_template SET InhabitType = 4 WHERE entry = 42186; -- Omnotron

UPDATE creature_template SET unit_class = 4, mingold = 526140, maxgold = 763859, lootid = entry WHERE entry IN (42166, 49056, 49057, 49058, 42178, 49053, 49054, 49055, 42179, 49047, 49048, 49049, 42180, 49050, 49051, 49052);

DELETE FROM creature_loot_template WHERE entry IN (42166, 49056, 49057, 49058, 42178, 49053, 49054, 49055, 42179, 49047, 49048, 49049, 42180, 49050, 49051, 49052);
INSERT INTO `creature_loot_template` (`entry`,`item`,`ChanceOrQuestChance`,`lootmode`,`groupid`) VALUES
-- group 2 - additional item
-- 10N - 2 total
(42178, 59220, 0, 2, 1), -- Magmatron 	Security Measure Alpha
(42178, 59217, 0, 2, 1), -- Magmatron 	X-Tron Duct Tape
(42178, 59117, 0, 2, 1), -- Magmatron 	Jumbotron Power Belt
(42180, 59216, 0, 2, 1), -- Toxitron 	Life Force Chargers
(42180, 59120, 0, 2, 1), -- Toxitron 	Poison Protocol Pauldrons
(42180, 59122, 0, 2, 1), -- Toxitron 	Organic Lifeform Inverter
(42166, 59219, 0, 2, 1), -- Arcanotron 	Power Generator Hood
(42166, 63540, 0, 2, 1), -- Arcanotron 	Circuit Design Breastplate
(42166, 59218, 0, 2, 1), -- Arcanotron 	Passive Resistor Spaulders
(42179, 59121, 0, 2, 1), -- Electron 	Lightning Conductor Band
(42179, 59119, 0, 2, 1), -- Electron 	Voltage Source Chestguard
(42179, 59118, 0, 2, 1), -- Electron 	Electron Inductor Coils
-- 25N - 5 total 4 + 1 random
(49053, 59220, 0, 1, 1), -- Magmatron 	Security Measure Alpha
(49053, 59217, 0, 1, 1), -- Magmatron 	X-Tron Duct Tape
(49053, 59117, 0, 2, 1), -- Magmatron 	Jumbotron Power Belt
(49050, 59216, 0, 1, 1), -- Toxitron 	Life Force Chargers
(49050, 59120, 0, 1, 1), -- Toxitron 	Poison Protocol Pauldrons
(49050, 59122, 0, 2, 1), -- Toxitron 	Organic Lifeform Inverter
(49056, 59219, 0, 1, 1), -- Arcanotron 	Power Generator Hood
(49056, 63540, 0, 1, 1), -- Arcanotron 	Circuit Design Breastplate
(49056, 59218, 0, 2, 1), -- Arcanotron 	Passive Resistor Spaulders
(49047, 59121, 0, 1, 1), -- Electron 	Lightning Conductor Band
(49047, 59119, 0, 1, 1), -- Electron 	Voltage Source Chestguard
(49047, 59118, 0, 2, 1), -- Electron 	Electron Inductor Coils
-- 10HC - 2 total
(49054, 65076, 0, 2, 1), -- Magmatron 	Security Measure Alpha
(49054, 65079, 0, 2, 1), -- Magmatron 	X-Tron Duct Tape
(49054, 65086, 0, 2, 1), -- Magmatron 	Jumbotron Power Belt
(49051, 65080, 0, 2, 1), -- Toxitron 	Life Force Chargers
(49051, 65083, 0, 2, 1), -- Toxitron 	Poison Protocol Pauldrons
(49051, 65081, 0, 2, 1), -- Toxitron 	Organic Lifeform Inverter
(49057, 65077, 0, 2, 1), -- Arcanotron 	Power Generator Hood
(49057, 65004, 0, 2, 1), -- Arcanotron 	Circuit Design Breastplate
(49057, 65078, 0, 2, 1), -- Arcanotron 	Passive Resistor Spaulders
(49048, 65082, 0, 2, 1), -- Electron 	Lightning Conductor Band
(49048, 65084, 0, 2, 1), -- Electron 	Voltage Source Chestguard
(49048, 65085, 0, 2, 1), -- Electron 	Electron Inductor Coils
-- 25HC - 6 total: 4 + 2 random
(49055, 65076, 0, 1, 1), -- Magmatron 	Security Measure Alpha
(49055, 65079, 0, 1, 1), -- Magmatron 	X-Tron Duct Tape
(49055, 65086, 0, 2, 1), -- Magmatron 	Jumbotron Power Belt
(49052, 65080, 0, 1, 1), -- Toxitron 	Life Force Chargers
(49052, 65083, 0, 1, 1), -- Toxitron 	Poison Protocol Pauldrons
(49052, 65081, 0, 2, 1), -- Toxitron 	Organic Lifeform Inverter
(49058, 65077, 0, 1, 1), -- Arcanotron 	Power Generator Hood
(49058, 65004, 0, 1, 1), -- Arcanotron 	Circuit Design Breastplate
(49058, 65078, 0, 2, 1), -- Arcanotron 	Passive Resistor Spaulders
(49049, 65082, 0, 1, 1), -- Electron 	Lightning Conductor Band
(49049, 65084, 0, 1, 1), -- Electron 	Voltage Source Chestguard
(49049, 65085, 0, 2, 1); -- Electron 	Electron Inductor Coils