CREATE TABLE `account_online` (
  `accountId` int(11) unsigned NOT NULL,
  `realmId` int(11) unsigned NOT NULL,
  PRIMARY KEY (`accountId`,`realmId`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
