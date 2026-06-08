DROP TABLE IF EXISTS `spell_ammo`;
CREATE TABLE `spell_ammo` (
  `spellEntry` int(10) unsigned NOT NULL DEFAULT '0',
  `ammoDisplayID` int(10) unsigned NOT NULL DEFAULT '0',
  `inventoryType` int(10) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`spellEntry`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;