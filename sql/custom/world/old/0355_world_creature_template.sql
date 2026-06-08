UPDATE creature_template SET InhabitType = 5 WHERE entry IN 
(41442,49583,49584,49585, -- Atramedes
45992,49897,49898,49899, -- Valiona
45993,49903,49904,49905); -- Theralion

DELETE FROM spell_linked_spell WHERE spell_trigger = 86202 AND spell_effect = -88436;
INSERT INTO spell_linked_spell (spell_trigger, spell_effect, type, comment) VALUES
(86202, -88436, 2, 'Valiona - Immune to Twilight Shift');