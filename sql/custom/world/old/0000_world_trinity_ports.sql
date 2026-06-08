-- 422
UPDATE `command` SET `help`='Syntax: .account set addon [$account] #addon\n\nSet user (possible targeted) expansion addon level allowed. Addon values: 0 - normal, 1 - tbc, 2 - wotlk, 3 - cata.' WHERE `name`='account set addon';
UPDATE `command` SET `help`='Syntax: .account addon #addon\nSet expansion addon level allowed. Addon values: 0 - normal, 1 - tbc, 2 - wotlk, 3 - cata.' WHERE `name`='account addon';

DELETE FROM `player_xp_for_level` WHERE `lvl` BETWEEN 80 AND 84;
INSERT INTO `player_xp_for_level` (`lvl`, `xp_for_next_level`) VALUES
(80, 1686300),
(81, 2121500),
(82, 4004000),
(83, 5203400),
(84, 9165100);

DROP TABLE IF EXISTS `item_script_names`;
CREATE TABLE `item_script_names` (
`Id` INT(10) UNSIGNED NOT NULL,
`ScriptName` VARCHAR(64) NOT NULL,
PRIMARY KEY(`Id`)
) ENGINE=MYISAM DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;
INSERT INTO `item_script_names`
SELECT
`item_template`.`entry` AS `Id`,
`item_template`.`ScriptName` AS `ScriptName`
FROM
`item_template`
WHERE
LENGTH(`item_template`.`ScriptName`)>0;
ALTER TABLE `item_template` DROP `ScriptName`;

-- Nepenthe: this was really boring to convert to our db
ALTER TABLE `item_template`
  CHANGE `unk_stat_type1` `stat_unk1_1` INT(11) NOT NULL DEFAULT '0' AFTER `stat_value1`,
  CHANGE `unk_stat_value1` `stat_unk2_1` INT(11) NOT NULL DEFAULT '0' AFTER `stat_unk1_1`,
  CHANGE `unk_stat_type2` `stat_unk1_2` INT(11) NOT NULL DEFAULT '0' AFTER `stat_value2`,
  CHANGE `unk_stat_value2` `stat_unk2_2` INT(11) NOT NULL DEFAULT '0' AFTER `stat_unk1_2`,
  CHANGE `unk_stat_type3` `stat_unk1_3` INT(11) NOT NULL DEFAULT '0' AFTER `stat_value3`,
  CHANGE `unk_stat_value3` `stat_unk2_3` INT(11) NOT NULL DEFAULT '0' AFTER `stat_unk1_3`,
  CHANGE `unk_stat_type4` `stat_unk1_4` INT(11) NOT NULL DEFAULT '0' AFTER `stat_value4`,
  CHANGE `unk_stat_value4` `stat_unk2_4` INT(11) NOT NULL DEFAULT '0' AFTER `stat_unk1_4`,
  CHANGE `unk_stat_type5` `stat_unk1_5` INT(11) NOT NULL DEFAULT '0' AFTER `stat_value5`,
  CHANGE `unk_stat_value5` `stat_unk2_5` INT(11) NOT NULL DEFAULT '0' AFTER `stat_unk1_5`,
  CHANGE `unk_stat_type6` `stat_unk1_6` INT(11) NOT NULL DEFAULT '0' AFTER `stat_value6`,
  CHANGE `unk_stat_value6` `stat_unk2_6` INT(11) NOT NULL DEFAULT '0' AFTER `stat_unk1_6`,
  CHANGE `unk_stat_type7` `stat_unk1_7` INT(11) NOT NULL DEFAULT '0' AFTER `stat_value7`,
  CHANGE `unk_stat_value7` `stat_unk2_7` INT(11) NOT NULL DEFAULT '0' AFTER `stat_unk1_7`,
  CHANGE `unk_stat_type8` `stat_unk1_8` INT(11) NOT NULL DEFAULT '0' AFTER `stat_value8`,
  CHANGE `unk_stat_value8` `stat_unk2_8` INT(11) NOT NULL DEFAULT '0' AFTER `stat_unk1_8`,
  CHANGE `unk_stat_type9` `stat_unk1_9` INT(11) NOT NULL DEFAULT '0' AFTER `stat_value9`,
  CHANGE `unk_stat_value9` `stat_unk2_9` INT(11) NOT NULL DEFAULT '0' AFTER `stat_unk1_9`,
  CHANGE `unk_stat_type10` `stat_unk1_10` INT(11) NOT NULL DEFAULT '0' AFTER `stat_value10`,
  CHANGE `unk_stat_value10` `stat_unk2_10` INT(11) NOT NULL DEFAULT '0' AFTER `stat_unk1_10`,
  DROP `block`,
  DROP `RequiredDisenchantSkill`,
  DROP `DisenchantId`,
  ADD `Field130` INT(11) NOT NULL DEFAULT 0 AFTER `StatScalingFactor`,
  ADD `Field131` INT(11) NOT NULL DEFAULT 0 AFTER `Field130`;

DROP TABLE IF EXISTS `item_template_addon`;
CREATE TABLE `item_template_addon` (
`Id` INT(10) UNSIGNED NOT NULL,
`BuyCount` TINYINT(3) UNSIGNED NOT NULL DEFAULT 1,
`FoodType` TINYINT(3) UNSIGNED NOT NULL DEFAULT 0,
`MinMoneyLoot` INT(10) UNSIGNED NOT NULL DEFAULT 0,
`MaxMoneyLoot` INT(10) UNSIGNED NOT NULL DEFAULT 0,
`SpellPPMChance` FLOAT UNSIGNED NOT NULL DEFAULT 0,
PRIMARY KEY(`Id`)
) ENGINE=MYISAM DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;
INSERT INTO `item_template_addon`
SELECT
`item_template`.`entry` AS `Id`,
`item_template`.`BuyCount` AS `BuyCount`,
`item_template`.`FoodType` AS `FoodType`,
`item_template`.`minMoneyLoot` AS `MinMoneyLoot`,
`item_template`.`maxMoneyLoot` AS `MaxMoneyLoot`,
ABS(IF(`item_template`.`spelltrigger_1`=2, `item_template`.`spellppmRate_1`,
      IF (`item_template`.`spelltrigger_2`=2, `item_template`.`spellppmRate_2`,
        IF (`item_template`.`spelltrigger_3`=2, `item_template`.`spellppmRate_3`,
          IF (`item_template`.`spelltrigger_4`=2, `item_template`.`spellppmRate_4`,
            IF (`item_template`.`spelltrigger_5`=2, `item_template`.`spellppmRate_5`, 0))))))
  AS `SpellPPMChance`
