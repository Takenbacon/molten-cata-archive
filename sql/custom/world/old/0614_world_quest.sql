DELETE FROM `creature` WHERE `id` IN (52408, 52382);
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
--  Coridormi
(@GUID + 1, 52408, 0, 1, 1, 0, 0, -9009.46, 862.2413, 30.45247, 1.204277, 7200, 0, 0, 0, 0, 0, 0, 0, 0),
--  Ziradormi
(@GUID + 2, 52382, 1, 1, 1, 0, 0, 1673.214, -4354.397, 27.09088, 3.001966, 7200, 0, 0, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `faction_a` = 1779, `faction_h` = 1779 WHERE `entry` = 15192;
UPDATE `quest_template` SET `Method` = 0 WHERE `Id` = 29134;

DELETE FROM `creature_questrelation` WHERE `quest` = 29129 AND `id` = 52382;
INSERT INTO `creature_questrelation` (`id`, `quest`) VALUES
(52382, 29129);
DELETE FROM `creature_questrelation` WHERE `quest` = 29132 AND `id` = 52408;
INSERT INTO `creature_questrelation` (`id`, `quest`) VALUES
(52408, 29132);
DELETE FROM `creature_questrelation` WHERE `quest` = 29134 AND `id` = 15192;
INSERT INTO `creature_questrelation` (`id`, `quest`) VALUES
(15192, 29134);
DELETE FROM `creature_questrelation` WHERE `quest` = 29135 AND `id` = 15192;
INSERT INTO `creature_questrelation` (`id`, `quest`) VALUES
(15192, 29135);

DELETE FROM `creature_involvedrelation` WHERE `quest` = 29129 AND `id` = 15192;
INSERT INTO `creature_involvedrelation` (`id`, `quest`) VALUES
(15192, 29129);
DELETE FROM `creature_involvedrelation` WHERE `quest` = 29132 AND `id` = 15192;
INSERT INTO `creature_involvedrelation` (`id`, `quest`) VALUES
(15192, 29132);
DELETE FROM `creature_involvedrelation` WHERE `quest` = 29134 AND `id` = 15192;
INSERT INTO `creature_involvedrelation` (`id`, `quest`) VALUES
(15192, 29134);
DELETE FROM `creature_involvedrelation` WHERE `quest` = 29135 AND `id` = 15192;
INSERT INTO `creature_involvedrelation` (`id`, `quest`) VALUES
(15192, 29135);