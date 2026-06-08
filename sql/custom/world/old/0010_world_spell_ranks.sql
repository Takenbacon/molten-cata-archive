DELETE FROM `spell_ranks` WHERE `first_spell_id` IN (44445, 44446);
INSERT INTO `spell_ranks` (`first_spell_id`, `spell_id`, `rank`)
VALUES
  (44446, 44446, 1),
  (44446, 44448, 2);
