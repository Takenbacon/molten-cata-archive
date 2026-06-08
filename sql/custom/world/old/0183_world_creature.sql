-- [SQL] [Bug 8980] Transmogrification - Transmogrifier is now in Orgrimmar
UPDATE `creature_template` SET `exp` = '3', `mindmg` = '550', `maxdmg` = '950', `attackpower` = '36' WHERE `entry` = '54473';
DELETE FROM `creature` WHERE `id`='54473';
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
('500007', '54473', '1', '1', '1', '38804', '0', '1727.33', '-4519.5', '32.6442', '1.29154', '300', '0', '0', '185976', '58182', '0');