-- -----------------------------------------------------------------------------
-- corpse
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `corpse` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`guid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

ALTER TABLE
  `corpse`
ADD CONSTRAINT
  `fk__corpse__characters`
    FOREIGN KEY (`guid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;
