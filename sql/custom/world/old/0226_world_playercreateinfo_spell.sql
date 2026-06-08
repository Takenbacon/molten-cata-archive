DROP TABLE IF EXISTS `playercreateinfo_spell_new`;
CREATE TABLE `playercreateinfo_spell_new` (
  `spell` INT UNSIGNED NOT NULL,
  `racemask` INT UNSIGNED NOT NULL,
  `classmask` INT UNSIGNED NOT NULL,
  `note` VARCHAR(100) DEFAULT NULL,
  PRIMARY KEY (`spell`)
) ENGINE=INNODB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;

INSERT INTO
  `playercreateinfo_spell_new`
SELECT
  `Spell`,
  BIT_OR(CASE WHEN `race` > 0 THEN 1 << (`race` - 1) ELSE 0 END),
  BIT_OR(CASE WHEN `class` > 0 THEN 1 << (`class` - 1) ELSE 0 END),
  `Note`
FROM
  `playercreateinfo_spell`
GROUP BY
  `Spell`;

DROP TABLE `playercreateinfo_spell`;
RENAME TABLE `playercreateinfo_spell_new` TO `playercreateinfo_spell`;

DELETE `t1`
  FROM `playercreateinfo_spell` AS `t1`
  LEFT JOIN `dbc_spell` AS `t2`
  ON `t1`.`spell` = `t2`.`id`
  WHERE `t2`.`id` IS NULL;

ALTER TABLE `playercreateinfo_spell`
  ADD CONSTRAINT `fk__playercreateinfo_spell__dbc_spell`
    FOREIGN KEY (`spell`) REFERENCES `dbc_spell`(`id`);

DROP TABLE IF EXISTS `playercreateinfo_spell_custom_new`;
CREATE TABLE `playercreateinfo_spell_custom_new` (
  `spell` INT UNSIGNED NOT NULL,
  `racemask` INT UNSIGNED NOT NULL,
  `classmask` INT UNSIGNED NOT NULL,
  `note` VARCHAR(100) DEFAULT NULL,
  PRIMARY KEY (`spell`)
) ENGINE=INNODB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;

INSERT INTO
  `playercreateinfo_spell_custom_new`
SELECT
  `Spell`,
  BIT_OR(CASE WHEN `race` > 0 THEN 1 << (`race` - 1) ELSE 0 END),
  BIT_OR(CASE WHEN `class` > 0 THEN 1 << (`class` - 1) ELSE 0 END),
  `Note`
FROM
  `playercreateinfo_spell_custom`
GROUP BY
  `Spell`;

DROP TABLE `playercreateinfo_spell_custom`;
RENAME TABLE `playercreateinfo_spell_custom_new` TO `playercreateinfo_spell_custom`;

DELETE `t1`
  FROM `playercreateinfo_spell_custom` AS `t1`
  LEFT JOIN `dbc_spell` AS `t2`
  ON `t1`.`spell` = `t2`.`id`
  WHERE `t2`.`id` IS NULL;

ALTER TABLE `playercreateinfo_spell_custom`
  ADD CONSTRAINT `fk__playercreateinfo_spell_custom__dbc_spell`
    FOREIGN KEY (`spell`) REFERENCES `dbc_spell`(`id`);
