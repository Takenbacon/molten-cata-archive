-- -----------------------------------------------------------------------------
-- guild
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`leaderguid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

ALTER TABLE
  `guild`
ADD CONSTRAINT
  `fk__guild__characters`
    FOREIGN KEY (`leaderguid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_achievement
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_achievement` AS `t1`
  LEFT JOIN `guild` AS `t2`
    ON `t1`.`guildid` = `t2`.`guildid`
WHERE
  `t2`.`guildid` IS NULL;

ALTER TABLE
  `guild_achievement`
ADD CONSTRAINT
  `fk__guild_achievement__guild`
    FOREIGN KEY (`guildid`) REFERENCES `guild`(`guildid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_achievement_progress
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_achievement_progress` AS `t1`
  LEFT JOIN `guild` AS `t2`
    ON `t1`.`guildid` = `t2`.`guildid`
WHERE
  `t2`.`guildid` IS NULL;

ALTER TABLE
  `guild_achievement_progress`
ADD CONSTRAINT
  `fk__guild_achievement_progress__guild`
    FOREIGN KEY (`guildid`) REFERENCES `guild`(`guildid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_bank_eventlog
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_bank_eventlog` AS `t1`
  LEFT JOIN `guild` AS `t2`
    ON `t1`.`guildid` = `t2`.`guildid`
WHERE
  `t2`.`guildid` IS NULL;

ALTER TABLE
  `guild_bank_eventlog`
ADD CONSTRAINT
  `fk__guild_bank_eventlog__guild`
    FOREIGN KEY (`guildid`) REFERENCES `guild`(`guildid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_bank_item
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_bank_item` AS `t1`
  LEFT JOIN `guild` AS `t2`
    ON `t1`.`guildid` = `t2`.`guildid`
WHERE
  `t2`.`guildid` IS NULL;

ALTER TABLE
  `guild_bank_item`
ADD CONSTRAINT
  `fk__guild_bank_item__guild`
    FOREIGN KEY (`guildid`) REFERENCES `guild`(`guildid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_bank_right
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_bank_right` AS `t1`
  LEFT JOIN `guild` AS `t2`
    ON `t1`.`guildid` = `t2`.`guildid`
WHERE
  `t2`.`guildid` IS NULL;

ALTER TABLE
  `guild_bank_right`
DROP INDEX
  `guildid_key`,
ADD CONSTRAINT
  `fk__guild_bank_right__guild`
    FOREIGN KEY (`guildid`) REFERENCES `guild`(`guildid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_bank_tab
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_bank_tab` AS `t1`
  LEFT JOIN `guild` AS `t2`
    ON	`t1`.`guildid` = `t2`.`guildid`
WHERE
  `t2`.`guildid` IS NULL;

ALTER TABLE
  `guild_bank_tab`
DROP INDEX
  `guildid_key`,
ADD CONSTRAINT
  `fk__guild_bank_tab__guild`
    FOREIGN KEY (`guildid`) REFERENCES `guild`(`guildid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_eventlog
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_eventlog` AS `t1`
  LEFT JOIN `guild` AS `t2`
    ON `t1`.`guildid` = `t2`.`guildid`
WHERE
  `t2`.`guildid` IS NULL;

ALTER TABLE
  `guild_eventlog`
MODIFY COLUMN
  `PlayerGuid1` INT UNSIGNED DEFAULT NULL COMMENT 'Player 1',
MODIFY COLUMN
  `PlayerGuid2` INT UNSIGNED DEFAULT NULL COMMENT 'Player 2';

UPDATE
  `guild_eventlog`
SET
  `PlayerGuid1` = NULL
WHERE
  `PlayerGuid1` = 0;

UPDATE
  `guild_eventlog`
SET
  `PlayerGuid2` = NULL
WHERE
  `PlayerGuid2` = 0;

DELETE
  `t1`
FROM
  `guild_eventlog` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`PlayerGuid1` = `t2`.`guid`
WHERE
  `t1`.`PlayerGuid1` IS NOT NULL
  AND `t2`.`guid` IS NULL;

DELETE
  `t1`
FROM
  `guild_eventlog` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`PlayerGuid2` = `t2`.`guid`
WHERE
  `t1`.`PlayerGuid2` IS NOT NULL
  AND `t2`.`guid` IS NULL;

ALTER TABLE
  `guild_eventlog`
ADD CONSTRAINT
  `fk__guild_eventlog__guild`
    FOREIGN KEY (`guildid`) REFERENCES `guild`(`guildid`)
    ON DELETE CASCADE,
ADD CONSTRAINT
  `fk__guild_eventlog_Player1__characters`
    FOREIGN KEY (`PlayerGuid1`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE,
ADD CONSTRAINT
  `fk__guild_eventlog_Player2__characters`
    FOREIGN KEY (`PlayerGuid2`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_finder_applicant
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_finder_applicant` AS `t1`
  LEFT JOIN `guild` AS `t2`
    ON `t1`.`guildId` = `t2`.`guildid`
