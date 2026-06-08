DROP TABLE IF EXISTS `spell_enchant_proc_data_new`;
CREATE TABLE `spell_enchant_proc_data_new` (
  `entry` INT UNSIGNED NOT NULL,
  `customChance` INT UNSIGNED NOT NULL DEFAULT 0,
  `PPMChance` FLOAT UNSIGNED NOT NULL DEFAULT 0,
  `procEx` INT UNSIGNED NOT NULL DEFAULT 0,
  PRIMARY KEY (`entry`)
) ENGINE=INNODB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC COMMENT='Spell enchant proc data';

INSERT IGNORE INTO
  `spell_enchant_proc_data_new`
SELECT
  `entry`, `customChance`, `PPMChance`, `procEx`
FROM
  `spell_enchant_proc_data`;

DROP TABLE `spell_enchant_proc_data`;
RENAME TABLE `spell_enchant_proc_data_new` TO `spell_enchant_proc_data`;

DELETE
  `t1`
FROM
  `spell_enchant_proc_data` AS `t1`
  LEFT JOIN `dbc_spell_item_enchantment` AS `t2`
    ON `t1`.`entry` = `t2`.`id`
WHERE
  `t2`.`id` IS NULL;

ALTER TABLE
  `spell_enchant_proc_data`
ADD CONSTRAINT
  `fk__spell_enchant_proc_data__dbc_spell_item_enchantment`
    FOREIGN KEY (`entry`) REFERENCES `dbc_spell_item_enchantment`(`id`);
