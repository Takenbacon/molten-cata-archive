UPDATE creature_template SET ScriptName = 'npc_soulguard_adept' WHERE entry = 36620;
UPDATE creature_template SET ScriptName = 'npc_soulguard_reaper' WHERE entry = 36499;
UPDATE creature_template SET ScriptName = 'npc_soulguard_watchman' WHERE entry = 36478;
UPDATE creature_template SET ScriptName = 'npc_soulguard_animator' WHERE entry = 36516;
UPDATE creature_template SET ScriptName = 'npc_soul_horror' WHERE entry = 36522;
UPDATE creature_template SET ScriptName = 'npc_soulguard_bonecaster' WHERE entry = 36564;
UPDATE creature_template SET ScriptName = 'npc_spectral_warden' WHERE entry = 36666;
DELETE FROM spell_script_names WHERE spell_id = 69131;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(69131,'spell_fos_soul_sickness');