WHERE
  `t2`.`guildid` IS NULL;

DELETE
  `t1`
FROM
  `guild_finder_applicant` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`playerGuid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

ALTER TABLE
  `guild_finder_applicant`
DROP KEY
  `guildId`,
MODIFY COLUMN
  `guildId` INT UNSIGNED NOT NULL,
MODIFY COLUMN
  `playerGuid` INT UNSIGNED NOT NULL,
ADD PRIMARY KEY
  (`guildid`, `playerGuid`),
ADD CONSTRAINT
  `fk__guild_finder_applicant__guild`
    FOREIGN KEY (`guildId`) REFERENCES `guild`(`guildid`)
    ON DELETE CASCADE,
ADD CONSTRAINT
  `fk__guild_finder_applicant__characters`
    FOREIGN KEY (`playerGuid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_finder_guild_settings
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_finder_guild_settings` AS `t1`
  LEFT JOIN `guild` AS `t2`
    ON `t1`.`guildId` = `t2`.`guildid`
WHERE
  `t2`.`guildid` IS NULL;

ALTER TABLE
  `guild_finder_guild_settings`
ADD CONSTRAINT
  `fk__guild_finder_guild_settings__guild`
    FOREIGN KEY (`guildId`) REFERENCES `guild`(`guildid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_member
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_member` AS `t1`
  LEFT JOIN `guild` AS `t2`
    ON `t1`.`guildid` = `t2`.`guildid`
WHERE
  `t2`.`guildid` IS NULL;

DELETE
  `t1`
FROM
  `guild_member` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`guid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

ALTER TABLE
  `guild_member`
DROP INDEX
  `guid_key`,
DROP INDEX
  `guildid_key`,
ADD PRIMARY KEY
  (`guid`),
ADD CONSTRAINT
  `fk__guild_member__guild`
    FOREIGN KEY (`guildid`) REFERENCES `guild`(`guildid`)
    ON DELETE CASCADE,
ADD CONSTRAINT
  `fk__guild_member__characters`
    FOREIGN KEY (`guid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_member_weekly
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_member_weekly` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`guid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

ALTER TABLE
  `guild_member_weekly`
ADD CONSTRAINT
  `fk__guild_member_weekly__characters`
    FOREIGN KEY (`guid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_member_withdraw
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_member_withdraw` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`guid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

ALTER TABLE
  `guild_member_withdraw`
ADD CONSTRAINT
  `fk__guild_member_withdraw__characters`
    FOREIGN KEY (`guid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_newslog
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_newslog` AS `t1`
  LEFT JOIN `guild` AS `t2`
    ON `t1`.`guildid` = `t2`.`guildid`
WHERE
  `t2`.`guildid` IS NULL;

ALTER TABLE
  `guild_newslog`
MODIFY COLUMN
  `playerGuid` INT UNSIGNED DEFAULT NULL;

UPDATE
  `guild_newslog`
SET
  `playerGuid` = NULL
WHERE
  `playerGuid` = 0;

DELETE
  `t1`
FROM
  `guild_newslog` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`playerGuid` = `t2`.`guid`
WHERE
  `t1`.`playerGuid` IS NOT NULL
  AND `t2`.`guid` IS NULL;

ALTER TABLE
  `guild_newslog`
ADD CONSTRAINT
  `fk__guild_newslog__guild`
    FOREIGN KEY (`guildid`) REFERENCES `guild`(`guildid`)
    ON DELETE CASCADE,
ADD CONSTRAINT
  `fk__guild_newslog__characters`
    FOREIGN KEY (`playerGuid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- guild_rank
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `guild_rank` AS `t1`
  LEFT JOIN `guild` AS `t2`
    ON `t1`.`guildid` = `t2`.`guildid`
WHERE
  `t2`.`guildid` IS NULL;

ALTER TABLE
  `guild_rank`
ADD CONSTRAINT
  `fk__guild_rank__guild`
    FOREIGN KEY (`guildid`) REFERENCES `guild`(`guildid`)
    ON DELETE CASCADE;
