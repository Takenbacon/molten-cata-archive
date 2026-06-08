DELETE FROM `spell_script_names` WHERE `spell_id` IN (45477, 49020, 49143, 49184);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (45477, 'spell_dk_icy_touch'),
  (49020, 'spell_dk_obliterate'),
  (49143, 'spell_dk_frost_strike'),
  (49184, 'spell_dk_howling_blast');
