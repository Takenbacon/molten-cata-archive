-- -----------------------------------------------------------------------------
-- pool_creature
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `pool_creature` AS `t1`
  LEFT JOIN `pool_template` AS `t2`
    ON `t1`.`pool_entry` = `t2`.`entry`
WHERE
  `t2`.`entry` IS NULL;

DELETE
  `t1`
FROM
  `pool_creature` AS `t1`
  LEFT JOIN `creature` AS `t2`
    ON `t1`.`guid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

ALTER TABLE
  `pool_creature`
MODIFY COLUMN
  `guid` INT UNSIGNED NOT NULL,
MODIFY COLUMN
  `pool_entry` MEDIUMINT UNSIGNED NOT NULL,
ADD CONSTRAINT
  `fk__pool_creature__creature`
    FOREIGN KEY (`guid`) REFERENCES `creature`(`guid`),
ADD CONSTRAINT
  `fk__pool_creature__pool_template`
    FOREIGN KEY (`pool_entry`) REFERENCES `pool_template`(`entry`);

-- -----------------------------------------------------------------------------
-- pool_gameobject
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `pool_gameobject` AS `t1`
  LEFT JOIN `pool_template` AS `t2`
    ON `t1`.`pool_entry` = `t2`.`entry`
WHERE
  `t2`.`entry` IS NULL;

DELETE
  `t1`
FROM
  `pool_gameobject` AS `t1`
  LEFT JOIN `gameobject` AS `t2`
    ON `t1`.`guid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

ALTER TABLE
  `pool_gameobject`
MODIFY COLUMN
  `guid` INT UNSIGNED NOT NULL,
MODIFY COLUMN
  `pool_entry` MEDIUMINT UNSIGNED NOT NULL,
ADD CONSTRAINT
  `fk__pool_gameobject__gameobject`
    FOREIGN KEY (`guid`) REFERENCES `gameobject`(`guid`),
ADD CONSTRAINT
  `fk__pool_gameobject__pool_template`
    FOREIGN KEY (`pool_entry`) REFERENCES `pool_template`(`entry`);

-- -----------------------------------------------------------------------------
-- pool_pool
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `pool_pool` AS `t1`
  LEFT JOIN `pool_template` AS `t2`
    ON `t1`.`pool_id` = `t2`.`entry`
WHERE
  `t2`.`entry` IS NULL;

DELETE
  `t1`
FROM
  `pool_pool` AS `t1`
  LEFT JOIN `pool_template` AS `t2`
    ON `t1`.`mother_pool` = `t2`.`entry`
WHERE
  `t2`.`entry` IS NULL;

ALTER TABLE
  `pool_pool`
MODIFY COLUMN
  `pool_id` MEDIUMINT UNSIGNED NOT NULL,
MODIFY COLUMN
  `mother_pool` MEDIUMINT UNSIGNED NOT NULL,
ADD CONSTRAINT
  `fk__pool_pool__pool_template__pool_id`
    FOREIGN KEY (`pool_id`) REFERENCES `pool_template`(`entry`),
ADD CONSTRAINT
  `fk__pool_pool__pool_template__mother_pool`
    FOREIGN KEY (`mother_pool`) REFERENCES `pool_template`(`entry`);

-- -----------------------------------------------------------------------------
-- pool_quest
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `pool_quest` AS `t1`
  LEFT JOIN `pool_template` AS `t2`
    ON `t1`.`pool_entry` = `t2`.`entry`
WHERE
  `t2`.`entry` IS NULL;

DELETE
  `t1`
FROM
  `pool_quest` AS `t1`
  LEFT JOIN `quest_template` AS `t2`
    ON `t1`.`entry` = `t2`.`Id`
WHERE
  `t2`.`Id` IS NULL;

ALTER TABLE
  `pool_quest`
MODIFY COLUMN
  `entry` MEDIUMINT UNSIGNED NOT NULL,
MODIFY COLUMN
  `pool_entry` MEDIUMINT UNSIGNED NOT NULL,
ADD CONSTRAINT
  `fk__pool_quest__quest_template`
    FOREIGN KEY (`entry`) REFERENCES `quest_template`(`Id`),
ADD CONSTRAINT
  `fk__pool_quest__pool_template`
    FOREIGN KEY (`pool_entry`) REFERENCES `pool_template`(`entry`);
