ALTER TABLE `character_currency`
  ADD COLUMN `current_count` INT UNSIGNED NOT NULL DEFAULT 0,
  CHANGE COLUMN `total_count` `season_count` INT UNSIGNED NOT NULL DEFAULT 0;

UPDATE `character_currency` SET `current_count` = `season_count`;
UPDATE `character_currency` SET `season_count` = GREATEST(`season_count`, `week_count`);
