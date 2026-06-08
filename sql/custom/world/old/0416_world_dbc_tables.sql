SET FOREIGN_KEY_CHECKS = 0;

DROP TABLE IF EXISTS `dbc_spell_new`;
CREATE TABLE `dbc_spell_new` (
  `id` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`id`)
) ENGINE = INNODB ROW_FORMAT = DYNAMIC;

INSERT INTO `dbc_spell_new` SELECT `id` FROM `dbc_spell`;
DROP TABLE `dbc_spell`;
RENAME TABLE `dbc_spell_new` TO `dbc_spell`;

DROP TABLE IF EXISTS `dbc_creature_display_info_new`;
CREATE TABLE `dbc_creature_display_info_new` (
  `id` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`id`)
) ENGINE = INNODB ROW_FORMAT = DYNAMIC;

INSERT INTO `dbc_creature_display_info_new` SELECT `id` FROM `dbc_creature_display_info`;
DROP TABLE `dbc_creature_display_info`;
RENAME TABLE `dbc_creature_display_info_new` TO `dbc_creature_display_info`;

DROP TABLE IF EXISTS `dbc_emotes_new`;
CREATE TABLE `dbc_emotes_new` (
  `id` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`id`)
) ENGINE = INNODB ROW_FORMAT = DYNAMIC;

INSERT INTO `dbc_emotes_new` SELECT `id` FROM `dbc_emotes`;
DROP TABLE `dbc_emotes`;
RENAME TABLE `dbc_emotes_new` TO `dbc_emotes`;

SET FOREIGN_KEY_CHECKS = 1;
