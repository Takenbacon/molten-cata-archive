-- [SQL] [Alex's fix] [10101] Quests - Tarenar Sunstrike fixed
DELETE FROM `creature_template_aura` WHERE `entry` = 45429 AND `aura` = 83305;

-- [SQL] [Alex's fix] [12887] Gamon damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '20' WHERE `entry` = '6466';

-- [SQL] [Alex's fix] [14339] Garrosh Hellscream will now be considered racial leader
UPDATE `creature_template` SET `faction_A` = '85' , `faction_H` = '85' , `RacialLeader` = '1' , `mechanic_immune_mask` = '652951551' WHERE `entry` = '39605';

-- [SQL] [Alex's fix] [14340] Baine Bloodhoof will now be considered racial leader
UPDATE `creature_template` SET `faction_A` = '105' , `faction_H` = '105' , `RacialLeader` = '1' WHERE `entry` = '36648';

-- [SQL] [Alex's fix] Npcs - Amish Wildhammer health and level corrected
UPDATE `creature_template` SET `minlevel` = '85' , `maxlevel` = '85' , `exp` = '3' , `mindmg` = '9876' , `maxdmg` = '12345' , `attackpower` = '20000' , `dmg_multiplier` = '5' WHERE `entry` = '18931';

-- [SQL] [Alex's fix] Npcs - Lor'themar Theron will now be considered racial leader
UPDATE `creature_template` SET `faction_A` = '1603' , `faction_H` = '1603' , `RacialLeader` = '1' WHERE `entry` = '16802';

-- [SQL] [Alex's fix] Npcs - King Varian Wrynn will now be considered racial leader
UPDATE `creature_template` SET `faction_A` = '11' , `faction_H` = '11' , `RacialLeader` = '1' WHERE `entry` = '29611';

-- [SQL] [Alex's fix] Npcs - Prophet Velen will now be considered racial leader
UPDATE `creature_template` SET `faction_A` = '1639' , `faction_H` = '1639' , `RacialLeader` = '1' WHERE `entry` = '17468';

-- [SQL] [Alex's fix] Npcs - Shield of Velen damage, level and health corrected
UPDATE `creature_template` SET `minlevel` = '85' , `maxlevel` = '85' , `exp` = '3' , `faction_A` = '1639' , `faction_H` = '1639' , `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '5' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '20674';

-- [SQL] [Alex's fix] Npcs - Stormwind Royal Guard damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '5' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '1756';

-- [SQL] [Alex's fix] Npcs - Thunder Bluff Honor Guard damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '5' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '3083';

-- [SQL] [Alex's fix] Npcs - Undercity Royal Dreadguard damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '5' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '13839';

-- [SQL] [Alex's fix] Npcs - Silvermoon City Guard damage corrected
UPDATE `creature_template` SET `faction_A` = '1603' , `faction_H` = '1603' , `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '16222';

-- [SQL] [Alex's fix] Npcs - Silvermoon City Royal Guard health, level and damage corrected 
UPDATE `creature_template` SET `minlevel` = '85' , `maxlevel` = '85' , `exp` = '3' , `faction_A` = '1603' , `faction_H` = '1603' , `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '5' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '20672';

-- [SQL] [Alex's fix] Npcs - Undercity Kor'kron Overseer damage corrected 
UPDATE `creature_template` SET `faction_A` = '71' , `faction_H` = '71' , `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '36213';

-- [SQL] [Alex's fix] Npcs - Orgrimmar Grunt walk speed and damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768', `speed_walk` = '1' , `speed_run` = '1.14286' WHERE `entry` = '3296';

-- [SQL] [Alex' fix] Npcs - Some vendors will now be visible only on Warsong
DELETE FROM `game_event_creature` WHERE `guid` IN (81010, 81015, 81014, 81106, 81011, 81013, 81012, 81105, 81108, 81113, 81112, 81115, 81109, 81111, 81110, 81114, 81117, 81122,
81121, 81124, 81118, 81120, 81119, 81123, 81143, 81144, 81146, 81149, 81147, 81148, 81145, 81127, 81125, 81128, 81130, 81133, 81131, 81132, 81129, 81135, 81136, 81138, 81141, 81139, 81140, 81137);
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(133, 81010),
(133, 81015),
(133, 81014),
(133, 81106),
(133, 81011),
(133, 81013),
(133, 81012),
(133, 81105),
(133, 81108),
(133, 81113),
(133, 81112),
(133, 81115),
(133, 81109),
(133, 81111),
(133, 81110),
(133, 81114),
(133, 81117),
(133, 81122),
(133, 81121),
(133, 81124),
(133, 81118),
(133, 81120),
(133, 81119),
(133, 81123),
(133, 81143),
(133, 81144),
(133, 81146),
(133, 81149),
(133, 81147),
(133, 81148),
(133, 81145),
(133, 81127),
(133, 81125),
(133, 81128),
(133, 81130),
(133, 81133),
(133, 81131),
(133, 81132),
(133, 81129),
(133, 81135),
(133, 81136),
(133, 81138),
(133, 81141),
(133, 81139),
(133, 81140),
(133, 81137);