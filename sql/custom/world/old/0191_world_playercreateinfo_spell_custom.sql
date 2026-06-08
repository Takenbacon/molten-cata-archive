-- Warsong Only - Players no longer need Class trainers, all specific class spells are available at character creation
DELETE FROM `playercreateinfo_spell_custom`;
INSERT INTO `playercreateinfo_spell_custom` (`race`, `class`, `Spell`, `Note`) VALUES
('1','6','48778','Acherus Deathcharger'),
('1','6','53428','Runeforging'),
('2','6','48778','Acherus Deathcharger'),
('2','6','53428','Runeforging'),
('3','6','48778','Acherus Deathcharger'),
('3','6','53428','Runeforging'),
('5','6','48778','Acherus Deathcharger'),
('5','6','53428','Runeforging'),
('6','6','48778','Acherus Deathcharger'),
('6','6','53428','Runeforging'),
('7','6','48778','Acherus Deathcharger'),
('7','6','53428','Runeforging'),
('8','6','48778','Acherus Deathcharger'),
('8','6','53428','Runeforging'),
('9','6','48778','Acherus Deathcharger'),
('9','6','53428','Runeforging'),
('10','6','48778','Acherus Deathcharger'),
('10','6','53428','Runeforging'),
('22','1','68975','Viciousness'),
('22','1','68976','Aberration'),
('22','1','68978','Flayer'),
('22','1','68992','Darkflight'),
('22','1','68996','Two Forms'),
('22','1','69001','Transform: Worgen'),
('22','1','87840','Running Wild'),
('22','1','94293','Enable Worgen Altered Form'),
('22','3','68975','Viciousness'),
('22','3','68976','Aberration'),
('22','3','68978','Flayer'),
('22','3','68992','Darkflight'),
('22','3','68996','Two Forms'),
('22','3','69001','Transform: Worgen'),
('22','3','87840','Running Wild'),
('22','3','94293','Enable Worgen Altered Form'),
('22','4','68975','Viciousness'),
('22','4','68976','Aberration'),
('22','4','68978','Flayer'),
('22','4','68992','Darkflight'),
('22','4','68996','Two Forms'),
('22','4','69001','Transform: Worgen'),
('22','4','87840','Running Wild'),
('22','4','94293','Enable Worgen Altered Form'),
('22','5','68975','Viciousness'),
('22','5','68976','Aberration'),
('22','5','68978','Flayer'),
('22','5','68992','Darkflight'),
('22','5','68996','Two Forms'),
('22','5','69001','Transform: Worgen'),
('22','5','87840','Running Wild'),
('22','5','94293','Enable Worgen Altered Form'),
('22','6','48778','Acherus Deathcharger'),
('22','6','53428','Runeforging'),
('22','8','68975','Viciousness'),
('22','8','68976','Aberration'),
('22','8','68978','Flayer'),
('22','8','68992','Darkflight'),
('22','8','68996','Two Forms'),
('22','8','69001','Transform: Worgen'),
('22','8','87840','Running Wild'),
('22','8','94293','Enable Worgen Altered Form'),
('22','9','68975','Viciousness'),
('22','9','68976','Aberration'),
('22','9','68978','Flayer'),
('22','9','68992','Darkflight'),
('22','9','68996','Two Forms'),
('22','9','69001','Transform: Worgen'),
('22','9','87840','Running Wild'),
('22','9','94293','Enable Worgen Altered Form'),
('22','11','68975','Viciousness'),
('22','11','68976','Aberration'),
('22','11','68978','Flayer'),
('22','11','68992','Darkflight'),
('22','11','68996','Two Forms'),
('22','11','69001','Transform: Worgen'),
('22','11','87840','Running Wild'),
('22','11','94293','Enable Worgen Altered Form');

DROP TABLE IF EXISTS `known_races`;
CREATE TEMPORARY TABLE `known_races` (
  `race` TINYINT UNSIGNED NOT NULL,
  PRIMARY KEY (`race`)
) ENGINE = INNODB;
INSERT INTO `known_races` (`race`) VALUES
(1), (2), (3), (4), (5), (6), (7), (8), (9), (10), (11), (22);

