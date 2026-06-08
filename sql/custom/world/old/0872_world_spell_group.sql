DELETE FROM spell_group WHERE spell_id IN (91565, 8647, 58567, 95466, 95467);
DELETE FROM spell_group WHERE id IN (2030, 1013, 1012, 1014, 1015);
INSERT INTO spell_group (id, spell_id, `comment`)
VALUES
  (2030, 91565, 'Faerie Fire'), 
  (2030, 8647,  'Expose Armor'),
  (2030, 58567, 'Sunder Armor'),
  (2030, 95466, 'Corrosive Spit'),
  (2030, 95467, 'Tear Armor');

DELETE FROM spell_group_stack_rules WHERE group_id IN (2030, 1013, 1012, 1014, 1015);
INSERT INTO spell_group_stack_rules (group_id, stack_rule)
VALUES
  (2030, 3);

DELETE FROM spell_group WHERE spell_id IN (55095, 58179, 58180, 68055, 8042, 6343);
DELETE FROM spell_group WHERE id IN (2031, 1063, 1064, 1060, 1061, 1062);
INSERT INTO spell_group (id, spell_id, `comment`)
VALUES
  (2031, 55095, 'Icy Touch'),
  (2031, 58179, 'Infected Wounds'),
  (2031, 58180, 'Infected Wounds'),
  (2031, 68055, 'Judgments of the Just'),
  (2031, 8042,  'Earth Shock'),
  (2031, 6343,  'Thunder Clap');

DELETE FROM spell_group_stack_rules WHERE group_id IN (2031, 1063, 1064, 1060, 1061, 1062);
INSERT INTO spell_group_stack_rules (group_id, stack_rule)
VALUES
  (2031, 3);

DELETE FROM spell_group WHERE spell_id IN (33876, 33878, 46856, 46857, 16511, 35290, 50271, 57386);
DELETE FROM spell_group WHERE id IN (2032, 1033, 1030, 1031, 1032);
INSERT INTO spell_group (id, spell_id, `comment`)
VALUES
  (2032, 33876, 'Mangle: Cat'),
  (2032, 33878, 'Mangle: Bear'),
  (2032, 46856, 'Trauma'),
  (2032, 46857, 'Trauma'),
  (2032, 16511, 'Hemorrhage'),
  (2032, 35290, 'Gore'),
  (2032, 50271, 'Tendon Rip'),
  (2032, 57386, 'Stampede');

DELETE FROM spell_group_stack_rules WHERE group_id IN (2032, 1033, 1030, 1031, 1032);
INSERT INTO spell_group_stack_rules (group_id, stack_rule)
VALUES
  (2032, 3);

DELETE FROM spell_group WHERE spell_id IN (73975, 5760, 1714, 58604, 31589);
DELETE FROM spell_group WHERE id IN (2033, 1103);
INSERT INTO spell_group (id, spell_id, `comment`)
VALUES
  (2033, 73975, 'Necrotic Strike'),
  (2033, 5760,  'Mind-numbing Poison'),
  (2033, 1714,  'Curse of Tongues'),
  (2033, 58604, 'Lava Breath'),
  (2033, 31589, 'Slow');

DELETE FROM spell_group_stack_rules WHERE group_id IN (2033, 1103);
INSERT INTO spell_group_stack_rules (group_id, stack_rule)
VALUES
  (2033, 3);

DELETE FROM spell_group WHERE spell_id IN (96265, 81130, 1160, 26017, 702, 99, 50256, 24423);
DELETE FROM spell_group WHERE id IN (2034, 1076, 1077, 1078, 1079);
INSERT INTO spell_group (id, spell_id, `comment`)
VALUES
  (2034, 96265, 'Scarlet Fever'),
  (2034, 81130, 'Scarlet Fever'),
  (2034, 1160,  'Demoralizing Shout'),
  (2034, 26017, 'Vindication'),
  (2034, 702,   'Curse of Weakness'),
  (2034, 99,    'Demoralizing Roar: Bear form'),
  (2034, 50256, 'Demoralizing Roar: Bear pet'),
  (2034, 24423, 'Demoralizing Screech');

DELETE FROM spell_group_stack_rules WHERE group_id IN (2034, 1076, 1077, 1078, 1079);
INSERT INTO spell_group_stack_rules (group_id, stack_rule)
VALUES
  (2034, 3);

DELETE FROM spell_group WHERE spell_id IN (22959, 17800);
DELETE FROM spell_group WHERE id = 2035;
INSERT INTO spell_group (id, spell_id, `comment`)
VALUES
  (2035, 22959, 'Critical Mass'),
  (2035, 17800, 'Shadow and Flame');

DELETE FROM spell_group_stack_rules WHERE group_id = 2035;
INSERT INTO spell_group_stack_rules (group_id, stack_rule)
VALUES
  (2035, 3);

DELETE FROM spell_group WHERE spell_id IN (65142, 60433, 93068, 1490, 85547, 86105, 34889, 24844);
DELETE FROM spell_group WHERE id = 2036;
INSERT INTO spell_group (id, spell_id, `comment`)
VALUES
  (2036, 65142, 'Ebon Plague'),
  (2036, 60433, 'Earth and Moon'),
  (2036, 93068, 'Master Poisoner'),
  (2036, 1490,  'Curse of the Elements'),
  (2036, 85547, 'Jinx: Curse of the Elements'),
  (2036, 86105, 'Jinx: Curse of the Elements'),
  (2036, 34889, 'Fire Breath'),
  (2036, 24844, 'Lightning Breath');

DELETE FROM spell_group_stack_rules WHERE group_id = 2036;
INSERT INTO spell_group_stack_rules (group_id, stack_rule)
VALUES
  (2036, 3);

DELETE FROM spell_group WHERE spell_id IN (81325, 81326, 58684, 58683, 30069, 30070, 50518, 55749);
DELETE FROM spell_group WHERE id = 2037;
INSERT INTO spell_group (id, spell_id, `comment`)
VALUES
  (2037, 81325, 'Brittle Bones'),
  (2037, 81326, 'Brittle Bones'),
  (2037, 58684, 'Savage Combat'),
  (2037, 58683, 'Savage Combat'),
  (2037, 30069, 'Blood Frenzy'),
  (2037, 30070, 'Blood Frenzy'),
  (2037, 50518, 'Ravage'),
  (2037, 55749, 'Acid Spit');

DELETE FROM spell_group_stack_rules WHERE group_id = 2037;
INSERT INTO spell_group_stack_rules (group_id, stack_rule)
VALUES
  (2037, 3);

DELETE FROM spell_group WHERE spell_id IN (8072, 465);
DELETE FROM spell_group WHERE id = 2038;
INSERT INTO spell_group (id, spell_id, `comment`)
VALUES
  (2038, 8072, 'Stoneskin Totem'),
  (2038, 465,  'Devotion Aura');

DELETE FROM spell_group_stack_rules WHERE group_id = 2038;
INSERT INTO spell_group_stack_rules (group_id, stack_rule)
VALUES
  (2038, 3);

DELETE FROM spell_group WHERE spell_id IN (16177, 16236, 14893, 15357);
DELETE FROM spell_group WHERE id = 2039;
INSERT INTO spell_group (id, spell_id, `comment`)
VALUES
  (2039, 16177, 'Ancestral Healing'),
  (2039, 16236, 'Ancestral Healing'),
  (2039, 14893, 'Inspiration'),
  (2039, 15357, 'Inspiration');

DELETE FROM spell_group_stack_rules WHERE group_id = 2039;
INSERT INTO spell_group_stack_rules (group_id, stack_rule)
VALUES
  (2039, 3);
