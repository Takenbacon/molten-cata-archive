DROP TABLE IF EXISTS `creature_script_names`;
CREATE TABLE `creature_script_names` (
  `guid` int(10) unsigned NOT NULL,
  `ScriptName` char(64) NOT NULL DEFAULT '',
  PRIMARY KEY (`guid`),
  CONSTRAINT `fk__creature_scriptname__creature` FOREIGN KEY (`guid`) REFERENCES `creature` (`guid`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;