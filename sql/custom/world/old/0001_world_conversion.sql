DROP TABLE IF EXISTS `achievement_criteria_data`;
DROP TABLE IF EXISTS `areatrigger_queststart`;

ALTER TABLE `battleground_template`
  CHANGE COLUMN `MaxSpawnDistance` `StartMaxDist` FLOAT NOT NULL DEFAULT 0 AFTER `HordeStartO`;

DROP TABLE IF EXISTS `battlemaster_entry`;
CREATE TABLE `battlemaster_entry` (
  `entry` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Entry of a creature',
  `bg_template` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Battleground template id',
  PRIMARY KEY (`entry`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8;

DROP TABLE IF EXISTS `character_banned`;

ALTER TABLE `conditions`
  DROP PRIMARY KEY,
  ADD COLUMN `SourceId` INT(11) NOT NULL DEFAULT 0 AFTER `SourceEntry`,
  ADD COLUMN `ConditionTarget` TINYINT(3) UNSIGNED NOT NULL DEFAULT 0 AFTER `ConditionTypeOrReference`,
  ADD COLUMN `NegativeCondition` TINYINT(3) UNSIGNED NOT NULL DEFAULT 0 AFTER `ConditionValue3`,
  ADD PRIMARY KEY (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`);

DROP TABLE IF EXISTS `core_string`;

ALTER TABLE `creature`
  DROP COLUMN `DeathState`;

ALTER TABLE `creature_classlevelstats`
  CHANGE COLUMN `basehp0` `basehp0` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 1,
  CHANGE COLUMN `basehp1` `basehp1` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 1,
  CHANGE COLUMN `basehp2` `basehp2` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 1,
  CHANGE COLUMN `basehp3` `basehp3` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 1,
  CHANGE COLUMN `basemana` `basemana` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 1,
  CHANGE COLUMN `basearmor` `basearmor` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 1;

ALTER TABLE `creature_equip_template`
  CHANGE COLUMN `entry` `entry` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 0,
  CHANGE COLUMN `equipentry1` `itemEntry1` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 0,
  CHANGE COLUMN `equipentry2` `itemEntry2` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 0,
  CHANGE COLUMN `equipentry3` `itemEntry3` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 0;

DROP TABLE IF EXISTS `creature_respawn`;

ALTER TABLE `creature_template`
  ADD COLUMN `exp_unk` SMALLINT(2) NOT NULL DEFAULT 0 AFTER `exp`,
  ADD COLUMN `unit_flags2` INT(10) UNSIGNED NOT NULL DEFAULT 0 AFTER `unit_flags`,
  ADD COLUMN `type_flags2` INT(10) UNSIGNED NOT NULL DEFAULT 0 AFTER `type_flags`,
  ADD COLUMN `HoverHeight` FLOAT NOT NULL DEFAULT 1 AFTER `InhabitType`,
  ADD COLUMN `Mana_mod_extra` FLOAT NOT NULL DEFAULT 1 AFTER `Mana_mod`;

DROP TABLE IF EXISTS `creature_transport`;
CREATE TABLE `creature_transport` (
  `guid` INT(11) NOT NULL AUTO_INCREMENT COMMENT 'GUID of NPC on transport - not the same as creature.guid',
  `transport_entry` INT(11) NOT NULL COMMENT 'Transport entry',
  `npc_entry` INT(11) NOT NULL COMMENT 'NPC entry',
  `TransOffsetX` FLOAT NOT NULL DEFAULT '0',
  `TransOffsetY` FLOAT NOT NULL DEFAULT '0',
  `TransOffsetZ` FLOAT NOT NULL DEFAULT '0',
  `TransOffsetO` FLOAT NOT NULL DEFAULT '0',
  `emote` INT(11) NOT NULL,
  PRIMARY KEY (`transport_entry`,`guid`),
  UNIQUE KEY `entry` (`transport_entry`,`guid`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8;

ALTER TABLE `disenchant_loot_template`
  CHANGE COLUMN `entry` `entry` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Recommended id selection: item_level*100 + item_quality',
  CHANGE COLUMN `item` `item` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  CHANGE COLUMN `ChanceOrQuestChance` `ChanceOrQuestChance` FLOAT NOT NULL DEFAULT '100',
  CHANGE COLUMN `lootmode` `lootmode` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '1',
  CHANGE COLUMN `groupid` `groupid` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  CHANGE COLUMN `mincountOrRef` `mincountOrRef` MEDIUMINT(9) NOT NULL DEFAULT '1',
  CHANGE COLUMN `maxcount` `maxcount` TINYINT(3) UNSIGNED NOT NULL DEFAULT '1',
  ADD PRIMARY KEY (`entry`,`item`);

DROP TABLE IF EXISTS `emuopcodes`;

ALTER TABLE `game_event`
  CHANGE COLUMN `entry` `eventEntry` SMALLINT(3) UNSIGNED NOT NULL;

DROP TABLE IF EXISTS `game_event_battleground_holiday`;
CREATE TABLE `game_event_battleground_holiday` (
  `eventEntry` TINYINT(3) UNSIGNED NOT NULL COMMENT 'Entry of the game event',
  `bgflag` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`eventEntry`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8;

ALTER TABLE `game_event_condition`
  CHANGE COLUMN `event_id` `eventEntry` TINYINT(3) UNSIGNED NOT NULL COMMENT 'Entry of the game event';

ALTER TABLE `game_event_creature`
  DROP PRIMARY KEY,
  CHANGE COLUMN `event` `eventEntry` SMALLINT(5) NOT NULL COMMENT 'Entry of the game event. Put negative entry to remove during event.',
  CHANGE COLUMN `guid` `guid` INT(10) UNSIGNED NOT NULL AFTER `eventEntry`,
  ADD PRIMARY KEY (`guid`,`eventEntry`);

ALTER TABLE `game_event_creature_quest`
  CHANGE COLUMN `event` `eventEntry` SMALLINT(5) UNSIGNED NOT NULL COMMENT 'Entry of the game event.',
  CHANGE COLUMN `id` `id` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 0 AFTER `eventEntry`,
  CHANGE COLUMN `quest` `quest` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 0 AFTER `id`;

ALTER TABLE `game_event_gameobject`
  DROP PRIMARY KEY,
  CHANGE COLUMN `event` `eventEntry` SMALLINT(4) NOT NULL COMMENT 'Entry of the game event. Put negative entry to remove during event.',
  CHANGE COLUMN `guid` `guid` INT(10) UNSIGNED NOT NULL AFTER `eventEntry`,
  ADD PRIMARY KEY (`guid`,`eventEntry`);

ALTER TABLE `game_event_gameobject_quest`
  CHANGE COLUMN `event` `eventEntry` SMALLINT(5) UNSIGNED NOT NULL COMMENT 'Entry of the game event.',
  CHANGE COLUMN `id` `id` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 0 AFTER `eventEntry`,
  CHANGE COLUMN `quest` `quest` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 0 AFTER `id`;

ALTER TABLE `game_event_model_equip`
  CHANGE COLUMN `event` `eventEntry` SMALLINT(5) NOT NULL COMMENT 'Entry of the game event.',
  CHANGE COLUMN `guid` `guid` INT(10) UNSIGNED NOT NULL DEFAULT 0 AFTER `eventEntry`,
  CHANGE COLUMN `modelid` `modelid` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 0 AFTER `guid`,
  CHANGE COLUMN `equipment_id` `equipment_id` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 0 AFTER `modelid`;

DROP TABLE IF EXISTS `game_event_npc_gossip`;

ALTER TABLE `game_event_npc_vendor`
  DROP PRIMARY KEY,
  CHANGE COLUMN `event` `eventEntry` SMALLINT(5) UNSIGNED NOT NULL COMMENT 'Entry of the game event.',
  ADD COLUMN `type` TINYINT UNSIGNED NOT NULL DEFAULT 1 AFTER `ExtendedCost`,
  ADD PRIMARY KEY (`guid`,`item`,`ExtendedCost`,`type`);

ALTER TABLE `game_event_npcflag`
  DROP PRIMARY KEY,
  CHANGE COLUMN `event_id` `eventEntry` SMALLINT(5) UNSIGNED NOT NULL COMMENT 'Entry of the game event.',
  CHANGE COLUMN `guid` `guid` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 0 AFTER `eventEntry`,
  CHANGE COLUMN `npcflag` `npcflag` INT(10) UNSIGNED NOT NULL DEFAULT 0 AFTER `guid`,
  ADD PRIMARY KEY (`guid`,`eventEntry`);

ALTER TABLE `game_event_pool`
  CHANGE COLUMN `event` `eventEntry` SMALLINT(5) NOT NULL COMMENT 'Entry of the game event. Put negative entry to remove during event.' FIRST;

ALTER TABLE `game_event_prerequisite`
  CHANGE COLUMN `event_id` `eventEntry` SMALLINT(5) UNSIGNED NOT NULL COMMENT 'Entry of the game event.';

ALTER TABLE `game_event_quest_condition`
  CHANGE COLUMN `event_id` `eventEntry` SMALLINT(5) UNSIGNED NOT NULL COMMENT 'Entry of the game event.';

DROP TABLE IF EXISTS `game_event_seasonal_questrelation`;
CREATE TABLE `game_event_seasonal_questrelation` (
  `questId` INT(10) UNSIGNED NOT NULL COMMENT 'Quest Identifier',
  `eventEntry` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Entry of the game event',
  PRIMARY KEY (`questId`,`eventEntry`),
  KEY `idx_quest` (`questId`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8 COMMENT='Player System';

DROP TABLE IF EXISTS `gameobject_respawn`;

DROP TABLE IF EXISTS `gameobject_scripts`;
CREATE TABLE `gameobject_scripts` (
  `id` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `delay` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `command` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `datalong` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `datalong2` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `dataint` INT(11) NOT NULL DEFAULT '0',
  `x` FLOAT NOT NULL DEFAULT '0',
  `y` FLOAT NOT NULL DEFAULT '0',
  `z` FLOAT NOT NULL DEFAULT '0',
  `o` FLOAT NOT NULL DEFAULT '0'
) ENGINE=MyISAM DEFAULT CHARSET=utf8;

DROP TABLE IF EXISTS `hotfix_data`;
CREATE TABLE `hotfix_data` (
  `entry` int(10) unsigned NOT NULL,
  `type` int(10) unsigned NOT NULL DEFAULT '0',
  `hotfixDate` datetime NOT NULL DEFAULT '0000-00-00 00:00:00',
  PRIMARY KEY (`entry`,`type`,`hotfixDate`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8;

DROP TABLE IF EXISTS `instance`;

DROP TABLE IF EXISTS `instance_encounters`;
CREATE TABLE `instance_encounters` (
  `entry` INT(10) UNSIGNED NOT NULL COMMENT 'Unique entry from DungeonEncounter.dbc',
  `creditType` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `creditEntry` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `lastEncounterDungeon` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'If not 0, LfgDungeon.dbc entry for the instance it is last encounter in',
  `comment` VARCHAR(255) NOT NULL DEFAULT '',
  PRIMARY KEY (`entry`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8;

ALTER TABLE `instance_template`
  MODIFY COLUMN `parent` SMALLINT(5) UNSIGNED NOT NULL,
  DROP COLUMN `startLocX`,
  DROP COLUMN `startLocY`,
  DROP COLUMN `startLocZ`,
  DROP COLUMN `startLocO`,
  MODIFY COLUMN `allowMount` TINYINT(3) UNSIGNED NOT NULL DEFAULT 0;

DROP TABLE IF EXISTS `ip2nation`;
CREATE TABLE `ip2nation` (
  `ip` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `country` CHAR(2) NOT NULL DEFAULT '',
  KEY `ip` (`ip`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

DROP TABLE IF EXISTS `ip2nationcountries`;
CREATE TABLE `ip2nationcountries` (
  `code` VARCHAR(4) NOT NULL DEFAULT '',
  `iso_code_2` VARCHAR(2) NOT NULL DEFAULT '',
  `iso_code_3` VARCHAR(3) DEFAULT '',
  `iso_country` VARCHAR(255) NOT NULL DEFAULT '',
  `country` VARCHAR(255) NOT NULL DEFAULT '',
  `lat` FLOAT NOT NULL DEFAULT '0',
  `lon` FLOAT NOT NULL DEFAULT '0',
  PRIMARY KEY (`code`),
  KEY `code` (`code`)
) ENGINE=INNODB DEFAULT CHARSET=utf8;

ALTER TABLE `item_loot_template`
  MODIFY COLUMN `maxcount` TINYINT(3) UNSIGNED NOT NULL DEFAULT 1;

DROP TABLE IF EXISTS `item_set_names`;

DROP TABLE IF EXISTS `item_script_names`;
CREATE TABLE `item_script_names` (
  `Id` INT(10) UNSIGNED NOT NULL,
  `ScriptName` VARCHAR(64) NOT NULL,
  PRIMARY KEY (`Id`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;

DROP TABLE IF EXISTS `item_template`;
CREATE TABLE `item_template` (
  `entry` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `class` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `subclass` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `SoundOverrideSubclass` TINYINT(3) NOT NULL DEFAULT '-1',
  `name` VARCHAR(255) NOT NULL DEFAULT '',
  `displayid` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `Quality` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `Flags` BIGINT(20) NOT NULL DEFAULT '0',
  `FlagsExtra` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `Unk430_1` FLOAT UNSIGNED NOT NULL DEFAULT '1',
  `Unk430_2` FLOAT NOT NULL DEFAULT '1',
  `BuyCount` TINYINT(3) UNSIGNED NOT NULL DEFAULT '1',
  `BuyPrice` BIGINT(20) NOT NULL DEFAULT '0',
  `SellPrice` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `InventoryType` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `AllowableClass` INT(11) NOT NULL DEFAULT '-1',
  `AllowableRace` INT(11) NOT NULL DEFAULT '-1',
  `ItemLevel` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `RequiredLevel` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `RequiredSkill` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `RequiredSkillRank` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `requiredspell` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `requiredhonorrank` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `RequiredCityRank` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `RequiredReputationFaction` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `RequiredReputationRank` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `maxcount` INT(11) NOT NULL DEFAULT '0',
  `stackable` INT(11) DEFAULT '1',
  `ContainerSlots` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `stat_type1` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `stat_value1` SMALLINT(6) NOT NULL DEFAULT '0',
  `stat_unk1_1` INT(11) NOT NULL DEFAULT '0',
  `stat_unk2_1` INT(11) NOT NULL DEFAULT '0',
  `stat_type2` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `stat_value2` SMALLINT(6) NOT NULL DEFAULT '0',
  `stat_unk1_2` int(11) NOT NULL DEFAULT '0',
  `stat_unk2_2` int(11) NOT NULL DEFAULT '0',
  `stat_type3` tinyint(3) unsigned NOT NULL DEFAULT '0',
  `stat_value3` smallint(6) NOT NULL DEFAULT '0',
  `stat_unk1_3` int(11) NOT NULL DEFAULT '0',
  `stat_unk2_3` int(11) NOT NULL DEFAULT '0',
  `stat_type4` tinyint(3) unsigned NOT NULL DEFAULT '0',
  `stat_value4` smallint(6) NOT NULL DEFAULT '0',
  `stat_unk1_4` int(11) NOT NULL DEFAULT '0',
  `stat_unk2_4` int(11) NOT NULL DEFAULT '0',
  `stat_type5` tinyint(3) unsigned NOT NULL DEFAULT '0',
  `stat_value5` smallint(6) NOT NULL DEFAULT '0',
  `stat_unk1_5` int(11) NOT NULL DEFAULT '0',
  `stat_unk2_5` int(11) NOT NULL DEFAULT '0',
  `stat_type6` tinyint(3) unsigned NOT NULL DEFAULT '0',
  `stat_value6` smallint(6) NOT NULL DEFAULT '0',
  `stat_unk1_6` int(11) NOT NULL DEFAULT '0',
  `stat_unk2_6` int(11) NOT NULL DEFAULT '0',
  `stat_type7` tinyint(3) unsigned NOT NULL DEFAULT '0',
  `stat_value7` smallint(6) NOT NULL DEFAULT '0',
  `stat_unk1_7` int(11) NOT NULL DEFAULT '0',
  `stat_unk2_7` int(11) NOT NULL DEFAULT '0',
  `stat_type8` tinyint(3) unsigned NOT NULL DEFAULT '0',
  `stat_value8` smallint(6) NOT NULL DEFAULT '0',
  `stat_unk1_8` int(11) NOT NULL DEFAULT '0',
  `stat_unk2_8` int(11) NOT NULL DEFAULT '0',
  `stat_type9` tinyint(3) unsigned NOT NULL DEFAULT '0',
  `stat_value9` smallint(6) NOT NULL DEFAULT '0',
  `stat_unk1_9` int(11) NOT NULL DEFAULT '0',
  `stat_unk2_9` int(11) NOT NULL DEFAULT '0',
  `stat_type10` tinyint(3) unsigned NOT NULL DEFAULT '0',
  `stat_value10` SMALLINT(6) NOT NULL DEFAULT '0',
  `stat_unk1_10` INT(11) NOT NULL DEFAULT '0',
  `stat_unk2_10` INT(11) NOT NULL DEFAULT '0',
  `ScalingStatDistribution` SMALLINT(6) NOT NULL DEFAULT '0',
  `DamageType` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `delay` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '1000',
  `RangedModRange` FLOAT NOT NULL DEFAULT '0',
  `spellid_1` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `spelltrigger_1` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `spellcharges_1` SMALLINT(6) DEFAULT NULL,
  `spellcooldown_1` INT(11) NOT NULL DEFAULT '-1',
  `spellcategory_1` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `spellcategorycooldown_1` INT(11) NOT NULL DEFAULT '-1',
  `spellid_2` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `spelltrigger_2` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `spellcharges_2` SMALLINT(6) DEFAULT NULL,
  `spellcooldown_2` INT(11) NOT NULL DEFAULT '-1',
  `spellcategory_2` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `spellcategorycooldown_2` INT(11) NOT NULL DEFAULT '-1',
  `spellid_3` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `spelltrigger_3` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `spellcharges_3` SMALLINT(6) DEFAULT NULL,
  `spellcooldown_3` INT(11) NOT NULL DEFAULT '-1',
  `spellcategory_3` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `spellcategorycooldown_3` INT(11) NOT NULL DEFAULT '-1',
  `spellid_4` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `spelltrigger_4` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `spellcharges_4` SMALLINT(6) DEFAULT NULL,
  `spellcooldown_4` INT(11) NOT NULL DEFAULT '-1',
  `spellcategory_4` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `spellcategorycooldown_4` INT(11) NOT NULL DEFAULT '-1',
  `spellid_5` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `spelltrigger_5` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `spellcharges_5` SMALLINT(6) DEFAULT NULL,
  `spellcooldown_5` INT(11) NOT NULL DEFAULT '-1',
  `spellcategory_5` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `spellcategorycooldown_5` INT(11) NOT NULL DEFAULT '-1',
  `bonding` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `description` VARCHAR(255) NOT NULL DEFAULT '',
  `PageText` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `LanguageID` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `PageMaterial` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `startquest` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `lockid` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `Material` TINYINT(4) NOT NULL DEFAULT '0',
  `sheath` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `RandomProperty` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `RandomSuffix` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `itemset` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `MaxDurability` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `area` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `Map` SMALLINT(6) NOT NULL DEFAULT '0',
  `BagFamily` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `TotemCategory` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `socketColor_1` TINYINT(4) NOT NULL DEFAULT '0',
  `socketContent_1` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `socketColor_2` TINYINT(4) NOT NULL DEFAULT '0',
  `socketContent_2` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `socketColor_3` TINYINT(4) NOT NULL DEFAULT '0',
  `socketContent_3` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `socketBonus` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `GemProperties` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `ArmorDamageModifier` FLOAT NOT NULL DEFAULT '0',
  `duration` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `ItemLimitCategory` SMALLINT(6) NOT NULL DEFAULT '0',
  `HolidayId` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `StatScalingFactor` FLOAT NOT NULL DEFAULT '0',
  `CurrencySubstitutionId` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `CurrencySubstitutionCount` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `flagsCustom` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `WDBVerified` SMALLINT(6) DEFAULT '1',
  PRIMARY KEY (`entry`),
  KEY `idx_name` (`name`),
  KEY `items_index` (`class`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8 ROW_FORMAT=FIXED COMMENT='Item System';

DROP TABLE IF EXISTS `item_template_addon`;
CREATE TABLE `item_template_addon` (
  `Id` INT(10) UNSIGNED NOT NULL,
  `FlagsCu` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `FoodType` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `MinMoneyLoot` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `MaxMoneyLoot` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `SpellPPMChance` FLOAT UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`Id`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;

DROP TABLE IF EXISTS `lfg_entrances`;
CREATE TABLE `lfg_entrances` (
  `dungeonId` INT(10) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Unique id from LFGDungeons.dbc',
  `name` VARCHAR(255) DEFAULT NULL,
  `position_x` FLOAT NOT NULL DEFAULT '0',
  `position_y` FLOAT NOT NULL DEFAULT '0',
  `position_z` FLOAT NOT NULL DEFAULT '0',
  `orientation` FLOAT NOT NULL DEFAULT '0',
  PRIMARY KEY (`dungeonId`)
) ENGINE=INNODB DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `locales_creature_text`;
CREATE TABLE `locales_creature_text` (
  `entry` INT(10) UNSIGNED NOT NULL,
  `textGroup` TINYINT(3) UNSIGNED NOT NULL,
  `id` INT(10) UNSIGNED NOT NULL,
  `text_loc1` TEXT,
  `text_loc2` TEXT,
  `text_loc3` TEXT,
  `text_loc4` TEXT,
  `text_loc5` TEXT,
  `text_loc6` TEXT,
  `text_loc7` TEXT,
  `text_loc8` TEXT,
  PRIMARY KEY (`entry`,`textGroup`,`id`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8;

DROP TABLE IF EXISTS `locales_item_set_names`;

DROP TABLE IF EXISTS `locales_quest`;
CREATE TABLE `locales_quest` (
  `entry` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `Title_loc1` TEXT,
  `Title_loc2` TEXT,
  `Title_loc3` TEXT,
  `Title_loc4` TEXT,
  `Title_loc5` TEXT,
  `Title_loc6` TEXT,
  `Title_loc7` TEXT,
  `Title_loc8` TEXT,
  `Details_loc1` TEXT,
  `Details_loc2` TEXT,
  `Details_loc3` TEXT,
  `Details_loc4` TEXT,
  `Details_loc5` TEXT,
  `Details_loc6` TEXT,
  `Details_loc7` TEXT,
  `Details_loc8` TEXT,
  `Objectives_loc1` TEXT,
  `Objectives_loc2` TEXT,
  `Objectives_loc3` TEXT,
  `Objectives_loc4` TEXT,
  `Objectives_loc5` TEXT,
  `Objectives_loc6` TEXT,
  `Objectives_loc7` TEXT,
  `Objectives_loc8` TEXT,
  `OfferRewardText_loc1` TEXT,
  `OfferRewardText_loc2` TEXT,
  `OfferRewardText_loc3` TEXT,
  `OfferRewardText_loc4` TEXT,
  `OfferRewardText_loc5` TEXT,
  `OfferRewardText_loc6` TEXT,
  `OfferRewardText_loc7` TEXT,
  `OfferRewardText_loc8` TEXT,
  `RequestItemsText_loc1` TEXT,
  `RequestItemsText_loc2` TEXT,
  `RequestItemsText_loc3` TEXT,
  `RequestItemsText_loc4` TEXT,
  `RequestItemsText_loc5` TEXT,
  `RequestItemsText_loc6` TEXT,
  `RequestItemsText_loc7` TEXT,
  `RequestItemsText_loc8` TEXT,
  `EndText_loc1` TEXT,
  `EndText_loc2` TEXT,
  `EndText_loc3` TEXT,
  `EndText_loc4` TEXT,
  `EndText_loc5` TEXT,
  `EndText_loc6` TEXT,
  `EndText_loc7` TEXT,
  `EndText_loc8` TEXT,
  `CompletedText_loc1` TEXT,
  `CompletedText_loc2` TEXT,
  `CompletedText_loc3` TEXT,
  `CompletedText_loc4` TEXT,
  `CompletedText_loc5` TEXT,
  `CompletedText_loc6` TEXT,
  `CompletedText_loc7` TEXT,
  `CompletedText_loc8` TEXT,
  `ObjectiveText1_loc1` TEXT,
  `ObjectiveText1_loc2` TEXT,
  `ObjectiveText1_loc3` TEXT,
  `ObjectiveText1_loc4` TEXT,
  `ObjectiveText1_loc5` TEXT,
  `ObjectiveText1_loc6` TEXT,
  `ObjectiveText1_loc7` TEXT,
  `ObjectiveText1_loc8` TEXT,
  `ObjectiveText2_loc1` TEXT,
  `ObjectiveText2_loc2` TEXT,
  `ObjectiveText2_loc3` TEXT,
  `ObjectiveText2_loc4` TEXT,
  `ObjectiveText2_loc5` TEXT,
  `ObjectiveText2_loc6` TEXT,
  `ObjectiveText2_loc7` TEXT,
  `ObjectiveText2_loc8` TEXT,
  `ObjectiveText3_loc1` TEXT,
  `ObjectiveText3_loc2` TEXT,
  `ObjectiveText3_loc3` TEXT,
  `ObjectiveText3_loc4` TEXT,
  `ObjectiveText3_loc5` TEXT,
  `ObjectiveText3_loc6` TEXT,
  `ObjectiveText3_loc7` TEXT,
  `ObjectiveText3_loc8` TEXT,
  `ObjectiveText4_loc1` TEXT,
  `ObjectiveText4_loc2` TEXT,
  `ObjectiveText4_loc3` TEXT,
  `ObjectiveText4_loc4` TEXT,
  `ObjectiveText4_loc5` TEXT,
  `ObjectiveText4_loc6` TEXT,
  `ObjectiveText4_loc7` TEXT,
  `ObjectiveText4_loc8` TEXT,
  `QuestGiverTextWindow_loc1` TEXT,
  `QuestGiverTextWindow_loc2` TEXT,
  `QuestGiverTextWindow_loc3` TEXT,
  `QuestGiverTextWindow_loc4` TEXT,
  `QuestGiverTextWindow_loc5` TEXT,
  `QuestGiverTextWindow_loc6` TEXT,
  `QuestGiverTextWindow_loc7` TEXT,
  `QuestGiverTextWindow_loc8` TEXT,
  `QuestGiverTargetName_loc1` TEXT,
  `QuestGiverTargetName_loc2` TEXT,
  `QuestGiverTargetName_loc3` TEXT,
  `QuestGiverTargetName_loc4` TEXT,
  `QuestGiverTargetName_loc5` TEXT,
  `QuestGiverTargetName_loc6` TEXT,
  `QuestGiverTargetName_loc7` TEXT,
  `QuestGiverTargetName_loc8` TEXT,
  `QuestTurnTextWindow_loc1` TEXT,
  `QuestTurnTextWindow_loc2` TEXT,
  `QuestTurnTextWindow_loc3` TEXT,
  `QuestTurnTextWindow_loc4` TEXT,
  `QuestTurnTextWindow_loc5` TEXT,
  `QuestTurnTextWindow_loc6` TEXT,
  `QuestTurnTextWindow_loc7` TEXT,
  `QuestTurnTextWindow_loc8` TEXT,
  `QuestTurnTargetName_loc1` TEXT,
  `QuestTurnTargetName_loc2` TEXT,
  `QuestTurnTargetName_loc3` TEXT,
  `QuestTurnTargetName_loc4` TEXT,
  `QuestTurnTargetName_loc5` TEXT,
  `QuestTurnTargetName_loc6` TEXT,
  `QuestTurnTargetName_loc7` TEXT,
  `QuestTurnTargetName_loc8` TEXT,
  PRIMARY KEY (`entry`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8;

DROP TABLE IF EXISTS `mailbox_queue`;

ALTER TABLE `npc_trainer`
  DROP COLUMN `KillCredit`;

ALTER TABLE `npc_vendor`
  DROP PRIMARY KEY,
  MODIFY COLUMN `maxcount` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT 0,
  ADD COLUMN `type` TINYINT(3) UNSIGNED NOT NULL DEFAULT 1 AFTER `ExtendedCost`,
  ADD PRIMARY KEY (`entry`,`item`,`ExtendedCost`,`type`);

DROP TABLE IF EXISTS `phase_definitions`;
CREATE TABLE `phase_definitions` (
  `zoneId` MEDIUMINT(7) UNSIGNED NOT NULL DEFAULT '0',
  `entry` SMALLINT(5) UNSIGNED NOT NULL AUTO_INCREMENT,
  `phasemask` BIGINT(20) UNSIGNED NOT NULL DEFAULT '0',
  `phaseId` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `terrainswapmap` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `flags` TINYINT(3) UNSIGNED DEFAULT '0',
  `comment` TEXT,
  PRIMARY KEY (`zoneId`,`entry`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8;

DROP TABLE IF EXISTS `player_classlevelstats`;

ALTER TABLE `player_factionchange_achievement`
  MODIFY COLUMN `alliance_id` INT(10) UNSIGNED NOT NULL,
  MODIFY COLUMN `horde_id` INT(10) UNSIGNED NOT NULL;

ALTER TABLE `player_factionchange_items`
  MODIFY COLUMN `race_A` INT(10) UNSIGNED NOT NULL,
  MODIFY COLUMN `alliance_id` INT(10) UNSIGNED NOT NULL,
  MODIFY COLUMN `commentA` TEXT,
  MODIFY COLUMN `race_H` INT(10) UNSIGNED NOT NULL,
  MODIFY COLUMN `horde_id` INT(10) UNSIGNED NOT NULL,
  MODIFY COLUMN `commentH` TEXT;

ALTER TABLE `player_factionchange_reputations`
  MODIFY COLUMN `alliance_id` INT(10) UNSIGNED NOT NULL,
  MODIFY COLUMN `horde_id` INT(10) UNSIGNED NOT NULL;

ALTER TABLE `player_factionchange_spells`
  MODIFY COLUMN `alliance_id` INT(10) UNSIGNED NOT NULL,
  MODIFY COLUMN `horde_id` INT(10) UNSIGNED NOT NULL;

DROP TABLE IF EXISTS `player_factionchange_titles`;
CREATE TABLE `player_factionchange_titles` (
  `alliance_id` INT(8) NOT NULL,
  `horde_id` INT(8) NOT NULL,
  PRIMARY KEY (`alliance_id`,`horde_id`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8;

ALTER TABLE `player_xp_for_level`
  MODIFY COLUMN `lvl` TINYINT(3) UNSIGNED NOT NULL;

ALTER TABLE `playercreateinfo_action`
  DROP KEY `race`,
  MODIFY COLUMN `race` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `class` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `button` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `action` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `type` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  ADD PRIMARY KEY (`race`,`class`,`button`);

DROP TABLE IF EXISTS `pool_quest_save`;

ALTER TABLE `quest_poi`
  DROP KEY `questId`,
  DROP KEY `id`;

DROP TABLE IF EXISTS `quest_poi_new`;
CREATE TABLE `quest_poi_new` LIKE `quest_poi`;

ALTER TABLE `quest_poi_new`
  ADD PRIMARY KEY (`questId`,`id`);

INSERT IGNORE INTO `quest_poi_new`
  SELECT * FROM `quest_poi`;

DROP TABLE `quest_poi`;
RENAME TABLE `quest_poi_new` TO `quest_poi`;

ALTER TABLE `quest_poi_points`
  DROP KEY `questId_id`;

DROP TABLE IF EXISTS `quest_poi_points_new`;
CREATE TABLE `quest_poi_points_new` LIKE `quest_poi_points`;

ALTER TABLE `quest_poi_points_new`
  ADD PRIMARY KEY (`questId`,`id`,`idx`);

INSERT IGNORE INTO `quest_poi_points_new`
  SELECT * FROM `quest_poi_points`;

DROP TABLE `quest_poi_points`;
RENAME TABLE `quest_poi_points_new` TO `quest_poi_points`;

ALTER TABLE `quest_template`
  DROP COLUMN `QuestStartType`,
  MODIFY COLUMN `Id` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `Method` TINYINT(3) UNSIGNED NOT NULL DEFAULT '2',
  MODIFY COLUMN `Level` SMALLINT(3) NOT NULL DEFAULT '1',
  MODIFY COLUMN `MinLevel` SMALLINT(6) NOT NULL DEFAULT '0',
  MODIFY COLUMN `MaxLevel` SMALLINT(6) NOT NULL DEFAULT '0',
  MODIFY COLUMN `ZoneOrSort` SMALLINT(6) NOT NULL DEFAULT '0',
  MODIFY COLUMN `Type` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `SuggestedPlayers` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `LimitTime` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredClasses` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredRaces` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSkillId` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSkillPoints` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredFactionId1` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredFactionId2` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredFactionValue1` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredFactionValue2` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredMinRepFaction` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredMaxRepFaction` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredMinRepValue` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredMaxRepValue` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `PrevQuestId` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `NextQuestId` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `ExclusiveGroup` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `NextQuestIdChain` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardXPId` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardOrRequiredMoney` INT(11) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardMoneyMaxLevel` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardSpell` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardSpellCast` INT(11) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardHonor` INT(11) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardHonorMultiplier` FLOAT NOT NULL DEFAULT '1',
  MODIFY COLUMN `RewardMailTemplateId` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardMailDelay` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `SourceItemId` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `SourceItemCount` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `SourceSpellId` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `Flags` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `SpecialFlags` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `MinimapTargetMark` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardTitleId` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredPlayerKills` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardTalents` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardArenaPoints` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardSkillId` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardSkillPoints` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardReputationMask` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `QuestGiverPortrait` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `QuestTurnInPortrait` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardItemId1` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardItemId2` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardItemId3` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardItemId4` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardItemCount1` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardItemCount2` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardItemCount3` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardItemCount4` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardChoiceItemId1` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardChoiceItemId2` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardChoiceItemId3` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardChoiceItemId4` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardChoiceItemId5` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardChoiceItemId6` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardChoiceItemCount1` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardChoiceItemCount2` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardChoiceItemCount3` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardChoiceItemCount4` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardChoiceItemCount5` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardChoiceItemCount6` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardFactionId1` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'faction id from Faction.dbc in this case',
  MODIFY COLUMN `RewardFactionId2` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'faction id from Faction.dbc in this case',
  MODIFY COLUMN `RewardFactionId3` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'faction id from Faction.dbc in this case',
  MODIFY COLUMN `RewardFactionId4` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'faction id from Faction.dbc in this case',
  MODIFY COLUMN `RewardFactionId5` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'faction id from Faction.dbc in this case',
  MODIFY COLUMN `RewardFactionValueId1` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardFactionValueId2` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardFactionValueId3` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardFactionValueId4` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardFactionValueId5` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardFactionValueIdOverride1` INT(11) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardFactionValueIdOverride2` INT(11) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardFactionValueIdOverride3` INT(11) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardFactionValueIdOverride4` INT(11) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardFactionValueIdOverride5` INT(11) NOT NULL DEFAULT '0',
  MODIFY COLUMN `PointMapId` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `PointX` FLOAT NOT NULL DEFAULT '0',
  MODIFY COLUMN `PointY` FLOAT NOT NULL DEFAULT '0',
  MODIFY COLUMN `PointOption` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `Title` TEXT,
  MODIFY COLUMN `Objectives` TEXT,
  MODIFY COLUMN `Details` TEXT,
  MODIFY COLUMN `EndText` TEXT,
  MODIFY COLUMN `OfferRewardText` TEXT,
  MODIFY COLUMN `RequestItemsText` TEXT,
  MODIFY COLUMN `CompletedText` TEXT,
  MODIFY COLUMN `RequiredNpcOrGo1` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredNpcOrGo2` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredNpcOrGo3` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredNpcOrGo4` MEDIUMINT(8) NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredNpcOrGoCount1` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredNpcOrGoCount2` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredNpcOrGoCount3` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredNpcOrGoCount4` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSourceItemId1` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSourceItemId2` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSourceItemId3` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSourceItemId4` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSourceItemCount1` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSourceItemCount2` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSourceItemCount3` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSourceItemCount4` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredItemId1` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredItemId2` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredItemId3` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredItemId4` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredItemId5` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredItemId6` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredItemCount1` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredItemCount2` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredItemCount3` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredItemCount4` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredItemCount5` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredItemCount6` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSpell` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSpellCast1` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSpellCast2` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSpellCast3` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredSpellCast4` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `ObjectiveText1` TEXT,
  MODIFY COLUMN `ObjectiveText2` TEXT,
  MODIFY COLUMN `ObjectiveText3` TEXT,
  MODIFY COLUMN `ObjectiveText4` TEXT,
  MODIFY COLUMN `RewardCurrencyId1` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardCurrencyId2` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardCurrencyId3` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardCurrencyId4` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardCurrencyCount1` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardCurrencyCount2` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardCurrencyCount3` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RewardCurrencyCount4` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredCurrencyId1` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredCurrencyId2` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredCurrencyId3` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredCurrencyId4` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredCurrencyCount1` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredCurrencyCount2` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredCurrencyCount3` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `RequiredCurrencyCount4` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `QuestGiverTextWindow` TEXT,
  MODIFY COLUMN `QuestGiverTargetName` TEXT,
  MODIFY COLUMN `QuestTurnTextWindow` TEXT,
  MODIFY COLUMN `QuestTurnTargetName` TEXT,
  MODIFY COLUMN `SoundAccept` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '890',
  MODIFY COLUMN `SoundTurnIn` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '878',
  MODIFY COLUMN `DetailsEmote1` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `DetailsEmote2` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `DetailsEmote3` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `DetailsEmote4` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `DetailsEmoteDelay1` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `DetailsEmoteDelay2` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `DetailsEmoteDelay3` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `DetailsEmoteDelay4` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `EmoteOnIncomplete` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `EmoteOnComplete` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `OfferRewardEmote1` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `OfferRewardEmote2` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `OfferRewardEmote3` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `OfferRewardEmote4` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `OfferRewardEmoteDelay1` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `OfferRewardEmoteDelay2` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `OfferRewardEmoteDelay3` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `OfferRewardEmoteDelay4` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `StartScript` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `CompleteScript` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `WDBVerified` SMALLINT(6) NOT NULL DEFAULT '1',
  ADD COLUMN `Unknown0` TINYINT(2) UNSIGNED NOT NULL DEFAULT '0' AFTER `RequiredSpellCast4`;

ALTER TABLE `reputation_spillover_template`
  ADD COLUMN `faction5` SMALLINT(5) UNSIGNED NOT NULL DEFAULT 0,
  ADD COLUMN `rate_5` FLOAT NOT NULL DEFAULT 0,
  ADD COLUMN `rank_5` TINYINT(3) UNSIGNED NOT NULL DEFAULT 0;

DROP TABLE IF EXISTS `skyfire_string`;

DROP TABLE IF EXISTS `spell_phase`;
CREATE TABLE `spell_phase` (
  `id` MEDIUMINT(7) UNSIGNED NOT NULL DEFAULT '0',
  `phasemask` BIGINT(20) UNSIGNED NOT NULL DEFAULT '1',
  `terrainswapmap` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8;

DROP TABLE IF EXISTS `spell_proc`;
CREATE TABLE `spell_proc` (
  `spellId` MEDIUMINT(8) NOT NULL DEFAULT '0',
  `schoolMask` TINYINT(4) NOT NULL DEFAULT '0',
  `spellFamilyName` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  `spellFamilyMask0` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `spellFamilyMask1` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `spellFamilyMask2` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `typeMask` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `spellTypeMask` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `spellPhaseMask` INT(11) NOT NULL DEFAULT '0',
  `hitMask` INT(11) NOT NULL DEFAULT '0',
  `attributesMask` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `ratePerMinute` FLOAT NOT NULL DEFAULT '0',
  `chance` FLOAT NOT NULL DEFAULT '0',
  `cooldown` FLOAT UNSIGNED NOT NULL DEFAULT '0',
  `charges` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`spellId`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8;

ALTER TABLE `spell_enchant_proc_data`
  MODIFY COLUMN `procEx` INT(10) UNSIGNED NOT NULL DEFAULT '0';

ALTER TABLE `spell_group`
  MODIFY COLUMN `id` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  ADD PRIMARY KEY (`id`,`spell_id`);

UPDATE `spell_proc_event`
  SET `SpellFamilyMask0` = 0
  WHERE `spellFamilyMask0` IS NULL;

UPDATE `spell_proc_event`
  SET `SpellFamilyMask1` = 0
  WHERE `spellFamilyMask1` IS NULL;

UPDATE `spell_proc_event`
  SET `SpellFamilyMask2` = 0
  WHERE `spellFamilyMask2` IS NULL;

ALTER TABLE `spell_proc_event`
  MODIFY COLUMN `entry` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `SchoolMask` TINYINT(4) NOT NULL DEFAULT '0',
  MODIFY COLUMN `SpellFamilyName` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `SpellFamilyMask0` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `SpellFamilyMask1` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `SpellFamilyMask2` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `procFlags` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `procEx` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  MODIFY COLUMN `ppmRate` FLOAT NOT NULL DEFAULT '0',
  MODIFY COLUMN `CustomChance` FLOAT NOT NULL DEFAULT '0',
  MODIFY COLUMN `Cooldown` INT(10) UNSIGNED NOT NULL DEFAULT '0';

DROP TABLE IF EXISTS `spell_threat`;
CREATE TABLE `spell_threat` (
  `entry` MEDIUMINT(8) UNSIGNED NOT NULL,
  `flatMod` INT(11) DEFAULT NULL,
  `pctMod` FLOAT NOT NULL DEFAULT '1' COMMENT 'threat multiplier for damage/healing',
  `apPctMod` FLOAT NOT NULL DEFAULT '0' COMMENT 'additional threat bonus from attack power',
  PRIMARY KEY (`entry`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8 ROW_FORMAT=FIXED;

ALTER TABLE `vehicle_accessory`
  ADD COLUMN `summontype` TINYINT(3) UNSIGNED NOT NULL DEFAULT '6' COMMENT 'see enum TempSummonType',
  ADD COLUMN `summontimer` INT(10) UNSIGNED NOT NULL DEFAULT '30000' COMMENT 'timer, only relevant for certain summontypes';

RENAME TABLE `vehicle_accessory` TO `vehicle_template_accessory`;

CREATE TABLE `vehicle_accessory` (
  `guid` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `accessory_entry` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
  `seat_id` TINYINT(4) NOT NULL DEFAULT '0',
  `minion` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
  `description` TEXT NOT NULL,
  `summontype` TINYINT(3) UNSIGNED NOT NULL DEFAULT '6' COMMENT 'see enum TempSummonType',
  `summontimer` INT(10) UNSIGNED NOT NULL DEFAULT '30000' COMMENT 'timer, only relevant for certain summontypes',
  PRIMARY KEY (`guid`,`seat_id`)
) ENGINE=MyISAM DEFAULT CHARSET=utf8 ROW_FORMAT=FIXED;

DROP TABLE `vehicle_scaling_info`;

ALTER TABLE `version`
  DROP COLUMN `script_version`;

ALTER TABLE `warden_data_result`
  MODIFY COLUMN `id` SMALLINT(5) UNSIGNED NOT NULL AUTO_INCREMENT,
  CHANGE COLUMN `check` `type` TINYINT(3) UNSIGNED DEFAULT NULL,
  MODIFY COLUMN `data` VARCHAR(48) DEFAULT NULL,
  MODIFY COLUMN `str` VARCHAR(20) DEFAULT NULL,
  MODIFY COLUMN `address` INT(10) UNSIGNED DEFAULT NULL,
  MODIFY COLUMN `length` TINYINT(3) UNSIGNED DEFAULT NULL,
  MODIFY COLUMN `result` VARCHAR(24) DEFAULT NULL,
  MODIFY COLUMN `COMMENT` VARCHAR(50) DEFAULT NULL;

RENAME TABLE `warden_data_result` TO `warden_checks`;

DROP TABLE IF EXISTS `waypoint_data_new`;
CREATE TABLE `waypoint_data_new` LIKE `waypoint_data`;

ALTER TABLE `waypoint_data_new`
  ADD PRIMARY KEY (`id`,`point`);

INSERT IGNORE INTO `waypoint_data_new`
  SELECT * FROM `waypoint_data`;

DROP TABLE `waypoint_data`;
RENAME TABLE `waypoint_data_new` TO `waypoint_data`;

DELETE FROM `spell_area` WHERE `spell` = 49416 AND `area` = 4430 AND `quest_start_active` = 0;

ALTER TABLE `spell_area` ADD COLUMN `quest_start_status` INT(11) NOT NULL DEFAULT 64; -- default is QUEST_STATUS_REWARDED
ALTER TABLE `spell_area` ADD COLUMN `quest_end_status` INT(11) NOT NULL DEFAULT 11; -- default is QUEST_STATUS_COMPLETE | QUEST_STATUS_NONE | QUEST_STATUS_INCOMPLETE
UPDATE spell_area SET `quest_start_status` = (1 << 6) | (1 << 3) | (1 << 1) WHERE `quest_start_active` = 1;
ALTER TABLE spell_area DROP COLUMN `quest_start_active`;
