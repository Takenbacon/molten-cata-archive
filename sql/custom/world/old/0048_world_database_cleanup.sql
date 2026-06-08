-- Delete creatures with 0 entry from world
DELETE FROM creature WHERE id = 0;
-- Update faction to friendly for non-existing faction
UPDATE creature_template SET faction_A = 35 WHERE faction_A = 0;
-- Update faction to friendly for non-existing faction
UPDATE creature_template SET faction_H = 35 WHERE faction_H = 0;
-- Delete non-existing anymore gameobjects from world
DELETE `g`.* FROM gameobject g LEFT JOIN gameobject_template gt ON gt.entry = g.id WHERE gt.entry IS NULL;
-- Set warrior type for 0-type creatures (it is done on core load anyway
UPDATE creature_template SET unit_class = 1 WHERE unit_class = 0;
-- Delete non-existing spells from creature_template
UPDATE creature_template as ct LEFT JOIN dbc_spell as spell on ct.spell1 = spell.id SET ct.spell1 = 0 WHERE ct.spell1 <> 0 AND spell.id IS NULL;
UPDATE creature_template as ct LEFT JOIN dbc_spell as spell on ct.spell2 = spell.id SET ct.spell2 = 0 WHERE ct.spell2 <> 0 AND spell.id IS NULL;
UPDATE creature_template as ct LEFT JOIN dbc_spell as spell on ct.spell3 = spell.id SET ct.spell3 = 0 WHERE ct.spell3 <> 0 AND spell.id IS NULL;
UPDATE creature_template as ct LEFT JOIN dbc_spell as spell on ct.spell4 = spell.id SET ct.spell4 = 0 WHERE ct.spell4 <> 0 AND spell.id IS NULL;
