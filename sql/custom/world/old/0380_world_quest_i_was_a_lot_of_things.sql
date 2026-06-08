-- Quests - I Was A Lot Of Things... scripted
SET @ENTRY_FELBOAR := 21195;
SET @ENTRY_TUBER_NODE := 21347;
SET @SPELL_WHISTLE := 36652;
SET @CGUID_TRIGGER := 30019; -- 10
SET @CGUID_BOAR := 30028; -- 8
UPDATE `creature_template` SET `unit_flags`=33554944, `InhabitType`=4, `AIName`='', `ScriptName`='npc_shadowmoon_tuber_node', `flags_extra`=`flags_extra`|128 WHERE `entry`=@ENTRY_TUBER_NODE;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=@SPELL_WHISTLE;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`Comment`) VALUES
(13,1,@SPELL_WHISTLE,31,3,@ENTRY_TUBER_NODE,"Tuber Whistle targets Shadowmoon Valley Tuber Node");
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry`=@ENTRY_FELBOAR;
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@ENTRY_FELBOAR;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY_FELBOAR AND `source_type`=0;
INSERT INTO `smart_scripts`(`entryorguid`,`id`,`link`,`event_type`,`event_param2`,`action_type`,`action_param1`,`action_param2`,`target_type`,`target_param1`,`target_param2`,`comment`) VALUES
(@ENTRY_FELBOAR,1,0,34,1,24,0,0,1,0,0, "Nepenthe-Domesticated Felboar - Movementinform - Evade (Required for core script npc_shadowmoon_tuber_node)"),
(@ENTRY_FELBOAR,2,0,34,1,45,1,1,11,@ENTRY_TUBER_NODE,5, "Nepenthe-Domesticated Felboar - Movementinform - Set data (Required for core script npc_shadowmoon_tuber_node)");
DELETE FROM `creature` WHERE `id`=@ENTRY_TUBER_NODE OR `guid` BETWEEN @CGUID_TRIGGER AND @CGUID_TRIGGER+9;
SET @CGUID_TRIGGER = @CGUID_TRIGGER-1;
INSERT INTO `creature`(`guid`,`id`,`map`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`curhealth`)
SELECT (SELECT @CGUID_TRIGGER:=@CGUID_TRIGGER+1),@ENTRY_TUBER_NODE,`map`,3,`position_x`,`position_y`,`position_z`,`orientation`,42 FROM `gameobject` WHERE `id`=184701 LIMIT 10;
DELETE FROM `creature` WHERE (`id`=@ENTRY_FELBOAR AND `map`=530) OR `guid` BETWEEN @CGUID_BOAR+0 AND @CGUID_BOAR+7;
INSERT INTO `creature`(`guid`,`id`,`map`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`curhealth`,`MovementType`) VALUES
(@CGUID_BOAR+0,@ENTRY_FELBOAR,530,-2506.78,1190.22,55.9496,4.15084,120,5,6116,1),
(@CGUID_BOAR+1,@ENTRY_FELBOAR,530,-2486.92,1326.49,64.4239,5.31872,120,5,6116,1),
(@CGUID_BOAR+2,@ENTRY_FELBOAR,530,-2476.05,1284.68,48.0809,1.20087,120,5,5914,1),
(@CGUID_BOAR+3,@ENTRY_FELBOAR,530,-2476.74,1228.44,40.4087,3.72907,120,5,5914,1),
(@CGUID_BOAR+4,@ENTRY_FELBOAR,530,-2549.03,1162.94,78.8947,1.48754,120,5,6116,1),
(@CGUID_BOAR+5,@ENTRY_FELBOAR,530,-2553.91,1186.80,78.5604,1.17575,120,5,6116,1),
(@CGUID_BOAR+6,@ENTRY_FELBOAR,530,-2694.88,1495.00,19.2922,2.33106,120,5,5914,1),
(@CGUID_BOAR+7,@ENTRY_FELBOAR,530,-2706.26,1538.41,16.6343,1.96146,120,5,5914,1);
UPDATE `gameobject_template` SET `data1` = 5 WHERE `entry` = 184701;
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance` = -100 WHERE `item` = 30356;