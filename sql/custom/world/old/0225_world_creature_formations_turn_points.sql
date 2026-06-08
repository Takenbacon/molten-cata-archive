DROP TABLE IF EXISTS `creature_formations_turn_points`;
CREATE TABLE `creature_formations_turn_points` (
  `leaderGUID` int(10) unsigned NOT NULL,
  `wp_id` tinyint(3) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`leaderGUID`,`wp_id`),
  CONSTRAINT `fk__creature_formations_turn_points__creature` FOREIGN KEY (`leaderGUID`) REFERENCES `creature` (`guid`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;