DROP TABLE IF EXISTS championing_data;
CREATE TABLE championing_data(
  spell_id INT UNSIGNED NOT NULL COMMENT 'Tabard aura ID',
  expansionMask TINYINT(3) UNSIGNED NOT NULL DEFAULT 0 COMMENT '0xF = all dungeons',
  faction MEDIUMINT(8) UNSIGNED NOT NULL,
  `comment` VARCHAR(255) NOT NULL,
  PRIMARY KEY (spell_id),
  CONSTRAINT fk__championing_data__dbc_spell
    FOREIGN KEY (spell_id) REFERENCES dbc_spell(id)
) ENGINE = INNODB DEFAULT CHARSET = UTF8;

INSERT INTO championing_data (spell_id, expansionMask, faction, `comment`) VALUES
  (93806, 0xF, 69 ,'Darnassus Champion'),
  (93816, 0xF, 1134 ,'Gilneas Champion'),
  (93821, 0xF, 54 ,'Gnomeregan Champion'),
  (93805, 0xF, 47 ,'Ironforge Champion'),
  (93825, 0xF, 76 ,'Orgrimmar Champion'),
  (93337, 0x8, 1173 ,'Champion of Ramkahen'),
  (93828, 0xF, 911 ,'Silvermoon Champion'),
  (93795, 0xF, 72 ,'Stormwind Champion'),
  (57819, 0x4, 1106 ,'Argent Champion'),
  (93830, 0xF, 1133 ,'Bilgewater Champion'),
  (93827, 0xF, 530 ,'Darkspear Champion'),
  (94158, 0x8, 1172 ,'Champion of the Dragonmaw Clan'),
  (93339, 0x8, 1135 ,'Champion of the Earthen Ring'),
  (93811, 0xF, 930 ,'Exodar Champion'),
  (93341, 0x8, 1158 ,'Champion of the Guardians of Hyjal'),
  (57821, 0x4, 1090 ,'Champion of the Kirin Tor'),
  (57820, 0x4, 1098 ,'Ebon Champion'),
  (93368, 0x8, 1174 ,'Champion of the Wildhammer Clan'),
  (57822, 0x4, 1091 ,'Wyrmrest Champion'),
  (93347, 0x8, 1171 ,'Champion of Therazane'),
  (94463, 0xF, 81 ,'Thunder Bluff Champion'),
  (94462, 0xF, 68 ,'Undercity Champion');
