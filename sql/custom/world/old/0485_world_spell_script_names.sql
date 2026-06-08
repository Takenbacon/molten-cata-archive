DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_pal_judgement_damage';

DELETE FROM `spell_bonus_data` WHERE `entry` = 54158;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`)
VALUES
  (54158, -1, -1, -1, -1, 'Paladin - Judgement damage');
