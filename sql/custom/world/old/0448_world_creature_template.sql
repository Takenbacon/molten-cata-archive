DELETE FROM spell_script_names WHERE spell_id = 78019;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(78019, 'spell_lava_parasite_aur');

DELETE FROM disables WHERE sourceType = 0 AND entry IN (77929, 77940, 77917, 77941);
INSERT INTO disables (sourceType, entry, flags, comment) VALUES
(0, 77917, 64, 'Magmaw Chain L'),
(0, 77941, 64, 'Magmaw Chain R'),
(0, 77929, 64, 'Magmaw Chain L'),
(0, 77940, 64, 'Magmaw Chain R');

DELETE FROM npc_spellclick_spells WHERE npc_entry = 41570;
INSERT INTO npc_spellclick_spells (npc_entry, spell_id, cast_flags, user_type) VALUES
(41570, 46598, 1, 0);

UPDATE creature_template SET AIName = '' WHERE entry IN (42347, 48270, 51248, 51249, 51250, 51251, 51252, 51253);

-- UPDATE creature_template SET type_flags = 0x60100040 WHERE  entry IN (41620, 41789); -- Pincer
UPDATE creature_template SET VehicleId = 910 WHERE entry = 41620;
UPDATE creature_template SET VehicleId = 833 WHERE entry = 41789;