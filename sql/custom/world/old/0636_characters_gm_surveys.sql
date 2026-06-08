DROP TABLE `gm_subsurveys`;
DROP TABLE `gm_surveys`;

CREATE TABLE `gm_surveys` (
  `id` INT UNSIGNED NOT NULL,
  `submitter` INT UNSIGNED NOT NULL,
  `createTime` INT UNSIGNED NOT NULL,
  `comment` TEXT DEFAULT NULL,
  PRIMARY KEY (`id`),
  CONSTRAINT `fk__gm_surveys__characters`
    FOREIGN KEY (`submitter`) REFERENCES `characters`(`guid`)
    ON DELETE CASCADE
) ENGINE=INNODB DEFAULT CHARSET=UTF8 ROW_FORMAT=DYNAMIC;

CREATE TABLE `gm_subsurveys` (
  `surveyid` INT UNSIGNED NOT NULL,
  `subsurveyid` INT UNSIGNED NOT NULL,
  `rank` TINYINT UNSIGNED NOT NULL,
  `comment` TEXT DEFAULT NULL,
  PRIMARY KEY (`surveyid`, `subsurveyid`),
  CONSTRAINT `fk__gm_subsurveys__gm_surveys`
    FOREIGN KEY (`surveyid`) REFERENCES `gm_surveys`(`id`)
    ON DELETE CASCADE  
) ENGINE=INNODB DEFAULT CHARSET=UTF8 ROW_FORMAT=DYNAMIC;
