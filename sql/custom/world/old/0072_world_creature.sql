-- [Bug 8299] Npcs - High Admiral "Shelly" Jorrik has been spawned and it's now possible to be Exalted with Bloodsail Buccaneers
SET @ENTRY_ADMIRAL := 26081;
SET @EQUIP_ENTRY := 100013;
SET @CGUID := 1119;
UPDATE `creature_template` SET `npcflag` = '4224', `equipment_id` = @EQUIP_ENTRY WHERE `entry` = @ENTRY_ADMIRAL;
DELETE FROM `creature_equip_template` WHERE `entry`=@EQUIP_ENTRY;
INSERT INTO `creature_equip_template` (`entry`, `itemEntry1`) VALUES
(@EQUIP_ENTRY, '1117');
DELETE FROM `creature_template_emote` WHERE `entry` = @ENTRY_ADMIRAL;
INSERT INTO `creature_template_emote` (`entry`, `emote`) VALUES
(@ENTRY_ADMIRAL, '379');
DELETE FROM `creature` WHERE `id`=@ENTRY_ADMIRAL;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@CGUID, @ENTRY_ADMIRAL, '0', '1', '1', '0', '0', '-6378.08', '1268.46', '7.27086', '2.44346', '90', '0', '0', '3300', '0', '0');