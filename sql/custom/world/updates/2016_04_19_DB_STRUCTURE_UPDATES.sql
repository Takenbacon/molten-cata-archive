ALTER TABLE creature_equip_template
    ADD COLUMN `VerifiedBuild` smallint(5) DEFAULT '0' AFTER `itemEntry3`;

-- creature_equip_template
ALTER TABLE `creature_equip_template`
CHANGE `entry` `CreatureID` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
CHANGE `id` `ID` TINYINT(3) UNSIGNED NOT NULL DEFAULT '1',
CHANGE `itemEntry1` `ItemID1` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
CHANGE `itemEntry2` `ItemID2` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0',
CHANGE `itemEntry3` `ItemID3` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0';
    
ALTER TABLE `creature_template` DROP `faction_H`;
ALTER TABLE `creature_template` CHANGE `faction_A` `faction` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0';

ALTER TABLE gameobject_template
    CHANGE `WDBVerified` `VerifiedBuild` smallint(5) DEFAULT '1';

ALTER TABLE `creature_template`
	ADD COLUMN `leash_range` FLOAT UNSIGNED NOT NULL DEFAULT '0' AFTER `flags_extra`;
    
ALTER TABLE `creature`
    DROP `AreaID`,
    ADD COLUMN `zoneId` smallint(5) unsigned NOT NULL DEFAULT '0' COMMENT 'Zone Identifier' AFTER `map`,
    ADD COLUMN `areaId` smallint(5) unsigned NOT NULL DEFAULT '0' COMMENT 'Area Identifier' AFTER `zoneId`;

ALTER TABLE `gameobject`
    DROP `AreaID`,
    ADD COLUMN `zoneId` smallint(5) unsigned NOT NULL DEFAULT '0' COMMENT 'Zone Identifier' AFTER `map`,
    ADD COLUMN `areaId` smallint(5) unsigned NOT NULL DEFAULT '0' COMMENT 'Area Identifier' AFTER `zoneId`;

ALTER TABLE `creature_template`
    ADD COLUMN `trainer_spell` mediumint(8) unsigned NOT NULL DEFAULT '0' AFTER `trainer_type`;

ALTER TABLE `creature_template`
    CHANGE `WDBVerified` `VerifiedBuild` smallint(5) DEFAULT '1';
    
ALTER TABLE `waypoint_data` CHANGE `move_flag` `move_type` INT(11) NOT NULL DEFAULT 0;


ALTER TABLE `creature_text`
    ADD `BroadcastTextId` MEDIUMINT(6) DEFAULT 0 NOT NULL,
    ADD COLUMN `TextRange` TINYINT(3) UNSIGNED DEFAULT 0 NOT NULL AFTER `BroadcastTextId`;

ALTER TABLE `npc_text` ADD `BroadcastTextID0` MEDIUMINT(6) DEFAULT 0 NOT NULL AFTER `text0_1`;
ALTER TABLE `npc_text` ADD `BroadcastTextID1` MEDIUMINT(6) DEFAULT 0 NOT NULL AFTER `text1_1`;
ALTER TABLE `npc_text` ADD `BroadcastTextID2` MEDIUMINT(6) DEFAULT 0 NOT NULL AFTER `text2_1`;
ALTER TABLE `npc_text` ADD `BroadcastTextID3` MEDIUMINT(6) DEFAULT 0 NOT NULL AFTER `text3_1`;
ALTER TABLE `npc_text` ADD `BroadcastTextID4` MEDIUMINT(6) DEFAULT 0 NOT NULL AFTER `text4_1`;
ALTER TABLE `npc_text` ADD `BroadcastTextID5` MEDIUMINT(6) DEFAULT 0 NOT NULL AFTER `text5_1`;
ALTER TABLE `npc_text` ADD `BroadcastTextID6` MEDIUMINT(6) DEFAULT 0 NOT NULL AFTER `text6_1`;
ALTER TABLE `npc_text` ADD `BroadcastTextID7` MEDIUMINT(6) DEFAULT 0 NOT NULL AFTER `text7_1`;

ALTER TABLE `npc_text`
    CHANGE `prob0` `Probability0` FLOAT NOT NULL DEFAULT '0',
    CHANGE `prob1` `Probability1` FLOAT NOT NULL DEFAULT '0',
    CHANGE `prob2` `Probability2` FLOAT NOT NULL DEFAULT '0',
    CHANGE `prob3` `Probability3` FLOAT NOT NULL DEFAULT '0',
    CHANGE `prob4` `Probability4` FLOAT NOT NULL DEFAULT '0',
    CHANGE `prob5` `Probability5` FLOAT NOT NULL DEFAULT '0',
    CHANGE `prob6` `Probability6` FLOAT NOT NULL DEFAULT '0',
    CHANGE `prob7` `Probability7` FLOAT NOT NULL DEFAULT '0';

ALTER TABLE `npc_text`
    CHANGE `WDBVerified` `VerifiedBuild` smallint(5) DEFAULT '1';

ALTER TABLE `spell_target_position`
    CHANGE `id` `ID` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0' COMMENT 'Identifier',
    CHANGE `effIndex` `EffectIndex` TINYINT(3) UNSIGNED NOT NULL DEFAULT '0',
    CHANGE `target_map` `MapID` SMALLINT(5) UNSIGNED NOT NULL DEFAULT '0',
    CHANGE `target_position_x` `PositionX` FLOAT NOT NULL DEFAULT '0',
    CHANGE `target_position_y` `PositionY` FLOAT NOT NULL DEFAULT '0',
    CHANGE `target_position_z` `PositionZ` FLOAT NOT NULL DEFAULT '0',
    CHANGE `target_orientation` `Orientation` FLOAT NOT NULL DEFAULT '0';

ALTER TABLE `creature`
    ADD COLUMN `VerifiedBuild` smallint(5) DEFAULT '1';

ALTER TABLE `spell_target_position`
    ADD COLUMN `VerifiedBuild` smallint(5) DEFAULT '1';

ALTER TABLE `gossip_menu_option` ADD `OptionBroadcastTextID` MEDIUMINT(6) DEFAULT 0 NOT NULL AFTER `option_text`;
ALTER TABLE `gossip_menu_option` ADD `BoxBroadcastTextID` MEDIUMINT(6) DEFAULT 0 NOT NULL AFTER `box_text`;