-- Warriors
REPLACE INTO `playercreateinfo_spell_custom` SELECT `race`, 1 AS `class`, `spell`, '' FROM `npc_trainer` JOIN `known_races` WHERE `entry` IN (200001, 200002) AND `race` IN (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 22) ORDER BY `spell`;
-- Paladin
REPLACE INTO `playercreateinfo_spell_custom` SELECT `race`, 2 AS `class`, `spell`, '' FROM `npc_trainer` JOIN `known_races` WHERE `entry` IN (200003, 200004) AND `race` IN (1, 3, 6, 10, 11) ORDER BY `spell`;
-- Hunter
REPLACE INTO `playercreateinfo_spell_custom` SELECT `race`, 3 AS `class`, `spell`, '' FROM `npc_trainer` JOIN `known_races` WHERE `entry` IN (200013, 200014) AND `race` IN (1, 2, 3, 4, 5, 6, 8, 9, 10, 11, 22) ORDER BY `spell`;
-- Rogue
REPLACE INTO `playercreateinfo_spell_custom` SELECT `race`, 4 AS `class`, `spell`, '' FROM `npc_trainer` JOIN `known_races` WHERE `entry` IN (200015, 200016) AND `race` IN (1, 2, 3, 4, 5, 7, 8, 9, 10, 22) ORDER BY `spell`;
-- Priest
REPLACE INTO `playercreateinfo_spell_custom` SELECT `race`, 5 AS `class`, `spell`, '' FROM `npc_trainer` JOIN `known_races` WHERE `entry` IN (200011, 200012) AND `race` IN (1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 22) ORDER BY `spell`;
-- Death Knight
REPLACE INTO `playercreateinfo_spell_custom` SELECT `race`, 6 AS `class`, `spell`, '' FROM `npc_trainer` JOIN `known_races` WHERE `entry` IN (200019) AND `race` IN (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 22) ORDER BY `spell`;
-- Shaman
REPLACE INTO `playercreateinfo_spell_custom` SELECT `race`, 7 AS `class`, `spell`, '' FROM `npc_trainer` JOIN `known_races` WHERE `entry` IN (200017, 200018) AND `race` IN (2, 3, 6, 8, 9, 11) ORDER BY `spell`;
-- Mage
REPLACE INTO `playercreateinfo_spell_custom` SELECT `race`, 8 AS `class`, `spell`, '' FROM `npc_trainer` JOIN `known_races` WHERE `entry` IN (200007, 200008) AND `race` IN (1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 22) ORDER BY `spell`;
-- Warlock
REPLACE INTO `playercreateinfo_spell_custom` SELECT `race`, 9 AS `class`, `spell`, '' FROM `npc_trainer` JOIN `known_races` WHERE `entry` IN (200009, 200010) AND `race` IN (1, 2, 3, 5, 7, 8, 9, 10, 22) ORDER BY `spell`;
-- Druid
REPLACE INTO `playercreateinfo_spell_custom` SELECT `race`, 11 AS `class`, `spell`, '' FROM `npc_trainer` JOIN `known_races` WHERE `entry` IN (200005, 200006) AND `race` IN (4, 6, 8, 22) ORDER BY `spell`;

-- Paladin mounts, Heroism and Bloodlust require some manual work
DELETE FROM `playercreateinfo_spell_custom` WHERE `spell` IN (13819, 23214, 34769, 34767, 69820, 69826, 73629, 73630, 32182, 2825);
INSERT INTO `playercreateinfo_spell_custom` (`race`, `class`, `Spell`, `Note`) VALUES
(1, 2, 13819, ''),
(3, 2, 13819, ''),
(1, 2, 23214, ''),
(3, 2, 23214, ''),
(10, 2, 34769, ''),
(10, 2, 34767, ''),
(6, 2, 69820, ''),
(6, 2, 69826, ''),
(11, 2, 73629, ''),
(11, 2, 73630, ''),
(3, 7, 32182, ''),
(11, 7, 32182, ''),
(2, 7, 2825, ''),
(6, 7, 2825, ''),
(8, 7, 2825, ''),
(9, 7, 2825, '');

-- add note/description from spell_dbc from another
UPDATE `playercreateinfo_spell_custom` `p`, `dbc_spell` `s`
SET `p`.`Note` = concat("(PVP) ", `s`.`name`)
WHERE `p`.`Spell` = `s`.`id`;

-- cleanup
DELETE FROM `playercreateinfo_spell_custom` WHERE `spell` IN (5500, 72, 48562, 63672, 20116, 23160, 1710, 48168, 89745, 86091, 89744, 87504, 86530, 86529, 86528, 86524, 86525, 86526, 33950);