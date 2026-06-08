DROP TABLE IF EXISTS `character_digsites`;
CREATE TABLE `character_digsites` (
  `guid` INT UNSIGNED NOT NULL COMMENT 'Player GUID',
  `id` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `digsiteId` SMALLINT UNSIGNED DEFAULT 0 COMMENT 'Digsite ID',
  `digs` TINYINT UNSIGNED DEFAULT 0,
  PRIMARY KEY (`guid`, `id`)
) ENGINE = InnoDB;

DROP TABLE IF EXISTS `character_research_projects`;
CREATE TABLE `character_research_projects` (
  `guid` INT UNSIGNED NOT NULL COMMENT 'Player GUID',
  `id` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `projectId` SMALLINT UNSIGNED DEFAULT 0 COMMENT 'Project ID',
  PRIMARY KEY (`guid`, `id`)
) ENGINE = InnoDB;

DROP TABLE IF EXISTS `character_completed_projects`;
CREATE TABLE `character_completed_projects` (
  `guid` INT UNSIGNED NOT NULL COMMENT 'Player GUID',
  `projectId` SMALLINT UNSIGNED DEFAULT 0 COMMENT 'Project ID',
  `lastCompletion` BIGINT UNSIGNED DEFAULT 0,
  `count` SMALLINT UNSIGNED NOT NULL DEFAULT 1,
  PRIMARY KEY (`guid`, `projectId`)
) ENGINE = InnoDB;
