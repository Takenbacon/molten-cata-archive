DELETE FROM spell_proc_event WHERE entry IN (49027, 49542);

DELETE FROM spell_script_names WHERE spell_id IN (50453, 81280);
INSERT INTO spell_script_names (spell_id, ScriptName)
VALUES
  (50453, 'spell_gen_blood_gorged_passive'),
  (81280, 'spell_gen_blood_burst');
