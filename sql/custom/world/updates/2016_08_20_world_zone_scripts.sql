DROP TABLE IF EXISTS `worldzonescript_template`;
CREATE TABLE `worldzonescript_template` (
  `zoneId` int(10) unsigned NOT NULL,
  `ScriptName` char(64) NOT NULL DEFAULT '',
  `comment` text,
  PRIMARY KEY (`zoneId`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
