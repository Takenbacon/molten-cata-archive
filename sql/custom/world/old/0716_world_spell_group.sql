DELETE FROM spell_group WHERE id = 2003 AND spell_id IN (96175, 72590);
INSERT INTO spell_group (id, spell_id, `comment`)
VALUES
  (2003, 96175, 'Fortitude'),
  (2003, 72590, 'Fortitude');

DELETE FROM spell_group WHERE id = 2002 AND spell_id = 72586;
INSERT INTO spell_group (id, spell_id, `comment`)
VALUES
  (2002, 72586, 'Blessing of Forgotten Kings');
