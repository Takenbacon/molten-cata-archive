DROP TABLE IF EXISTS `temp_void_storage_fix`;
CREATE TEMPORARY TABLE `temp_void_storage_fix` (
  `item_guid` INT UNSIGNED NOT NULL,
  `player_guid` INT UNSIGNED NOT NULL,
  `item_entry` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`item_guid`)
) ENGINE = INNODB DEFAULT CHARSET = utf8; 

INSERT INTO
  `temp_void_storage_fix` (`item_guid`, `player_guid`, `item_entry`)
SELECT
  `t1`.`item_guid`, `t1`.`playerGuid`, `t1`.`itemEntry`
FROM
  `character_void_storage` AS `t1`
JOIN
  `character_void_storage` AS `t2`
    ON `t1`.`playerGuid` = `t2`.`playerGuid`
WHERE
  `t1`.`item_guid` > `t2`.`item_guid`
  AND `t1`.`slot` = `t2`.`slot`;

INSERT INTO
  `mailbox_queue` (`receiver`, `item1`, `itemcount1`)
SELECT
  `player_guid`, `item_entry`, 1
FROM
  `temp_void_storage_fix`;

DELETE
  `t1`
FROM
  `character_void_storage` AS `t1`
JOIN
  `temp_void_storage_fix` AS `t2`
    ON `t1`.`item_guid` = `t2`.`item_guid`;

DROP TABLE `temp_void_storage_fix`;
