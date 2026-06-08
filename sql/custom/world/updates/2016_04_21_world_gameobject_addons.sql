SET FOREIGN_KEY_CHECKS=0;

DROP TABLE IF EXISTS `gameobject_template_addon`;
CREATE TABLE `gameobject_template_addon` (
  `entry` mediumint(8) unsigned NOT NULL,
  `invisibilityType` tinyint(3) unsigned NOT NULL DEFAULT '0',
  `invisibilityValue` int(10) unsigned NOT NULL DEFAULT '0',
  `mingold` mediumint(8) NOT NULL DEFAULT '0',
  `maxgold` mediumint(8) NOT NULL DEFAULT '0',
  PRIMARY KEY (`entry`),
  CONSTRAINT `fk__gameobject_template_addon__gameobject_template` FOREIGN KEY (`entry`) REFERENCES `gameobject_template` (`entry`) ON UPDATE CASCADE ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

DROP TABLE IF EXISTS `gameobject_addon`;
CREATE TABLE `gameobject_addon` (
  `guid` int(10) unsigned NOT NULL,
  `invisibilityType` tinyint(3) unsigned NOT NULL DEFAULT '0',
  `invisibilityValue` int(10) unsigned NOT NULL DEFAULT '0',
  `mingold` mediumint(8) NOT NULL DEFAULT '0',
  `maxgold` mediumint(8) NOT NULL DEFAULT '0',
  PRIMARY KEY (`guid`),
  CONSTRAINT `fk__gameobject_addon__gameobject` FOREIGN KEY (`guid`) REFERENCES `gameobject` (`guid`) ON UPDATE CASCADE ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

SET FOREIGN_KEY_CHECKS=1;