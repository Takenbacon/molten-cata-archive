-- [SQL] [Alex's fix] Npcs - Baradin's Wardens npcs corrected
UPDATE `creature_template` SET `faction_A` = '2354' , `faction_H` = '2354' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '47240';
UPDATE `creature_template` SET `faction_A` = '2354' , `faction_H` = '2354' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '48252';
UPDATE `creature_template` SET `faction_A` = '2354' , `faction_H` = '2354' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '48255';
UPDATE `creature_template` SET `faction_A` = '2354' , `faction_H` = '2354' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '52015';
UPDATE `creature_template` SET `faction_A` = '2354' , `faction_H` = '2354' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '48251';
UPDATE `creature_template` SET `faction_A` = '2354' , `faction_H` = '2354' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '48250';
UPDATE `creature_template` SET `faction_A` = '2354' , `faction_H` = '2354' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '51288';
UPDATE `creature_template` SET `faction_A` = '2354' , `faction_H` = '2354' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '47373';
UPDATE `creature_template` SET `faction_A` = '2354' , `faction_H` = '2354' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '48254';
UPDATE `creature_template` SET `faction_A` = '2354' , `faction_H` = '2354' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '47328';
UPDATE `creature_template` SET `faction_A` = '2376' , `faction_H` = '2376' , `speed_run` = '2' , `mindmg` = '12345' , `maxdmg` = '16789' , `attackpower` = '21221' , `dmg_multiplier` = '7' , `unit_class` = '1' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '48253';
UPDATE `creature` SET `id`=48253 WHERE `guid` IN (1083825,1083829,1083828,1089203,1083827,1089202,1057822,1057820,1083806,1083803,1083801,1083824,1083826,1083805,1083804,1083832,1083830,6528342);
UPDATE `creature` SET `equipment_id`=1 WHERE `guid` IN (1083825,1083829,1083828,1089203,1083827,1089202,1057822,1057820,1083806,1083803,1083801,1083824,1083826,1083805,1083804,1083832,1083830,6528342);

-- [SQL] [Alex's fix] Npcs - Hellscream's Reach npcs corrected
UPDATE `creature_template` SET `faction_A` = '2355' , `faction_H` = '2355' , `rank` = '1' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '48363';
UPDATE `creature_template` SET `faction_A` = '2355' , `faction_H` = '2355' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '48360';
UPDATE `creature_template` SET `faction_A` = '2355' , `faction_H` = '2355' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '51287';
UPDATE `creature_template` SET `faction_A` = '2355' , `faction_H` = '2355' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '48358';
UPDATE `creature_template` SET `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '48357';
UPDATE `creature_template` SET `faction_A` = '2355' , `faction_H` = '2355' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '48356';
UPDATE `creature_template` SET `faction_A` = '2355' , `faction_H` = '2355' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '48531';
UPDATE `creature_template` SET `faction_A` = '2355' , `faction_H` = '2355' , `mindmg` = '7891' , `maxdmg` = '12345' , `attackpower` = '12345' , `dmg_multiplier` = '5' WHERE `entry` = '48361';
UPDATE `creature_template` SET `faction_A` = '2377' , `faction_H` = '2377' , `speed_run` = '2' , `mindmg` = '12345' , `maxdmg` = '16789' , `attackpower` = '21221' , `dmg_multiplier` = '7' , `unit_class` = '1' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '48355';

-- [SQL] [Alex's fix] Npcs - Grom Hellscream spawn position corrected
UPDATE `creature` SET `position_x` = '1669.161987' , `position_y` = '-4343.176758' , `position_z` = '28.361786' , `orientation` = '3.627022' WHERE `id` = '39605';

-- [SQL] [Alex's fix] Npcs - Thunder Bluff Guards damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '3084';
-- [SQL] [Alex's fix] Npcs - Exodar Guards damage corrected
UPDATE `creature_template` SET `faction_A` = '1639' , `faction_H` = '1639' , `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '16733';
-- [SQL] [Alex's fix] Npcs - Stormwind Guards damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '68';
-- [SQL] [Alex's fix] Npcs - Darnassus Guards damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '4262';
-- [SQL] [Alex's fix] Npcs - Ironforge Guards damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '5595';
-- [SQL] [Alex's fix] Npcs - Hunter Ragetotem damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14441';
-- [SQL] [Alex's fix] Npcs - Hunter Sagewind damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14440';
-- [SQL] [Alex's fix] Npcs - Hunter Thunderhorn damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14442';
-- [SQL] [Alex's fix] Npcs - Thunder Bluff Wind Rider will now fly
UPDATE `creature_template` SET `name`='Thunder Bluff Wind Rider', `inhabitType`='4', `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '51372';
-- [SQL] [Alex's fix] Npcs - Stormwind Gryphon Rider will now fly
UPDATE `creature_template` SET `name` = 'Stormwind Gryphon Rider',`inhabitType` = '4', `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '51348';
-- [SQL] [Alex's fix] Npcs - Orgrimmar Wind Rider will now fly
UPDATE `creature_template` SET `name` = 'Orgrimmar Wind Rider', `inhabitType` = '4',`mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '51346';
-- [SQL] [Alex's fix] Npcs - Darnassus Hippogryph Rider will now fly
UPDATE `creature_template` SET `name` = 'Darnassus Hippogryph Rider', `inhabitType` = '4',`mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '51371';
-- [SQL] [Alex's fix] Npcs - Ironforge Gryphon Rider will now fly
UPDATE `creature_template` SET `name` = 'Ironforge Gryphon Rider', `inhabitType` = '4',`mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '51383';
-- [SQL] [Alex's fix] Npcs - Forsaken Bat will now fly
UPDATE `creature_template` SET `inhabitType` = '4', `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '51384';
-- [SQL] [Alex's fix] Npcs - Scout Manslayer damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14376';
-- [SQL] [Alex's fix] Npcs - Scout Obrok damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '47663';
-- [SQL] [Alex's fix] Npcs - Scout Stronghand damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14375';
-- [SQL] [Alex's fix] Npcs - Darkspear Headhunter damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '45015';
-- [SQL] [Alex's fix] Npcs - Orgrimmar Bruiser damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '45814';
-- [SQL] [Alex's fix] Npcs - Dark Ranger Anya damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '36225';
-- [SQL] [Alex's fix] Npcs - Dark Ranger Clea damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '36224';
-- [SQL] [Alex's fix] Npcs - Dark Ranger Cyndia damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '36226';
-- [SQL] [Alex's fix] Npcs - Lady Sylvanas Windrunner changed to faction leader
UPDATE `creature_template` SET `faction_A` = '71' , `faction_H` = '71' , `RacialLeader` = '1' WHERE `entry` = '10181';
-- [SQL] [Alex's fix] Npcs - Undercity Guardian damage corrected
UPDATE `creature_template` SET `faction_A`='71', `faction_H`='71',`mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '5624';
-- [SQL] [Alex's fix] Npcs - Arcane Guardian damage corrected
UPDATE `creature_template` SET `faction_A`='1603', `faction_H`='1603',`mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '18103';
-- [SQL] [Alex's fix] Npcs - Officer Brady damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14439';
-- [SQL] [Alex's fix] Npcs - Officer Connelly damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '47688';
-- [SQL] [Alex's fix] Npcs - Officer Jaxon damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14423';
-- [SQL] [Alex's fix] Npcs - Officer Pomeroy damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14438';
-- [SQL] [Alex's fix] Npcs - Stormwind Patroller damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '1976';
-- [SQL] [Alex's fix] Npcs - Stormwind Harbor Guard damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '29712';
-- [SQL] [Alex's fix] Npcs - Huntress Leafrunner damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14380';
-- [SQL] [Alex's fix] Npcs - Huntress Ravenoak damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14379';
-- [SQL] [Alex's fix] Npcs - Ancient of Lore damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '3468';
-- [SQL] [Alex's fix] Npcs - Huntress Skymane damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14378';
-- [SQL] [Alex's fix] Npcs - Ancient Protector damage corrected
UPDATE `creature_template` SET `faction_A`='79', `faction_H`='79',`mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '2041';
-- [SQL] [Alex's fix] Npcs - Darnassian Protector damage corrected
UPDATE `creature_template` SET `mindmg` = '4280' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '3' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '4423';
-- [SQL] [Alex's fix] Npcs - Thief Catcher Thunderbrew damage corrected
UPDATE `creature_template` SET `minlevel` = '85' , `maxlevel` = '85' , `exp` = '3' , `mindmg` = '4220' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14367';
-- [SQL] [Alex's fix] Npcs - Thief Catcher Shadowdelve damage corrected
UPDATE `creature_template` SET `minlevel` = '85' , `maxlevel` = '85' , `exp` = '3' , `mindmg` = '4220' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14363';
-- [SQL] [Alex's fix] Npcs - Thief Catcher Farmountain damage corrected
UPDATE `creature_template` SET `minlevel` = '85' , `maxlevel` = '85' , `exp` = '3' , `speed_walk` = '1' , `speed_run` = '1.2', `mindmg` = '4220' , `maxdmg` = '5860' , `attackpower` = '6420' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '14365';
-- [SQL] [Alex's fix] Npcs - Camp Narache Brave damage corrected
UPDATE `creature_template` SET `mindmg` = '24567' , `maxdmg` = '31234' , `attackpower` = '27805' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '7975';
-- [SQL] [Alex's fix] Npcs - Den Grunt damage corrected
UPDATE `creature_template` SET `mindmg` = '24567' , `maxdmg` = '31234' , `attackpower` = '27805' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '5952';
-- [SQL] [Alex's fix] Npcs - Darkspear Watcher damage corrected
UPDATE `creature_template` SET `minlevel` = '90' , `maxlevel` = '90' , `exp` = '3' , `mindmg` = '24567' , `maxdmg` = '31234' , `attackpower` = '27805' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '38217';
-- [SQL] [Alex's fix] Npcs - Sunstrider Guardian damage corrected
UPDATE `creature_template` SET `faction_A`='1603',`faction_H`='1603',`mindmg` = '24567' , `maxdmg` = '31234' , `attackpower` = '27805' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '15371';
-- [SQL] [Alex's fix] Npcs - Northshire Guardian damage corrected
UPDATE `creature_template` SET `mindmg` = '24567' , `maxdmg` = '31234' , `attackpower` = '27805' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '1642';
-- [SQL] [Alex's fix] Npcs - Coldridge Mountaineer damage corrected
UPDATE `creature_template` SET `mindmg` = '24567' , `maxdmg` = '31234' , `attackpower` = '27805' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '853';
-- [SQL] [Alex's fix] Npcs - Gnomeregan Infantry damage corrected
UPDATE `creature_template` SET `mindmg` = '24567' , `maxdmg` = '31234' , `attackpower` = '27805' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '42316';
-- [SQL] [Alex's fix] Npcs - Shadowglen Sentinel damage corrected
UPDATE `creature_template` SET `mindmg` = '24567' , `maxdmg` = '31234' , `attackpower` = '27805' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '12160';
-- [SQL] [Alex's fix] Npcs - Amen Vale Guardian damage corrected
UPDATE `creature_template` SET `faction_A`='1639',`faction_H`='1639',`mindmg` = '24567' , `maxdmg` = '31234' , `attackpower` = '27805' , `dmg_multiplier` = '10' , `mechanic_immune_mask` = '652951551' , `flags_extra` = '32768' WHERE `entry` = '16921';
-- [SQL] [Alex's fix] [12073] Npcs - Dinorae Swiftfeather duplicate spawn removed
DELETE FROM `creature` WHERE `guid`='629';
-- [SQL] [Alex's fix] [13211] Npcs - Borun Thundersky duplicate spawn removed
DELETE FROM `creature` WHERE `guid`='6389722';

-- [SQL] [Alex's fix] [14361] Npcs - Tak level corrected
UPDATE `creature_template` SET `minlevel` = '85' , `maxlevel` = '85' , `exp` = '3' , `mindmg` = '1234' , `maxdmg` = '2345' , `attackpower` = '3456' , `dmg_multiplier` = '40' WHERE `entry` = '40809';

-- [SQL] [WotLK port] [Internal] Death Knight - Added more custom spawns for gameobjects to avoid multi-loot bug in starting zone
DELETE FROM `gameobject` WHERE `id` IN ('190938', '190937', '190947');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
('66377','190937','609','1','4','1783.84','-5877.65','109.5','-2.58','0','0','0','1','10','100','1'),
('66378','190938','609','1','4','1817.74','-6010.35','119.75','2.3','0','0','0','1','10','100','1'),
('66384','190947','609','1','4','1590.48','-5706.93','124.19','0.42','0','0','0','1','10','100','1'),
('3918783','190937','609','1','4','1783.78','-5874.76','109.496','4.66481','0','0','0.723727','-0.690087','10','100','1'),
('3918916','190937','609','1','4','1781.45','-5874.11','109.496','1.59783','0','0','0.716601','0.697483','10','100','1'),
('3918926','190937','609','1','4','1786.4','-5872.59','109.496','3.09009','0','0','0.999668','0.0257482','10','100','1'),
('3919040','190938','609','1','4','1816.1','-6009.89','117.657','5.55231','0','0','0.357359','-0.933967','10','100','1'),
('3919043','190938','609','1','4','1815.92','-6009.73','117.657','5.55231','0','0','0.357359','-0.933967','10','100','1'),
('3919051','190938','609','1','4','1816.8','-6010.14','117.657','5.55231','0','0','0.357359','-0.933967','10','100','1'),
('3919053','190938','609','1','4','1817.18','-6010.49','118.106','5.55231','0','0','0.357359','-0.933967','10','100','1'),
('3919055','190938','609','1','4','1817.18','-6010.49','118.386','5.55231','0','0','0.357359','-0.933967','10','100','1'),
('3919059','190938','609','1','4','1817.18','-6010.49','118.946','5.55231','0','0','0.357359','-0.933967','10','100','1'),
('3919060','190938','609','1','4','1817.18','-6010.49','119.324','5.55231','0','0','0.357359','-0.933967','10','100','1'),
('3919062','190938','609','1','4','1817.18','-6010.49','120.073','5.55231','0','0','0.357359','-0.933967','10','100','1'),
('3919064','190938','609','1','4','1817.18','-6010.49','121.473','5.55231','0','0','0.357359','-0.933967','10','100','1'),
('3919095','190938','609','1','4','1816.87','-6010.83','121.473','5.55231','0','0','0.357359','-0.933967','10','100','1'),
('3919358','190947','609','1','4','1588.97','-5704.45','123.04','4.98682','0','0','0.603737','-0.797184','10','100','1'),
('3919365','190947','609','1','4','1589.25','-5705.55','123.04','4.96326','0','0','0.613086','-0.790016','10','100','1'),
('3919367','190947','609','1','4','1590.88','-5705.13','123.04','4.96326','0','0','0.613086','-0.790016','10','100','1'),
('3919380','190947','609','1','4','1590.59','-5704.02','123.04','4.96326','0','0','0.613086','-0.790016','10','100','1'),
('3919384','190947','609','1','4','1588.86','-5706.95','123.763','4.96326','0','0','0.613086','-0.790016','10','100','1'),
('3919391','190947','609','1','4','1589.62','-5708.33','124.923','4.96326','0','0','0.613086','-0.790016','10','100','1'),
('3919396','190947','609','1','4','1591.1','-5708.36','124.174','4.20143','0','0','0.862849','-0.505462','10','100','1'),
('3919421','190947','609','1','4','1588.75','-5708.03','124.888','4.20143','0','0','0.862849','-0.505462','10','100','1'),
('3919427','190947','609','1','4','1592.31','-5707.62','123.164','2.57958','0','0','0.960777','0.277324','10','100','1');