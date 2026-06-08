ALTER TABLE `game_event_condition_save`
  MODIFY COLUMN `eventEntry` SMALLINT UNSIGNED NOT NULL;
ALTER TABLE `game_event_save`
  MODIFY COLUMN `eventEntry` SMALLINT UNSIGNED NOT NULL;
