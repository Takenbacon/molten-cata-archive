-- [SQL] [Ed's report] [10627] Inscription: Mage - Glyph of Frost Armor can finally be discovered
DELETE FROM `skill_discovery_template` WHERE `spellId` IN (69773, 98398);
INSERT INTO `skill_discovery_template` (`spellId`, `reqSpell`, `reqSkillValue`, `chance`) VALUES
(98398, 61177, 385, 100);