FROM
`item_template`
HAVING -- need to use having due to `SpellPPMChance` usage which is not an actual field in table
`item_template`.`BuyCount`!=1 OR
`item_template`.`FoodType`!=0 OR
(`item_template`.`minMoneyLoot`!=0 AND
`item_template`.`maxMoneyLoot`!=0) OR
`SpellPPMChance`!=0;
ALTER TABLE `item_template`
  DROP `BuyCount`,
  DROP `FoodType`,
  DROP `minMoneyLoot`,
  DROP `maxMoneyLoot`,
  DROP `spellppmRate_1`,
  DROP `spellppmRate_2`,
  DROP `spellppmRate_3`,
  DROP `spellppmRate_4`,
  DROP `spellppmRate_5`;

ALTER TABLE `locales_quest`
    ADD `QuestGiverTextWindow_loc1` TEXT NULL DEFAULT NULL AFTER `ObjectiveText4_loc8`,
    ADD `QuestGiverTextWindow_loc2` TEXT NULL DEFAULT NULL AFTER `QuestGiverTextWindow_loc1`,
    ADD `QuestGiverTextWindow_loc3` TEXT NULL DEFAULT NULL AFTER `QuestGiverTextWindow_loc2`,
    ADD `QuestGiverTextWindow_loc4` TEXT NULL DEFAULT NULL AFTER `QuestGiverTextWindow_loc3`,
    ADD `QuestGiverTextWindow_loc5` TEXT NULL DEFAULT NULL AFTER `QuestGiverTextWindow_loc4`,
    ADD `QuestGiverTextWindow_loc6` TEXT NULL DEFAULT NULL AFTER `QuestGiverTextWindow_loc5`,
    ADD `QuestGiverTextWindow_loc7` TEXT NULL DEFAULT NULL AFTER `QuestGiverTextWindow_loc6`,
    ADD `QuestGiverTextWindow_loc8` TEXT NULL DEFAULT NULL AFTER `QuestGiverTextWindow_loc7`,
    ADD `QuestGiverTargetName_loc1` TEXT NULL DEFAULT NULL AFTER `QuestGiverTextWindow_loc8`,
    ADD `QuestGiverTargetName_loc2` TEXT NULL DEFAULT NULL AFTER `QuestGiverTargetName_loc1`,
    ADD `QuestGiverTargetName_loc3` TEXT NULL DEFAULT NULL AFTER `QuestGiverTargetName_loc2`,
    ADD `QuestGiverTargetName_loc4` TEXT NULL DEFAULT NULL AFTER `QuestGiverTargetName_loc3`,
    ADD `QuestGiverTargetName_loc5` TEXT NULL DEFAULT NULL AFTER `QuestGiverTargetName_loc4`,
    ADD `QuestGiverTargetName_loc6` TEXT NULL DEFAULT NULL AFTER `QuestGiverTargetName_loc5`,
    ADD `QuestGiverTargetName_loc7` TEXT NULL DEFAULT NULL AFTER `QuestGiverTargetName_loc6`,
    ADD `QuestGiverTargetName_loc8` TEXT NULL DEFAULT NULL AFTER `QuestGiverTargetName_loc7`,
    ADD `QuestTurnTextWindow_loc1` TEXT NULL DEFAULT NULL AFTER `QuestGiverTargetName_loc8`,
    ADD `QuestTurnTextWindow_loc2` TEXT NULL DEFAULT NULL AFTER `QuestTurnTextWindow_loc1`,
    ADD `QuestTurnTextWindow_loc3` TEXT NULL DEFAULT NULL AFTER `QuestTurnTextWindow_loc2`,
    ADD `QuestTurnTextWindow_loc4` TEXT NULL DEFAULT NULL AFTER `QuestTurnTextWindow_loc3`,
    ADD `QuestTurnTextWindow_loc5` TEXT NULL DEFAULT NULL AFTER `QuestTurnTextWindow_loc4`,
    ADD `QuestTurnTextWindow_loc6` TEXT NULL DEFAULT NULL AFTER `QuestTurnTextWindow_loc5`,
    ADD `QuestTurnTextWindow_loc7` TEXT NULL DEFAULT NULL AFTER `QuestTurnTextWindow_loc6`,
    ADD `QuestTurnTextWindow_loc8` TEXT NULL DEFAULT NULL AFTER `QuestTurnTextWindow_loc7`,
    ADD `QuestTurnTargetName_loc1` TEXT NULL DEFAULT NULL AFTER `QuestTurnTextWindow_loc8`,
    ADD `QuestTurnTargetName_loc2` TEXT NULL DEFAULT NULL AFTER `QuestTurnTargetName_loc1`,
    ADD `QuestTurnTargetName_loc3` TEXT NULL DEFAULT NULL AFTER `QuestTurnTargetName_loc2`,
    ADD `QuestTurnTargetName_loc4` TEXT NULL DEFAULT NULL AFTER `QuestTurnTargetName_loc3`,
    ADD `QuestTurnTargetName_loc5` TEXT NULL DEFAULT NULL AFTER `QuestTurnTargetName_loc4`,
    ADD `QuestTurnTargetName_loc6` TEXT NULL DEFAULT NULL AFTER `QuestTurnTargetName_loc5`,
    ADD `QuestTurnTargetName_loc7` TEXT NULL DEFAULT NULL AFTER `QuestTurnTargetName_loc6`,
    ADD `QuestTurnTargetName_loc8` TEXT NULL DEFAULT NULL AFTER `QuestTurnTargetName_loc7`;
    
