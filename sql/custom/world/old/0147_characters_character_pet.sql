DROP TABLE IF EXISTS `character_pet`;
CREATE TABLE `character_pet` (
  `guid` INT UNSIGNED NOT NULL,
  `pet_id` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`guid`),
  CONSTRAINT `fk__character_pet__characters`
    FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`)
    ON DELETE CASCADE ON UPDATE RESTRICT,
  CONSTRAINT `fk__character_pet__pet_info`
    FOREIGN KEY (`pet_id`) REFERENCES `pet_info` (`id`)
    ON DELETE CASCADE ON UPDATE RESTRICT
) ENGINE = INNODB DEFAULT CHARSET = UTF8;

INSERT INTO `character_pet` (`guid`, `pet_id`)
  SELECT `guid`, `current_pet_id` FROM `characters` WHERE `current_pet_id` IS NOT NULL;

ALTER TABLE `characters`
  DROP FOREIGN KEY `fk__characters__pet_info`,
  DROP COLUMN `current_pet_id`;
