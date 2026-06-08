DROP TABLE IF EXISTS `creature_template_currency`;
CREATE TABLE `creature_template_currency` (
  `entry` mediumint(8) unsigned NOT NULL,
  `currencyId` mediumint(8) unsigned NOT NULL,
  `currencyCount` mediumint(8) unsigned NOT NULL,
  PRIMARY KEY (`entry`,`currencyId`),
  CONSTRAINT `fk__creature_template_currency__creature_template` FOREIGN KEY (`entry`) REFERENCES `creature_template` (`entry`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;

INSERT INTO `creature_template_currency` (`entry`, `currencyId`, `currencyCount`)
SELECT `entry`, `currencyId`, `currencyCount` FROM `creature_template` WHERE `currencyId` > 0;

ALTER TABLE `creature_template` DROP COLUMN `currencyId`;
ALTER TABLE `creature_template` DROP COLUMN `currencyCount`;