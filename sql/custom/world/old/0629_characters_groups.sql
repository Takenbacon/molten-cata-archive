-- -----------------------------------------------------------------------------
-- groups
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `groups` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`leaderGuid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

ALTER TABLE
  `groups`
ADD CONSTRAINT
  `fk__groups__characters`
    FOREIGN KEY (`leaderGuid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- group_member
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `group_member` AS `t1`
  LEFT JOIN `groups` AS `t2`
    ON `t1`.`guid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

DELETE
  `t1`
FROM
  `group_member` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`memberGuid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

ALTER TABLE
  `group_member`
ADD CONSTRAINT
  `fk__group_member__groups`
    FOREIGN KEY (`guid`) REFERENCES `groups`(`guid`)
    ON DELETE CASCADE,
ADD CONSTRAINT
  `fk__group_member__characters`
    FOREIGN KEY (`memberGuid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- group_instance
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `group_instance` AS `t1`
  LEFT JOIN `groups` AS `t2`
    ON `t1`.`guid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

ALTER TABLE
  `group_instance`
ADD CONSTRAINT
  `fk__group_instance__groups`
    FOREIGN KEY (`guid`) REFERENCES `groups`(`guid`)
    ON DELETE CASCADE;
