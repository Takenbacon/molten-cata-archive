-- [SQL] [Internal] Added primary and foreign keys to spell_scripts which had duplicate entries
DROP TABLE IF EXISTS `spell_scripts_new`;
CREATE TABLE `spell_scripts_new` (
  `id` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `effIndex` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `delay` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `command` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `datalong` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `datalong2` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `dataint` INT(11) NOT NULL DEFAULT '0',
  `x` FLOAT NOT NULL DEFAULT '0',
  `y` FLOAT NOT NULL DEFAULT '0',
  `z` FLOAT NOT NULL DEFAULT '0',
  `o` FLOAT NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`effIndex`,`delay`,`command`,`datalong`,`datalong2`,`dataint`,`x`,`y`,`z`,`o`)
) ENGINE=INNODB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;

INSERT IGNORE INTO
  `spell_scripts_new`
SELECT
  `id`,`effIndex`,`delay`,`command`,`datalong`,`datalong2`,`dataint`,`x`,`y`,`z`,`o`
FROM
  `spell_scripts`;

DROP TABLE IF EXISTS `spell_scripts`;
RENAME TABLE `spell_scripts_new` TO `spell_scripts`;

DELETE `t1`
FROM `spell_scripts` AS `t1`
LEFT JOIN `dbc_spell` AS `t2`
ON `t1`.`id` = `t2`.`id`
WHERE `t2`.`id` IS NULL;

ALTER TABLE `spell_scripts`
  ADD CONSTRAINT `fk__spell_scripts__dbc_spell`
    FOREIGN KEY (`id`) REFERENCES `dbc_spell`(`id`)
    ON DELETE CASCADE ON UPDATE RESTRICT;