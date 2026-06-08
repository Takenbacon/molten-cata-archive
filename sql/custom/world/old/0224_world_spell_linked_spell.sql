DELETE FROM `spell_linked_spell` WHERE `spell_trigger` IN (81021, 81022);
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`)
VALUES
  (81021, 109881, 2, 'Druid - Stampede Ravage Marker'),
  (81022, 109881, 2, 'Druid - Stampede Ravage Marker');
