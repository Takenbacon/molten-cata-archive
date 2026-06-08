DELETE FROM `spell_script_names` WHERE `spell_id` = 77487;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (77487, 'spell_pri_shadow_orb');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (8092, 73510);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
  (8092, 'spell_pri_shadow_orb_benefit'),
  (73510, 'spell_pri_shadow_orb_benefit');
