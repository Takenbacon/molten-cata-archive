DELETE FROM creature_template_aura WHERE entry = 19668;
INSERT INTO creature_template_aura (entry, aura) VALUES
(19668,28305);

DELETE FROM spell_proc_event WHERE entry = 28305;
INSERT INTO spell_proc_event (entry, procFlags, procEx, CustomChance) VALUES
(28305, 4, 7, 100);