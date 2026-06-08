-- [SQL] Inscription: Paladin - Glyph of the Long Word can now be discovered
DELETE FROM `skill_discovery_template` WHERE `spellId` = '95825';
INSERT INTO `skill_discovery_template` (`spellId`, `reqSpell`, `reqSkillValue`, `chance`) VALUES
('95825','61177','385','100');
-- [SQL] Inscription: Rogue - Glyph of Vanish can now be discovered
DELETE FROM `skill_discovery_template` WHERE `spellId` = '94711';
INSERT INTO `skill_discovery_template` (`spellId`, `reqSpell`, `reqSkillValue`, `chance`) VALUES
('94711','64323','385','100');
-- [SQL] [9969] Inscription: Shaman - Glyph of Unleashed Lightning can now be discovered
DELETE FROM `skill_discovery_template` WHERE `spellId` = '101057';
INSERT INTO `skill_discovery_template` (`spellId`, `reqSpell`, `reqSkillValue`, `chance`) VALUES
('101057','61177','385','100');
-- [SQL] [10135] Inscription: Priest - Glyph of Shadow can now be discovered
DELETE FROM `skill_discovery_template` WHERE `spellId` = '107907';
INSERT INTO `skill_discovery_template` (`spellId`, `reqSpell`, `reqSkillValue`, `chance`) VALUES
('107907','61288','385','100');