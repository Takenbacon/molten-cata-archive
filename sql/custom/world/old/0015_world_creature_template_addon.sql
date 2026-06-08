DROP TABLE IF EXISTS `creature_template_path`;
CREATE TABLE `creature_template_path` (
  `entry` MEDIUMINT UNSIGNED NOT NULL,
  `path` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`entry`),
  CONSTRAINT `fk__creature_template_path__creature_template`
    FOREIGN KEY (`entry`) REFERENCES `creature_template`(`entry`)
    ON DELETE CASCADE ON UPDATE RESTRICT,
  CONSTRAINT `fk__creature_template_path__waypoint_data`
    FOREIGN KEY (`path`) REFERENCES `waypoint_data`(`id`)
    ON DELETE CASCADE ON UPDATE RESTRICT
) ENGINE=INNODB ROW_FORMAT=DYNAMIC;

UPDATE `creature_template_addon` AS `t1`
LEFT JOIN `waypoint_data` AS `t2`
ON `t1`.`path_id` = `t2`.`id`
SET `t1`.`path_id` = 0
WHERE `t1`.`path_id` <> 0 AND `t2`.`id` IS NULL;

INSERT INTO `creature_template_path`
  SELECT `entry`, `path_id`
  FROM `creature_template_addon`
  WHERE `path_id` <> 0;

DROP TABLE IF EXISTS `creature_template_mount`;
CREATE TABLE `creature_template_mount` (
  `entry` MEDIUMINT UNSIGNED NOT NULL,
  `mount` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`entry`),
  CONSTRAINT `fk__creature_template_mount__creature_template`
    FOREIGN KEY (`entry`) REFERENCES `creature_template`(`entry`)
    ON DELETE CASCADE ON UPDATE RESTRICT,
  CONSTRAINT `fk__creature_template_mount__dbc_creature_display_info`
    FOREIGN KEY (`mount`) REFERENCES `dbc_creature_display_info`(`id`)
    ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=INNODB ROW_FORMAT=DYNAMIC;

INSERT INTO `creature_template_mount`
  SELECT `entry`, `mount`
  FROM `creature_template_addon`
  WHERE `mount` <> 0;

DROP TABLE IF EXISTS `creature_template_bytes`;
CREATE TABLE `creature_template_bytes` (
  `entry` MEDIUMINT UNSIGNED NOT NULL,
  `index` TINYINT UNSIGNED NOT NULL,
  `bytes` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`entry`, `index`),
  CONSTRAINT `fk__creature_template_bytes__creature_template`
    FOREIGN KEY (`entry`) REFERENCES `creature_template`(`entry`)
    ON DELETE CASCADE ON UPDATE RESTRICT
) ENGINE=INNODB ROW_FORMAT=DYNAMIC;

INSERT INTO `creature_template_bytes`
  SELECT `entry`, 0, `bytes1`
  FROM `creature_template_addon`
  WHERE `bytes1` <> 0;

INSERT INTO `creature_template_bytes`
  SELECT `entry`, 1, `bytes2`
  FROM `creature_template_addon`
  WHERE `bytes2` <> 0;

DROP TABLE IF EXISTS `creature_template_emote`;
CREATE TABLE `creature_template_emote` (
  `entry` MEDIUMINT UNSIGNED NOT NULL,
  `emote` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`entry`),
  CONSTRAINT `fk__creature_template_emote__creature_template`
    FOREIGN KEY (`entry`) REFERENCES `creature_template`(`entry`)
    ON DELETE CASCADE ON UPDATE RESTRICT,
  CONSTRAINT `fk__creature_template_emote__dbc_emotes`
    FOREIGN KEY (`emote`) REFERENCES `dbc_emotes`(`id`)
    ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=INNODB ROW_FORMAT=DYNAMIC;

INSERT INTO `creature_template_emote`
  SELECT `entry`, `emote`
  FROM `creature_template_addon`
  WHERE `emote` <> 0;

DROP TABLE IF EXISTS `creature_template_aura`;
CREATE TABLE `creature_template_aura` (
  `entry` MEDIUMINT UNSIGNED NOT NULL,
  `aura` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`entry`, `aura`),
  CONSTRAINT `fk__creature_template_aura__creature_template`
    FOREIGN KEY (`entry`) REFERENCES `creature_template`(`entry`)
    ON DELETE CASCADE ON UPDATE RESTRICT,
  CONSTRAINT `fk__creature_template_aura__dbc_spell`
    FOREIGN KEY (`aura`) REFERENCES `dbc_spell`(`id`)
    ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=INNODB ROW_FORMAT=DYNAMIC;

DROP PROCEDURE IF EXISTS `temp_auras_fetcher`;

DELIMITER ;;

CREATE PROCEDURE `temp_auras_fetcher` ()
SQL SECURITY INVOKER
BEGIN
  DECLARE `done` BOOLEAN DEFAULT FALSE;
  DECLARE `creatureEntry` MEDIUMINT UNSIGNED;
  DECLARE `aurasString` TEXT;
  DECLARE `countOfTokens` MEDIUMINT;
  DECLARE `aura` INT UNSIGNED;
  DECLARE `auraIsValid` INT UNSIGNED;
  DECLARE `cur` CURSOR FOR
    SELECT `entry`, RTRIM(`auras`), LENGTH(RTRIM(`auras`)) - LENGTH(REPLACE(RTRIM(`auras`), ' ', '')) + 1
    FROM `creature_template_addon`
    WHERE `auras` <> '' AND `auras` IS NOT NULL;
  DECLARE CONTINUE HANDLER FOR NOT FOUND SET `done` = TRUE;

  OPEN `cur`;

  read_loop: LOOP
    FETCH `cur` INTO `creatureEntry`, `aurasString`, `countOfTokens`;
    IF `done` THEN
      LEAVE read_loop;
    END IF;
    -- some fields already have new format, handle them differently
    IF `countOfTokens` < 2 THEN
      SET `aura` = `aurasString`;
      SELECT COUNT(`id`) INTO `auraIsValid` FROM `dbc_spell` WHERE `id` = `aura`;
      IF `auraIsValid` > 0 THEN
        INSERT IGNORE INTO `creature_template_aura` VALUES (`creatureEntry`, `aura`);
      END IF;
      ITERATE read_loop;
    END IF;
    -- loop over spell ids and skip effect indexes
    WHILE `countOfTokens` > 0 DO
      SET `aura` = REPLACE(SUBSTRING(SUBSTRING_INDEX(`aurasString`, ' ', `countOfTokens` - 1), LENGTH(SUBSTRING_INDEX(`aurasString`, ' ', `countOfTokens` - 2)) + 1), ' ', '');
      SELECT COUNT(`id`) INTO `auraIsValid` FROM `dbc_spell` WHERE `id` = `aura`;
      IF `auraIsValid` > 0 THEN
        INSERT IGNORE INTO `creature_template_aura` VALUES (`creatureEntry`, `aura`);
      END IF;
      SET `countOfTokens` = `countOfTokens` - 2;
    END WHILE;
  END LOOP;

  CLOSE `cur`;
END;;

DELIMITER ;

CALL `temp_auras_fetcher`();
DROP PROCEDURE `temp_auras_fetcher`;

DROP TABLE `creature_template_addon`;
