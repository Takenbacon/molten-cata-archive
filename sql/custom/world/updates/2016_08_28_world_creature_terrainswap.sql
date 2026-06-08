CREATE TABLE `creature_terrainswap` (
  `guid` int(10) unsigned NOT NULL,
  `terrainswap` int(10) unsigned NOT NULL,
  PRIMARY KEY (`guid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

CREATE TABLE `creature_template_terrainswap` (
  `entry` int(10) unsigned NOT NULL,
  `terrainswap` int(10) unsigned NOT NULL,
  PRIMARY KEY (`entry`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
