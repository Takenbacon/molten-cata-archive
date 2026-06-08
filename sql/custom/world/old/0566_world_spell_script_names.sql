DELETE FROM spell_script_names WHERE spell_id = 99175;
INSERT INTO spell_script_names (spell_id, ScriptName)
VALUES
  (99175, 'spell_rog_t12_4p_bonus');

DELETE FROM spell_proc_event WHERE entry = 99175;
INSERT INTO spell_proc_event (entry, SpellFamilyName, SpellFamilyMask1)
VALUES
  (99175, 8, 0x20000);
