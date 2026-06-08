-- [9214] Npcs - Temple of Earth npcs faction has been corrected
UPDATE `creature_template` SET `faction_A` = '1733', `faction_H` = '1733' WHERE `entry` IN ('44799', '44802', '45289', '45294');
UPDATE `creature_template` SET `faction_A` = '1734', `faction_H` = '1734' WHERE `entry` IN ('45290', '45293', '45297');
UPDATE `creature_template` SET `faction_A` = '1735', `faction_H` = '1735' WHERE `entry` IN ('44818', '44823');
-- Npcs - Mariahn the Soulcleanser will now sell her reagents as intented
DELETE FROM `npc_vendor` WHERE `entry` = '43405';
INSERT INTO `npc_vendor` (`entry`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
('43405','17020','0','0','0'),
('43405','17030','0','0','0'),
('43405','17031','0','0','0'),
('43405','17032','0','0','0'),
('43405','17034','0','0','0');
-- Npcs - Tawn Winterbluff and Tharm Wildfire have been spawned
DELETE FROM `creature` WHERE `id` IN ('44352', '44631');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`) VALUES
('6592676','44352','646','1','1','33048','0','1392.42','782.094','-60.0816','0.546001','90','3','0','464940','53448','1'),
('6682999','44631','646','1','1','33041','0','1091.14','577.767','-45.0085','0.628318','90','0','0','464940','53448','0');