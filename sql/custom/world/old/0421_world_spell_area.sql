DELETE
  `t1`
FROM
  `spell_area` AS `t1`
  LEFT JOIN `dbc_spell` AS `t2`
    ON `t1`.`spell` = `t2`.`id`
WHERE
  `t2`.`id` IS NULL;

ALTER TABLE
  `spell_area`
MODIFY COLUMN
  `spell` INT UNSIGNED NOT NULL,
ADD CONSTRAINT
  `fk__spell_area__dbc_spell`
    FOREIGN KEY (`spell`) REFERENCES `dbc_spell`(`id`);
