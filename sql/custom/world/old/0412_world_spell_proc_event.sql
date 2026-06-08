DELETE
  `t1`
FROM
  `spell_proc_event` AS `t1`
  LEFT JOIN `dbc_spell` AS `t2`
    ON `t1`.`entry` = `t2`.`id`
WHERE
  `t2`.`id` IS NULL;

ALTER TABLE
  `spell_proc_event`
MODIFY COLUMN
  `entry` INT UNSIGNED NOT NULL,
ADD CONSTRAINT
  `fk__spell_proc_event__dbc_spell`
    FOREIGN KEY (`entry`) REFERENCES `dbc_spell`(`id`);
