DROP TABLE IF EXISTS `player_factionchange_rewarded_racials`;
CREATE TABLE `player_factionchange_rewarded_racials` (
  `race` TINYINT UNSIGNED NOT NULL,
  `spell` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`race`, `spell`),
  CONSTRAINT `fk__player_factionchange_rewarded_racials__dbc_spell`
    FOREIGN KEY (`spell`) REFERENCES `dbc_spell`(`id`)
) ENGINE = INNODB ROW_FORMAT = DYNAMIC;

INSERT INTO `player_factionchange_rewarded_racials` (`race`, `spell`)
VALUES
  (9,  69046),  (22, 68976),  (22, 68992),  (22, 94293),  (22, 68978),  (22, 87840),  (22, 68996),  (22, 68975);
