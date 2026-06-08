DELETE FROM `playercreateinfo_spell` WHERE `race` = 0 AND `class` = 0 AND `Spell` IN (89964, 90647);
INSERT INTO `playercreateinfo_spell` (`race`, `class`, `Spell`, `Note`)
VALUES
  (0, 0, 89964, 'Clear Glyph'),
  (0, 0, 90647, 'Clear Glyph');
