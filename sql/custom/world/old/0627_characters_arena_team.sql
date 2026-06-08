-- -----------------------------------------------------------------------------
-- arena_team
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `arena_team` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`captainGuid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

ALTER TABLE
  `arena_team`
ADD CONSTRAINT
  `fk__arena_team__characters`
    FOREIGN KEY (`captainGuid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;

-- -----------------------------------------------------------------------------
-- arena_team_member
-- -----------------------------------------------------------------------------

DELETE
  `t1`
FROM
  `arena_team_member` AS `t1`
  LEFT JOIN `characters` AS `t2`
    ON `t1`.`guid` = `t2`.`guid`
WHERE
  `t2`.`guid` IS NULL;

DELETE
  `t1`
FROM
  `arena_team_member` AS `t1`
  LEFT JOIN `arena_team` AS `t2`
    ON `t1`.`arenaTeamId` = `t2`.`arenaTeamId`
WHERE
  `t2`.`arenaTeamId` IS NULL;

ALTER TABLE
  `arena_team_member`
ADD CONSTRAINT
  `fk__arena_team_member__arena_team`
    FOREIGN KEY (`arenaTeamId`) REFERENCES `arena_team`(`arenaTeamId`)
    ON DELETE CASCADE,
ADD CONSTRAINT
  `fk__arena_team_member__characters`
    FOREIGN KEY (`guid`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE;
