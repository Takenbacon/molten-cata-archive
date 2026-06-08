DROP TABLE IF EXISTS `waypoint_spline_data`;
CREATE TABLE `waypoint_spline_data` (
  `c_entry` INT UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Creature entry',
  `path_id` TINYINT UNSIGNED NOT NULL DEFAULT '0',
  `wp_id` TINYINT UNSIGNED NOT NULL DEFAULT '0',
  `position_x` float NOT NULL DEFAULT '0',
  `position_y` float NOT NULL DEFAULT '0',
  `position_z` float NOT NULL DEFAULT '0',
  PRIMARY KEY (`c_entry`,`path_id`,`wp_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;
