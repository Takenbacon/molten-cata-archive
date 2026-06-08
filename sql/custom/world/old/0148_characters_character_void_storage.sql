ALTER TABLE `character_void_storage`
  CHANGE COLUMN `itemId` `item_guid` INT UNSIGNED NOT NULL,
  DROP KEY `idx_player`,
  DROP KEY `idx_player_slot`,
  ADD CONSTRAINT `fk__character_void_storage__characters`
    FOREIGN KEY (`playerGuid`) REFERENCES `characters` (`guid`)
    ON DELETE CASCADE;

DELETE `t1`
  FROM `character_cuf_profiles` AS `t1`
  LEFT JOIN `characters` AS `t2`
  ON `t1`.`guid` = `t2`.`guid`
  WHERE `t2`.`guid` IS NULL;

ALTER TABLE `character_cuf_profiles`
  ADD CONSTRAINT `fk__character_cuf_profiles__characters`
  FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`)
  ON DELETE CASCADE;

DELETE `t1`
  FROM `character_cp_weekcap` AS `t1`
  LEFT JOIN `characters` AS `t2`
  ON `t1`.`guid` = `t2`.`guid`
  WHERE `t2`.`guid` IS NULL;

ALTER TABLE `character_cp_weekcap`
  ADD CONSTRAINT `fk__character_cp_weekcap__characters`
  FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`)
  ON DELETE CASCADE;

DELETE `t1`
  FROM `character_completed_projects` AS `t1`
  LEFT JOIN `characters` AS `t2`
  ON `t1`.`guid` = `t2`.`guid`
  WHERE `t2`.`guid` IS NULL;

ALTER TABLE `character_completed_projects`
  ADD CONSTRAINT `fk__character_completed_projects__characters`
  FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`)
  ON DELETE CASCADE;

DELETE `t1`
  FROM `character_branchspec` AS `t1`
  LEFT JOIN `characters` AS `t2`
  ON `t1`.`guid` = `t2`.`guid`
  WHERE `t2`.`guid` IS NULL;

ALTER TABLE `character_branchspec`
  ADD CONSTRAINT `fk__character_branchspec__characters`
  FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`)
  ON DELETE CASCADE;

DELETE `t1`
  FROM `character_queststatus_daily` AS `t1`
  LEFT JOIN `characters` AS `t2`
  ON `t1`.`guid` = `t2`.`guid`
  WHERE `t2`.`guid` IS NULL;

ALTER TABLE `character_queststatus_daily`
  ADD CONSTRAINT `fk__character_queststatus_daily__characters`
  FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`)
  ON DELETE CASCADE;

DELETE `t1`
  FROM `character_queststatus_monthly` AS `t1`
  LEFT JOIN `characters` AS `t2`
  ON `t1`.`guid` = `t2`.`guid`
  WHERE `t2`.`guid` IS NULL;

ALTER TABLE `character_queststatus_monthly`
  ADD CONSTRAINT `fk__character_queststatus_monthly__characters`
  FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`)
  ON DELETE CASCADE;

DELETE `t1`
  FROM `character_queststatus_seasonal` AS `t1`
  LEFT JOIN `characters` AS `t2`
  ON `t1`.`guid` = `t2`.`guid`
  WHERE `t2`.`guid` IS NULL;

ALTER TABLE `character_queststatus_seasonal`
  ADD CONSTRAINT `fk__character_queststatus_seasonal__characters`
  FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`)
  ON DELETE CASCADE;

DELETE `t1`
  FROM `character_queststatus_weekly` AS `t1`
  LEFT JOIN `characters` AS `t2`
  ON `t1`.`guid` = `t2`.`guid`
  WHERE `t2`.`guid` IS NULL;

ALTER TABLE `character_queststatus_weekly`
  ADD CONSTRAINT `fk__character_queststatus_weekly__characters`
  FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`)
  ON DELETE CASCADE;

DELETE `t1`
  FROM `character_rated_bg_stats` AS `t1`
  LEFT JOIN `characters` AS `t2`
  ON `t1`.`guid` = `t2`.`guid`
  WHERE `t2`.`guid` IS NULL;

ALTER TABLE `character_rated_bg_stats`
  ADD CONSTRAINT `fk__character_rated_bg_stats__characters`
  FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`)
  ON DELETE CASCADE;

DELETE `t1`
  FROM `character_research_projects` AS `t1`
  LEFT JOIN `characters` AS `t2`
  ON `t1`.`guid` = `t2`.`guid`
  WHERE `t2`.`guid` IS NULL;

ALTER TABLE `character_research_projects`
  ADD CONSTRAINT `fk__character_research_projects__characters`
  FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`)
  ON DELETE CASCADE;
