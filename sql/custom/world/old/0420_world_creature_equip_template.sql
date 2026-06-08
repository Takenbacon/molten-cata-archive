ALTER TABLE
  `creature_equip_template`
MODIFY COLUMN
  `itemEntry1` MEDIUMINT UNSIGNED DEFAULT NULL,
MODIFY COLUMN
  `itemEntry2` MEDIUMINT UNSIGNED DEFAULT NULL,
MODIFY COLUMN
  `itemEntry3` MEDIUMINT UNSIGNED DEFAULT NULL;

UPDATE
  `creature_equip_template` AS `t1`
  LEFT JOIN `dbc_item` AS `t2`
    ON `t1`.`itemEntry1` = `t2`.`id`
SET
  `t1`.`itemEntry1` = NULL
WHERE
  `t1`.`itemEntry1` <> 0
  AND `t2`.`id` IS NULL;

UPDATE
  `creature_equip_template` AS `t1`
  LEFT JOIN `dbc_item` AS `t2`
    ON `t1`.`itemEntry2` = `t2`.`id`
SET
  `t1`.`itemEntry2` = NULL
WHERE
  `t1`.`itemEntry2` <> 0
  AND `t2`.`id` IS NULL;

UPDATE
  `creature_equip_template` AS `t1`
  LEFT JOIN `dbc_item` AS `t2`
    ON `t1`.`itemEntry3` = `t2`.`id`
SET
  `t1`.`itemEntry3` = NULL
WHERE
  `t1`.`itemEntry3` <> 0
  AND `t2`.`id` IS NULL;

UPDATE
  `creature_equip_template`
SET
  `itemEntry1` = NULL
WHERE
  `itemEntry1` = 0;

UPDATE
  `creature_equip_template`
SET
  `itemEntry2` = NULL
WHERE
  `itemEntry2` = 0;

UPDATE
  `creature_equip_template`
SET
  `itemEntry3` = NULL
WHERE
  `itemEntry3` = 0;

ALTER TABLE
  `creature_equip_template`
ADD CONSTRAINT
  `fk__creature_equip_template__dbc_item__itemEntry1`
    FOREIGN KEY (`itemEntry1`) REFERENCES `dbc_item`(`id`),
ADD CONSTRAINT
  `fk__creature_equip_template__dbc_item__itemEntry2`
    FOREIGN KEY (`itemEntry2`) REFERENCES `dbc_item`(`id`),
ADD CONSTRAINT
  `fk__creature_equip_template__dbc_item__itemEntry3`
    FOREIGN KEY (`itemEntry3`) REFERENCES `dbc_item`(`id`);
