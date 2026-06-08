DELETE FROM spell_proc_event WHERE entry = 77616;
DELETE FROM spell_proc_event WHERE entry = 77606;
INSERT INTO spell_proc_event (entry, procFlags, procEx, CustomChance) VALUE
(77606, 0x15400, 0x10000, 100); -- Dark Simulacrum