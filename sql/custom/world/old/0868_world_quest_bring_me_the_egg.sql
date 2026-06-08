-- [SQL] [Blue's report] [12845] Quests - Bring Me The Egg! scripted
SET @NPC_WAZAT := 19035;
SET @NPC_WINDROC_MATRIARCH := 19055;
SET @SPELL_EAGLE_CLAW := 30285;
SET @SPELL_WING_BUFFET := 32914;
SET @CGUID := 68343;
SET @PATH := @CGUID;
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`=@NPC_WAZAT;
UPDATE `creature_template` SET `AIName`="SmartAI",`faction_A`=32, `faction_H`=32,`InhabitType`=4,`spell1`=0 WHERE `entry`=@NPC_WINDROC_MATRIARCH;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_WAZAT, @NPC_WINDROC_MATRIARCH);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_WAZAT,@NPC_WINDROC_MATRIARCH,@NPC_WINDROC_MATRIARCH*100);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_WAZAT,0,0,0,1,0,100,0,20000,40000,60000,80000,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Wazat - OOC - Say Text 0"),
(@NPC_WAZAT,0,1,0,1,0,100,0,60000,80000,80000,110000,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Wazat - OOC - Say Text 1"),
(@NPC_WAZAT,0,2,0,1,0,100,0,110000,130000,150000,170000,1,2,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Wazat - OOC - Say Text 2"),
(@NPC_WINDROC_MATRIARCH,0,0,0,11,0,100,0,0,0,0,0,53,0,@NPC_WINDROC_MATRIARCH,1,0,0,0,1,0,0,0,0,0,0,0, "Nepenthe-Windroc Matriarch - Start WP movement"),
(@NPC_WINDROC_MATRIARCH,0,1,0,1,0,100,1,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Windroc Matriarch - On Spawn - Emote Text 0"),
(@NPC_WINDROC_MATRIARCH,0,2,0,40,0,100,0,3,@NPC_WINDROC_MATRIARCH,0,0,80,@NPC_WINDROC_MATRIARCH*100,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Windroc Matriarch - Load script 1 at WP 3"),
(@NPC_WINDROC_MATRIARCH,0,3,0,0,0,100,0,4000,4000,6000,6000,11,@SPELL_EAGLE_CLAW,0,0,0,0,0,2,0,0,0,0,0,0,0,"Nepenthe-Windroc Matriarch - In Combat - Cast Eagle Claw"),
(@NPC_WINDROC_MATRIARCH,0,4,0,0,0,100,0,7000,8000,11000,14000,11,@SPELL_WING_BUFFET,0,0,0,0,0,2,0,0,0,0,0,0,0,"Nepenthe-Windroc Matriarch - In Combat - Cast Wing Buffet"),
(@NPC_WINDROC_MATRIARCH*100,9,0,0,0,0,100,0,0,0,0,0,54,1000000000,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Windroc Matriarch - Script - Pause Path"),
(@NPC_WINDROC_MATRIARCH*100,9,1,0,0,0,100,1,0,0,0,0,2,14,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Windroc Matriarch - On Script - Set Faction Aggressive"),
(@NPC_WINDROC_MATRIARCH*100,9,2,0,0,0,100,0,0,0,0,0,19,256,0,0,0,0,0,1,0,0,0,0,0,0,0,"Nepenthe-Windroc Matriarch - Script - Remove unit_flag OOC_NOT_ATTACKABLE"),
(@NPC_WINDROC_MATRIARCH*100,9,3,0,0,0,100,0,0,0,0,0,20,1,0,0,0,0,0,21,0,0,0,0,0,0,0,"Nepenthe-Windroc Matriarch - Script - Attack Nearest Player");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_WAZAT, @NPC_WINDROC_MATRIARCH);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_WAZAT,0,0,"Oh sweet, delicious, spotted eggs - you will be mine...",12,0,100,0,0,0,"Wazat"),
(@NPC_WAZAT,1,1,"If only I could get this blasted machine working!",12,0,100,0,0,0,"Wazat"),
(@NPC_WAZAT,2,2,"They look so delicious...",12,0,100,0,0,0,"Wazat"),
(@NPC_WINDROC_MATRIARCH,0,0,"Windroc Matriarch lets loose a terrifying shriek.",16,0,100,0,0,0,"Windroc Matriarch");
DELETE FROM `waypoint_data` WHERE `id`=@PATH;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `delay`, `move_flag`, `action`, `action_chance`, `wpguid`) VALUES
(@PATH,1,-2428.704590,6890.355469,4.297834,20000,0,0,100,0),
(@PATH,2,-2434.878418,6889.507813,4.266439,20000,0,0,100,0),
(@PATH,3,-2428.169922,6885.750000,4.196100,20000,0,0,100,0);
DELETE FROM `creature` WHERE `id` IN (@NPC_WAZAT, @NPC_WINDROC_MATRIARCH);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID, @NPC_WAZAT, 530, 1, 1, 0, 1, -2428.17, 6885.75, 4.196, 5.618, 120, 0, 0, 5914, 0, 2, 0, 0, 0);
DELETE FROM `creature_path` WHERE `guid`=@CGUID;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@CGUID,@PATH);
DELETE FROM `waypoints` WHERE `entry`=@NPC_WINDROC_MATRIARCH;
INSERT INTO `waypoints` (`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`) VALUES
(@NPC_WINDROC_MATRIARCH,1,-2422.512695,6910.643555,20.124718,"Windroc Matriarch WP 1"),
(@NPC_WINDROC_MATRIARCH,2,-2420.722168,6901.208008,15.225160,"Windroc Matriarch WP 2"),
(@NPC_WINDROC_MATRIARCH,3,-2400.643066,6887.521973,-1.384245,"Windroc Matriarch WP 3");