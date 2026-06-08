DELETE
  `t1`
FROM
  `spell_ranks` AS `t1`
  LEFT JOIN `dbc_spell` AS `t2`
    ON `t1`.`first_spell_id` = `t2`.`id`
WHERE
  `t2`.`id` IS NULL;

DELETE
  `t1`
FROM
  `spell_ranks` AS `t1`
  LEFT JOIN `dbc_spell` AS `t2`
    ON `t1`.`spell_id` = `t2`.`id`
WHERE
  `t2`.`id` IS NULL;

ALTER TABLE
  `spell_ranks`
ADD CONSTRAINT
  `fk__spell_ranks__dbc_spell__first_spell_id`
    FOREIGN KEY (`first_spell_id`) REFERENCES `dbc_spell`(`id`),
ADD CONSTRAINT
  `fk__spell_ranks__dbc_spell__spell_id`
    FOREIGN KEY (`spell_id`) REFERENCES `dbc_spell`(`id`);
