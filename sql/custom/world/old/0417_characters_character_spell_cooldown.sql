ALTER TABLE
  `character_spell_cooldown`
MODIFY COLUMN
  `startTime` BIGINT UNSIGNED NOT NULL;

DELETE FROM `character_spell_cooldown`;