-- Remove unneeded achievement criteria datas for implemented DBC conditions:
-- TYPE_T_PLAYER_DEAD 4, TYPE_S_AREA 6, TYPE_MAP_DIFFICULTY 12, TYPE_MAP_ID 20
DELETE FROM achievement_criteria_data WHERE `type` IN (4, 6, 12, 20);

DROP TABLE IF EXISTS `hotfix_data`;
CREATE TABLE `hotfix_data` (
  `entry` INT(10) UNSIGNED NOT NULL,
  `type` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  `unk` INT(10) UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (`entry`,`type`,`unk`)
) ENGINE=MYISAM DEFAULT CHARSET=utf8;
-- Dumping data for table `hotfix_data`
INSERT INTO `hotfix_data` VALUES
(6948,1344507586,1322022853),
(44623,1344507586,1322022844),
(44625,1344507586,1322022844),
(44626,1344507586,1322022844),
(44632,1344507586,1322022844),
(44812,1344507586,1322022840),
(44834,1344507586,1322022840),
(44835,1344507586,1322022840),
(44836,1344507586,1322022840),
(44837,1344507586,1322022840),
(44838,1344507586,1322022840),
(44839,1344507586,1322022840),
(44840,1344507586,1322022840),
(44844,1344507586,1322022840),
(44853,1344507586,1322022840),
(44854,1344507586,1322022840),
(44855,1344507586,1322022840),
(44856,1344507586,1322022840),
(46784,1344507586,1322022840),
(46793,1344507586,1322022840),
(46796,1344507586,1322022840),
(46797,1344507586,1322022840),
(46887,1344507586,1322022840),
(46888,1344507586,1322022840),
(64488,1344507586,1322022853),
(69847,1344507586,1322022843),
(69847,1344507586,1322022846),
(72068,1344507586,1322022843),
(72068,1344507586,1322022846);

ALTER TABLE hotfix_data ADD `hotfixDate` DATETIME NOT NULL DEFAULT '0000-00-00 00:00:00' AFTER `unk`;
UPDATE `hotfix_data` SET `hotfixDate`=FROM_UNIXTIME(`unk`);
ALTER TABLE `hotfix_data` DROP PRIMARY KEY;
ALTER TABLE `hotfix_data` ADD PRIMARY KEY (`entry`,`type`,`hotfixDate`);
ALTER TABLE `hotfix_data` DROP `unk`;

ALTER TABLE `item_template`
 ADD `Unk430_1` FLOAT UNSIGNED NOT NULL DEFAULT '1' AFTER `FlagsExtra`,
 ADD `Unk430_2` FLOAT NOT NULL DEFAULT '1' AFTER `Unk430_1`,
 ADD `BuyCount` TINYINT(3) UNSIGNED NOT NULL DEFAULT '1' AFTER `Unk430_2`;
ALTER TABLE `item_template`
 CHANGE `Field130` `CurrencySubstitutionId` INT(10) UNSIGNED NOT NULL DEFAULT '0',
 CHANGE `Field131` `CurrencySubstitutionCount` INT(10) UNSIGNED NOT NULL DEFAULT '0';

-- 434
ALTER TABLE `item_template_addon` DROP `BuyCount`;
ALTER TABLE `item_template_addon` ADD `FlagsCu` INT(10) UNSIGNED NOT NULL DEFAULT 0 AFTER `Id`;

-- it seems that this table is no longer needed and trinity is using creature_classlevelstats also for players, need to be verified
-- DROP TABLE IF EXISTS `player_classlevelstats`;

DROP TABLE IF EXISTS `locales_item_set_names`;
DROP TABLE IF EXISTS `item_set_names`;

DELETE FROM `command` WHERE `name` = 'reload locales_item_set_name';
DELETE FROM `command` WHERE `name` = 'reload item_set_names';

ALTER TABLE `creature_classlevelstats` CHANGE `basehp0` `basehp0` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '1';
ALTER TABLE `creature_classlevelstats` CHANGE `basehp1` `basehp1` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '1';
ALTER TABLE `creature_classlevelstats` CHANGE `basehp2` `basehp2` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '1';
ALTER TABLE `creature_classlevelstats` CHANGE `basehp3` `basehp3` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '1';
ALTER TABLE `creature_classlevelstats` CHANGE `basemana` `basemana` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '1';
ALTER TABLE `creature_classlevelstats` CHANGE `basearmor` `basearmor` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '1';

ALTER TABLE `creature_template` ADD `Mana_mod_extra` FLOAT NOT NULL DEFAULT '1' AFTER `Mana_mod`;

UPDATE `creature_template` SET `ScriptName`='' WHERE `ScriptName` IN (
'mobs_spitelashes',
'npc_loramus_thalipedes',
'mob_rizzle_sprysprocket',
'mob_depth_charge',
'npc_geezle',
'boss_azuregos',
'npc_kerlonian',
'npc_prospector_remtravel',
'npc_threshwackonator',
'go_iruxos',
'npc_dalinda',
'npc_tiger_matriarch_credit',
'npc_tiger_matriarch',
'npc_troll_volunteer',
'mobs_risen_husk_spirit',
'npc_lady_jaina_proudmoore',
'npc_nat_pagle',
'npc_private_hendel',
'npc_zelfrax',
'npc_theramore_guard',
'npcs_riverbreeze_and_silversky',
'npc_gregan_brewspewer',
'npc_oox22fe',
'npc_screecher_spirit',
'npc_bunthen_plainswind',
'npc_great_bear_spirit',
'npc_silva_filnaveth',
'npc_clintar_dreamwalker',
'npc_clintar_spirit',
'npc_plains_vision',
'npc_shenthul',
'npc_thrall_warchief',
'go_crystalline_tear',
'npc_anachronos_quest_trigger',
'npc_anachronos_the_ancient',
'mob_qiraj_war_spawn',
'npc_braug_dimspirit',
'npc_kaya_flathoof',
'mob_aquementas',
'npc_marin_noggenfogger',
'npc_stone_watcher_of_norgannon',
'npc_tooga',
'npc_beaten_corpse',
'npc_gilthares',
'npc_sputtervalve',
'npc_taskmaster_fizzule',
'npc_twiggy_flathead',
'npc_kanati',
'npc_lakota_windsong',
'npc_paoka_swiftmountain',
'npc_plucky',
'npc_enraged_panther',
'go_panther_cage',
'npc_ame',
'npc_ringo'
);
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_mount_check','spell_voljin_war_drums');

