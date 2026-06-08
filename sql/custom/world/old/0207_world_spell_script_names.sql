DELETE FROM spell_proc_event WHERE entry = 77606;
DELETE FROM spell_script_names WHERE spell_id = 77606;
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(77606, 'spell_dk_dark_simulacrum');