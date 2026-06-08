DROP TABLE IF EXISTS `guild_member_saved_data`;
CREATE TABLE `guild_member_saved_data` (
  `guid` int(10) unsigned NOT NULL COMMENT 'Player guid',
  `guildid` int(10) unsigned NOT NULL COMMENT 'Guild Identificator',
  `time` bigint(20) unsigned NOT NULL DEFAULT '0',
  `reputation` int(10) unsigned NOT NULL DEFAULT '0',
  `activity` bigint(20) unsigned NOT NULL DEFAULT '0',
  `weekReputation` int(10) unsigned NOT NULL DEFAULT '0',
  `weekActivity` bigint(20) unsigned NOT NULL DEFAULT '0',
  `tab0` int(10) unsigned NOT NULL DEFAULT '0',
  `tab1` int(10) unsigned NOT NULL DEFAULT '0',
  `tab2` int(10) unsigned NOT NULL DEFAULT '0',
  `tab3` int(10) unsigned NOT NULL DEFAULT '0',
  `tab4` int(10) unsigned NOT NULL DEFAULT '0',
  `tab5` int(10) unsigned NOT NULL DEFAULT '0',
  `tab6` int(10) unsigned NOT NULL DEFAULT '0',
  `tab7` int(10) unsigned NOT NULL DEFAULT '0',
  `money` int(10) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`guid`)
);