DELETE FROM `creature_text` WHERE `entry`=2768;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(2768,0,0,'Ok, $N. Follow me to the cave where I''ll attempt to harness the power of the rune stone into these goggles.',12,0,100,0,0,0,'Professor Phizzlethorpe - SAY_PROGRESS_1'),
(2768,1,0,'I discovered this cave on our first day here. I believe the energy in the stone can be used to our advantage.',12,0,100,0,0,0,'Professor Phizzlethorpe - SAY_PROGRESS_2'),
(2768,2,0,'I''ll begin drawing energy from the stone. Your job, $N, is to defend me. This place is cursed... trust me.',12,0,100,0,0,0,'Professor Phizzlethorpe - SAY_PROGRESS_3'),
(2768,3,0,'%s begins tinkering with the goggles before the stone.',16,0,100,0,0,0,'Professor Phizzlethorpe - EMOTE_PROGRESS_4'),
(2768,4,0,'Help!!! Get these things off me so I can get my work done!',12,0,100,0,0,0,'Professor Phizzlethorpe - SAY_AGGRO'),
(2768,5,0,'Almost done! Just a little longer!',12,0,100,0,0,0,'Professor Phizzlethorpe - SAY_PROGRESS_5'),
(2768,6,0,'I''ve done it! I have harnessed the power of the stone into the goggles! Let''s get out of here!',12,0,100,0,0,0,'Professor Phizzlethorpe - SAY_PROGRESS_6'),
(2768,7,0,'Phew! Glad to be back from that creepy cave.',12,0,100,0,0,0,'Professor Phizzlethorpe - SAY_PROGRESS_7'),
(2768,8,0,'%s hands one glowing goggles over to Doctor Draxlegauge.',16,0,100,0,0,0,'Professor Phizzlethorpe - EMOTE_PROGRESS_8'),
(2768,9,0,'Doctor Draxlegauge will give you further instructions, $N. Many thanks for your help!',12,0,100,0,0,0,'Professor Phizzlethorpe - SAY_PROGRESS_9');
DELETE FROM `script_waypoint` WHERE `entry`=2768;
INSERT INTO `script_waypoint` (`entry`, `pointid`, `location_x`, `location_y`, `location_z`, `waittime`, `point_comment`) VALUES
(2768,1,-2072.32,-2089.59,9.14603,0,''),
(2768,2,-2078.18,-2096.31,10.8916,0,''),
(2768,3,-2079.21,-2105.22,13.3174,0,''),
(2768,4,-2074.81,-2108.72,14.1485,0,''),
(2768,5,-2076,-2116.21,16.3934,0,''),
(2768,6,-2073.31,-2123.92,18.6202,4000,''),
(2768,7,-2064.41,-2133.33,21.5776,0,''),
(2768,8,-2044.08,-2153.12,20.121,18000,''),
(2768,9,-2044.08,-2153.12,20.121,3000,''),
(2768,10,-2044.08,-2153.12,20.121,0,''),
(2768,11,-2044.08,-2153.12,20.121,14000,''),
(2768,12,-2063.89,-2133.33,21.5648,0,''),
(2768,13,-2075,-2121.98,17.8443,0,''),
(2768,14,-2074.83,-2108.53,14.1036,0,''),
(2768,15,-2079.59,-2091.61,9.80862,0,''),
(2768,16,-2071.29,-2086.44,8.5181,0,''),
(2768,17,-2066.46,-2085.97,8.9241,7000,'');
DELETE FROM `creature_questrelation` WHERE `id`=2768 AND `quest`=26050;
INSERT INTO `creature_questrelation` (`id`, `quest`)
VALUES (2768, 26050);
UPDATE `creature_template` SET `ScriptName`='npc_professor_phizzlethorpe' WHERE `entry`=2768;

/* Nepenthe: they converted all eventai to smartai, probably with a php tool, we should do this one day and get rid of the duplicate script library, can give a performance boost
DROP TABLE `creature_ai_scripts`;
DROP TABLE `creature_ai_summons`;
DROP TABLE `creature_ai_texts`;
DELETE FROM `command` WHERE `name`='reload all eventai';*/

ALTER TABLE `reputation_spillover_template`    
ADD COLUMN `faction5` SMALLINT(6) UNSIGNED DEFAULT '0' NOT NULL AFTER `rank_4`,   
ADD COLUMN `rate_5` FLOAT DEFAULT '0' NOT NULL AFTER `faction5`,    
ADD COLUMN `rank_5` TINYINT(3) UNSIGNED DEFAULT '0' NOT NULL AFTER `rate_5`;
UPDATE `reputation_spillover_template` SET `faction5`=1134,`rate_5`=0.25,`rank_5`=7 WHERE `faction` IN (72,47,54,930,69);
UPDATE `reputation_spillover_template` SET `faction5`=1133,`rate_5`=0.25,`rank_5`=7 WHERE `faction` IN (76,530,911,81,68);
DELETE FROM `reputation_spillover_template` WHERE `faction` IN (1134,1133);
INSERT INTO `reputation_spillover_template`(`faction`,`faction1`,`rate_1`,`rank_1`,`faction2`,`rate_2`,`rank_2`,`faction3`,`rate_3`,`rank_3`,`faction4`,`rate_4`,`rank_4`,`faction5`,`rate_5`,`rank_5`) VALUES
(1134,72,0.25,7,47,0.27,7,54,0.25,7,930,0.25,7,69,0.25,7),
(1133,76,0.25,7,530,0.27,7,911,0.25,7,81,0.25,7,68,0.25,7);

ALTER TABLE `npc_vendor`            CHANGE `maxcount` `maxcount` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0';
ALTER TABLE `game_event_npc_vendor` CHANGE `maxcount` `maxcount` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0';
UPDATE `trinity_string` SET `content_default` = 'Item \'%u\' (type %u) not found in database.' WHERE `entry`=207;
UPDATE `trinity_string` SET `content_default` = 'Item \'%u\' (with extended cost %u, type %u) already in vendor list' WHERE `entry`=210;

