-- [SQL] Quests - Combat Training (Alliance) scripted
SET @NPC_THURMAN_GRANT := 45165;
SET @NPC_GORY := 45212;
SET @NPC_PROVINCIAL_SETTLER := 45208;
SET @NPC_PROVINCIAL_MINUTEMAN_1 := 45231;
SET @NPC_PROVINCIAL_MINUTEMAN_2 := 45232;
SET @NPC_PROVINCIAL_MINUTEMAN_3 := 45233;
SET @NPC_PROVINCIAL_MINUTEMAN_4 := 45234;
SET @SPELL_SUMMON_PROVINCIAL_MINUTEMAN_1_GUARDIAN := 84482;
SET @SPELL_SUMMON_PROVINCIAL_MINUTEMAN_1_PET := 84452;
SET @SPELL_SUMMON_PROVINCIAL_MINUTEMAN_2 := 84456;
SET @SPELL_SUMMON_PROVINCIAL_MINUTEMAN_3 := 84457;
SET @SPELL_SUMMON_PROVINCIAL_MINUTEMAN_4 := 84458;
SET @SPELL_SCOURGE_HOOK := 50335;
SET @SPELL_CLEAVE := 40504;
SET @GOSSIP_GORY := 11953;
SET @QUEST := 27174;
SET @CGUID := 40828;
UPDATE `creature_template` SET `faction_A` = 12, `faction_H` = 12, `mindmg` = 61, `maxdmg` = 92, `attackpower` = 23, `dmg_multiplier` = 1.1, `baseattacktime` = 2000, `unit_class` = 2, `unit_flags` = 256, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_THURMAN_GRANT;
UPDATE `creature_template` SET `minlevel` = 34, `maxlevel` = 35, `faction_A` = 35, `faction_H` = 35, `mindmg` = 45, `maxdmg` = 68, `attackpower` = 17, `dmg_multiplier` = 35, `baseattacktime` = 2000, `unit_flags` = 32768, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_GORY;
UPDATE `creature_template` SET `faction_A` = 2202, `faction_H` = 2202, `mindmg` = 43, `maxdmg` = 65, `attackpower` = 16, `dmg_multiplier` = 1.1, `baseattacktime` = 2000, `unit_class` = 2, `unit_flags` = 32768, `WDBVerified` = 15595 WHERE `entry` = @NPC_PROVINCIAL_SETTLER;
UPDATE `creature_template` SET `minlevel` = 34, `maxlevel` = 35, `faction_A` = 2202, `faction_H` = 2202, `mindmg` = 43, `maxdmg` = 65, `attackpower` = 16, `dmg_multiplier` = 1.1, `baseattacktime` = 2000, `unit_class` = 2, `flags_extra` = 2, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` BETWEEN @NPC_PROVINCIAL_MINUTEMAN_1 AND @NPC_PROVINCIAL_MINUTEMAN_4;
UPDATE `creature_template` SET `speed_run` = 0.99 WHERE `entry` = @NPC_PROVINCIAL_MINUTEMAN_1;
UPDATE `creature_template` SET `speed_run` = 0.98 WHERE `entry` = @NPC_PROVINCIAL_MINUTEMAN_2;
UPDATE `creature_template` SET `speed_run` = 0.97 WHERE `entry` = @NPC_PROVINCIAL_MINUTEMAN_3;
UPDATE `creature_template` SET `speed_run` = 0.96 WHERE `entry` = @NPC_PROVINCIAL_MINUTEMAN_4;
DELETE FROM `creature` WHERE `id` IN (@NPC_GORY, @NPC_PROVINCIAL_SETTLER, @NPC_THURMAN_GRANT);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+0, @NPC_GORY, 0, 1, 1, 0, 0, 1485.436, -1860.274, 58.684, 3.047, 90, 0, 0, 8540, 0, 0, 0, 0, 0),
(@CGUID+1, @NPC_THURMAN_GRANT, 0, 1, 1, 0, 1, 955.528, -1419.61, 66.3221, 0, 90, 0, 0, 1995, 1534, 0, 0, 0, 0),
(@CGUID+2, @NPC_PROVINCIAL_SETTLER, 0, 1, 1, 0, 1, 942.676, -1421.3, 66.2905, 4.11815, 120, 0, 0, 1009, 1067, 0, 0, 0, 0),
(@CGUID+3, @NPC_PROVINCIAL_SETTLER, 0, 1, 1, 0, 1, 936.863, -1416.04, 67.5961, 2.80998, 120, 8, 0, 1009, 1067, 1, 0, 0, 0),
(@CGUID+4, @NPC_PROVINCIAL_SETTLER, 0, 1, 1, 0, 1, 948.13, -1412.68, 68.1261, 1.48353, 120, 8, 0, 1009, 1067, 1, 0, 0, 0),
(@CGUID+5, @NPC_PROVINCIAL_SETTLER, 0, 1, 1, 0, 1, 940.415, -1429.13, 64.7067, 3.4383, 120, 8, 0, 1009, 1067, 1, 0, 0, 0),
(@CGUID+6, @NPC_PROVINCIAL_SETTLER, 0, 1, 1, 0, 1, 937.681, -1430.25, 64.6745, 0.471239, 120, 8, 0, 1009, 1067, 1, 0, 0, 0),
(@CGUID+7, @NPC_PROVINCIAL_SETTLER, 0, 1, 1, 0, 1, 949.639, -1410.59, 68.3029, 3.89208, 120, 8, 0, 1009, 1067, 1, 0, 0, 0),
(@CGUID+8, @NPC_PROVINCIAL_SETTLER, 0, 1, 1, 0, 1, 930.193, -1419.96, 65.9716, 6.05629, 120, 8, 0, 1009, 1067, 1, 0, 0, 0),
(@CGUID+9, @NPC_PROVINCIAL_SETTLER, 0, 1, 1, 0, 1, 947.514, -1410.32, 68.9494, 5.16617, 120, 8, 0, 1009, 1067, 1, 0, 0, 0),
(@CGUID+10, @NPC_PROVINCIAL_SETTLER, 0, 1, 1, 0, 1, 934.998, -1415.28, 67.7239, 5.77704, 120, 8, 0, 1009, 1067, 1, 0, 0, 0);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_GORY, @NPC_THURMAN_GRANT, @NPC_PROVINCIAL_MINUTEMAN_1, @NPC_PROVINCIAL_MINUTEMAN_2, @NPC_PROVINCIAL_MINUTEMAN_3, @NPC_PROVINCIAL_MINUTEMAN_4) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_THURMAN_GRANT, 0, 0, 0, 19, 0, 100, 0, @QUEST, 0, 120000, 120000, 85, @SPELL_SUMMON_PROVINCIAL_MINUTEMAN_1_PET, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thurman Grant - On Quest Accept - Cast Summon Provincial Minuteman 1 Pet"),
(@NPC_PROVINCIAL_MINUTEMAN_1, 0, 0, 0, 1, 0, 100, 0, 180000, 180000, 180000, 180000, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Provincial Minuteman 1 - OOC - Despawn"),
(@NPC_PROVINCIAL_MINUTEMAN_2, 0, 0, 0, 1, 0, 100, 0, 180000, 180000, 180000, 180000, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Provincial Minuteman 2 - OOC - Despawn"),
(@NPC_PROVINCIAL_MINUTEMAN_3, 0, 0, 0, 1, 0, 100, 0, 180000, 180000, 180000, 180000, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Provincial Minuteman 3 - OOC - Despawn"),
(@NPC_PROVINCIAL_MINUTEMAN_4, 0, 0, 0, 1, 0, 100, 0, 180000, 180000, 180000, 180000, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Provincial Minuteman 4 - OOC - Despawn"),
(@NPC_GORY, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 42, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gory - On Spawn - Set Invincibility HP level to 1"),
(@NPC_GORY, 0, 1, 0, 62, 0, 100, 0, @GOSSIP_GORY, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gory - On Gossip Select - Say Line 0"),
(@NPC_GORY, 0, 2, 0, 62, 0, 100, 0, @GOSSIP_GORY, 0, 0, 0, 2, 974, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gory - On Gossip Select - Set Faction Hostile"),
(@NPC_GORY, 0, 3, 0, 1, 0, 100, 0, 3000, 4000, 10000, 13000, 11, @SPELL_CLEAVE, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gory - IC - Cast Cleave"),
(@NPC_GORY, 0, 4, 0, 1, 0, 100, 0, 6000, 8000, 15000, 18000, 11, @SPELL_SCOURGE_HOOK, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gory - IC - Cast Scourge Hook"),
(@NPC_GORY, 0, 5, 6, 2, 0, 100, 1, 0, 0, 0, 0, 33, @NPC_GORY, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gory - On Low Health - Kill Credit"),
(@NPC_GORY, 0, 6, 7, 61, 0, 100, 0, 0, 1, 0, 0, 2, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gory - On Low Health - Set Faction Friendly"),
(@NPC_GORY, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gory - On Low Health - Say Line 1"),
(@NPC_GORY, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gory - On Low Health - Set Run"),
(@NPC_GORY, 0, 9, 10, 61, 0, 100, 0, 0, 0, 0, 0, 46, 30, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gory - On Low Health - Move Forward 30 yards"),
(@NPC_GORY, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 4000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gory - On Low Health - Delayed Despawn");
DELETE FROM `creature_text` WHERE `entry` = @NPC_GORY;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_GORY, 0, 0, "You want to fight? Alright, Gory fight.", 12, 0, 100, 0, 0, 0, "Gory"),
(@NPC_GORY, 1, 0, "Gory give up! You farmers fight more good!", 12, 0, 100, 0, 0, 0, "Gory");
DELETE FROM `gossip_menu_option` WHERE `menu_id` = @GOSSIP_GORY;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES
(@GOSSIP_GORY, 0, 0, "If you really want to help out, you can help me and my friends with some combat practice.", 1, 1);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = @GOSSIP_GORY;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, @GOSSIP_GORY, 0, 0, 9, @QUEST, 0, 0, 0, "", "Only show gossip menu if player is on quest");
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = @SPELL_SUMMON_PROVINCIAL_MINUTEMAN_1_PET;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(@SPELL_SUMMON_PROVINCIAL_MINUTEMAN_1_PET, @SPELL_SUMMON_PROVINCIAL_MINUTEMAN_2, 1, "Summon Provincial Minuteman 1 Pet casts Summon Provincial Minuteman 2"),
(@SPELL_SUMMON_PROVINCIAL_MINUTEMAN_1_PET, @SPELL_SUMMON_PROVINCIAL_MINUTEMAN_3, 1, "Summon Provincial Minuteman 1 Pet casts Summon Provincial Minuteman 3"),
(@SPELL_SUMMON_PROVINCIAL_MINUTEMAN_1_PET, @SPELL_SUMMON_PROVINCIAL_MINUTEMAN_4, 1, "Summon Provincial Minuteman 1 Pet casts Summon Provincial Minuteman 4");