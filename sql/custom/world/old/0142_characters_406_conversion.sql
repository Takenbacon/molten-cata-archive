--
-- No longer used tables, just removed
--

DROP TABLE IF EXISTS `arena_team_stats`;
DROP TABLE IF EXISTS `character_achievement_realm_first`;
DROP TABLE IF EXISTS `character_pet_declinedname`;
DROP TABLE IF EXISTS `item_guid_map`;
DROP TABLE IF EXISTS `reserved_name`;

--
-- New 4.3.4 tables
--

CREATE TABLE IF NOT EXISTS `calendar_events` (
  `id` BIGINT(20) UNSIGNED NOT NULL DEFAULT '0',
  `creator` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `title` VARCHAR(255) NOT NULL DEFAULT '',
  `description` VARCHAR(255) NOT NULL DEFAULT '',
  `type` TINYINT(1) UNSIGNED NOT NULL DEFAULT '4',
  `dungeon` INT(10) NOT NULL DEFAULT '-1',
  `eventtime` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `flags` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `time2` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

CREATE TABLE IF NOT EXISTS `calendar_invites` (
  `id` BIGINT(20) UNSIGNED NOT NULL DEFAULT '0',
  `event` BIGINT(20) UNSIGNED NOT NULL DEFAULT '0',
  `invitee` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `sender` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `status` TINYINT(1) UNSIGNED NOT NULL DEFAULT '0',
  `statustime` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `rank` TINYINT(1) UNSIGNED NOT NULL DEFAULT '0',
  `text` VARCHAR(255) NOT NULL DEFAULT '',
  PRIMARY KEY (`id`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

CREATE TABLE IF NOT EXISTS `character_cuf_profiles` (
  `guid` INT(10) UNSIGNED NOT NULL COMMENT 'Character Guid',
  `id` TINYINT(3) UNSIGNED NOT NULL COMMENT 'Profile Id (0-4)',
  `name` VARCHAR(12) NOT NULL COMMENT 'Profile Name',
  `frameHeight` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Profile Frame Height',
  `frameWidth` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Profile Frame Width',
  `sortBy` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Frame Sort By',
  `healthText` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Frame Health Text',
  `boolOptions` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Many Configurable Bool Options',
  `unk146` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Profile Unk Int8',
  `unk147` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Profile Unk Int8',
  `unk148` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Profile Unk Int8',
  `unk150` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Profile Unk Int16',
  `unk152` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Profile Unk Int16',
  `unk154` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Profile Unk Int16',
  PRIMARY KEY (`guid`,`id`),
  KEY `index` (`id`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

CREATE TABLE IF NOT EXISTS `character_queststatus_monthly` (
  `guid` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Global Unique Identifier',
  `quest` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Quest Identifier',
  PRIMARY KEY (`guid`,`quest`)
) ENGINE=INNODB DEFAULT CHARSET=utf8 COMMENT='Player System';

CREATE TABLE IF NOT EXISTS `character_queststatus_seasonal` (
  `guid` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Global Unique Identifier',
  `quest` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Quest Identifier',
  `event` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Event Identifier',
  PRIMARY KEY (`guid`,`quest`)
) ENGINE=INNODB DEFAULT CHARSET=utf8 COMMENT='Player System';

CREATE TABLE IF NOT EXISTS `character_void_storage` (
  `itemId` BIGINT(20) UNSIGNED NOT NULL,
  `playerGuid` INT(10) UNSIGNED NOT NULL,
  `itemEntry` MEDIUMINT(8) UNSIGNED NOT NULL,
  `slot` TINYINT(3) UNSIGNED NOT NULL,
  `creatorGuid` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `randomProperty` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `suffixFactor` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`itemId`),
  UNIQUE KEY `idx_player_slot` (`playerGuid`,`slot`),
  KEY `idx_player` (`playerGuid`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

CREATE TABLE IF NOT EXISTS `guild_finder_applicant` (
  `guildId` INT(10) UNSIGNED DEFAULT NULL,
  `playerGuid` INT(10) UNSIGNED DEFAULT NULL,
  `availability` TINYINT(3) UNSIGNED DEFAULT '0',
  `classRole` TINYINT(3) UNSIGNED DEFAULT '0',
  `interests` TINYINT(3) UNSIGNED DEFAULT '0',
  `comment` VARCHAR(255) DEFAULT NULL,
  `submitTime` INT(10) UNSIGNED DEFAULT NULL,
  UNIQUE KEY `guildId` (`guildId`,`playerGuid`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

CREATE TABLE IF NOT EXISTS `guild_finder_guild_settings` (
  `guildId` INT(10) UNSIGNED NOT NULL,
  `availability` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `classRoles` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `interests` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `level` TINYINT(3) UNSIGNED NOT NULL DEFAULT '1',
  `listed` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `comment` VARCHAR(255) DEFAULT NULL,
  PRIMARY KEY (`guildId`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

CREATE TABLE IF NOT EXISTS `item_loot_items` (
  `container_id` INT(10) UNSIGNED NOT NULL COMMENT 'guid of container (item_instance.guid)',
  `item_id` INT(10) UNSIGNED NOT NULL COMMENT 'loot item entry (item_instance.itemEntry)',
  `item_count` INT(10) NOT NULL DEFAULT '0' COMMENT 'stack size',
  `follow_rules` TINYINT(1) NOT NULL DEFAULT '0' COMMENT 'follow loot rules',
  `ffa` TINYINT(1) NOT NULL DEFAULT '0' COMMENT 'free-for-all',
  `blocked` TINYINT(1) NOT NULL DEFAULT '0',
  `counted` TINYINT(1) NOT NULL DEFAULT '0',
  `under_threshold` TINYINT(1) NOT NULL DEFAULT '0',
  `needs_quest` TINYINT(1) NOT NULL DEFAULT '0' COMMENT 'quest drop',
  `rnd_prop` INT(10) NOT NULL DEFAULT '0' COMMENT 'random enchantment added when originally rolled',
  `rnd_suffix` INT(10) NOT NULL DEFAULT '0' COMMENT 'random suffix added when originally rolled',
  KEY `fk__item_loot_items__item_instance` (`container_id`),
  CONSTRAINT `fk__item_loot_items__item_instance` FOREIGN KEY (`container_id`) REFERENCES `item_instance` (`guid`) ON DELETE CASCADE
) ENGINE=INNODB DEFAULT CHARSET=utf8;

CREATE TABLE IF NOT EXISTS `item_loot_money` (
  `container_id` INT(10) UNSIGNED NOT NULL COMMENT 'guid of container (item_instance.guid)',
  `money` INT(10) NOT NULL DEFAULT '0' COMMENT 'money loot (in copper)',
  PRIMARY KEY (`container_id`),
  CONSTRAINT `fk__item_loot_money__item_instance` FOREIGN KEY (`container_id`) REFERENCES `item_instance` (`guid`) ON DELETE CASCADE
) ENGINE=INNODB DEFAULT CHARSET=utf8;

CREATE TABLE IF NOT EXISTS `lfg_data` (
  `guid` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Global Unique Identifier',
  `dungeon` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `state` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`guid`)
) ENGINE=INNODB DEFAULT CHARSET=utf8 COMMENT='LFG Data';

CREATE TABLE IF NOT EXISTS `warden_action` (
  `wardenId` SMALLINT(5) UNSIGNED NOT NULL,
  `action` TINYINT(3) UNSIGNED DEFAULT NULL,
  PRIMARY KEY (`wardenId`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

--
-- Data in these tables is intentionally truncated
--

TRUNCATE `character_instance`;
TRUNCATE `data_backup`;
TRUNCATE `group_instance`;
TRUNCATE `instance`;
TRUNCATE `instance_reset`;

-- 
-- New pet system, better to keep it first as foreign keys are used
--

DROP TABLE IF EXISTS `pet_action_bar`;
DROP TABLE IF EXISTS `pet_aura`;
DROP TABLE IF EXISTS `pet_declined_name`;
DROP TABLE IF EXISTS `pet_slot`;
DROP TABLE IF EXISTS `pet_spell`;
DROP TABLE IF EXISTS `pet_spell_cooldown`;
DROP TABLE IF EXISTS `pet_info`;

CREATE TABLE `pet_info` (
  `id` INT(10) UNSIGNED NOT NULL,
  `owner` INT(10) UNSIGNED NOT NULL,
  `entry` INT(10) UNSIGNED NOT NULL,
  `model_id` INT(10) UNSIGNED NOT NULL,
  `create_spell_id` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `type` TINYINT(3) UNSIGNED NOT NULL,
  `level` TINYINT(3) UNSIGNED NOT NULL,
  `experience` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `react_state` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `name` VARCHAR(21) NOT NULL DEFAULT 'Pet',
  `renamed` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `cur_health` INT(10) UNSIGNED NOT NULL,
  `cur_mana` INT(10) UNSIGNED NOT NULL,
  `save_time` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`),
  KEY `fk__pet_info__characters` (`owner`),
  CONSTRAINT `fk__pet_info__characters` FOREIGN KEY (`owner`) REFERENCES `characters` (`guid`) ON DELETE CASCADE
) ENGINE=INNODB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;

CREATE TABLE `pet_action_bar` (
  `id` INT(10) UNSIGNED NOT NULL,
  `index` TINYINT(3) UNSIGNED NOT NULL,
  `type` TINYINT(3) UNSIGNED NOT NULL,
  `action` INT(10) UNSIGNED NOT NULL,
  PRIMARY KEY (`id`,`index`),
  CONSTRAINT `fk__pet_action_bar__pet_info` FOREIGN KEY (`id`) REFERENCES `pet_info` (`id`) ON DELETE CASCADE
) ENGINE=INNODB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;

CREATE TABLE `pet_aura` (
  `id` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Global Unique Identifier',
  `caster_guid` BIGINT(20) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Full Global Unique Identifier',
  `spell` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `effect_mask` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `recalculate_mask` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `stackcount` TINYINT(3) UNSIGNED NOT NULL DEFAULT '1',
  `amount0` MEDIUMINT(8) NOT NULL,
  `amount1` MEDIUMINT(8) NOT NULL,
  `amount2` MEDIUMINT(8) NOT NULL,
  `base_amount0` MEDIUMINT(8) NOT NULL,
  `base_amount1` MEDIUMINT(8) NOT NULL,
  `base_amount2` MEDIUMINT(8) NOT NULL,
  `maxduration` INT(11) NOT NULL DEFAULT '0',
  `remaintime` INT(11) NOT NULL DEFAULT '0',
  `remaincharges` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`spell`,`effect_mask`),
  CONSTRAINT `fk__pet_aura__pet_info` FOREIGN KEY (`id`) REFERENCES `pet_info` (`id`) ON DELETE CASCADE
) ENGINE=INNODB DEFAULT CHARSET=utf8 COMMENT='Pet System';

CREATE TABLE `pet_declined_name` (
  `id` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `genitive` VARCHAR(12) NOT NULL DEFAULT '',
  `dative` VARCHAR(12) NOT NULL DEFAULT '',
  `accusative` VARCHAR(12) NOT NULL DEFAULT '',
  `instrumental` VARCHAR(12) NOT NULL DEFAULT '',
  `prepositional` VARCHAR(12) NOT NULL DEFAULT '',
  PRIMARY KEY (`id`),
  CONSTRAINT `fk__pet_declined_name__pet_info` FOREIGN KEY (`id`) REFERENCES `pet_info` (`id`) ON DELETE CASCADE
) ENGINE=INNODB DEFAULT CHARSET=utf8;

CREATE TABLE `pet_slot` (
  `id` INT(10) UNSIGNED NOT NULL,
  `slot` TINYINT(3) UNSIGNED NOT NULL,
  PRIMARY KEY (`id`),
  CONSTRAINT `fk__pet_slot__pet_info` FOREIGN KEY (`id`) REFERENCES `pet_info` (`id`) ON DELETE CASCADE
) ENGINE=INNODB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;

CREATE TABLE `pet_spell` (
  `id` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Global Unique Identifier',
  `spell` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Spell Identifier',
  `active` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`spell`),
  CONSTRAINT `fk__pet_spell__pet_info` FOREIGN KEY (`id`) REFERENCES `pet_info` (`id`) ON DELETE CASCADE
) ENGINE=INNODB DEFAULT CHARSET=utf8 COMMENT='Pet System';

CREATE TABLE `pet_spell_cooldown` (
  `id` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Global Unique Identifier, Low part',
  `spell` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Spell Identifier',
  `time` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`spell`),
  CONSTRAINT `fk__pet_spell_cooldown__pet_info` FOREIGN KEY (`id`) REFERENCES `pet_info` (`id`) ON DELETE CASCADE
) ENGINE=INNODB DEFAULT CHARSET=utf8;

--
-- General conversion from 406 to 434
--

ALTER TABLE `account_data`
  CHANGE COLUMN `account` `accountId` INT UNSIGNED NOT NULL DEFAULT 0;

ALTER TABLE `character_tutorial`
  CHANGE COLUMN `account` `accountId` INT UNSIGNED NOT NULL DEFAULT 0;
RENAME TABLE `character_tutorial` TO `account_tutorial`;

ALTER TABLE `character_branchspec`
  MODIFY COLUMN `spec` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  ENGINE=INNODB;

DROP FUNCTION IF EXISTS `CP_CAP_FROM_RATING`;

DELIMITER ;;
CREATE FUNCTION `CP_CAP_FROM_RATING`(
  `rating` SMALLINT UNSIGNED
)
  RETURNS SMALLINT UNSIGNED
  SQL SECURITY INVOKER
  READS SQL DATA
BEGIN
  DECLARE `cpr` SMALLINT UNSIGNED DEFAULT 0;
  
  IF `rating` < 1500 THEN
    SET `cpr` = 1350;
  ELSEIF `rating` > 3000 THEN
    SET `cpr` = 3000;
  ELSE
    SET `cpr` = (1.4326 * (1511.26 / (1 + 1639.28 / EXP(0.00412 * `rating`))) + 850.15);
  END IF;
  
  RETURN `cpr` * 0.9;
END;;
DELIMITER ;

DROP TABLE IF EXISTS `character_cp_weekcap`;
CREATE TABLE `character_cp_weekcap` (
  `guid` INT UNSIGNED NOT NULL DEFAULT 0,
  `max_personal_rating` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  `arena_cap` SMALLINT UNSIGNED NOT NULL DEFAULT 1350,
  `max_rated_bg_rating` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  `rated_bg_cap` SMALLINT UNSIGNED NOT NULL DEFAULT 1647,
  PRIMARY KEY (`guid`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

ALTER TABLE `character_currency`
  CHANGE COLUMN `count` `total_count` INT UNSIGNED NOT NULL,
  CHANGE COLUMN `thisweek` `week_count` INT UNSIGNED NOT NULL;

ALTER TABLE `character_digsites`
  MODIFY COLUMN `guid` INT UNSIGNED NOT NULL;

DROP TABLE IF EXISTS `character_equipmentsets`;
CREATE TABLE `character_equipmentsets` (
  `guid` INT(10) NOT NULL DEFAULT '0',
  `setguid` BIGINT(20) NOT NULL AUTO_INCREMENT,
  `setindex` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `name` VARCHAR(31) NOT NULL,
  `iconname` VARCHAR(100) NOT NULL,
  `ignore_mask` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item0` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item1` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item2` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item3` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item4` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item5` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item6` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item7` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item8` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item9` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item10` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item11` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item12` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item13` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item14` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item15` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item16` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item17` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `item18` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`setguid`),
  UNIQUE KEY `idx_set` (`guid`,`setguid`,`setindex`),
  KEY `Idx_setindex` (`setindex`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

ALTER TABLE `character_glyphs`
  MODIFY COLUMN `glyph1` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  MODIFY COLUMN `glyph2` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  MODIFY COLUMN `glyph3` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  MODIFY COLUMN `glyph4` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  MODIFY COLUMN `glyph5` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  MODIFY COLUMN `glyph6` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  MODIFY COLUMN `glyph7` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  MODIFY COLUMN `glyph8` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  MODIFY COLUMN `glyph9` SMALLINT UNSIGNED NOT NULL DEFAULT 0;

ALTER TABLE `character_homebind`
  CHANGE COLUMN `map` `mapId` SMALLINT UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Map Identifier',
  CHANGE COLUMN `zone` `zoneId` SMALLINT UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Zone Identifier',
  CHANGE COLUMN `position_x` `posX` FLOAT NOT NULL DEFAULT '0',
  CHANGE COLUMN `position_y` `posY` FLOAT NOT NULL DEFAULT '0',
  CHANGE COLUMN `position_z` `posZ` FLOAT NOT NULL DEFAULT '0';

ALTER TABLE `character_inventory`
  ADD INDEX `idx__bag_slot` (`bag`, `slot`);

DROP TABLE IF EXISTS `character_pet`;
CREATE TABLE `character_pet` (
  `guid` INT UNSIGNED NOT NULL,
  `pet_id` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`guid`),
  KEY `fk__character_pet__pet_info` (`pet_id`),
  CONSTRAINT `fk__character_pet__characters` FOREIGN KEY (`guid`) REFERENCES `characters` (`guid`) ON DELETE CASCADE,
  CONSTRAINT `fk__character_pet__pet_info` FOREIGN KEY (`pet_id`) REFERENCES `pet_info` (`id`) ON DELETE CASCADE
) ENGINE=INNODB DEFAULT CHARSET=utf8;

ALTER TABLE `character_queststatus`
  ADD COLUMN `playercount` SMALLINT UNSIGNED NOT NULL DEFAULT 0 AFTER `itemcount4`;

ALTER TABLE `character_queststatus_weekly`
  DROP INDEX `idx_guid`;

ALTER TABLE `character_research_projects`
  MODIFY COLUMN `guid` INT(10) UNSIGNED NOT NULL COMMENT 'Player GUID';

DROP TABLE IF EXISTS `character_stats`;
CREATE TABLE `character_stats` (
  `guid` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Global Unique Identifier, Low part',
  `maxhealth` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `maxpower1` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `maxpower2` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `maxpower3` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `maxpower4` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `maxpower5` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `strength` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `agility` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `stamina` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `intellect` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `spirit` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `armor` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `resHoly` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `resFire` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `resNature` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `resFrost` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `resShadow` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `resArcane` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `blockPct` FLOAT UNSIGNED NOT NULL DEFAULT '0',
  `dodgePct` FLOAT UNSIGNED NOT NULL DEFAULT '0',
  `parryPct` FLOAT UNSIGNED NOT NULL DEFAULT '0',
  `critPct` FLOAT UNSIGNED NOT NULL DEFAULT '0',
  `rangedCritPct` FLOAT UNSIGNED NOT NULL DEFAULT '0',
  `spellCritPct` FLOAT UNSIGNED NOT NULL DEFAULT '0',
  `attackPower` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `rangedAttackPower` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `spellPower` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `resilience` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`guid`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

ALTER TABLE `characters`
  MODIFY COLUMN `map` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  MODIFY COLUMN `drunk` TINYINT UNSIGNED DEFAULT 0,
  DROP COLUMN `power6`,
  DROP COLUMN `power7`,
  DROP COLUMN `power8`,
  DROP COLUMN `power9`,
  DROP COLUMN `power10`,
  DROP COLUMN `power11`,
  DROP COLUMN `stable_slots`,
  DROP COLUMN `arenaPoints`,
  DROP COLUMN `totalHonorPoints`,
  DROP COLUMN `todayHonorPoints`,
  DROP COLUMN `yesterdayHonorPoints`,
  DROP COLUMN `ammoId`,
  DROP COLUMN `currentPetSlot`,
  DROP COLUMN `petSlotUsed`,
  DROP COLUMN `knownCurrencies`,
  ADD COLUMN `slot` TINYINT UNSIGNED NOT NULL DEFAULT 0 AFTER `name`,
  ADD COLUMN `grantableLevels` TINYINT UNSIGNED DEFAULT 0 AFTER `actionBars`;

ALTER TABLE `corpse`
  DROP COLUMN `guildId`;

DROP TABLE IF EXISTS `creature_respawn`;
CREATE TABLE `creature_respawn` (
  `guid` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Global Unique Identifier',
  `respawnTime` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `mapId` SMALLINT(10) UNSIGNED NOT NULL DEFAULT '0',
  `instanceId` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Instance Identifier',
  PRIMARY KEY (`guid`,`instanceId`),
  KEY `idx__mapId_instanceId` (`mapId`, `instanceId`)
) ENGINE=INNODB DEFAULT CHARSET=utf8 COMMENT='Grid Loading System';

ALTER TABLE `game_event_condition_save`
  CHANGE COLUMN `event_id` `eventEntry` SMALLINT UNSIGNED NOT NULL;

ALTER TABLE `game_event_save`
  CHANGE COLUMN `event_id` `eventEntry` SMALLINT UNSIGNED NOT NULL;

DROP TABLE IF EXISTS `gameobject_respawn`;
CREATE TABLE `gameobject_respawn` (
  `guid` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Global Unique Identifier',
  `respawnTime` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `mapId` SMALLINT(10) UNSIGNED NOT NULL DEFAULT '0',
  `instanceId` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Instance Identifier',
  PRIMARY KEY (`guid`,`instanceId`),
  KEY `idx_instance` (`instanceId`)
) ENGINE=INNODB DEFAULT CHARSET=utf8 COMMENT='Grid Loading System';

ALTER TABLE `gm_surveys`
  CHANGE COLUMN `player` `guid` INT UNSIGNED NOT NULL DEFAULT 0,
  CHANGE COLUMN `overall_comment` `overallComment` LONGTEXT NOT NULL,
  CHANGE COLUMN `timestamp` `createTime` INT UNSIGNED NOT NULL DEFAULT 0;

DROP TABLE IF EXISTS `gm_tickets`;
CREATE TABLE `gm_tickets` (
  `ticketId` INT(10) UNSIGNED NOT NULL AUTO_INCREMENT,
  `guid` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Global Unique Identifier of ticket creator',
  `name` VARCHAR(12) NOT NULL COMMENT 'Name of ticket creator',
  `message` TEXT NOT NULL,
  `createTime` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `mapId` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `posX` FLOAT NOT NULL DEFAULT '0',
  `posY` FLOAT NOT NULL DEFAULT '0',
  `posZ` FLOAT NOT NULL DEFAULT '0',
  `lastModifiedTime` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `closedBy` INT(10) NOT NULL DEFAULT '0',
  `assignedTo` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'GUID of admin to whom ticket is assigned',
  `comment` TEXT NOT NULL,
  `response` TEXT NOT NULL,
  `completed` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `escalated` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `viewed` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `haveTicket` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`ticketId`)
) ENGINE=INNODB DEFAULT CHARSET=utf8 COMMENT='Player System';

ALTER TABLE `guild`
  CHANGE COLUMN `level` `level` INT(10) UNSIGNED DEFAULT '1' AFTER `BankMoney`,
  CHANGE COLUMN `xp` `experience` BIGINT(20) UNSIGNED DEFAULT '0' AFTER `level`,
  CHANGE COLUMN `today_xp` `todayExperience` BIGINT(20) UNSIGNED DEFAULT '0' AFTER `experience`;

ALTER TABLE `guild_bank_item`
  DROP KEY `guildid_key`;

ALTER TABLE `guild_newslog`
  CHANGE COLUMN `logid` `logguid` INT(10) UNSIGNED NOT NULL,
  CHANGE COLUMN `type` `eventType` INT(10) UNSIGNED NOT NULL,
  CHANGE COLUMN `guid` `playerGuid` BIGINT(20) UNSIGNED NOT NULL,
  ADD COLUMN `flags` INT(10) UNSIGNED NOT NULL AFTER `value`,
  CHANGE COLUMN `TimeStamp` `timestamp` INT(10) UNSIGNED NOT NULL DEFAULT 0;

DROP TABLE IF EXISTS `lag_reports`;
CREATE TABLE `lag_reports` (
  `reportId` INT(10) UNSIGNED NOT NULL AUTO_INCREMENT,
  `guid` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `lagType` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `mapId` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `posX` FLOAT NOT NULL DEFAULT '0',
  `posY` FLOAT NOT NULL DEFAULT '0',
  `posZ` FLOAT NOT NULL DEFAULT '0',
  `latency` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `createTime` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`reportId`)
) ENGINE=INNODB DEFAULT CHARSET=utf8 COMMENT='Player System';

ALTER TABLE `petition`
  DROP COLUMN `id`;

ALTER TABLE `petition_sign`
  DROP COLUMN `type`;

--
-- Post-conversion updates
--

UPDATE `arena_team` SET `rating` = 0, `seasonGames` = 0, `seasonWins` = 0, `weekGames` = 0, `weekWins` = 0, `rank` = 0;
UPDATE `arena_team_member` SET `weekGames` = 0, `weekWins` = 0, `seasonGames` = 0, `seasonWins` = 0, `personalRating` = 0;
UPDATE `character_arena_stats` SET `matchMakerRating` = 1500;

DELETE FROM `character_achievement` WHERE `achievement` IN (1202, 4867, 5085, 5125, 5242, 5243, 5424, 5428);
DELETE FROM `character_achievement_progress` WHERE `criteria` IN (
  164, 600, 1066, 1067, 1254, 1259, 2106, 2135, 2148, 2161, 3397, 3409, 4015, 4161, 4492, 4670, 5576, 5577,
  5578, 5579, 5580, 5581, 5582, 5583, 5584, 5585, 5586, 5587, 5588, 5589, 5590, 5591, 6769, 10742, 13257,
  14059, 14128, 14232, 14374, 14441, 14452, 14453, 14916, 14917, 15134, 15135, 15136, 15137, 15138, 15477,
  15478, 15479, 15483, 15484, 15631, 15861, 15862, 15863, 15864, 15865, 15866, 15909, 15910, 16090, 16245,
  16688, 16722
);

DELETE FROM `character_achievement_progress` WHERE `criteria` IN (3805, 3806, 3807, 3808, 14965);
DELETE FROM `character_achievement_progress` WHERE `criteria` IN (3809, 3810, 3811, 3812, 3813);

UPDATE `character_achievement_progress` SET `criteria` = 14933 WHERE `criteria` IN (14934, 14935, 14936, 14937, 14967);
UPDATE `character_achievement_progress` SET `criteria` = 14938 WHERE `criteria` IN (14939, 14940, 14941, 14942, 14968);

UPDATE `character_currency` SET `season_count` = `season_count` / 100, `current_count` = `current_count` / 100 WHERE `currency` IN (
  391, 402, 81, 241, 384, 385, 393, 394, 397, 398, 399, 400, 401
);

UPDATE `characters` SET `power1` = 0, `power2` = 0, `power3` = 0, `power4` = 0, `power5` = 0, `knownTitles` = CONCAT(SUBSTRING_INDEX(`knownTitles`, ' ', 6), ' 0 0 ');

DROP PROCEDURE IF EXISTS `CURRENCY_CONVERSION`;

DELIMITER ;;
CREATE PROCEDURE `CURRENCY_CONVERSION` (
  IN `i_src` INT UNSIGNED,
  IN `i_dst` INT UNSIGNED,
  IN `i_cap` INT UNSIGNED,
  IN `i_money` INT UNSIGNED
)
  SQL SECURITY INVOKER
  MODIFIES SQL DATA
BEGIN
  DECLARE `l_done` BOOLEAN DEFAULT FALSE;

  DECLARE `l_guid` INT UNSIGNED;
  DECLARE `l_src_count` INT UNSIGNED;
  DECLARE `l_dst_count` INT UNSIGNED;

  DECLARE `l_may_be_converted` INT UNSIGNED;
  DECLARE `l_src_to_dst` INT UNSIGNED;
  DECLARE `l_src_to_money` INT UNSIGNED;

  DECLARE `l_mail_id` INT UNSIGNED;

  DECLARE `cr_currency` CURSOR FOR
    SELECT
      `t1`.`guid`, `t1`.`total_count` AS `src_count`,
      COALESCE(`t2`.`total_count`, 0) AS `dst_count`
    FROM
      `character_currency` AS `t1`
    LEFT JOIN
      `character_currency` AS `t2`
    ON
      `t1`.`guid` = `t2`.`guid`
      AND `t2`.`currency` = `i_dst`
    WHERE 
      `t1`.`currency` = `i_src`
      AND `t1`.`total_count` <> 0;

  DECLARE CONTINUE HANDLER FOR NOT FOUND SET `l_done` = TRUE;

  SELECT COALESCE(MAX(`id`) + 1, 1) FROM `mail` INTO `l_mail_id`;

  UPDATE `character_currency` SET `total_count` = `i_cap` WHERE `currency` IN (`i_src`, `i_dst`) AND `total_count` > `i_cap`;

  OPEN `cr_currency`;

  `l_loop` : LOOP
    FETCH `cr_currency` INTO `l_guid`, `l_src_count`, `l_dst_count`;

    IF `l_done` THEN
      LEAVE `l_loop`;
    END IF;

    SET `l_may_be_converted` = `i_cap` - `l_dst_count`;
    IF `l_may_be_converted` > 0 THEN
      SET `l_src_to_dst` = LEAST(`l_may_be_converted`, `l_src_count`);
      SET `l_src_to_money` = `l_src_count` - `l_src_to_dst`;
    ELSE
      SET `l_src_to_dst` = 0;
      SET `l_src_to_money` = `l_src_count`;
    END IF;

    IF `l_src_to_dst` > 0 THEN
      INSERT INTO `character_currency` (`guid`, `currency`, `total_count`)
        VALUES (`l_guid`, `i_dst`, `l_dst_count` + `l_src_to_dst`)
        ON DUPLICATE KEY UPDATE `total_count` = VALUES(`total_count`); 
    END IF;

    IF `l_src_to_money` > 0 THEN
      INSERT INTO `mail` (`id`, `stationery`, `sender`, `receiver`, `deliver_time`, `expire_time`, `money`)
        VALUES(`l_mail_id`, 61, `l_guid`, `l_guid`, UNIX_TIMESTAMP(), UNIX_TIMESTAMP() + 30 * 24 * 3600, `l_src_to_money` * `i_money`);
      SET `l_mail_id` = `l_mail_id` + 1;
    END IF;
  END LOOP;

  CLOSE `cr_currency`;

  UPDATE `character_currency` SET `total_count` = 0, `week_count` = 0 WHERE `currency` = `i_src`;
  UPDATE `character_currency` SET `week_count` = 0 WHERE `currency` = `i_dst`;
END;;
DELIMITER ;

CALL `CURRENCY_CONVERSION`(390, 392, 400000, 35);
CALL `CURRENCY_CONVERSION`(396, 395, 400000, 47);

DROP PROCEDURE `CURRENCY_CONVERSION`;

UPDATE `item_instance` SET `enchantments` = CONCAT_WS(' ', SUBSTRING_INDEX(`enchantments`, ' ', 27), '0 0 0', SUBSTRING_INDEX(`enchantments`, ' ', -16));