ALTER TABLE `quest_template` CHANGE `MinLevel` `MinLevel` SMALLINT(6) NOT NULL DEFAULT '0';
ALTER TABLE `quest_template` CHANGE `MaxLevel` `MaxLevel` SMALLINT(6) NOT NULL DEFAULT '0';

ALTER TABLE `game_event_npc_vendor` DROP INDEX `PRIMARY`, ADD PRIMARY KEY (`guid`, `item`, `ExtendedCost`, `type`);
ALTER TABLE `npc_vendor` DROP INDEX `PRIMARY`, ADD PRIMARY KEY (`entry`, `item`, `ExtendedCost`, `type`);

-- Fixes bug 5687
DELETE FROM `spell_script_names` WHERE `spell_id` IN (2912,5176,78674);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(2912,  'spell_dru_eclipse_energize'),
(5176,  'spell_dru_eclipse_energize'),
(78674, 'spell_dru_eclipse_energize');

ALTER TABLE `quest_template` CHANGE `RewardFactionValueIdOverride1` `RewardFactionValueIdOverride1` INT(11) NOT NULL DEFAULT '0';
ALTER TABLE `quest_template` CHANGE `RewardFactionValueIdOverride2` `RewardFactionValueIdOverride2` INT(11) NOT NULL DEFAULT '0';
ALTER TABLE `quest_template` CHANGE `RewardFactionValueIdOverride3` `RewardFactionValueIdOverride3` INT(11) NOT NULL DEFAULT '0';
ALTER TABLE `quest_template` CHANGE `RewardFactionValueIdOverride4` `RewardFactionValueIdOverride4` INT(11) NOT NULL DEFAULT '0';
ALTER TABLE `quest_template` CHANGE `RewardFactionValueIdOverride5` `RewardFactionValueIdOverride5` INT(11) NOT NULL DEFAULT '0';

ALTER TABLE `quest_template` CHANGE `RequiredRaces` `RequiredRaces` MEDIUMINT(8) UNSIGNED NOT NULL DEFAULT '0';

-- has chance to fix bug 5753
DELETE FROM `spell_script_names` WHERE `spell_id`=15473;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(15473,'spell_pri_shadowform');

/* needs core devs' review
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_warr_improved_spell_reflection', 'spell_warr_vigilance', 'spell_warr_charge', 'spell_warr_slam', 'spell_warr_execute', 'spell_warr_overpower');
INSERT INTO `spell_script_names`(`spell_id`,`ScriptName`) VALUES 
(100,'spell_warr_charge'),
(1464,'spell_warr_slam'),
(5308,'spell_warr_execute');

DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_warl_banish','spell_warl_create_healthstone','spell_warl_ritual_of_doom_effect');
INSERT INTO `spell_script_names`(`spell_id`,`ScriptName`) VALUES 
(710,'spell_warl_banish'),
(6201,'spell_warl_create_healthstone');

DELETE FROM spell_script_names WHERE scriptName="spell_dru_savage_roar";
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(52610, 'spell_dru_savage_roar');

DELETE FROM `spell_proc_event` WHERE `entry` IN (48492,48494,48495);
DELETE FROM `spell_script_names` WHERE `spell_id` IN(-5217, -5229);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(-5217, "spell_dru_tiger_s_fury"),
(-5229, "spell_dru_enrage");

DELETE FROM spell_bonus_data WHERE entry IN (33778,33763,61840,6489,6789);
INSERT INTO spell_bonus_data (entry, direct_bonus, dot_bonus, ap_bonus, ap_dot_bonus, comments) VALUES
(33778, 0, 0, 0, 0, 'Druid - Lifebloom final heal'),
(33763, 0.516, 0.0952, 0, 0, 'Druid - Lifebloom HoT(rank 1)'),
(61840, 0, 0, 0, 0, 'No bonus for Righteous Vengance DoT'),
(6789,0.2143,0,0,0,'Spell Power Coeff for Death Coil');

DELETE FROM `spell_script_names` WHERE `spell_id`=6940;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(6940, 'spell_pal_hand_of_sacrifice');

DELETE FROM `spell_script_names` WHERE `spell_id`=64205;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(64205, 'spell_pal_divine_sacrifice');*/

ALTER TABLE `creature_template` ADD `unit_flags2` INT(10) UNSIGNED NOT NULL DEFAULT '0' AFTER `unit_flags`;

UPDATE `creature_template` SET `unit_flags2`=0 WHERE `entry`=33109; -- Salvaged Demolisher
UPDATE `creature_template` SET `unit_flags2`=2049 WHERE `entry`=33063; -- Wrecked Siege Engine
UPDATE `creature_template` SET `unit_flags2`=1 WHERE `entry`=33059; -- Wrecked Demolisher
UPDATE `creature_template` SET `unit_flags2`=0 WHERE `entry`=33167; -- Salvaged Demolisher Mechanic Seat

-- Razorscale
UPDATE `creature_template` SET `InhabitType`=4 WHERE `entry` IN (33186,33724);
DELETE FROM `creature_template_addon` WHERE `entry` IN (33186,33724);
INSERT INTO `creature_template_addon` (`entry`, `mount`, `bytes1`, `bytes2`, `auras`) VALUES
(33186, 0, 0x3000000, 0x1, ''),
(33724, 0, 0x3000000, 0x1, '');

