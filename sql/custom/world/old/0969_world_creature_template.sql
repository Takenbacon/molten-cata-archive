UPDATE creature_template SET ScriptName = 'npc_golem_sentry_bwd' WHERE entry = 42800;
UPDATE creature_template SET faction_A = 14, faction_H = 14, minlevel = 88, maxlevel = 88, ScriptName = 'npc_laser_strike', flags_extra = 128 WHERE entry = 43362;
UPDATE creature_template SET faction_A = 14, faction_H = 14, minlevel = 88, maxlevel = 88, ScriptName = 'npc_flash_bomb', flags_extra = 128 WHERE entry = 43361;

DELETE FROM creature_template_aura WHERE entry IN (43361, 43362);
INSERT INTO creature_template_aura (entry, aura) VALUES
(43361, 81058),
(43362, 81065);