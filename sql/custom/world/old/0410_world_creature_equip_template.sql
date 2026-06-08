UPDATE
  `creature` AS `t1`
  JOIN `creature_equip_template` AS `t2`
    ON `t1`.`id` = `t2`.`entry`
  JOIN `creature_equip_template` AS `t3`
    ON `t2`.`entry` = `t3`.`entry`
SET
  `t1`.`equipment_id` = 1
WHERE
  `t2`.`id` > `t3`.`id`
  AND `t2`.`itemEntry1` = `t3`.`itemEntry1`
  AND `t2`.`itemEntry2` = `t3`.`itemEntry2`
  AND `t2`.`itemEntry3` = `t3`.`itemEntry3`;

DELETE
  `t1`
FROM
  `creature_equip_template` AS `t1`
  JOIN `creature_equip_template` AS `t2`
    ON `t1`.`entry` = `t2`.`entry`
WHERE
  `t1`.`id` > `t2`.`id`
  AND `t1`.`itemEntry1` = `t2`.`itemEntry1`
  AND `t1`.`itemEntry2` = `t2`.`itemEntry2`
  AND `t1`.`itemEntry3` = `t2`.`itemEntry3`;

DELETE FROM
  `creature_equip_template`
WHERE
  `itemEntry1` = 0
  AND `itemEntry2` = 0
  AND `itemEntry3` = 0;

DELETE
  `t1`
FROM
  `creature_equip_template` AS `t1`
  LEFT JOIN `creature_template` AS `t2`
    ON `t1`.`entry` = `t2`.`entry`
WHERE
  `t2`.`entry` IS NULL;

ALTER TABLE
  `creature_equip_template`
ADD CONSTRAINT
  `fk__creature_equip_template__creature_template`
    FOREIGN KEY (`entry`) REFERENCES `creature_template`(`entry`);