/* probably not needed as I can't find any report for the achievement Dwarfageddon in ICC Raid
-- Edit the required spell credit markers for Dwarfageddon (10/25 player) achievements
UPDATE `spell_dbc` SET `attributes`=0x00800100,`DmgMultiplier1`=0, `DmgMultiplier2`=0, `DmgMultiplier3`=0,`RangeIndex`=12 WHERE `ID`=65387; -- (SPELL_ATTR0_HIDE_IN_COMBAT_LOG, SPELL_ATTR0_CASTABLE_WHILE_DEAD)
-- Edit SAI support for Dwarfageddon (10 and 25 player) achievement /required changes since attribute castable_while_dead is not working/
SET @Defender := 33236;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@Defender AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@Defender,0,0,0,25,0,100,0,0,0,0,0,42,0,1,0,0,0,0,1,0,0,0,0,0,0,0,'Steelforged Defender - On reset - Set Invincibility for 1%'),
(@Defender,0,1,2,2,0,100,0,1,1,0,0,11,65387,0,0,0,0,0,1,0,0,0,0,0,0,0,'Steelforged Defender - Health Percentage (1%) - Cast spell for achievement credit'),
(@Defender,0,2,0,61,0,100,0,0,0,0,0,37,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Steelforged Defender - Linked with previous event - Die'),
(@Defender,0,3,0,0,0,100,0,0,2500,9000,12000,11,62845,0,0,0,0,0,2,0,0,0,0,0,0,0,'Steelforged Defender - IC - Hamstring'),
(@Defender,0,4,0,0,0,100,0,0,2600,13000,14000,11,50370,0,0,0,0,0,2,0,0,0,0,0,0,0,'Steelforged Defender - IC - Cast Sunder armor'),
(@Defender,0,5,0,0,0,100,0,500,4000,4500,9000,11,57780,0,0,0,0,0,2,0,0,0,0,0,0,0,'Steelforged Defender - IC - Cast Lightening Bolt');
-- Add conditions to prevent lag and for the sake of logic
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (65387);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,65387,0,1,31,0,4,0,0,0,0,'','Steelforged Defender kill credit for achievement can hit only players');*/

UPDATE `creature_model_info` SET `combat_reach`=10 WHERE `modelid`=28787;

-- VoA
UPDATE `creature_model_info` SET `bounding_radius`=0.3875,`combat_reach`=7.5 WHERE `modelid`=29524; -- Koralon
UPDATE `creature_model_info` SET `bounding_radius`=0.465,`combat_reach`=7.5 WHERE `modelid`=27108; -- Emalon
UPDATE `creature_model_info` SET `bounding_radius`=0.465,`combat_reach`=9 WHERE `modelid`=31089; -- Toravon
UPDATE `creature_model_info` SET `bounding_radius`=0.465,`combat_reach`=7.5 WHERE `modelid`=26967; -- Archavon
-- ToCr
UPDATE `creature_model_info` SET `bounding_radius`=1.085,`combat_reach`=10.5 WHERE `modelid`=29614; -- Gormok
UPDATE `creature_model_info` SET `bounding_radius`=1.55,`combat_reach`=5 WHERE `modelid`=29815; -- Acidmaw
UPDATE `creature_model_info` SET `bounding_radius`=1.24,`combat_reach`=12 WHERE `modelid`=24564; -- Dreadscale
UPDATE `creature_model_info` SET `bounding_radius`=4,`combat_reach`=14 WHERE `modelid`=21601; -- Icehowl
UPDATE `creature_model_info` SET `bounding_radius`=1.52778,`combat_reach`=5 WHERE `modelid`=29615; -- Jaraxxus
UPDATE `creature_model_info` SET `bounding_radius`=1.5,`combat_reach`=9 WHERE `modelid`=29267; -- Eydis Darkbane
UPDATE `creature_model_info` SET `bounding_radius`=1.5,`combat_reach`=9 WHERE `modelid`=29240; -- Fjola Lightbane
UPDATE `creature_model_info` SET `bounding_radius`=1.5,`combat_reach`=2.25 WHERE `modelid`=29773; -- Saamul
UPDATE `creature_model_info` SET `bounding_radius`=0.459,`combat_reach`=2.25 WHERE `modelid`=29774; -- Baelnor Lightbearer
UPDATE `creature_model_info` SET `bounding_radius`=0.312,`combat_reach`=2.25 WHERE `modelid`=29776; -- Irieth Shadowstep
UPDATE `creature_model_info` SET `bounding_radius`=0.52785,`combat_reach`=2.5875 WHERE `modelid`=29777; -- Serissa Grimdabbler
UPDATE `creature_model_info` SET `bounding_radius`=0.312,`combat_reach`=2.25 WHERE `modelid`=29778; -- Brienna Nightfell
UPDATE `creature_model_info` SET `bounding_radius`=1.5,`combat_reach`=2.25 WHERE `modelid`=29779; -- Shocuul
UPDATE `creature_model_info` SET `bounding_radius`=0.4511,`combat_reach`=2.6 WHERE `modelid`=29780; -- Melador Valestrider / Erin Misthoof

