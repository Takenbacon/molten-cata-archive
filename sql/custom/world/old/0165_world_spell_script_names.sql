DELETE FROM spell_script_names WHERE spell_id IN (86150, 86700, 86701, 86703, 86674);
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(86150, 'spell_pal_guardian_kings'),
(86701, 'spell_ancient_crusader'),
(86703, 'spell_ancient_crusader'),
(86700, 'spell_pal_ancient_power'),
(86674, 'spell_pal_ancient_healer');

DELETE FROM creature_template_aura WHERE entry IN (46506, 46490, 46499);
INSERT INTO creature_template_aura (entry, aura) VALUES
(46506, 86703),
(46506, 61017),
(46499, 61017),
(46490, 61017);

DELETE FROM spell_linked_spell WHERE spell_trigger IN (86698, -86698, 86669);
INSERT INTO `spell_linked_spell` (`spell_trigger`,`spell_effect`,`type`,`comment`) VALUES 
(86698, 86701, 2, 'Guardian of Ancient Kings (Retribution) - Ancient Crusader'),
(-86698, -86700, 0, 'Guardian of Ancient Kings - remove Ancient Power'),
(86669, 86674, 2, 'Guardian of Ancient Kings (Holy) - Ancient Healer');

UPDATE creature_template SET flags_extra = 2 WHERE entry = 46499; -- Guardian of Ancient Kings
UPDATE creature_template SET mindmg = 4530, maxdmg = 6713 WHERE entry = 46490; -- Prot

DELETE FROM creature_equip_template WHERE entry IN (46499, 46490, 46506);
INSERT INTO creature_equip_template (entry, id, itemEntry1, itemEntry2, itemEntry3) VALUES
(46499, 1, 46017, 47079, 0), -- Holy
(46490, 1, 47526, 46963, 0), -- Prot
(46506, 1, 47515, 47515, 0); -- Ret