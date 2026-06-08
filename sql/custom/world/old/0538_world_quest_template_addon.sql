DROP TABLE IF EXISTS `quest_template_addon`;
CREATE TABLE `quest_template_addon` (
  `Id` mediumint(8) NOT NULL,
  `RequiredNpcOrGo1` mediumint(8) NOT NULL DEFAULT '0',
  `RequiredNpcOrGo2` mediumint(8) NOT NULL DEFAULT '0',
  `RequiredNpcOrGo3` mediumint(8) NOT NULL DEFAULT '0',
  `RequiredNpcOrGo4` mediumint(8) NOT NULL DEFAULT '0',
  `RequiredNpcOrGoCount1` smallint(5) NOT NULL DEFAULT '0',
  `RequiredNpcOrGoCount2` smallint(5) NOT NULL DEFAULT '0',
  `RequiredNpcOrGoCount3` smallint(5) NOT NULL DEFAULT '0',
  `RequiredNpcOrGoCount4` smallint(5) NOT NULL DEFAULT '0',
  `RequiredSpellCast1` mediumint(8) NOT NULL DEFAULT '0',
  `RequiredSpellCast2` mediumint(8) NOT NULL DEFAULT '0',
  `RequiredSpellCast3` mediumint(8) NOT NULL DEFAULT '0',
  `RequiredSpellCast4` mediumint(8) NOT NULL DEFAULT '0',
  `Comment` text,
  PRIMARY KEY (`Id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC COMMENT='Quest System'