-- Custodian of Time's Whispers for quest 10277
DELETE FROM `script_texts` WHERE `entry` IN (-1000217,-1000218,-1000219,-1000220,-1000221,-1000222,-1000223,-1000224,-1000225,-1000226,-1000227,-1000228,-1000229,-1000230);
DELETE FROM `creature_text` WHERE `entry`=20129; 
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES 
(20129,0,0, 'Greetings, $N. I will guide you through the cavern. Please try and keep up.',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_1'),
(20129,1,0, 'We do not know if the Caverns of Time have always been accessible to mortals. Truly, it is impossible to tell as the Timeless One is in perpetual motion, changing our timeways as he sees fit. What you see now may very well not exist tomorrow. You may wake up and have no memory of this place.',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_2'),
(20129,2,0, 'It is strange, I know... Most mortals cannot actually comprehend what they see here, as often, what they see is not anchored within their own perception of reality.',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_3'),
(20129,3,0, 'Follow me, please.',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_4'),
(20129,4,0, 'There are only two truths to be found here: First, that time is chaotic, always in flux, and completely malleable and second, perception does not dictate reality.',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_5'),
(20129,5,0, 'As custodians of time, we watch over and care for Nozdormu''s realm. The master is away at the moment, which means that attempts are being made to dramatically alter time. The master never meddles in the affairs of mortals but instead corrects the alterations made to time by others. He is reactionary in this regard.',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_6'),
(20129,6,0, 'For normal maintenance of time, the Keepers of Time are sufficient caretakers. We are able to deal with most ordinary disturbances. I speak of little things, such as rogue mages changing something in the past to elevate their status or wealth in the present.',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_7'),
(20129,7,0, 'These tunnels that you see are called timeways. They are infinite in number. The ones that currently exist in your reality are what the master has deemed as ''trouble spots.'' These trouble spots may differ completely in theme but they always share a cause. That is, their existence is a result of the same temporal disturbance. Remember that should you venture inside one...',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_8'),
(20129,8,0, 'This timeway is in great disarray! We have agents inside right now attempting to restore order. What information I have indicates that Thrall''s freedom is in jeopardy. A malevolent organization known as the Infinite Dragonflight is trying to prevent his escape. I fear without outside assistance, all will be lost.',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_9'),
(20129,9,0, 'We have very little information on this timeway. Sa''at has been dispatched and is currently inside. The data we have gathered from his correspondence is that the Infinite Dragonflight are once again attempting to alter time. Could it be that the opening of the Dark Portal is being targeted for sabotage? Let us hope not...',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_10'),
(20129,10,0, 'This timeway collapsed and reformed. The result was Stratholme of yore. What could possibly be happening inside?',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_11'),
(20129,11,0, 'The timeways are currently ranked in order from least catastrophic to most catastrophic. Note that they are all classified as catastrophic, meaning that any single one of these timeways collapsing would mean that your world would end. We only classify them in such a way so that the heroes and adventurers that are sent here know which timeway best suits their abilities.',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_12'),
(20129,12,0, 'All we know of this timeway is that it leads to Mount Hyjal. The Infinite Dragonflight have gone to great lengths to prevent our involvement. We know next to nothing, mortal. Soridormi is currently attempting to break through the timeway''s defenses but has thus far been unsuccessful. You might be our only hope of breaking through and resolving the conflict.',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_13'),
(20129,13,0, 'Our time is at an end $N. I would wish you luck, if such a thing existed.',15,0,100,0,0,0, 'WHISPER_CUSTODIAN_14');
-- Mimiron
DELETE FROM `script_texts` WHERE `entry` BETWEEN -1603259 AND -1603240;
DELETE FROM `creature_text` WHERE `entry`=33350;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(33350,0,0, 'Oh, my! I wasn''t expecting company! The workshop is such a mess! How embarrassing!',14,0,100,0,0,15611, 'Mimiron SAY_AGGRO'),
(33350,1,0, 'Now why would you go and do something like that? Didn''t you see the sign that said ''DO NOT PUSH THIS BUTTON!''? How will we finish testing with the self-destruct mechanism active?',14,0,100,0,0,15629, 'Mimiron SAY_HARDMODE_ON'),
(33350,2,0, 'We haven''t much time, friends! You''re going to help me test out my latest and greatest creation. Now, before you change your minds, remember, that you kind of owe it to me after the mess you made with the XT-002.',14,0,100,0,0,15612, 'Mimiron SAY_MKII_ACTIVATE'),
(33350,3,0, 'MEDIC!',14,0,100,0,0,15613, 'Mimiron SAY_MKII_SLAY_1'),
(33350,3,1, 'I can fix that... or, maybe not! Sheesh, what a mess...',14,0,100,0,0,15614, 'Mimiron SAY_MKII_SLAY_2'),
(33350,4,0, 'WONDERFUL! Positively marvelous results! Hull integrity at 98.9 percent! Barely a dent! Moving right along.',14,0,100,0,0,15615, 'Mimiron SAY_MKII_DEATH'),
(33350,5,0, 'Behold the VX-001 Anti-personnel Assault Cannon! You might want to take cover.',14,0,100,0,0,15616, 'Mimiron SAY_VX001_ACTIVATE'),
(33350,6,0, 'Fascinating. I think they call that a "clean kill".',14,0,100,0,0,15617, 'Mimiron SAY_VX001_SLAY_1'),
(33350,6,1, 'Note to self: Cannon highly effective against flesh.',14,0,100,0,0,15618, 'Mimiron SAY_VX001_SLAY_2'),
(33350,7,0, 'Thank you, friends! Your efforts have yielded some fantastic data! Now, where did I put- oh, there it is!',14,0,100,0,0,15619, 'Mimiron SAY_VX001_DEATH'),
(33350,8,0, 'Isn''t it beautiful? I call it the magnificent aerial command unit!',14,0,100,0,0,15620, 'Mimiron SAY_AERIAL_ACTIVATE'),
(33350,9,0, 'Outplayed!',14,0,100,0,0,15621, 'Mimiron SAY_AERIAL_SLAY_1'),
(33350,9,1, 'You can do better than that!',14,0,100,0,0,15622, 'Mimiron SAY_AERIAL_SLAY_2'),
(33350,10,0, 'Preliminary testing phase complete. Now comes the true test!!',14,0,100,0,0,15623, 'Mimiron SAY_AERIAL_DEATH'),
(33350,11,0, 'Gaze upon its magnificence! Bask in its glorious, um, glory! I present you... V-07-TR-0N!',14,0,100,0,0,15624, 'Mimiron SAY_V07TRON_ACTIVATE'),
(33350,12,0, 'Prognosis: Negative!',14,0,100,0,0,15625, 'Mimiron SAY_V07TRON_SLAY_1'),
(33350,12,1, 'You''re not going to get up from that one, friend.',14,0,100,0,0,15626, 'Mimiron SAY_V07TRON_SLAY_2'),
(33350,13,0, 'It would appear that I''ve made a slight miscalculation. I allowed my mind to be corrupted by the fiend in the prison, overriding my primary directive. All systems seem to be functional now. Clear.',14,0,100,0,0,15627, 'Mimiron SAY_V07TRON_DEATH'),
(33350,14,0, 'Oh, my! It would seem that we are out of time, my friends!',14,0,100,0,0,15628, 'Mimiron SAY_BERSERK'),
(33350,15,0, 'Combat matrix enhanced. Behold wonderous rapidity!',14,0,100,0,0,15630, 'Mimiron SAY_YS_HELP');
-- AzjolNerub/Ahnkahet/Elder Nadox
DELETE FROM `script_texts` WHERE `entry` BETWEEN -1619020 AND -1619014;
DELETE FROM `creature_text` WHERE `entry`=29309;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(29309,0,0, 'The secrets of the deep shall remain hidden.',14,0,100,0,0,14033, 'SAY_AGGRO'),
(29309,1,0, 'Sleep now, in the cold dark.',14,0,100,0,0,14036, 'SAY_SLAY_1'),
(29309,1,1, 'For the Lich King!',14,0,100,0,0,14037, 'SAY_SLAY_2'),
(29309,1,2, 'Perhaps we will be allies soon.',14,0,100,0,0,14038, 'SAY_SLAY_3'),
(29309,2,0, 'Master, is my service complete?',14,0,100,0,0,14039, 'SAY_DEATH'),
(29309,3,0, 'The young must not grow hungry...',14,0,100,0,0,14034, 'SAY_EGG_SAC_1'),
(29309,3,1, 'Shhhad ak kereeesshh chak-k-k!',14,0,100,0,0,14035, 'SAY_EGG_SAC_2'),
(29309,4,0, 'An Ahn''kahar Guardian hatches!',16,0,100,0,0,14035, 'EMOTE_HATCHES');
-- AzjolNerub/Ahnkahet/Herald Volazj
DELETE FROM `script_texts` WHERE `entry` BETWEEN -1619036 AND -1619030;
DELETE FROM `creature_text` WHERE `entry`=29311;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(29311,0,0, 'Shgla''yos plahf mh''naus.', 14,0,100,0,0,14043, 'SAY_AGGRO_1'),
(29311,0,1, 'They who dine on lost souls know only hunger.', 15, 0, 100, 0, 0, 14043, 'SAY_AGGRO_2'),
(29311,1,0, 'Ywaq puul skshgn: on''ma yeh''glu zuq.', 14,0,100,0,0,14045, 'SAY_SLAY_1'),
(29311,1,1, 'Ywaq ma phgwa''cul hnakf.',14,0,100,0,0,14046, 'SAY_SLAY_2'),
(29311,1,2, 'Ywaq maq oou; ywaq maq ssaggh. Ywaq ma shg''fhn.',14,0,100,0,0,14047, 'SAY_SLAY_3'),
(29311,2,0, 'Iilth vwah, uhn''agth fhssh za.', 14, 0, 100, 0, 0, 14048, 'SAY_DEATH_1'),
(29311,2,1, 'Where one falls, many shall take its place.', 15, 0, 100, 0, 0, 14048, 'SAY_DEATH_2'),
(29311,3,0, 'Gul''kafh an''shel. Yoq''al shn ky ywaq nuul.', 14, 0, 100, 0, 0, 14044, 'SAY_PHASE');
-- AzjolNerub/Ahnkahet/Jedoga Shadowseeker
DELETE FROM `script_texts` WHERE `entry` BETWEEN -1619013 AND -1619000;
DELETE FROM `creature_text` WHERE `entry`=29310;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(29310, 0, 0, 'These are sacred halls! Your intrusion will be met with death!', 14, 0, 100, 0, 0, 14343, 'SAY_AGGRO'),
(29310, 1, 0, 'Who among you is devoted?', 14, 0, 100, 0, 0, 14343, 'SAY_SACRIFICE_1_1'),
(29310, 1, 1, 'You there! Step forward!', 14, 0, 100, 0, 0, 14343, 'SAY_SACRIFICE_1_2'),
(29310, 2, 0, 'Yogg-Saron, grant me your power!', 14, 0, 100, 0, 0, 14343, 'SAY_SACRIFICE_2_1'),
(29310, 2, 1, 'Master, a gift for you!', 14, 0, 100, 0, 0, 14343, 'SAY_SACRIFICE_2_2'),
(29310, 3, 0, 'Glory to Yogg-Saron!', 14, 0, 100, 0, 0, 0, 'SAY_SLAY_1'),
(29310, 3, 1, 'You are unworthy!', 14, 0, 100, 0, 0, 0, 'SAY_SLAY_2'),
(29310, 3, 2, 'Get up! You haven''t suffered enough.', 14, 0, 100, 0, 0, 14350, 'SAY_SLAY_3'),
(29310, 4, 0, 'Do not expect your sacrilege... to go unpunished.', 14, 0, 100, 0, 0, 0, 'SAY_DEATH'),
(29310, 5, 0, 'The elements themselves will rise up against the civilized world! Only the faithful will be spared!', 14, 0, 100, 0, 0, 14352, 'SAY_PREACHING_1'),
(29310, 5, 1, 'Immortality can be yours, but only if you pledge yourself fully to Yogg-Saron!', 14, 0, 100, 0, 0, 14353, 'SAY_PREACHING_2'),
(29310, 5, 2, 'Here, on the very borders of his domain, you will experience power you could have never imagined!', 14, 0, 100, 0, 0, 0, 'SAY_PREACHING_3'),
(29310, 5, 3, 'You have traveled long and risked much to be here! Your devotion shall be rewarded.', 14, 0, 100, 0, 0, 0, 'SAY_PREACHING_4'),
(29310, 5, 4, 'The faithful shall be exalted! But there is more work to be done. We will press on until all of Azeroth lies beneath his shadow!', 14, 0, 100, 0, 0, 0, 'SAY_PREACHING_5');

-- Title converter
DROP TABLE IF EXISTS `player_factionchange_titles`;
CREATE TABLE `player_factionchange_titles` (
 `alliance_id` INT(8) NOT NULL,
 `horde_id` INT(8) NOT NULL,
 PRIMARY KEY (`alliance_id`,`horde_id`)
) ENGINE=MYISAM DEFAULT CHARSET=utf8;
DELETE FROM `player_factionchange_titles` WHERE `alliance_id` IN (1,2,3,4,5,6,7,8,9,10,11,12,13,14,48,75,113,126,146,147,148,149);
INSERT INTO `player_factionchange_titles` (`alliance_id`,`horde_id`) VALUES
(1, 15),
(2, 16),
(3, 17),
(4, 18),
(5, 19),
(6, 20),
(7, 21),
(8, 22),
(9, 23),
(10, 24),
(11, 25),
(12, 26),
(13, 27),
(14, 28),
(48, 47),
(75, 76),
(113, 153),
(126, 127),
(146, 152),
(147, 154),
(148, 151),
(149, 150);

-- todo: fix conditions table and game_event, and god knows what else