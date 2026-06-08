DROP TABLE IF EXISTS `character_rated_bg_stats`;
CREATE TABLE IF NOT EXISTS `character_rated_bg_stats` (
  `guid` int(10) unsigned NOT NULL,
  `personalRating` int(10) unsigned NOT NULL,
  `matchmakerRating` int(10) unsigned NOT NULL,
  `totalGames` int(10) unsigned NOT NULL,
  `wonGames` int(10) unsigned NOT NULL,
  PRIMARY KEY (`guid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
