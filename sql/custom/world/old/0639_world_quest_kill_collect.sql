-- [SQL] [11530] Quests - Kill-Collect scripted
-- [SQL] Quests - Kill-Collect completion event scripted
SET @NPC_EPHRAM_MOONFALL := 43377;
SET @NPC_FREEWHEELIN_FITZTITTLE := 43376;
SET @NPC_MAURY_WILKINS := 2535;
SET @NPC_TICKING_BOMB := 29684;
SET @NPC_SEAWOLF_MACKINLEY := 2501;
SET @NPC_TEXT_EPHRAM_MOONFALL := 16429;
SET @NPC_TEXT_FREEWHEELIN_FITZTITTLE := 16428;
SET @GOSSIP_EPHRAM_MOONFALL := 11736;
SET @GOSSIP_FREEWHEELIN_FITZTITTLE := 11735;
SET @SPELL_INSECT_SWARM := 83017;
SET @SPELL_STARFALL1 := 78907;
SET @SPELL_STARFALL2 := 78907;
SET @SPELL_THROW := 38558;
SET @SPELL_TICKING_BOMB_SUMMON := 54962;
SET @SPELL_TICKING_BOMB := 54955;
SET @SPELL_TICKING_BOMB_EXPLOSION := 54954;
SET @SPELL_CLAW := 83009;
SET @QUEST := 26595;
SET @CGUID := 40245;
UPDATE `creature_template` SET `faction_A` = 80, `faction_H` = 80, `mindmg` = 38, `maxdmg` = 57, `attackpower` = 14, `dmg_multiplier` = 1.1, `baseattacktime` = 2000, `unit_class` = 2, `unit_flags` = 32768, `npcflag` = 1, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_EPHRAM_MOONFALL;
UPDATE `creature_template` SET `minlevel` = 32, `speed_run` = 1.14286, `mindmg` = 41, `maxdmg` = 61, `attackpower` = 15, `npcflag` = 1, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_FREEWHEELIN_FITZTITTLE;
UPDATE `creature_template` SET `faction_A` = 16, `faction_H` = 16, `speed_walk` = 0.777776, `unit_class` = 4, `AIName` = "SmartAI" WHERE `entry` = @NPC_MAURY_WILKINS;
UPDATE `creature_template` SET `faction_A` = 14, `faction_H` = 14, `unit_flags` = 33554432, `unit_flags2` = 32, `AIName` = "SmartAI" WHERE `entry` = @NPC_TICKING_BOMB;
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @NPC_SEAWOLF_MACKINLEY;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_EPHRAM_MOONFALL, @NPC_FREEWHEELIN_FITZTITTLE, @NPC_MAURY_WILKINS, @NPC_TICKING_BOMB, @NPC_SEAWOLF_MACKINLEY);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_EPHRAM_MOONFALL, @NPC_FREEWHEELIN_FITZTITTLE, @NPC_MAURY_WILKINS, @NPC_TICKING_BOMB, @NPC_SEAWOLF_MACKINLEY) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_SEAWOLF_MACKINLEY*100 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_EPHRAM_MOONFALL, 0, 0, 0, 62, 0, 100, 0, @GOSSIP_EPHRAM_MOONFALL, 0, 0, 0, 2, 16, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Nepenthe-Ephram "Midriff" Moonfall - On Gossip Select - Set Hostile'),
(@NPC_EPHRAM_MOONFALL, 0, 1, 0, 62, 0, 100, 0, @GOSSIP_EPHRAM_MOONFALL, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Nepenthe-Ephram "Midriff" Moonfall - On Gossip Select - Close Gossip'),
(@NPC_EPHRAM_MOONFALL, 0, 2, 0, 62, 0, 100, 0, @GOSSIP_EPHRAM_MOONFALL, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Nepenthe-Ephram "Midriff" Moonfall - On Gossip Select - Say Line 0'),
(@NPC_EPHRAM_MOONFALL, 0, 3, 0, 0, 0, 100, 0, 2000, 4000, 15000, 18000, 11, @SPELL_INSECT_SWARM, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Nepenthe-Ephram "Midriff" Moonfall - IC - Cast Insect Swarm'),
(@NPC_EPHRAM_MOONFALL, 0, 4, 0, 0, 0, 100, 0, 5000, 7000, 15000, 16000, 11, @SPELL_STARFALL1, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Nepenthe-Ephram "Midriff" Moonfall - IC - Cast Starfall'),
(@NPC_FREEWHEELIN_FITZTITTLE, 0, 0, 0, 62, 0, 100, 0, @GOSSIP_FREEWHEELIN_FITZTITTLE, 0, 0, 0, 2, 16, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Freewheelin' Juntz Fitztittle - On Gossip Select - Set Hostile"),
(@NPC_FREEWHEELIN_FITZTITTLE, 0, 1, 0, 62, 0, 100, 0, @GOSSIP_FREEWHEELIN_FITZTITTLE, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Freewheelin' Juntz Fitztittle - On Gossip Select - Close Gossip"),
(@NPC_FREEWHEELIN_FITZTITTLE, 0, 2, 0, 62, 0, 100, 0, @GOSSIP_FREEWHEELIN_FITZTITTLE, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Freewheelin' Juntz Fitztittle - On Gossip Select - Say Line 0"),
(@NPC_FREEWHEELIN_FITZTITTLE, 0, 3, 0, 0, 0, 100, 0, 2000, 4000, 7000, 12000, 11, @SPELL_THROW, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Freewheelin' Juntz Fitztittle - IC - Cast Throw"),
(@NPC_FREEWHEELIN_FITZTITTLE, 0, 4, 0, 0, 0, 100, 0, 6000, 8000, 18000, 20000, 11, @SPELL_TICKING_BOMB_SUMMON, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Freewheelin' Juntz Fitztittle - IC - Cast Ticking Bomb"),
(@NPC_TICKING_BOMB, 0, 0, 0, 11, 0, 100, 1, 0, 0, 0, 0, 11, @SPELL_TICKING_BOMB, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ticking Bomb - On Respawn - Cast Ticking Bomb"),
(@NPC_TICKING_BOMB, 0, 1, 0, 0, 0, 100, 1, 5500, 5500, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ticking Bomb - IC - Despawn"),
(@NPC_MAURY_WILKINS, 0, 0, 0, 0, 0, 100, 0, 2000, 4000, 7000, 12000, 11, @SPELL_CLAW, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Nepenthe-Maury "Club Foot" Wilkins - IC - Cast Claw'),
(@NPC_SEAWOLF_MACKINLEY, 0, 0, 0, 20, 0, 100, 0, @QUEST, 0, 0, 0, 80, @NPC_SEAWOLF_MACKINLEY, 0, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Nepenthe-"Sea Wolf" MacKinley - On Quest Complete - Start Script'),
(@NPC_SEAWOLF_MACKINLEY*100, 9, 0, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Nepenthe-"Sea Wolf" MacKinley - On Script - Say Line 0'),
(@NPC_SEAWOLF_MACKINLEY*100, 9, 1, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Nepenthe-"Sea Wolf" MacKinley - On Script - Say Line 1'),
(@NPC_SEAWOLF_MACKINLEY*100, 9, 2, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Nepenthe-"Sea Wolf" MacKinley - On Script - Say Line 2');
DELETE FROM `creature_ai_texts` WHERE `entry` = -160145;
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_EPHRAM_MOONFALL, @NPC_FREEWHEELIN_FITZTITTLE, @NPC_MAURY_WILKINS, @NPC_SEAWOLF_MACKINLEY);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_EPHRAM_MOONFALL, 0, 0, "I haven't got any money! Get away!", 14, 0, 100, 0, 0, 0, 'Ephram "Midriff" Moonfall'),
(@NPC_FREEWHEELIN_FITZTITTLE, 0, 0, "How did you find me!?", 14, 0, 100, 0, 0, 0, "Freewheelin' Juntz Fitztittle"),
(@NPC_SEAWOLF_MACKINLEY, 0, 0, "Alright, let's try cracking this thing open!", 12, 0, 100, 1, 0, 0, '"Sea Wolf" MacKinley'),
(@NPC_SEAWOLF_MACKINLEY, 1, 0, '"Sea Wolf" MacKinley tries opening Maury''s Clubbed Foot...', 16, 0, 100, 173, 0, 0, '"Sea Wolf" MacKinley'),
(@NPC_SEAWOLF_MACKINLEY, 2, 0, "Aha! It opened! I expected that to be harder. Thanks for your help, $N!", 12, 0, 100, 1, 0, 0, '"Sea Wolf" MacKinley');
DELETE FROM `spell_linked_spell` WHERE `spell_effect` = @SPELL_TICKING_BOMB_EXPLOSION;
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = @SPELL_STARFALL1;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(-@SPELL_TICKING_BOMB, @SPELL_TICKING_BOMB_EXPLOSION, 0, "Ticking Bomb aura removed casts Explosion"),
(@SPELL_STARFALL1, @SPELL_STARFALL2, 0, "Starfall damage casts Starfall persistent area aura");
DELETE FROM `creature` WHERE `id` = @NPC_EPHRAM_MOONFALL;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+0, @NPC_EPHRAM_MOONFALL, 0, 1, 1, 0, 0, -13885.4, -94.7738, 13.6556, 4.28802, 60, 0, 0, 1776, 935, 0, 0, 0, 0);
DELETE FROM `npc_text` WHERE `ID` IN (@NPC_TEXT_EPHRAM_MOONFALL, @NPC_TEXT_FREEWHEELIN_FITZTITTLE);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `lang0`, `prob0`, `em0_0`, `em0_1`, `em0_2`, `em0_3`, `em0_4`, `em0_5`, `text1_0`, `text1_1`, `lang1`, `prob1`, `em1_0`, `em1_1`, `em1_2`, `em1_3`, `em1_4`, `em1_5`, `text2_0`, `text2_1`, `lang2`, `prob2`, `em2_0`, `em2_1`, `em2_2`, `em2_3`, `em2_4`, `em2_5`, `text3_0`, `text3_1`, `lang3`, `prob3`, `em3_0`, `em3_1`, `em3_2`, `em3_3`, `em3_4`, `em3_5`, `text4_0`, `text4_1`, `lang4`, `prob4`, `em4_0`, `em4_1`, `em4_2`, `em4_3`, `em4_4`, `em4_5`, `text5_0`, `text5_1`, `lang5`, `prob5`, `em5_0`, `em5_1`, `em5_2`, `em5_3`, `em5_4`, `em5_5`, `text6_0`, `text6_1`, `lang6`, `prob6`, `em6_0`, `em6_1`, `em6_2`, `em6_3`, `em6_4`, `em6_5`, `text7_0`, `text7_1`, `lang7`, `prob7`, `em7_0`, `em7_1`, `em7_2`, `em7_3`, `em7_4`, `em7_5`, `WDBVerified`) VALUES
(@NPC_TEXT_EPHRAM_MOONFALL, "The gorillas are fascinating creatures.  Better than night elves, who do foolish things, like... gambling away all their money and getting put on Sea Wolf MacKinley's hit list.", "", 0, 1, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, 15595),
(@NPC_TEXT_FREEWHEELIN_FITZTITTLE, "I feel this is one of those days...", "", 0, 100, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, 1);
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (@GOSSIP_EPHRAM_MOONFALL, @GOSSIP_FREEWHEELIN_FITZTITTLE);
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(@GOSSIP_EPHRAM_MOONFALL, 0, 0, "So you know why I'm here then.$bAll right Midriff, pay up.", 1, 1, 0, 0, 0, 0, ""),
(@GOSSIP_FREEWHEELIN_FITZTITTLE, 0, 0, "MacKinley says it's time to pay your debt.", 1, 1, 0, 0, 0, 0, "");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (@GOSSIP_EPHRAM_MOONFALL, @GOSSIP_FREEWHEELIN_FITZTITTLE);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, @GOSSIP_EPHRAM_MOONFALL, 0, 0, 9, @QUEST, 0, 0, 0, "", "Only show gossip menu if player is on quest"),
(15, @GOSSIP_FREEWHEELIN_FITZTITTLE, 0, 0, 9, @QUEST, 0, 0, 0, "", "Only show gossip menu if player is on quest");