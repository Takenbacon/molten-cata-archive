DELETE
  `t1`
FROM
  `achievement_reward` AS `t1`
  LEFT JOIN `achievement_template` AS `t2`
    ON `t1`.`entry` = `t2`.`id`
WHERE
  `t2`.`id` IS NULL;

DELETE
  `t1`
FROM
  `achievement_reward` AS `t1`
  LEFT JOIN `item_template` AS `t2`
    ON `t1`.`item` = `t2`.`entry`
WHERE
  `t1`.`item` <> 0
  AND `t2`.`entry` IS NULL;

DELETE
  `t1`
FROM
  `achievement_reward` AS `t1`
  LEFT JOIN `creature_template` AS `t2`
    ON `t1`.`sender` = `t2`.`entry`
WHERE
  `t1`.`sender` <> 0
  AND `t2`.`entry` IS NULL;

ALTER TABLE
  `achievement_reward`
MODIFY COLUMN
  `entry` INT UNSIGNED NOT NULL,
MODIFY COLUMN
  `item` MEDIUMINT UNSIGNED DEFAULT NULL,
MODIFY COLUMN
  `sender` MEDIUMINT UNSIGNED DEFAULT NULL;

UPDATE
  `achievement_reward`
SET
  `item` = NULL
WHERE
  `item` = 0;

UPDATE
  `achievement_reward`
SET
  `sender` = NULL
WHERE
  `sender` = 0;

ALTER TABLE
  `achievement_reward`
ADD CONSTRAINT
  `fk__achievement_reward__achievement_template`
    FOREIGN KEY (`entry`) REFERENCES `achievement_template`(`id`),
ADD CONSTRAINT
  `fk__achievement_reward__item_template`
    FOREIGN KEY (`item`) REFERENCES `item_template`(`entry`),
ADD CONSTRAINT
  `fk__achievement_reward__creature_template`
    FOREIGN KEY (`sender`) REFERENCES `creature_template`(`entry`);
