-- [Bug 5010] Quests - Renewable Resource scripted
SET foreign_key_checks = 0;

SET @CGUID := 271708;
SET @ENTRY_BALBOA := 35759;
SET @ENTRY_ARCANE_CHARGE := 35762;
SET @SPELL_ARCANE_CHARGE := 67921;
SET @SPELL_SUMMON_CHUNK := 67950;
SET @SPELL_DETECTION_PULSE := 67926;
SET @SPELL_EXPLOSION := 67915;
REPLACE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `faction`, `flags`, `size`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `data0`, `data1`, `data2`, `data3`, `data4`, `data5`, `data6`, `data7`, `data8`, `data9`, `data10`, `data11`, `data12`, `data13`, `data14`, `data15`, `data16`, `data17`, `data18`, `data19`, `data20`, `data21`, `data22`, `data23`, `data24`, `data25`, `data26`, `data27`, `data28`, `data29`, `data30`, `data31`, `ScriptName`) VALUES
('195602','3','312','Animate Besalt Chunk','','','','0','4','0.25','49036','0','0','0','0','0','43','195602','0','1','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','');
DELETE FROM `gameobject_loot_template` WHERE `item` = '49036';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `mincountOrRef`, `maxcount`) VALUES
('195602','49036','-100','1','1');
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (@ENTRY_BALBOA, @ENTRY_ARCANE_CHARGE);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY_BALBOA, @ENTRY_BALBOA*100, @ENTRY_ARCANE_CHARGE);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_ARCANE_CHARGE, '0', '0', '1', '10', '0', '100', '0', '0', '5', '30000', '30000', '45', '0', '1', '0', '0', '0', '0', '10', @CGUID, @ENTRY_BALBOA, '0', '0', '0', '0', '0', "Nepenthe-Arcane Charge - On LOS - Set Data 0 1 Balboa"),
(@ENTRY_ARCANE_CHARGE, '0', '1', '0', '61', '0', '100', '0', '0', '0', '0', '0', '11', @SPELL_EXPLOSION, '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Arcane Charge - On LOS - Cast Explosion"),
(@ENTRY_BALBOA, '0', '0', '0', '0', '0', '100', '0', '4000', '6000', '15000', '18000', '11', '80835', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Balboa - Cast Thundering Stomp"),
(@ENTRY_BALBOA, '0', '1', '2', '38', '0', '100', '0', '1', '1', '0', '0', '80', @ENTRY_BALBOA*100, '0', '2', '0', '0', '0', '1', '0', '0','0', '0', '0', '0', '0', "Nepenthe-Balboa - On Data Set 0 1 - Run Script"),
(@ENTRY_BALBOA, '0', '2', '0', '61', '0', '100', '0', '0', '0', '0', '0', '37', '0', '0', '0', '0', '0', '0', '1', '0', '0','0', '0', '0', '0', '0', "Nepenthe-Balboa - On Data Set - Die"),
(@ENTRY_BALBOA*100, '9', '0', '0', '0', '0', '100', '0', '0', '0', '0', '0', '11', @SPELL_SUMMON_CHUNK, '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Balboa - On Script - Cast Summon Animate Besalt Chunk"),
(@ENTRY_BALBOA*100, '9', '1', '0', '0', '0', '100', '0', '0', '0', '0', '0', '11', @SPELL_SUMMON_CHUNK, '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Balboa - On Script - Cast Summon Animate Besalt Chunk"),
(@ENTRY_BALBOA*100, '9', '2', '0', '0', '0', '100', '0', '0', '0', '0', '0', '11', @SPELL_SUMMON_CHUNK, '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Balboa - On Script - Cast Summon Animate Besalt Chunk"),
(@ENTRY_BALBOA*100, '9', '3', '0', '0', '0', '100', '0', '0', '0', '0', '0', '11', @SPELL_SUMMON_CHUNK, '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Balboa - On Script - Cast Summon Animate Besalt Chunk"),
(@ENTRY_BALBOA*100, '9', '4', '0', '0', '0', '100', '0', '0', '0', '0', '0', '11', @SPELL_SUMMON_CHUNK, '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Balboa - On Script - Cast Summon Animate Besalt Chunk");
DELETE FROM `creature` WHERE `id`=@ENTRY_BALBOA;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
(@CGUID, @ENTRY_BALBOA, '1', '1', '1', '22356', '0', '4787.16', '-5953.87', '94.2427', '3.68915', '90', '0', '0', '2420', '0', '2');
DELETE FROM `creature_path` WHERE `guid` = @CGUID;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@CGUID, @CGUID);
DELETE FROM `waypoint_data` WHERE `id` = @CGUID;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `delay`, `move_flag`, `action`, `action_chance`, `wpguid`) VALUES
(@CGUID,'1','4805.79','-5942.5','93.7767','0','0','0','100','0'),
(@CGUID,'2','4806.64','-5941.98','93.7767','0','0','0','100','0'),
(@CGUID,'3','4799.81','-5946.15','94.314','0','0','0','100','0'),
(@CGUID,'4','4777.64','-5959.67','94.189','0','0','0','100','0');
DELETE FROM `creature_template_aura` WHERE `entry` = @ENTRY_ARCANE_CHARGE;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@ENTRY_ARCANE_CHARGE, '67921'), -- arcane charge aura
(@ENTRY_ARCANE_CHARGE, '31261'); -- root
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceID` = '13' AND `SourceEntry` IN (@SPELL_SUMMON_CHUNK, @SPELL_DETECTION_PULSE, @SPELL_EXPLOSION);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
('13', '0', @SPELL_SUMMON_CHUNK, '0', '0', '31', '0', '3', @ENTRY_ARCANE_CHARGE, '0', '0', '0', '', "Summon Animate Besalt Chunk targets Arcane Charge"),
('13', '0', @SPELL_DETECTION_PULSE, '0', '0', '31', '0', '3', @ENTRY_BALBOA, '0', '0', '0', '', "Arcane Detection Pulse targets Balboa"),
('13', '0', @SPELL_EXPLOSION, '0', '0', '31', '0', '3', @ENTRY_BALBOA, '0', '0', '0', '', "Arcane Charge explosion targets Balboa");

SET foreign_key_checks = 1;