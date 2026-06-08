DROP TABLE IF EXISTS `character_known_titles`;
CREATE TABLE `character_known_titles` (
  `guid` INT UNSIGNED NOT NULL,
  `offset` TINYINT UNSIGNED NOT NULL,
  `value` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`guid`, `offset`),
  CONSTRAINT `fk__character_known_titles__characters`
    FOREIGN KEY (`guid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE
) ENGINE = INNODB ROW_FORMAT = DYNAMIC;

DROP PROCEDURE IF EXISTS `move_titles_to_new_table`;

DELIMITER ;;

CREATE PROCEDURE `move_titles_to_new_table`()
  MODIFIES SQL DATA
  SQL SECURITY INVOKER
BEGIN
  DECLARE `l_done` INT DEFAULT 0;
  DECLARE `l_guid` INT UNSIGNED;
  DECLARE `l_known_titles` LONGTEXT;
  DECLARE `l_title_value` INT UNSIGNED;
  DECLARE `l_loop_index` INT;

  DECLARE `l_cursor` CURSOR FOR SELECT `guid`, `knownTitles` FROM `characters`;

  DECLARE CONTINUE HANDLER FOR NOT FOUND SET `l_done` = 1;

  OPEN `l_cursor`;

  l_loop : LOOP
    FETCH `l_cursor` INTO `l_guid`, `l_known_titles`;
    IF `l_done` = 1 THEN
      LEAVE l_loop;
    END IF;

    SET `l_loop_index` = -9;

    WHILE `l_loop_index` <> -1 DO
      SELECT CAST(SUBSTRING_INDEX(`l_known_titles`, ' ', `l_loop_index`) AS UNSIGNED) INTO `l_title_value`;
      IF `l_title_value` <> 0 THEN
        INSERT INTO `character_known_titles` (`guid`, `offset`, `value`) VALUES (`l_guid`, 9 + `l_loop_index`, `l_title_value`);
      END IF;
      SET `l_loop_index` = `l_loop_index` + 1;
    END WHILE;

  END LOOP;
END;;

DELIMITER ;

CALL `move_titles_to_new_table`();
DROP PROCEDURE `move_titles_to_new_table`;

ALTER TABLE `characters` DROP COLUMN `knownTitles`;
