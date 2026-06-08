-- Quests - In With a Bang scripted
SET foreign_key_checks = 0;

SET @ENTRY_LIL_CRAZY := 46245;
SET @ENTRY_SHORE_BUNNY := 45873;
SET @ENTRY_SHIP_BUNNY := 47538;
SET @ENTRY_SOUTH_BUNNY := 47538;
SET @GOSSIP := 12099;
SET @NPC_TEXT := 16987;
SET @QUEST := 27600;
SET @SPELL_SHORE_BUNNY := 85565;
SET @SPELL_SHIP_BUNNY := 88633;
SET @SPELL_SOUTH_BUNNY := 86685;
SET @SPELL_SAFE_FALL := 88632;
SET @SPELL_FORCE_CAST_FALL_SHORE := 85558;
SET @SPELL_FORCE_CAST_FALL_SOUTH := 86687;
SET @SPELL_PARACHUTE_PERIODIC_SHORE := 85557;
SET @SPELL_PARACHUTE_PERIODIC_SOUTH := 86686;
UPDATE `creature_template` SET `gossip_menu_id` = @GOSSIP, `faction_A` = '474', `faction_H` = '474', `npcflag` = '1', `mindmg` = '38', `maxdmg` = '57', `attackpower` = '14', `baseattacktime` = '2000', `unit_flags` = '32768', `AIName` = 'SmartAI' WHERE `entry` = @ENTRY_LIL_CRAZY;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @ENTRY_LIL_CRAZY;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY_LIL_CRAZY, '0', '0', '1', '62', '0', '100', '0', @GOSSIP, '0', '0', '0', '11', @SPELL_SHORE_BUNNY, '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Lil' Crazy Jerry - On Gossip Select - Summon Shore Bunny"),
(@ENTRY_LIL_CRAZY, '0', '1', '0', '61', '0', '100', '0', '0', '0', '0', '0', '72', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Lil' Crazy Jerry - On Gossip Select - Close Gossip");
DELETE FROM `creature` WHERE `id`='46245';
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`) VALUES
('1123', '46245', '0', '1', '1', '34975', '0', '-10168.8', '-4177.78', '22.7685', '3.61283', '90', '0', '0', '955', '0', '0');
DELETE FROM `gossip_menu` WHERE `entry` = @GOSSIP;
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(@GOSSIP,@NPC_TEXT);
DELETE FROM `npc_text` WHERE `ID` = @NPC_TEXT;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `lang0`, `prob0`) VALUES
(@NPC_TEXT,'Do you know my dad?','','0','100');
DELETE FROM `gossip_menu_option` WHERE `menu_id` = @GOSSIP;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(@GOSSIP, '0', '0', "Load me into that cannon, boy!", '1', '1', '0', '0', '0', '0', '');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '15' AND `SourceGroup` = @GOSSIP;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('15', @GOSSIP, '0', '0', '0', '9', '0', @QUEST, '0', '0', '0', '0', '', 'Show gossip option only if on quest');
REPLACE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `faction`, `flags`, `size`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `data0`, `data1`, `data2`, `data3`, `data4`, `data5`, `data6`, `data7`, `data8`, `data9`, `data10`, `data11`, `data12`, `data13`, `data14`, `data15`, `data16`, `data17`, `data18`, `data19`, `data20`, `data21`, `data22`, `data23`, `data24`, `data25`, `data26`, `data27`, `data28`, `data29`, `data30`, `data31`, `ScriptName`) VALUES
('205826','3','7548','Thousand-Thread-Count Fuse','','','0','4','1','61921','0','0','0','0','0','43','205826','0','1','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0',''),
('205827','3','9945','Extra-Pure Blasting Powder','','','0','4','1','61922','0','0','0','0','0','43','205827','0','1','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0',''),
('205828','3','43','Stack of Questionable Publications','','','0','4','1','61373','0','0','0','0','0','43','205828','0','1','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','');
DELETE FROM `gameobject_loot_template` WHERE `entry` IN ('205826', '205827', '205828');
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `mincountOrRef`, `maxcount`) VALUES
('205826','61921','-100','1','1'),
('205827','61922','-100','1','1'),
('205828','61373','-100','1','1');
DELETE FROM `gameobject` WHERE `id` IN ('205826', '205827', '205828');
DELETE FROM `gameobject` WHERE `id` = '205567' AND `guid` = '75966';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
('75963','205826','0','1','1','-9953.66','-4538.12','12.1607','2.14675','0','0','0.878817','0.47716','20','100','1'),
('75964','205827','0','1','1','-10002.8','-4562.32','6.34829','0.680677','0','0','0.333806','0.942642','20','100','1'),
('75965','205828','0','1','1','-9989.72','-4560.42','-0.972038','1.22173','0','0','0.573576','0.819152','20','100','1'),
('75966','205567','0','1','1','-10166.7','-4180.93','22.5469','0','0','0','-0.515037','0.857168','20','100','1');

SET foreign_key_checks = 1;