DELETE
  `t1`
FROM
  `spell_bonus_data` AS `t1`
  LEFT JOIN `dbc_spell` AS `t2`
    ON `t1`.`entry` = `t2`.`id`
WHERE
  `t2`.`id` IS NULL;

ALTER TABLE
  `spell_bonus_data`
MODIFY COLUMN
  `entry` INT UNSIGNED NOT NULL,
ADD CONSTRAINT
  `fk__spell_bonus_data__dbc_spell`
    FOREIGN KEY (`entry`) REFERENCES `dbc_spell`(`id`);
