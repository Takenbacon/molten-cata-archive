DROP TABLE IF EXISTS `arena_game_chart`;
CREATE TABLE `arena_game_chart` (
  `game_id` INT(10) UNSIGNED NOT NULL,
  `team_id` INT(10) UNSIGNED NOT NULL,
  `member_guid` INT(10) UNSIGNED NOT NULL,
  `change_type` TINYINT(3) UNSIGNED NOT NULL,
  `rating_change` INT(11) NOT NULL,
  `team_rating` INT(10) UNSIGNED NOT NULL,
  `damage_done` INT(10) UNSIGNED NOT NULL,
  `healing_done` INT(10) UNSIGNED NOT NULL,
  `damage_taken` INT(10) UNSIGNED NOT NULL,
  `healing_taken` INT(10) UNSIGNED NOT NULL,
  `killing_blows` INT(10) UNSIGNED NOT NULL,
  `deaths` INT(10) UNSIGNED NOT NULL,
  `map_id` INT(10) UNSIGNED NOT NULL,
  `start_time` INT(10) UNSIGNED NOT NULL,
  `end_time` INT(10) UNSIGNED NOT NULL,
  PRIMARY KEY (`game_id`,`team_id`,`member_guid`)
) ENGINE=INNODB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;

DROP TABLE IF EXISTS `character_branchspec`;
CREATE TABLE `character_branchspec` (
  `guid` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `spec` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `branchSpec` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`guid`,`spec`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

INSERT INTO `character_branchspec` (`guid`, `spec`, `branchSpec`)
  SELECT `guid`, 0, SUBSTRING_INDEX(`talentTree`, ' ', 1) FROM `characters`;
INSERT INTO `character_branchspec` (`guid`, `spec`, `branchSpec`)
  SELECT `guid`, 1, SUBSTRING_INDEX(`talentTree`, ' ', -2) FROM `characters`;

ALTER TABLE `characters`
  DROP COLUMN `talentTree`;
