-- [SQL] [Dino's report] Quests - The Usual Suspects scripted
SET @NPC_STORMWIND_DOCK_WORKER := 29152;
SET @NPC_ANDUIN_WRYNN := 44293;
SET @SPELL_STORMWIND_CITIZEN_UPDATE_INTERACTIONS := 87473;
SET @SPELL_GRILLING := 83577;
SET @KILL_CREDIT := 44827;
SET @QUEST_THE_USUAL_SUSPECTS := 26997;
UPDATE `creature_template` SET `faction_A` = 1078, `faction_H` = 1078, `IconName` = "Speak", `npcflag` = 16777216, `unit_flags` = 0, `AIName` = "SmartAI" WHERE `entry` = @NPC_STORMWIND_DOCK_WORKER;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = @NPC_STORMWIND_DOCK_WORKER;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(@NPC_STORMWIND_DOCK_WORKER, @SPELL_STORMWIND_CITIZEN_UPDATE_INTERACTIONS, 1, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = @SPELL_STORMWIND_CITIZEN_UPDATE_INTERACTIONS;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, @SPELL_STORMWIND_CITIZEN_UPDATE_INTERACTIONS, 0, 0, 29, 0, @NPC_STORMWIND_DOCK_WORKER, 10, 0, 0, 0, "", "Spell Stormwind Citizen: Update Interactions works in 10 yards radius");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = @NPC_STORMWIND_DOCK_WORKER;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, @NPC_STORMWIND_DOCK_WORKER, @SPELL_STORMWIND_CITIZEN_UPDATE_INTERACTIONS, 0, 0, 8, 0, @QUEST_THE_USUAL_SUSPECTS, 0, 0, 1, 0, 0, "", "Forbidden rewarded quest for spellclick"),
(18, @NPC_STORMWIND_DOCK_WORKER, @SPELL_STORMWIND_CITIZEN_UPDATE_INTERACTIONS, 0, 0, 9, 0, @QUEST_THE_USUAL_SUSPECTS, 0, 0, 0, 0, 0, "", "Required quest active for spellclick");
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_STORMWIND_DOCK_WORKER AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_STORMWIND_DOCK_WORKER, 0, 0, 1, 8, 0, 100, 0, @SPELL_STORMWIND_CITIZEN_UPDATE_INTERACTIONS, 0, 120000, 120000, 85, @SPELL_GRILLING, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Stormwind Dock Worker - On Spellhit 1 - Invoker Cast Grilling"),
(@NPC_STORMWIND_DOCK_WORKER, 0, 1, 2, 61, 0, 100, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Stormwind Dock Worker - On Spellhit 1 - Emote Line 0"),
(@NPC_STORMWIND_DOCK_WORKER, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 5, 430, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Stormwind Dock Worker - On Spellhit 1 - Play Emote Cower"),
(@NPC_STORMWIND_DOCK_WORKER, 0, 3, 4, 8, 0, 100, 0, @SPELL_GRILLING, 0, 120000, 120000, 33, @KILL_CREDIT, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Stormwind Dock Worker - On Spellhit 2 - KC"),
(@NPC_STORMWIND_DOCK_WORKER, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Stormwind Dock Worker - On Spellhit 2 - Say Line 1");
-- (@NPC_STORMWIND_DOCK_WORKER, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 9, @NPC_ANDUIN_WRYNN, 0, 30, 0, 0, 0, 0, "Stormwind Dock Worker - On Spellhit 2 - Say Line 2 Anduin Wrynn");
DELETE FROM `creature_text` WHERE `entry` = @NPC_STORMWIND_DOCK_WORKER;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_STORMWIND_DOCK_WORKER, 0, 0, "$N harshly interrogates a cowering dock worker.", 16, 0, 100, 0, 0, 0, "Stormwind Dock Worker"),
(@NPC_STORMWIND_DOCK_WORKER, 1, 0, "I don't know anything about a cult! Please let me get back to work...", 12, 0, 100, 0, 0, 0, "Stormwind Dock Worker"),
(@NPC_STORMWIND_DOCK_WORKER, 1, 1, "I haven't heard a thing. I swear!", 12, 0, 100, 0, 0, 0, "Stormwind Dock Worker"),
(@NPC_STORMWIND_DOCK_WORKER, 1, 2, "I swear that guy was dead when I found him! What - oh - Twilight's Hammer? No, I don't know anything about that.", 12, 0, 100, 0, 0, 0, "Stormwind Dock Worker"),
(@NPC_STORMWIND_DOCK_WORKER, 1, 3, "I'm innocent. Innocent I tell you! The Cataclysm isn't my fault!", 12, 0, 100, 0, 0, 0, "Stormwind Dock Worker"),
(@NPC_STORMWIND_DOCK_WORKER, 1, 4, "Tw- Tw- Twilight's Ha- Hammer? Keep them away from me!", 12, 0, 100, 0, 0, 0, "Stormwind Dock Worker"),
(@NPC_STORMWIND_DOCK_WORKER, 1, 5, "Twilight's Hammer? I don't know anything! Why are you asking me?", 12, 0, 100, 0, 0, 0, "Stormwind Dock Worker"),
(@NPC_STORMWIND_DOCK_WORKER, 1, 6, "What are you asking me for? I just schlepp boxes!", 12, 0, 100, 0, 0, 0, "Stormwind Dock Worker"),
(@NPC_STORMWIND_DOCK_WORKER, 1, 7, "What, that crazy end-of-the-world cult? If I hear anything, you'll be the first to know!", 12, 0, 100, 0, 0, 0, "Stormwind Dock Worker"),
(@NPC_STORMWIND_DOCK_WORKER, 2, 0, "You really have a way with people, $N. They fear and respect you.", 12, 0, 100, 0, 0, 0, "Anduin Wrynn"),
(@NPC_STORMWIND_DOCK_WORKER, 2, 1, "Does this feel like a wild goose chase to you? These workers don't know anything!", 12, 0, 100, 0, 0, 0, "Anduin Wrynn");
DELETE FROM `creature` WHERE `id` = @NPC_ANDUIN_WRYNN;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(518, @NPC_ANDUIN_WRYNN, 0, 1, 3969, 0, 1, -8360.215, 234.455, 156.991, 0.358, 300, 0, 0, 42, 0, 0, 0, 0, 0, 0); -- temp

-- [SQL] [Dino's report] Quests - Peasant Problems set to autocomplete for now
UPDATE `quest_template` SET `Method` = 0, `WDBVerified` = 1 WHERE `Id` = 27044;
-- UPDATE `quest_template` SET `Method` = 2, `WDBVerified` = 15595 WHERE `Id` = 27044;

-- [SQL] [Dino's report] Quests - Unholy Cow set to autocomplete for now
UPDATE `quest_template` SET `Method` = 0, `WDBVerified` = 1 WHERE `Id` = 27060;
-- UPDATE `quest_template` SET `Method` = 2, `WDBVerified` = 15595 WHERE `Id` = 27060;


-- [SQL] [Dino's report] Quests - He's Holding Out on Us set to autocomplete for now
UPDATE `quest_template` SET `Method` = 0, `WDBVerified` = 1 WHERE `Id` = 27064;
-- UPDATE `quest_template` SET `Method` = 2, `WDBVerified` = 15595 WHERE `Id` = 27064;

-- [SQL] [Dino's report] Quests - The Old Barracks scripted
SET @NPC_CRAZED_CULTIST := 44814;
SET @NPC_JACK_BAUDEN := 50049;
SET @GO_BAUDENS_CHAIR := 207405;
SET @SPELL_ZEALOTRY := 84535;
SET @CGUID := 503213;
UPDATE `creature_template` SET `faction_A` = 2296, `faction_H` = 2296, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_CRAZED_CULTIST;
UPDATE `creature_template` SET `faction_A` = 1078, `faction_H` = 1078, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `unit_flags` = 33280, `WDBVerified` = 15595 WHERE `entry` = @NPC_JACK_BAUDEN;
DELETE FROM `creature` WHERE `id` IN (@NPC_CRAZED_CULTIST, @NPC_JACK_BAUDEN);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+1, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8696.63, 1160.2, 17.3655, 1.23918, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+2, @NPC_CRAZED_CULTIST, 0, 1, 1, 34122, 1, -8705.56, 1155.75, 44.248, 5.14452, 300, 0, 0, 53681, 0, 0, 0, 0, 0),
(@CGUID+3, @NPC_CRAZED_CULTIST, 0, 1, 1, 34120, 1, -8686.3, 1165.93, 17.2717, 5.74624, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+4, @NPC_CRAZED_CULTIST, 0, 1, 1, 34122, 1, -8673.77, 1174.2, 41.6871, 5.29886, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+5, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8672.33, 1168.39, 28.3619, 4.92718, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+6, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8691.36, 1166.64, 32.6683, 3.22182, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+7, @NPC_CRAZED_CULTIST, 0, 1, 1, 34120, 1, -8684.97, 1148.11, 24.2344, 0.221413, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+8, @NPC_CRAZED_CULTIST, 0, 1, 1, 34120, 1, -8675.19, 1109.03, 99.5566, 0.676137, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+9, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8645.51, 1064.45, 125.242, 0.820305, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+10, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8661.52, 1081.97, 133.669, 2.08693, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+11, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8674.37, 1082.27, 119.17, 6.00393, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+12, @NPC_CRAZED_CULTIST, 0, 1, 1, 34122, 1, -8660.79, 1069.3, 114.361, 4.31224, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+13, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8646.38, 1051.33, 132.887, 4.67696, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+14, @NPC_CRAZED_CULTIST, 0, 1, 1, 34120, 1, -8629.59, 1081.65, 130.936, 5.42867, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+15, @NPC_CRAZED_CULTIST, 0, 1, 1, 34122, 1, -8651.85, 1084.35, 125.159, 2.27465, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+16, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8655.8, 1096.41, 114.361, 5.82589, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+17, @NPC_CRAZED_CULTIST, 0, 1, 1, 34120, 1, -8628.09, 978.57, 132.577, 3.56946, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+18, @NPC_CRAZED_CULTIST, 0, 1, 1, 34122, 1, -8659.8, 1042.21, 131.105, 2.96372, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+19, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8666.04, 1037.31, 99.5882, 5.53668, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+20, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8653.72, 1032.42, 131.408, 5.55913, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+21, @NPC_CRAZED_CULTIST, 0, 1, 1, 34120, 1, -8717.11, 991.601, 82.6693, 5.21853, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+22, @NPC_CRAZED_CULTIST, 0, 1, 1, 34122, 1, -8716.09, 989.979, 82.6664, 2.1293, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+23, @NPC_CRAZED_CULTIST, 0, 1, 1, 34120, 1, -8735.49, 944.356, 101.362, 2.22839, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+24, @NPC_CRAZED_CULTIST, 0, 1, 1, 34120, 1, -8679.84, 966.154, 101.258, 4.62512, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+25, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8695.51, 956.061, 101.27, 2.33314, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+26, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8666.1, 963.708, 101.207, 5.88009, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+27, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8646.46, 981.212, 98.727, 0.543279, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+28, @NPC_CRAZED_CULTIST, 0, 1, 1, 34122, 1, -8672.64, 1077.52, 105.603, 5.28578, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+29, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8658.94, 1085.16, 105.603, 4.59022, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+30, @NPC_CRAZED_CULTIST, 0, 1, 1, 34122, 1, -8615.4, 1002.77, 125.216, 2.23703, 300, 0, 0, 53681, 0, 0, 0, 0, 0),
(@CGUID+31, @NPC_CRAZED_CULTIST, 0, 1, 1, 34122, 1, -8622.88, 1075.44, 130.561, 2.26059, 300, 0, 0, 53681, 0, 0, 0, 0, 0),
(@CGUID+32, @NPC_CRAZED_CULTIST, 0, 1, 1, 34121, 1, -8659.74, 1064.23, 132.86, 1.18381, 300, 0, 0, 53681, 0, 0, 0, 0, 0),
(@CGUID+33, @NPC_JACK_BAUDEN, 0, 1, 1, 36697, 1, -8648.3, 1079.729, 114.362, 3.574, 300, 0, 0, 90295, 0, 0, 0, 0, 0);
UPDATE `gameobject_template` SET `flags` = 1, `WDBVerified` = 15595 WHERE `entry` = @GO_BAUDENS_CHAIR;
DELETE FROM `gameobject` WHERE `id` = @GO_BAUDENS_CHAIR;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(68967, @GO_BAUDENS_CHAIR, 0, 1, 1, -8648.431, 1079.618, 114.361, 3.089, 0, 0, 0, 1, 120, 255, 0);
DELETE FROM `creature_template_bytes` WHERE `entry` = @NPC_JACK_BAUDEN;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(@NPC_JACK_BAUDEN, 0, 5);
DELETE FROM `creature_template_aura` WHERE `entry` = @NPC_JACK_BAUDEN;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_JACK_BAUDEN, 93090);
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_CRAZED_CULTIST AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_CRAZED_CULTIST, 0, 0, 0, 1, 0, 100, 0, 8000, 12000, 19000, 24000, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Crazed Cultist - OOC - Say random Line 0"),
(@NPC_CRAZED_CULTIST, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Crazed Cultist - Aggro - Say Line 1"),
(@NPC_CRAZED_CULTIST, 0, 2, 0, 0, 0, 100, 0, 12000, 19000, 22000, 24000, 11, @SPELL_ZEALOTRY, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Crazed Cultist - IC - Cast Zealotry");
DELETE FROM `creature_text` WHERE `entry` = @NPC_CRAZED_CULTIST;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_CRAZED_CULTIST, 0, 0, "Biting... clawing... clutching... tearing...", 12, 0, 100, 0, 0, 0, "Crazed Cultist"),
(@NPC_CRAZED_CULTIST, 0, 1, "Do you not feel the master's gaze?! It watches us all!", 12, 0, 100, 0, 0, 0, "Crazed Cultist"),
(@NPC_CRAZED_CULTIST, 0, 2, "Embrace the coming of the end!", 12, 0, 100, 0, 0, 0, "Crazed Cultist"),
(@NPC_CRAZED_CULTIST, 0, 3, "I will prove myself to the master!", 12, 0, 100, 0, 0, 0, "Crazed Cultist"),
(@NPC_CRAZED_CULTIST, 0, 4, "The master will end everything!", 12, 0, 100, 0, 0, 0, "Crazed Cultist"),
(@NPC_CRAZED_CULTIST, 0, 5, "Whispers... whispers... I can hear the whispers....", 12, 0, 100, 0, 0, 0, "Crazed Cultist"),
(@NPC_CRAZED_CULTIST, 1, 0, "All will fall to the master's call....", 12, 0, 100, 0, 0, 0, "Crazed Cultist");

-- [SQL] [Dino's report] Quests - Cataclysm in the Catacombs scripted
SET @NPC_THE_BLACK_BISHOP := 44816;
SET @SPELL_INNER_FIRE := 48168;
SET @SPELL_POWER_WORD_SHIELD := 11974;
SET @SPELL_AIR_SHIELD := 84018;
SET @SPELL_DIAGONAL_SLIDE := 83991;
SET @SPELL_MIND_BLAST := 13860;
SET @SPELL_PENANCE := 54520;
SET @NPC_BABBLING_CULTIST := 50135;
SET @NPC_WARPED_CULTIST := 44815;
SET @SPELL_DEMORALIZING_SHOUT := 13730;
SET @SPELL_SHIELD_BASH := 82800;
SET @GO_PILE_OF_EXPLOSIVES := 205198;
UPDATE `creature_template` SET `faction_A` = 2296, `faction_H` = 2296, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `unit_class` = 2, `AIName` = "SmartAI", `mechanic_immune_mask` = 652951551, `WDBVerified` = 15595 WHERE `entry` = @NPC_THE_BLACK_BISHOP;
UPDATE `creature_template` SET `faction_A` = 2296, `faction_H` = 2296, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_WARPED_CULTIST;
UPDATE `creature_template` SET `faction_A` = 634, `faction_H` = 634, `mindmg` = 452, `maxdmg` = 678, `attackpower` = 169, `baseattacktime` = 2000, `AIName` = "SmartAI", `flags_extra` = 2, `WDBVerified` = 15595 WHERE `entry` = @NPC_BABBLING_CULTIST;
DELETE FROM `gameobject` WHERE `id` = @GO_PILE_OF_EXPLOSIVES;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(68968, @GO_PILE_OF_EXPLOSIVES, 0, 1, 1, -8489.92, 851.319, 73.691, -2.74, 0, 0, 0, 1, 120, 255, 1, 0);
DELETE FROM `creature` WHERE `id` IN (@NPC_THE_BLACK_BISHOP, @NPC_BABBLING_CULTIST, @NPC_WARPED_CULTIST);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+34, @NPC_THE_BLACK_BISHOP, 0, 1, 1, 34125, 1, -8483.69, 843.146, 73.0969, 5.37561, 300, 3, 0, 141891, 8726, 1, 0, 0, 0),
(@CGUID+35, @NPC_BABBLING_CULTIST, 0, 1, 1, 36733, 0, -8526.16, 784.191, 81.6992, 4.74729, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+36, @NPC_BABBLING_CULTIST, 0, 1, 1, 36733, 0, -8493.48, 779.085, 72.7959, 1.39626, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+37, @NPC_BABBLING_CULTIST, 0, 1, 1, 36733, 0, -8499.04, 758.195, 72.7959, 6.01089, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+38, @NPC_BABBLING_CULTIST, 0, 1, 1, 36735, 0, -8510.17, 759.172, 73.0183, 6.12536, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+39, @NPC_BABBLING_CULTIST, 0, 1, 1, 36734, 0, -8496.16, 760.064, 72.7959, 5.11381, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+40, @NPC_BABBLING_CULTIST, 0, 1, 1, 36736, 0, -8498.2, 759.773, 72.7959, 5.40288, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+41, @NPC_BABBLING_CULTIST, 0, 1, 1, 36734, 0, -8488.94, 767.112, 72.7126, 5.26397, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+42, @NPC_BABBLING_CULTIST, 0, 1, 1, 36733, 0, -8465.69, 802.894, 81.692, 4.74729, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+43, @NPC_BABBLING_CULTIST, 0, 1, 1, 36733, 0, -8460.59, 814.847, 81.6101, 2.20675, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+44, @NPC_BABBLING_CULTIST, 0, 1, 1, 36736, 0, -8488.97, 793.18, 81.6902, 0.174533, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+45, @NPC_BABBLING_CULTIST, 0, 1, 1, 36734, 0, -8501.87, 813.538, 81.6959, 4.43314, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+46, @NPC_BABBLING_CULTIST, 0, 1, 1, 36734, 0, -8508.24, 806.23, 81.6122, 3.53139, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+47, @NPC_BABBLING_CULTIST, 0, 1, 1, 36733, 0, -8497.71, 813.538, 81.6954, 5.48033, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+48, @NPC_BABBLING_CULTIST, 0, 1, 1, 36736, 0, -8519.7, 800.363, 81.697, 5.89921, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+49, @NPC_BABBLING_CULTIST, 0, 1, 1, 36734, 0, -8517.67, 800.477, 81.6968, 3.15905, 300, 3, 0, 44679, 0, 1, 0, 0, 0),
(@CGUID+50, @NPC_WARPED_CULTIST, 0, 1, 1, 34123, 1, -8496.25, 757.413, 73.3578, 2.28638, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+51, @NPC_WARPED_CULTIST, 0, 1, 1, 34124, 1, -8502.52, 806.637, 81.6118, 0.662993, 300, 3, 0, 53681, 0, 1, 0, 0, 0),
(@CGUID+52, @NPC_WARPED_CULTIST, 0, 1, 1, 34124, 1, -8475.41, 809.016, 81.9275, 5.41052, 300, 3, 0, 53681, 0, 1, 0, 0, 0);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_THE_BLACK_BISHOP, @NPC_BABBLING_CULTIST, @NPC_WARPED_CULTIST) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_THE_BLACK_BISHOP, 0, 0, 0, 10, 0, 100, 0, 0, 30, 120000, 120000, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Black Bishop - On Enemy OOC LoS - Say Line 0"),
(@NPC_THE_BLACK_BISHOP, 0, 1, 0, 0, 0, 100, 0, 6000, 6000, 6000, 6000, 11, @SPELL_MIND_BLAST, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Black Bishop - IC - Cast Mind Blast"),
(@NPC_THE_BLACK_BISHOP, 0, 2, 0, 0, 0, 100, 0, 8000, 8000, 8000, 8000, 11, @SPELL_MIND_BLAST, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Black Bishop - IC - Cast Mind Blast"),
(@NPC_THE_BLACK_BISHOP, 0, 3, 0, 0, 0, 100, 0, 10000, 10000, 10000, 10000, 11, @SPELL_PENANCE, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Black Bishop - IC - Cast Penance"),
(@NPC_THE_BLACK_BISHOP, 0, 4, 5, 0, 0, 100, 0, 7000, 7000, 21000, 21000, 11, @SPELL_DIAGONAL_SLIDE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Black Bishop - IC - Cast Diagonal Slide"),
(@NPC_THE_BLACK_BISHOP, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 62, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, -8486.597656, 827.007385, 72.707954, 1.322239, "Nepenthe-The Black Bishop - IC - Teleport"),
(@NPC_THE_BLACK_BISHOP, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Black Bishop - IC - Say Line 1"),
(@NPC_THE_BLACK_BISHOP, 0, 7, 0, 0, 0, 100, 0, 7000, 7000, 10000, 10000, 11, @SPELL_POWER_WORD_SHIELD, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Black Bishop - IC - Cast Power Word: Shield"),
(@NPC_THE_BLACK_BISHOP, 0, 8, 8, 0, 0, 100, 0, 14000, 14000, 28000, 28000, 11, @SPELL_DIAGONAL_SLIDE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-The Black Bishop - IC - Cast Diagonal Slide"),
(@NPC_THE_BLACK_BISHOP, 0, 9, 0, 61, 0, 100, 0, 0, 0, 0, 0, 62, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, -8476.052734, 852.282166, 72.707565, 4.695525, "Nepenthe-The Black Bishop - IC - Teleport"),
(@NPC_BABBLING_CULTIST, 0, 0, 0, 1, 0, 100, 0, 9000, 30000, 35000, 60000, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Babbling Cultist - OOC - Say random Line 0"),
(@NPC_WARPED_CULTIST, 0, 0, 0, 1, 0, 100, 0, 12000, 24000, 30000, 60000, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warped Cultist - OOC - Say random Line 0"),
(@NPC_WARPED_CULTIST, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warped Cultist - Aggro - Say Line 1"),
(@NPC_WARPED_CULTIST, 0, 2, 0, 0, 0, 100, 0, 12000, 19000, 22000, 24000, 11, @SPELL_ZEALOTRY, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warped Cultist - IC - Cast Zealotry");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_THE_BLACK_BISHOP, @NPC_BABBLING_CULTIST, @NPC_WARPED_CULTIST);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_THE_BLACK_BISHOP, 0, 0, "The game is afoot! But you are a mere pawn, whereas I am ... THE BLACK BISHOP!", 12, 0, 100, 0, 0, 0, "The Black Bishop"),
(@NPC_THE_BLACK_BISHOP, 1, 0, "The Bishop moves diagonally!", 12, 0, 100, 0, 0, 0, "The Black Bishop"),
(@NPC_THE_BLACK_BISHOP, 2, 0, "Bishop threatens pawn...", 12, 0, 100, 0, 0, 0, "The Black Bishop"),
(@NPC_THE_BLACK_BISHOP, 3, 0, "Check!", 12, 0, 100, 0, 0, 0, "The Black Bishop"),
(@NPC_THE_BLACK_BISHOP, 4, 0, "Checkmate.", 12, 0, 100, 0, 0, 0, "The Black Bishop"),
(@NPC_THE_BLACK_BISHOP, 5, 0, "The game isn't over yet...", 12, 0, 100, 0, 0, 0, "The Black Bishop"),
(@NPC_THE_BLACK_BISHOP, 6, 0, "Pawn ... takes ... bishop ...", 12, 0, 100, 0, 0, 0, "The Black Bishop"),
(@NPC_THE_BLACK_BISHOP, 7, 0, "The Black Bishop's shield dissipate as the wretched traitor breathes his last.", 16, 0, 100, 0, 0, 0, "The Black Bishop"),
(@NPC_BABBLING_CULTIST, 0, 0, "Fear broils forth from the heart of the infinite... Don't make me look! I've seen more than I can stand!", 12, 0, 100, 0, 0, 0, "Babbling Cultist"),
(@NPC_BABBLING_CULTIST, 0, 1, "Gillari, geth'shar. Gillari, teko'shar. It sees. It knows.", 12, 0, 100, 0, 0, 0, "Babbling Cultist"),
(@NPC_BABBLING_CULTIST, 0, 2, "My eyes are opened, yet they see only black.", 12, 0, 100, 0, 0, 0, "Babbling Cultist"),
(@NPC_BABBLING_CULTIST, 0, 3, "Nothing, nothing, we are nothing. The grasper touches our hearts and clenches his fist.", 12, 0, 100, 0, 0, 0, "Babbling Cultist"),
(@NPC_BABBLING_CULTIST, 0, 4, "Shethnoth, ol'goth, grell. Such is the mantra of those who come.", 12, 0, 100, 0, 0, 0, "Babbling Cultist"),
(@NPC_BABBLING_CULTIST, 0, 5, "The harbinger has come. The world heaves.", 12, 0, 100, 0, 0, 0, "Babbling Cultist"),
(@NPC_BABBLING_CULTIST, 0, 6, "The shadow sees. Bal'qwari Og Shadar. The end comes!", 12, 0, 100, 0, 0, 0, "Babbling Cultist"),
(@NPC_BABBLING_CULTIST, 0, 7, "The sun eclipses. Darkness crawls through earth and ash. The seas are as blood...", 12, 0, 100, 0, 0, 0, "Babbling Cultist"),
(@NPC_WARPED_CULTIST, 0, 0, "Biting... clawing... clutching... tearing...", 12, 0, 100, 0, 0, 0, "Warped Cultist"),
(@NPC_WARPED_CULTIST, 0, 1, "Do you not feel the master's gaze?! It watches us all!", 12, 0, 100, 0, 0, 0, "Warped Cultist"),
(@NPC_WARPED_CULTIST, 0, 2, "Embrace the coming of the end!", 12, 0, 100, 0, 0, 0, "Warped Cultist"),
(@NPC_WARPED_CULTIST, 0, 3, "I will prove myself to the master!", 12, 0, 100, 0, 0, 0, "Warped Cultist"),
(@NPC_WARPED_CULTIST, 0, 4, "The master will end everything!", 12, 0, 100, 0, 0, 0, "Warped Cultist"),
(@NPC_WARPED_CULTIST, 0, 5, "Whispers... whispers... I can hear the whispers....", 12, 0, 100, 0, 0, 0, "Warped Cultist"),
(@NPC_WARPED_CULTIST, 1, 0, "All will fall to the master's call....", 12, 0, 100, 0, 0, 0, "Warped Cultist");

-- [SQL] [Dino's report] Quests - Twilight Shores (2 quests) fixed
SET @NPC_LIEUTENANT_FAWKES := 49022;
UPDATE `creature_template` SET `faction_A` = 1078, `faction_H` = 1078, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `unit_flags` = 33536, `mingold` = 0, `maxgold` = 0, `WDBVerified` = 15595 WHERE `entry` = @NPC_LIEUTENANT_FAWKES;
DELETE FROM `creature` WHERE `id` = @NPC_LIEUTENANT_FAWKES;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(6398509, @NPC_LIEUTENANT_FAWKES, 0, 1, 1, 0, 1, -4924.82, -6738.91, 5.462, 0.863, 120, 0, 0, 70946, 0, 0, 0, 0, 0, 5140);

-- [SQL] [Dino's report] Quests - A Villain Unmasked set to autocomplete for now
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 0, `RequiredNpcOrGo2` = 0, `RequiredNpcOrGoCount1` = 0, `RequiredNpcOrGoCount2` = 0, `Method` = 2, `ObjectiveText1` = "", `WDBVerified` = 1 WHERE `Id` = 27106;
-- UPDATE `quest_template` SET `RequiredNpcOrGo1` = 44979, `RequiredNpcOrGo2` = 2439, `RequiredNpcOrGoCount1` = 1, `RequiredNpcOrGoCount2` = 1, `ObjectiveText1` = "Samuelson Unmasked", `WDBVerified` = 15595 WHERE `Id` = 27106;

-- [SQL] [Dino's report] Quests - Welcome to Highbank! set to autocomplete for now
UPDATE `quest_template` SET `Method` = 0 WHERE `Id` = 28596;
-- UPDATE `quest_template` SET `Method` = 2, `WDBVerified` = 15595 WHERE `Id` = 28596;

-- [SQL] [Kysio's report] Quests - Twilight Skies set to autocomplete for now
SET @QUEST_TWILIGHT_SKIES_1 := 28849;
SET @QUEST_TWILIGHT_SKIES_2 := 26388;
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 42977, `RequiredNpcOrGoCount1` = 1, `ObjectiveText1` = 'Accompany the Air Fleet', `WDBVerified` = 15595, `Method` = 2, `StartScript` = @QUEST_TWILIGHT_SKIES_2 WHERE `Id` = @QUEST_TWILIGHT_SKIES_2;
DELETE FROM `quest_start_scripts` WHERE `id` = @QUEST_TWILIGHT_SKIES_2;
INSERT INTO `quest_start_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(@QUEST_TWILIGHT_SKIES_2, 3, 8, 42977, 1, 0, 0, 0, 0, 0);
-- UPDATE `quest_template` SET `RequiredNpcOrGo1` = 42977, `RequiredNpcOrGoCount1` = 1, `ObjectiveText1` = 'Accompany the Air Fleet', `WDBVerified` = 15595, `Method` = 2, `StartScript` = 0 WHERE `Id` = @QUEST_TWILIGHT_SKIES_2;
-- DELETE FROM `quest_start_scripts` WHERE `id` = @QUEST_TWILIGHT_SKIES_2;

-- [SQL] [Dino's report] Quests - Negotiations Terminated fixed
-- [SQL] [Dino's report] Quests - Emergency Aid scripted
SET @NPC_ZAELA := 43190;
SET @NPC_GREGOR := 43191;
SET @NPC_WARLORD_KROGG := 43193;
SET @NPC_ADMIRAL_STONEFIST := 42978;
SET @NPC_AXEBITE_WARRIOR := 43482;
SET @NPC_ZAELA_CHAPTER_II := 43581;
SET @NPC_GREGOR_CHAPTER_II := 43580;
SET @NPC_GORTHUL_CHAPTER_II := 43576;
SET @NPC_ZAELA_MORGHOR := 43939;
SET @NPC_ZAELA_FINALE := 43962;
SET @NPC_ZAELA_DEFAULT := 44169;
SET @NPC_MORGHOR := 43189;
SET @NPC_ORNAK_CHAPTER_I := 43187;
SET @NPC_DRAGONMAW_INVISIBLE_BUNNY := 43483;
SET @NPC_GARROSH_HELLSCREAM_MORGHOR := 43943;
SET @NPC_ARTESH := 44024;
SET @NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR := 44050;
SET @GO_FIERCE_BLAZE := 3847;
SET @GO_DRAGONMAW_PORTAL_TO_ORGRIMMAR_DEFAULT := 204917;
SET @GO_DRAGONMAW_PORTAL_TO_ORGRIMMAR_CHAPTER_II := 204876;
SET @GOSSIP_GREGOR := 11707;
SET @KILL_CREDIT := 43212;
SET @SPELL_JUMP_TO := 86859;
SET @SPELL_FORCE_CUE_ZAELA_APPROACH := 81190;
SET @SPELL_CHAPTER_III_PHASE_SHIFT := 82239;
SET @SPELL_FADE_TO_BLACK := 87107;
SET @SPELL_GENERIC_QUEST_INVISIBILITY_2 := 49415;
SET @SPELL_DRAGONMAW_PORTAL_VISIBILITY := 82477;
SET @SPELL_DRAGONMAW_PORTAL_TO_ORGRIMMAR := 82450;
SET @SPELL_PORTAL_TO_ORGRIMMAR_VISUAL := 82454;
SET @SPELL_PORTAL_TO_DRAGONMAW_VISUAL := 82620;
SET @SPELL_ORGRIMMAR_PORTAL_TO_DRAGONMAW := 82621;
SET @SPELL_SUMMON_ZAELA_FINALE_AND_UPDATE_INVIS := 82273;
SET @SPELL_SEE_ZAELA_IN_GULLET := 88798;
SET @EVENT_SCRIPT_ID_FINALE := 25854;
SET @QUEST_MADNESS := 26549;
SET @QUEST_NEGOTIATIONS_TERMINATED := 26608;
SET @QUEST_EMERGENCY_AID := 26538;
SET @QUEST_DANGEROUS_COMPASSION := 26540;
SET @QUEST_YOU_SAY_YOU_WANT_A_REVOLUTION := 26619;
SET @QUEST_INSURRECTION := 26621;
SET @QUEST_DEATH_TO_MORGHOR := 26622;
SET @QUEST_SECURING_THE_BEACH_HEAD := 26786;
SET @QUEST_MUDDIED_WATERS := 26784;
SET @QUEST_THE_WARCHIEF_WILL_BE_PLEASED := 26798;
SET @QUEST_RETURN_TO_THE_HIGHLANDS := 26840;
SET @QUEST_TRAITORS_BAIT := 26830;
SET @MAP_DRAGONMAW_PHASE := 736;
SET @ZONE_TWILIGHT_HIGHLANDS := 4922;
SET @AREA_DRAGONMAW_PORT := 5136;
SET @PHASE_CHAPTER_I := 2;
SET @PHASE_CHAPTER_II := 4;
SET @CGUID_ZAELA := 6397234;
SET @CGUID_GREGOR := 6628564;
SET @OGUID := 19;
DELETE FROM `phase_definitions` WHERE `zoneId` = @ZONE_TWILIGHT_HIGHLANDS AND `terrainswapmap` = @MAP_DRAGONMAW_PHASE;
INSERT INTO `phase_definitions` (`zoneId`, `entry`, `phasemask`, `phaseId`, `terrainswapmap`, `worldMapAreaId`, `flags`, `comment`) VALUES
(@ZONE_TWILIGHT_HIGHLANDS, 1, @PHASE_CHAPTER_I, 229, @MAP_DRAGONMAW_PHASE, 770, 0, "Twilight Highlands: Dragonmaw Phase Horde"),
(@ZONE_TWILIGHT_HIGHLANDS, 2, @PHASE_CHAPTER_II, 238, @MAP_DRAGONMAW_PHASE, 770, 0, "Twilight Highlands: Dragonmaw Phase Horde");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 25 AND `SourceGroup` = @ZONE_TWILIGHT_HIGHLANDS AND `ConditionValue1` IN (@QUEST_TWILIGHT_SKIES_1, @QUEST_TWILIGHT_SKIES_2, @QUEST_DANGEROUS_COMPASSION, @QUEST_THE_WARCHIEF_WILL_BE_PLEASED);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(25, @ZONE_TWILIGHT_HIGHLANDS, 1, 1, 0, 8, 0, @QUEST_TWILIGHT_SKIES_1, 0, 0, 0, 0, "", "Nepenthe-Terrain Swap for Twilight Highlands in Dragonmaw Chapter I Horde"),
(25, @ZONE_TWILIGHT_HIGHLANDS, 1, 2, 0, 8, 0, @QUEST_NEGOTIATIONS_TERMINATED, 0, 0, 1, 0, "", "Nepenthe-Terrain Swap for Twilight Highlands in Dragonmaw End Chapter I Horde"),
(25, @ZONE_TWILIGHT_HIGHLANDS, 2, 1, 0, 8, 0, @QUEST_NEGOTIATIONS_TERMINATED, 0, 0, 0, 0, "", "Nepenthe-Terrain Swap for Twilight Highlands in Dragonmaw Chapter II Horde"),
(25, @ZONE_TWILIGHT_HIGHLANDS, 2, 2, 0, 8, 0, @QUEST_THE_WARCHIEF_WILL_BE_PLEASED, 0, 0, 1, 0, "", "Nepenthe-Terrain Swap for Twilight Highlands back to default phase Horde");
UPDATE `quest_template` SET `PrevQuestId` = 0, `NextQuestIdChain` = @QUEST_DANGEROUS_COMPASSION, `WDBVerified` = 15595 WHERE `Id` = @QUEST_EMERGENCY_AID;
UPDATE `creature_template` SET `faction_A` = 2305, `faction_H` = 2305, `unit_flags` = 32768, `WDBVerified` = 15595 WHERE `entry` = @NPC_ZAELA;
UPDATE `creature_template` SET `faction_A` = 2305, `faction_H` = 2305, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `WDBVerified` = 15595 WHERE `entry` = 47691;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `faction_A` = 2341, `faction_H` = 2341, `mindmg` = 500, `maxdmg` = 750, `attackpower` = 187, `dmg_multiplier` = 35, `baseattacktime` = 2000, `unit_flags` = 33024, `WDBVerified` = 15595 WHERE `entry` = 46897;
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @NPC_ADMIRAL_STONEFIST;
DELETE FROM `creature` WHERE `id` = @NPC_ZAELA;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(@CGUID_ZAELA, @NPC_ZAELA, 0, 1, @PHASE_CHAPTER_I, 0, 1, -3892.94, -6473.44, 15.4654, 2.79253, 120, 0, 0, 85239, 0, 0, 0, 0, 0, 5136);
DELETE FROM `creature` WHERE `id` = 47691;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(197371, 47691, 0, 1, 1, 0, 1, -3496.01, -4357.01, 212.107, 4.46804, 120, 0, 0, 85239, 0, 0, 0, 0, 0);
DELETE FROM `creature` WHERE `id` = 46897;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(199850, 46897, 0, 1, 1, 0, 1, -5242.07, -4833.35, 444.539, 2.96706, 120, 3, 0, 1704780, 0, 1, 0, 0, 0);
UPDATE `creature_template` SET `exp` = 3, `faction_A` = 2305, `faction_H` = 2305, `unit_flags` = 32768, `WDBVerified` = 15595, `gossip_menu_id` = @GOSSIP_GREGOR, `AIName` = "SmartAI" WHERE `entry` = @NPC_GREGOR;
DELETE FROM `creature` WHERE `id` = @NPC_GREGOR;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(@CGUID_GREGOR, @NPC_GREGOR, 0, 1, @PHASE_CHAPTER_I, 0, 1, -3894.53, -6471.06, 15.4654, 3.57792, 120, 0, 0, 44679, 0, 0, 0, 0, 0, 5136);
DELETE FROM `gameobject` WHERE `id` = @GO_FIERCE_BLAZE AND `guid` = @OGUID+0;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(@OGUID+0, @GO_FIERCE_BLAZE, 0, 1, @PHASE_CHAPTER_I|@PHASE_CHAPTER_II, -3894.19, -6476.145, 15.382, 3.065, 0, 0, 0.999269, 0.0382161, 120, 0, 1, 0);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_GREGOR, @NPC_ADMIRAL_STONEFIST) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_GREGOR*100 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_GREGOR, 0, 0, 1, 62, 0, 100, 0, @GOSSIP_GREGOR, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gregor - On Gossip Select - Close Gossip"),
(@NPC_GREGOR, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_GREGOR*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gregor - On Gossip Select - Run script"),
(@NPC_GREGOR*100, 9, 0, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gregor - On Script - Say Line 0"),
(@NPC_GREGOR*100, 9, 1, 0, 0, 0, 100, 0, 9000, 9000, 0, 0, 5, 430, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gregor - On Script - Emote Cower"),
(@NPC_GREGOR*100, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 9, @NPC_ZAELA, 0, 50, 0, 0, 0, 0, "Nepenthe-Gregor - On Script - Say Line 1"),
(@NPC_GREGOR*100, 9, 3, 0, 0, 0, 100, 0, 9000, 9000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Gregor - On Script - Say Line 2"),
(@NPC_GREGOR*100, 9, 4, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 33, @KILL_CREDIT, 0, 0, 0, 0, 0, 21, 5, 0, 0, 0, 0, 0, 0, "Nepenthe-Gregor - On Script - KC"),
(@NPC_ADMIRAL_STONEFIST, 0, 0, 0, 20, 0, 100, 0, @QUEST_TWILIGHT_SKIES_2, 0, 0, 0, 11, @SPELL_FADE_TO_BLACK, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Admiral Stonefist - On Quest Complete - Cast Fade To Black");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_GREGOR, @NPC_ZAELA);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_GREGOR, 0, 0, "I ... I can't give you any of our supplies! Our Warchief... He would...", 12, 0, 100, 274, 0, 0, "Gregor"),
(@NPC_ZAELA, 0, 0, "Gregor, you coward! Orcs of pure blood are dying off our shores. If you doom them, you doom us all.", 12, 0, 100, 5, 0, 0, "Zaela"),
(@NPC_GREGOR, 1, 0, "Very well, Zaela. I trust you to do the right thing. $C, I can help your fallen warriors...", 12, 0, 100, 2, 0, 0, "Gregor");
DELETE FROM `gossip_menu_option` WHERE `menu_id` = @GOSSIP_GREGOR;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES
(@GOSSIP_GREGOR, 0, "Our warriors are dying. Do you have medical supplies I can take back with me?", 1, 1);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `ConditionValue1` = @QUEST_EMERGENCY_AID;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, @GOSSIP_GREGOR, 0, 0, 0, 9, 0, @QUEST_EMERGENCY_AID, 0, 0, 0, 0, "", "Show Gossip on quest");

-- [SQL] [Dino's report] Quests - Madness set to autocomplete for now
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 43243, `RequiredNpcOrGoCount1` = 1, `ObjectiveText1` = "Negotiations Concluded", `WDBVerified` = 15595, `Method` = 2, `StartScript` = @QUEST_MADNESS WHERE `Id` = @QUEST_MADNESS;
DELETE FROM `quest_start_scripts` WHERE `id` = @QUEST_MADNESS;
INSERT INTO `quest_start_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(@QUEST_MADNESS, 3, 8, 43243, 1, 0, 0, 0, 0, 0);
-- UPDATE `quest_template` SET `RequiredNpcOrGo1` = 43243, `RequiredNpcOrGoCount1` = 1, `ObjectiveText1` = "Negotiations Concluded", `WDBVerified` = 15595, `StartScript` = 0 WHERE `Id` = @QUEST_MADNESS;
-- DELETE FROM `quest_start_scripts` WHERE `id` = @QUEST_MADNESS;

-- [SQL] [Dino's report] Quests - Stalled Negotiations fixed
UPDATE `creature_template` SET `exp` = 3, `faction_A` = 29, `faction_H` = 29, `WDBVerified` = 15595 WHERE `entry` = @NPC_ORNAK_CHAPTER_I;
DELETE FROM `creature` WHERE `id` = @NPC_ORNAK_CHAPTER_I;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(6398679, @NPC_ORNAK_CHAPTER_I, 0, 1, @PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 0, 0, -3975.2, -6593.06, 1.24299, 4.62512, 120, 0, 0, 44679, 0, 0, 0, 0, 0);

-- [SQL] [Dino's report] Quests - You Say You Want a Revolution fixed
-- [SQL] [Dino's report] Quests - Dangerous Compassion fixed
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `faction_A` = 29, `faction_H` = 29, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `unit_flags` = 32768, `WDBVerified` = 15595 WHERE `entry` = 43193;
UPDATE `creature_template` SET `faction_A` = 2305, `faction_H` = 2305, `npcflag` = 1, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `unit_flags` = 32768, `WDBVerified` = 15595 WHERE `entry` = @NPC_GORTHUL_CHAPTER_II;
UPDATE `creature_template` SET `faction_A` = 2305, `faction_H` = 2305, `unit_flags` = 32768, `InhabitType` = 3, `WDBVerified` = 15595 WHERE `entry` = @NPC_GREGOR_CHAPTER_II;
UPDATE `creature_template` SET `faction_A` = 2305, `faction_H` = 2305, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `unit_flags` = 33280, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_ZAELA_CHAPTER_II;
DELETE FROM `creature` WHERE `id` IN (@NPC_WARLORD_KROGG, @NPC_ADMIRAL_STONEFIST, @NPC_AXEBITE_WARRIOR, @NPC_ZAELA_CHAPTER_II, @NPC_GREGOR_CHAPTER_II, @NPC_GORTHUL_CHAPTER_II);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(699900, @NPC_WARLORD_KROGG, 0, 1, @PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 0, 1, -3911.08, -6790.88, 9.54166, 2.07694, 120, 0, 0, 85239, 0, 0, 0, 0, 0),
(6628305, @NPC_ADMIRAL_STONEFIST, 0, 1, @PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 0, 1, -3943.274, -6792.472, 7.152, 1.119, 120, 0, 0, 85239, 0, 0, 0, 0, 0),
(6397222, @NPC_AXEBITE_WARRIOR, 0, 1, @PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 0, 1, -3947.37, -6502.85, 15.942, 5.008, 120, 0, 0, 42, 0, 0, 0, 0, 0),
(6397223, @NPC_AXEBITE_WARRIOR, 0, 1, @PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 0, 1, -3939.292, -6797.276, 6.87, 1.203, 120, 0, 0, 42, 0, 0, 0, 0, 0),
(6397224, @NPC_AXEBITE_WARRIOR, 0, 1, @PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 0, 1, -3946.853, -6789.131, 7.389, 0.053, 120, 0, 0, 42, 0, 0, 0, 0, 0),
(699901, @NPC_ZAELA_CHAPTER_II, 0, 1, @PHASE_CHAPTER_II, 0, 1, -3896.32, -6474.26, 15.4654, 3.00197, 120, 0, 0, 85239, 0, 0, 0, 0, 0),
(195040, @NPC_GREGOR_CHAPTER_II, 0, 1, @PHASE_CHAPTER_II, 0, 0, -3898.99, -6475.69, 15.4654, 0.785398, 120, 0, 0, 44679, 0, 0, 0, 0, 0),
(195041, @NPC_GORTHUL_CHAPTER_II, 0, 1, @PHASE_CHAPTER_II, 0, 1, -3898.48, -6472.47, 15.4654, 5.32325, 120, 0, 0, 44679, 0, 0, 0, 0, 0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_ZAELA_CHAPTER_II AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_ZAELA_CHAPTER_II, 0, 0, 0, 10, 0, 100, 0, 0, 30, 120000, 120000, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Zaela - On Friendly LoS - Say Line 0");
DELETE FROM `creature_text` WHERE `entry` = @NPC_ZAELA_CHAPTER_II;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_ZAELA_CHAPTER_II, 0, 0, "Abandon the port? Has Mor'ghor beaten all the sense out of you? This attack is our best opportunity to take our destiny into our own - wait! Here comes $N from the Horde!", 12, 0, 100, 5, 0, 0, "Zaela");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = @NPC_ZAELA_CHAPTER_II;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, @NPC_ZAELA_CHAPTER_II, 0, 0, 9, 0, @QUEST_YOU_SAY_YOU_WANT_A_REVOLUTION, 0, 0, 0, 0, "", "Execute SmartAI action if on quest"),
(22, 1, @NPC_ZAELA_CHAPTER_II, 0, 0, 28, 0, @QUEST_YOU_SAY_YOU_WANT_A_REVOLUTION, 0, 0, 1, 0, "", "Execute SmartAI action if quest has not been completed");
DELETE FROM `creature_template_bytes` WHERE `entry` IN (@NPC_GREGOR_CHAPTER_II, @NPC_GORTHUL_CHAPTER_II);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(@NPC_GORTHUL_CHAPTER_II, 0, 8),
(@NPC_GREGOR_CHAPTER_II, 0, 1);

-- [SQL] [Dino's report] Quests - Insurrection scripted
UPDATE `creature_template` SET `npcflag` = `npcflag`|1, `gossip_menu_id` = 11757, `faction_A` = 2305, `faction_H` = 2305, `InhabitType` = 3, `WDBVerified` = 15595, `AIName` = "SmartAI" WHERE `entry` IN (43387, 43577, 43941, 49567);
UPDATE `creature_template` SET `minlevel` = 84, `faction_A` = 2315, `faction_H` = 2315, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `unit_flags` = 32784, `InhabitType` = 3, `WDBVerified` = 15595, `AIName` = "SmartAI" WHERE `entry` IN (43575, 43394);
UPDATE `creature_template` SET `unit_flags` = 32768, `unit_class` = 2 WHERE `entry` = 43394;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (43387, 43577, 43941, 49567, 43575, 43394) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(43387, 0, 0, 1, 62, 0, 100, 0, 11757, 0, 60000, 60000, 33, 43654, 0, 0, 0, 0, 0, 21, 5, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - KC"),
(43387, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - Close Gossip"),
(43387, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - Say Line 1"),
(43387, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - Despawn"),
(43941, 0, 0, 1, 62, 0, 100, 0, 11757, 0, 60000, 60000, 33, 43654, 0, 0, 0, 0, 0, 21, 5, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - KC"),
(43941, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - Close Gossip"),
(43941, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - Say Line 1"),
(43941, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - Despawn"),
(43577, 0, 0, 1, 62, 0, 100, 0, 11757, 0, 60000, 60000, 33, 43654, 0, 0, 0, 0, 0, 21, 5, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - KC"),
(43577, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - Close Gossip"),
(43577, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - Say Line 1"),
(43577, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - Despawn"),
(49567, 0, 0, 1, 62, 0, 100, 0, 11757, 0, 60000, 60000, 33, 43654, 0, 0, 0, 0, 0, 21, 5, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - KC"),
(49567, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - Close Gossip"),
(49567, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - Say Line 1"),
(49567, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Horde Worker - On Gossip Select - Despawn"),
(43575, 0, 0, 0, 0, 0, 100, 0, 6000, 8000, 14000, 16000, 11, 11971, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Dragonmaw Enforcer - IC - Cast Sunder Armor"),
(43575, 0, 1, 0, 2, 0, 100, 0, 0, 40, 25000, 29000, 11, 82836, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Dragonmaw Enforcer - On 40% Health - Cast Blood Fury"),
(43394, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 22000, 26000, 11, 18266, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Dragonmaw Warlock - IC - Cast Curse of Agony"),
(43394, 0, 1, 0, 0, 0, 100, 0, 6000, 8000, 14000, 16000, 11, 9613, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Dragonmaw Warlock - IC - Cast Shadow Bolt"),
(43394, 0, 2, 0, 2, 0, 100, 0, 0, 40, 15000, 18000, 11, 84533, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Dragonmaw Warlock - On 40% Health - Cast Drain Life");
DELETE FROM `creature_text` WHERE `entry` IN (43387, 43577, 43941, 49567);
insert into `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) values
(43387, 0, 0, "For the Horde!", 12, 0, 100, 0, 0, 0, "Horde Worker"),
(43387, 0, 1, "Victory for the Dragonmaw!", 12, 0, 100, 0, 0, 0, "Horde Worker"),
(49567, 0, 0, "For the Horde!", 12, 0, 100, 0, 0, 0, "Horde Worker"),
(49567, 0, 1, "Victory for the Dragonmaw!", 12, 0, 100, 0, 0, 0, "Horde Worker"),
(43941, 0, 0, "For the Horde!", 12, 0, 100, 0, 0, 0, "Horde Worker"),
(43941, 0, 1, "Victory for the Dragonmaw!", 12, 0, 100, 0, 0, 0, "Horde Worker"),
(43577, 0, 0, "For the Horde!", 12, 0, 100, 0, 0, 0, "Horde Worker"),
(43577, 0, 1, "Victory for the Dragonmaw!", 12, 0, 100, 0, 0, 0, "Horde Worker");
DELETE FROM `gossip_menu_option` WHERE `menu_id` = 11757;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES
(11757, 0, "Fight with me! Take up this blade and be a warrior.", 1, 1),
(11757, 1, "Support and heal me! Take up this warhammer and be a shaman.", 1, 1);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `ConditionTypeOrReference` = 9 AND `ConditionValue1` = 26621;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 11757, 0, 0, 0, 9, 0, 26621, 0, 0, 0, 0, "", "Show Gossip on quest"),
(15, 11757, 1, 0, 0, 9, 0, 26621, 0, 0, 0, 0, "", "Show Gossip on quest");
DELETE FROM `creature` WHERE `id` IN (43387, 43577, 43941, 49567, 43575, 43394);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`) VALUES
(699903, 43387, 0, 1, @PHASE_CHAPTER_I, 33346, 1, -4084.25, -6285.99, 6.1169, 0.279253, 300, 3, 0, 53681, 0, 1),
(699904, 43387, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -4064.94, -6475.06, 39.4013, 5.42797, 300, 3, 0, 53681, 0, 1),
(699905, 43387, 0, 1, @PHASE_CHAPTER_I, 33348, 1, -4044.66, -6399.61, 38.5994, 4.45022, 300, 3, 0, 53681, 0, 1),
(699906, 43387, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -3947.47, -6537.21, 14.2444, 5.53255, 300, 3, 0, 53681, 0, 1),
(699907, 43387, 0, 1, @PHASE_CHAPTER_I, 33346, 1, -3928.13, -6488.76, 14.5651, 4.91419, 300, 3, 0, 53681, 0, 1),
(699908, 43387, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -4003.11, -6514.15, 14.2464, 1.10891, 300, 3, 0, 53681, 0, 1),
(699909, 43387, 0, 1, @PHASE_CHAPTER_I, 33346, 1, -3950.6, -6393.72, 26.746, 0.615928, 300, 3, 0, 53681, 0, 1),
(699910, 43387, 0, 1, @PHASE_CHAPTER_II, 33346, 1, -3914.52, -6418.74, 28.0965, 5.40277, 300, 3, 0, 53681, 0, 1),
(699911, 43387, 0, 1, @PHASE_CHAPTER_I, 33348, 1, -4056.42, -6430.95, 39.2457, 2.70749, 300, 3, 0, 53681, 0, 1),
(699912, 43387, 0, 1, @PHASE_CHAPTER_II, 33348, 1, -3930.47, -6408.66, 27.9564, 2.33874, 300, 3, 0, 53681, 0, 1),
(699913, 43387, 0, 1, @PHASE_CHAPTER_I, 33347, 1, -4030.5, -6328.02, 38.1784, 2.33874, 300, 3, 0, 53681, 0, 1),
(699914, 43387, 0, 1, @PHASE_CHAPTER_II, 33348, 1, -4058.35, -6251.23, 2.55017, 2.42648, 300, 3, 0, 53681, 0, 1),
(699915, 43387, 0, 1, @PHASE_CHAPTER_I, 33346, 1, -4044.69, -6359.39, 37.4742, 0.174533, 300, 3, 0, 53681, 0, 1),
(699916, 43387, 0, 1, @PHASE_CHAPTER_I, 33346, 1, -3961.66, -6459.42, 15.2152, 4.8939, 300, 3, 0, 53681, 0, 1),
(699917, 43387, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -3930.73, -6480.14, 14.4164, 0.091321, 300, 3, 0, 53681, 0, 1),
(699918, 43387, 0, 1, @PHASE_CHAPTER_I, 33347, 1, -3950.35, -6326.27, 29.7267, 2.51574, 300, 3, 0, 53681, 0, 1),
(699919, 43387, 0, 1, @PHASE_CHAPTER_II, 33346, 1, -4049.81, -6516.14, 14.4703, 4.5204, 300, 3, 0, 53681, 0, 1),
(699920, 43387, 0, 1, @PHASE_CHAPTER_I, 33348, 1, -4000.85, -6491.2, 15.7469, 3.25839, 300, 3, 0, 53681, 0, 1),
(699921, 43387, 0, 1, @PHASE_CHAPTER_II, 33348, 1, -4041.48, -6361.91, 37.4708, 1.46608, 300, 3, 0, 53681, 0, 1),
(699922, 43387, 0, 1, @PHASE_CHAPTER_I, 33346, 1, -3982.91, -6493.77, 16.3636, 1.38524, 300, 3, 0, 53681, 0, 1),
(699923, 43577, 0, 1, @PHASE_CHAPTER_II, 33348, 0, -3973.1, -6557.61, 10.8809, -1.67594, 300, 0, 0, 22340, 0, 0),
(699924, 43577, 0, 1, @PHASE_CHAPTER_I, 33347, 0, -4046.29, -6376.23, 37.9692, 5.6988, 300, 0, 0, 22340, 0, 0),
(699925, 43577, 0, 1, @PHASE_CHAPTER_II, 33348, 0, -4010.84, -6520.29, 14.1578, -0.253454, 300, 0, 0, 22340, 0, 0),
(699926, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -4053.98, -6470.03, 39.6855, 2.82325, 300, 0, 0, 22340, 0, 0),
(699927, 43577, 0, 1, @PHASE_CHAPTER_II, 33347, 0, -4010.95, -6520.94, 14.0328, -0.0707562, 300, 0, 0, 22340, 0, 0),
(699928, 43577, 0, 1, @PHASE_CHAPTER_I, 33346, 0, -4004.78, -6518.55, 14.0364, -2.3297, 300, 0, 0, 22340, 0, 0),
(699929, 43577, 0, 1, @PHASE_CHAPTER_I, 33346, 0, -4009.99, -6523.67, 13.9264, 0.74212, 300, 0, 0, 22340, 0, 0),
(699930, 43577, 0, 1, @PHASE_CHAPTER_II, 33347, 0, -3963.35, -6328.19, 27.4427, 3.02009, 300, 0, 0, 22340, 0, 0),
(699931, 43577, 0, 1, @PHASE_CHAPTER_I, 33347, 0, -3949.71, -6480.67, 13.6433, 2.66107, 300, 0, 0, 22340, 0, 0),
(699932, 43577, 0, 1, @PHASE_CHAPTER_II, 33346, 0, -3970.62, -6327.98, 28.1435, 0.0627918, 300, 0, 0, 22340, 0, 0),
(699933, 43577, 0, 1, @PHASE_CHAPTER_II, 33347, 0, -3958.67, -6444.29, 16.3399, 2.89377, 300, 0, 0, 22340, 0, 0),
(699934, 43577, 0, 1, @PHASE_CHAPTER_II, 33347, 0, -3982.72, -6369.12, 32.8709, 0.594293, 300, 0, 0, 22340, 0, 0),
(699935, 43577, 0, 1, @PHASE_CHAPTER_I, 33347, 0, -3981.05, -6521.97, 13.9191, -2.13056, 300, 0, 0, 22340, 0, 0),
(699936, 43577, 0, 1, @PHASE_CHAPTER_II, 33347, 0, -3981.82, -6311.93, 29.0864, 0.883987, 300, 0, 0, 22340, 0, 0),
(699937, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -3933.2, -6358.64, 29.9264, -2.60343, 300, 0, 0, 22340, 0, 0),
(699938, 43577, 0, 1, @PHASE_CHAPTER_I, 33346, 0, -3953.66, -6480.51, 13.8054, 0.633819, 300, 0, 0, 22340, 0, 0),
(699939, 43577, 0, 1, @PHASE_CHAPTER_II, 33348, 0, -3964.59, -6304.38, 28.9083, -3.02072, 300, 0, 0, 22340, 0, 0),
(699940, 43577, 0, 1, @PHASE_CHAPTER_II, 33347, 0, -4020.06, -6363.91, 37.8284, -1.50743, 300, 0, 0, 22340, 0, 0),
(699941, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -3954.6, -6334.79, 27.6005, 2.18241, 300, 0, 0, 22340, 0, 0),
(699942, 43577, 0, 1, @PHASE_CHAPTER_II, 33346, 0, -3971.29, -6493.46, 14.4768, 4.27606, 300, 0, 0, 22340, 0, 0),
(699943, 43577, 0, 1, @PHASE_CHAPTER_I, 33346, 0, -3972.56, -6407.9, 23.7714, 5.51524, 300, 0, 0, 22340, 0, 0),
(699944, 43577, 0, 1, @PHASE_CHAPTER_II, 33348, 0, -3951.41, -6500.11, 16.7908, 1.20428, 300, 0, 0, 22340, 0, 0),
(699945, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -3924.6, -6396.4, 28.0912, 3.87463, 300, 0, 0, 22340, 0, 0),
(699946, 43577, 0, 1, @PHASE_CHAPTER_II, 33347, 0, -4026.05, -6519.94, 14.5361, 5.48033, 300, 0, 0, 22340, 0, 0),
(699947, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -3944.83, -6438.41, 17.0682, 3.66519, 300, 0, 0, 22340, 0, 0),
(699948, 43577, 0, 1, @PHASE_CHAPTER_II, 33347, 0, -4024.45, -6516.76, 14.3485, 5.48033, 300, 0, 0, 22340, 0, 0),
(699949, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -4022.19, -6401.26, 38.0666, 0.106237, 300, 0, 0, 22340, 0, 0),
(699950, 43577, 0, 1, @PHASE_CHAPTER_II, 33347, 0, -3968.89, -6301.22, 28.0185, -1.35408, 300, 0, 0, 22340, 0, 0),
(699951, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -3975.08, -6495.02, 15.0129, 5.48033, 300, 0, 0, 22340, 0, 0),
(699952, 43577, 0, 1, @PHASE_CHAPTER_II, 33346, 0, -3999.36, -6512.83, 14.3465, 4.83456, 300, 0, 0, 22340, 0, 0),
(699953, 43577, 0, 1, @PHASE_CHAPTER_II, 33347, 0, -3899.26, -6384.68, 28.0125, 1.15742, 300, 0, 0, 22340, 0, 0),
(699954, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -4008.12, -6352.15, 37.5784, -0.613978, 300, 0, 0, 22340, 0, 0),
(699955, 43577, 0, 1, @PHASE_CHAPTER_II, 33346, 0, -4034.95, -6402.81, 39.8464, 1.46608, 300, 0, 0, 22340, 0, 0),
(699956, 43577, 0, 1, @PHASE_CHAPTER_I, 33347, 0, -4004.66, -6538.94, 13.4152, 0.0565296, 300, 0, 0, 22340, 0, 0),
(699957, 43577, 0, 1, @PHASE_CHAPTER_II, 33348, 0, -3964.66, -6305.64, 28.8645, 2.90267, 300, 0, 0, 22340, 0, 0),
(699958, 43577, 0, 1, @PHASE_CHAPTER_II, 33348, 0, -4056.37, -6470.08, 39.5646, 1.64061, 300, 0, 0, 22340, 0, 0),
(699959, 43577, 0, 1, @PHASE_CHAPTER_I, 33346, 0, -3933.48, -6494.54, 14.451, -1.03251, 300, 0, 0, 22340, 0, 0),
(699960, 43577, 0, 1, @PHASE_CHAPTER_II, 33348, 0, -3932.23, -6358.06, 29.8912, 2.74017, 300, 0, 0, 22340, 0, 0),
(699961, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -4023.36, -6401.47, 38.1922, 0.118148, 300, 0, 0, 22340, 0, 0),
(699962, 43577, 0, 1, @PHASE_CHAPTER_II, 33347, 0, -3985.55, -6524.48, 14.0784, 3.85646, 300, 0, 0, 22340, 0, 0),
(699963, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -4051.26, -6447.79, 37.3844, 1.03052, 300, 0, 0, 22340, 0, 0),
(699964, 43577, 0, 1, @PHASE_CHAPTER_II, 33346, 0, -3935.25, -6498.08, 14.5112, 0.105804, 300, 0, 0, 22340, 0, 0),
(699965, 43577, 0, 1, @PHASE_CHAPTER_I, 33346, 0, -4083.16, -6348.91, 37.5319, 0.513781, 300, 0, 0, 22340, 0, 0),
(699966, 43577, 0, 1, @PHASE_CHAPTER_II, 33346, 0, -4068.67, -6468.23, 39.4605, 2.99701, 300, 0, 0, 22340, 0, 0),
(699967, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -4081.34, -6468.96, 38.1425, -3.05482, 300, 0, 0, 22340, 0, 0),
(699968, 43577, 0, 1, @PHASE_CHAPTER_II, 33346, 0, -4006.01, -6402.51, 38.6772, -2.09089, 300, 0, 0, 22340, 0, 0),
(699969, 43577, 0, 1, @PHASE_CHAPTER_I, 33346, 0, -4010.11, -6524.67, 13.7828, -2.31293, 300, 0, 0, 22340, 0, 0),
(699970, 43577, 0, 1, @PHASE_CHAPTER_II, 33346, 0, -3924.51, -6396.08, 28.2419, 0.907077, 300, 0, 0, 22340, 0, 0),
(699971, 43577, 0, 1, @PHASE_CHAPTER_I, 33347, 0, -4013.25, -6402.22, 37.7089, 0.0272179, 300, 0, 0, 22340, 0, 0),
(699972, 43577, 0, 1, @PHASE_CHAPTER_II, 33346, 0, -3973.42, -6280.75, 29.8716, 4.27606, 300, 0, 0, 22340, 0, 0),
(699973, 43577, 0, 1, @PHASE_CHAPTER_I, 33346, 0, -3954.28, -6308.19, 29.7799, 3.1765, 300, 0, 0, 22340, 0, 0),
(699974, 43577, 0, 1, @PHASE_CHAPTER_II, 33346, 0, -3945.33, -6330.37, 30.1282, 3.89208, 300, 0, 0, 22340, 0, 0),
(699975, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -4025.01, -6368.85, 37.9534, -1.70752, 300, 0, 0, 22340, 0, 0),
(699976, 43577, 0, 1, @PHASE_CHAPTER_II, 33346, 0, -3984.13, -6322.05, 29.8613, 5.81195, 300, 0, 0, 22340, 0, 0),
(699977, 43577, 0, 1, @PHASE_CHAPTER_I, 33346, 0, -4050.67, -6471.12, 39.7723, 0.837758, 300, 0, 0, 22340, 0, 0),
(699978, 43577, 0, 1, @PHASE_CHAPTER_II, 33347, 0, -3993.73, -6381.8, 37.8464, 2.72271, 300, 0, 0, 22340, 0, 0),
(699979, 43577, 0, 1, @PHASE_CHAPTER_I, 33348, 0, -4049.59, -6366.14, 39.504, 5.70723, 300, 0, 0, 22340, 0, 0),
(699980, 43577, 0, 1, @PHASE_CHAPTER_II, 33346, 0, -4090.95, -6354.96, 37.1676, 5.88176, 300, 0, 0, 22340, 0, 0),
(699981, 43941, 0, 1, @PHASE_CHAPTER_I, 33348, 1, -4015.98, -6358.97, 37.7642, 4.34587, 300, 3, 0, 26840, 0, 1),
(699982, 43941, 0, 1, @PHASE_CHAPTER_II, 33348, 1, -4002.07, -6384.49, 38.2286, 2.93215, 300, 3, 0, 26840, 0, 1),
(699983, 43941, 0, 1, @PHASE_CHAPTER_I, 33348, 1, -4035.35, -6360.32, 37.5784, 5.16617, 300, 3, 0, 26840, 0, 1),
(699984, 43941, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -4041.73, -6364.15, 37.6939, 5.72468, 300, 3, 0, 26840, 0, 1),
(699985, 43941, 0, 1, @PHASE_CHAPTER_I, 33348, 1, -4051.11, -6393.89, 37.9694, 2.00713, 300, 3, 0, 26840, 0, 1),
(699986, 43941, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -4008.1, -6395.59, 38.1434, 2.23402, 300, 3, 0, 26840, 0, 1),
(699987, 43941, 0, 1, @PHASE_CHAPTER_I, 33348, 1, -4003.54, -6390.99, 38.7296, 2.56563, 300, 3, 0, 26840, 0, 1),
(699988, 43941, 0, 1, @PHASE_CHAPTER_II, 33348, 1, -4073.99, -6344.74, 37.3793, 1.46608, 300, 3, 0, 26840, 0, 1),
(699989, 43941, 0, 1, @PHASE_CHAPTER_I, 33347, 1, -4023.34, -6341.94, 37.9708, 3.00197, 300, 3, 0, 26840, 0, 1),
(699990, 43941, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -3932.89, -6351.62, 28.5774, 4.88638, 300, 3, 0, 26840, 0, 1),
(699991, 43941, 0, 1, @PHASE_CHAPTER_I, 33347, 1, -3990.08, -6313.04, 29.7844, 4.02869, 300, 3, 0, 26840, 0, 1),
(699992, 43941, 0, 1, @PHASE_CHAPTER_I, 33346, 1, -4067.6, -6374.78, 38.6624, 3.76991, 300, 3, 0, 26840, 0, 1),
(699993, 43941, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -4051.16, -6466.54, 39.7792, 1.7283, 300, 3, 0, 26840, 0, 1),
(699994, 43941, 0, 1, @PHASE_CHAPTER_I, 33346, 1, -4062.19, -6386.71, 37.9738, 5.41052, 300, 3, 0, 26840, 0, 1),
(699995, 43941, 0, 1, @PHASE_CHAPTER_I, 33346, 1, -4055.84, -6382.81, 37.9635, 5.3058, 300, 3, 0, 26840, 0, 1),
(699996, 43941, 0, 1, @PHASE_CHAPTER_II, 33348, 1, -4035.01, -6396.13, 38.2894, 0.977384, 300, 3, 0, 26840, 0, 1),
(699997, 43941, 0, 1, @PHASE_CHAPTER_I, 33347, 1, -3948.26, -6290.14, 45.3641, 1.44862, 300, 3, 0, 26840, 0, 1),
(699998, 43941, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -3936.37, -6393.16, 27.478, 2.30604, 300, 3, 0, 26840, 0, 1),
(699999, 43941, 0, 1, @PHASE_CHAPTER_I, 33347, 1, -3953.63, -6441.25, 16.2235, 2.17343, 300, 3, 0, 26840, 0, 1),
(700000, 43941, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -3924.42, -6326.44, 28.0345, 0.0523599, 300, 3, 0, 26840, 0, 1),
(700001, 43941, 0, 1, @PHASE_CHAPTER_I, 33346, 1, -3911.15, -6352.36, 29.0109, 1.11701, 300, 3, 0, 26840, 0, 1),
(700002, 43941, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -4053.11, -6414.1, 38.5019, 2.1293, 300, 3, 0, 26840, 0, 1),
(700003, 43941, 0, 1, @PHASE_CHAPTER_I, 33347, 1, -3984.84, -6357.06, 32.4783, 0.690254, 300, 3, 0, 26840, 0, 1),
(700004, 43941, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -3943.89, -6316.02, 29.6664, 5.17401, 300, 3, 0, 26840, 0, 1),
(700005, 43941, 0, 1, @PHASE_CHAPTER_II, 33348, 1, -3943.36, -6295.89, 29.3511, 0.0523599, 300, 3, 0, 26840, 0, 1),
(700006, 43941, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -3917.62, -6355.26, 29.4288, 4.88189, 300, 3, 0, 26840, 0, 1),
(700007, 43941, 0, 1, @PHASE_CHAPTER_I, 33347, 1, -3961.13, -6308.03, 30.1429, 4.07165, 300, 3, 0, 26840, 0, 1),
(700008, 43941, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -3955.02, -6384.5, 27.4125, 3.82975, 300, 3, 0, 26840, 0, 1),
(700009, 43941, 0, 1, @PHASE_CHAPTER_I, 33348, 1, -3914.79, -6333.23, 27.5511, 4.11898, 300, 3, 0, 26840, 0, 1),
(700010, 43941, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -4090.07, -6486.67, 39.3936, 4.74729, 300, 3, 0, 26840, 0, 1),
(700011, 43941, 0, 1, @PHASE_CHAPTER_I, 33346, 1, -4103.89, -6484.06, 62.7709, 5.18363, 300, 3, 0, 26840, 0, 1),
(700012, 43941, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -3933.97, -6358.7, 29.8624, 4.41783, 300, 3, 0, 26840, 0, 1),
(700013, 43941, 0, 1, @PHASE_CHAPTER_I, 33348, 1, -3909.17, -6389.69, 27.9838, 4.81711, 300, 3, 0, 26840, 0, 1),
(700014, 49567, 0, 1, @PHASE_CHAPTER_II, 33347, 1, -3988.04, -6303.9, 29.8678, 4.66003, 300, 3, 0, 22340, 0, 1),
(700015, 49567, 0, 1, @PHASE_CHAPTER_I, 33347, 1, -4053.59, -6462.62, 39.7968, 4.20624, 300, 3, 0, 22340, 0, 1),
(700016, 49567, 0, 1, @PHASE_CHAPTER_II, 33346, 1, -3946.41, -6405.95, 28.3872, 0.0872665, 300, 3, 0, 22340, 0, 1),
(700017, 49567, 0, 1, @PHASE_CHAPTER_II, 33346, 1, -4101.14, -6477.26, 39.7884, 5.63741, 300, 3, 0, 22340, 0, 1),
(700018, 49567, 0, 1, @PHASE_CHAPTER_I, 33346, 1, -3939.33, -6437.5, 16.547, 5.42797, 300, 3, 0, 22340, 0, 1),
(700019, 43575, 0, 1, @PHASE_CHAPTER_II, 33351, 1, -3982.71, -6360.82, 31.6112, 5.92364, 300, 3, 0, 70946, 0, 1),
(700020, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -4094.32, -6352.43, 37.1569, 3.37771, 300, 3, 0, 70946, 8726, 1),
(700021, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -4040.67, -6457.12, 38.1811, 3.95615, 300, 3, 0, 70946, 8726, 1),
(700022, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -3968.1, -6304.8, 27.9497, 5.81255, 300, 3, 0, 70946, 8726, 1),
(700023, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -3933.85, -6343.15, 27.1596, 0.595666, 300, 3, 0, 70946, 8726, 1),
(700024, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -4057.46, -6468.88, 39.5669, 5.45129, 300, 3, 0, 70946, 8726, 1),
(700025, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -4025.51, -6372.48, 37.8284, 1.01628, 300, 3, 0, 70946, 8726, 1),
(700026, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -4009.88, -6403.63, 38.0522, 2.74617, 300, 3, 0, 70946, 8726, 1),
(700027, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -4009.61, -6402.12, 38.1324, -0.107802, 300, 3, 0, 70946, 8726, 1),
(700028, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -3998.08, -6535.26, 14.2342, -2.75346, 300, 3, 0, 70946, 8726, 1),
(700029, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -3946.35, -6447.92, 15.645, 4.9572, 300, 3, 0, 70946, 8726, 1),
(700030, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -3951.54, -6436.88, 17.4852, 0.531867, 300, 3, 0, 70946, 8726, 1),
(700031, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -3940.59, -6489.76, 14.3054, 2.33679, 300, 3, 0, 70946, 8726, 1),
(700032, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -3930.22, -6393.7, 27.8805, 3.29059, 300, 3, 0, 70946, 8726, 1),
(700033, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -3926.42, -6337.79, 27.361, 3.73102, 300, 3, 0, 70946, 8726, 1),
(700034, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -3922.81, -6392.92, 29.1305, -2.0628, 300, 3, 0, 70946, 8726, 1),
(700035, 43394, 0, 1, @PHASE_CHAPTER_II, 33352, 1, -3931.6, -6497.69, 14.4693, 5.64418, 300, 3, 0, 70946, 8726, 1),
(700036, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3888.11, -6523.96, 2.37297, -0.605999, 300, 0, 0, 70946, 0, 0),
(700037, 43575, 0, 1, @PHASE_CHAPTER_II, 33351, 1, -3880.93, -6511.24, 4.56657, 5.96154, 300, 0, 0, 70946, 0, 0),
(700038, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3889.39, -6518.62, 4.83149, 5.76365, 300, 0, 0, 70946, 0, 0),
(700039, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3884.7, -6518.21, 3.45649, -1.72021, 300, 0, 0, 70946, 0, 0),
(700040, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -4093.97, -6466.62, 37.5457, 0.438522, 300, 0, 0, 70946, 0, 0),
(700041, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -4049.38, -6444.65, 37.3061, 0.395134, 300, 0, 0, 70946, 0, 0),
(700042, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3966.61, -6311.68, 27.6328, 5.37391, 300, 3, 0, 70946, 0, 1),
(700043, 43575, 0, 1, @PHASE_CHAPTER_II, 33351, 1, -3966.99, -6327.75, 27.5185, 6.16168, 300, 0, 0, 70946, 0, 0),
(700044, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3949.8, -6367.19, 27.4752, 4.42314, 300, 0, 0, 70946, 0, 0),
(700045, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3979.65, -6309.28, 27.7685, 5.09705, 300, 0, 0, 70946, 0, 0),
(700046, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3973.48, -6561.25, 10.7342, 4.52129, 300, 0, 0, 70946, 0, 0),
(700047, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3990.94, -6527.53, 14.063, 1.62041, 300, 0, 0, 70946, 0, 0),
(700048, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3979.87, -6367.19, 31.496, 6.12846, 300, 0, 0, 70946, 0, 0),
(700049, 43575, 0, 1, @PHASE_CHAPTER_II, 33351, 1, -3991.66, -6576.78, 7.37951, -1.56406, 300, 0, 0, 70946, 0, 0),
(700050, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -4047.04, -6376.77, 37.9692, 0.632349, 300, 0, 0, 70946, 0, 0),
(700051, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3950.69, -6436.85, 17.7394, 0.688916, 300, 0, 0, 70946, 0, 0),
(700052, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3942.97, -6490.11, 14.3462, 0.733575, 300, 0, 0, 70946, 0, 0),
(700053, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3999.83, -6538.05, 13.3592, 1.77449, 300, 0, 0, 70946, 0, 0),
(700054, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -4005.77, -6564.23, 10.0402, -1.93759, 300, 0, 0, 70946, 0, 0),
(700055, 43575, 0, 1, @PHASE_CHAPTER_II, 33351, 1, -3997.63, -6573.75, 8.62951, -0.882717, 300, 0, 0, 70946, 0, 0),
(700056, 43575, 0, 1, @PHASE_CHAPTER_II, 33351, 1, -3996.44, -6510.61, 14.366, -2.4905, 300, 0, 0, 70946, 0, 0),
(700057, 43575, 0, 1, @PHASE_CHAPTER_II, 33351, 1, -3933.08, -6468.96, 14.4854, 1.96435, 300, 0, 0, 70946, 0, 0),
(700058, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -4022.39, -6520.2, 14.4638, 3.07094, 300, 0, 0, 70946, 0, 0),
(700059, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -4007.64, -6570.13, 8.26955, 1.30861, 300, 0, 0, 70946, 0, 0),
(700060, 43575, 0, 1, @PHASE_CHAPTER_II, 33351, 1, -3989.41, -6570.02, 8.93212, -1.76985, 300, 0, 0, 70946, 0, 0),
(700061, 43575, 0, 1, @PHASE_CHAPTER_II, 33351, 1, -3898.25, -6382.37, 28.2107, 0.84209, 300, 0, 0, 70946, 0, 0),
(700062, 43575, 0, 1, @PHASE_CHAPTER_II, 33350, 1, -3985.44, -6526.08, 14.313, -2.7364, 300, 0, 0, 70946, 0, 0);
DELETE FROM `creature_template_aura` WHERE `entry` = 43941;

-- [SQL] [Dino's report] Quests - Death to Mor'ghor fixed
UPDATE `creature_template` SET `faction_A` = 2315, `faction_H` = 2315, `mindmg` = 484, `maxdmg` = 726, `attackpower` = 181, `dmg_multiplier` = 35, `unit_flags` = 32832, `VehicleId` = 999, `InhabitType` = 3, `mechanic_immune_mask` = 617299967, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_MORGHOR;
UPDATE `creature_template` SET `faction_A` = 2307, `faction_H` = 2307, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `unit_flags` = 33280, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_ZAELA_MORGHOR;
DELETE FROM `creature` WHERE `id` IN (@NPC_MORGHOR, @NPC_ZAELA_MORGHOR, @NPC_DRAGONMAW_INVISIBLE_BUNNY, @NPC_GARROSH_HELLSCREAM_MORGHOR);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(6397304, @NPC_MORGHOR, 0, 1, @PHASE_CHAPTER_II, 0, 1, -4113.571, -6413.965, 37.705, 0.258, 160, 3, 0, 322480, 0, 1, 0, 0, 0, 5136),
(196114, @NPC_ZAELA_MORGHOR, 0, 1, @PHASE_CHAPTER_II, 0, 1, -4099.181, -6394.369, 38.641, 3.375, 120, 0, 0, 85239, 0, 0, 0, 0, 0, 0),
(538, @NPC_DRAGONMAW_INVISIBLE_BUNNY, 0, 1, @PHASE_CHAPTER_II, 0, 0, -4106.613, -6436.356, 43.575, 1.603, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0),
(565, @NPC_DRAGONMAW_INVISIBLE_BUNNY, 0, 1, @PHASE_CHAPTER_II, 0, 0, -4122.806, -6398.489, 47.671, 2.571, 120, 0, 0, 42, 0, 0, 0, 0, 0, 0),
(603, @NPC_GARROSH_HELLSCREAM_MORGHOR, 0, 1, @PHASE_CHAPTER_II, 0, 1, -4023.912, -6386.072, 37.292, 3.33, 120, 0, 0, 34356800, 47350, 0, 0, 0, 0, 0),
(6628455, @NPC_GARROSH_HELLSCREAM_MORGHOR, 0, 1, 1, 0, 1, -4073.24, -6410.49, 39.655, 1.023, 120, 0, 0, 34356800, 47350, 0, 0, 0, 0, 0);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_MORGHOR, @NPC_ZAELA_MORGHOR) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_ZAELA_CHAPTER_II AND `source_type` = 0 AND `id` IN (1, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_MORGHOR*100, @NPC_ZAELA_CHAPTER_II*100, @NPC_ZAELA_MORGHOR*100) AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_MORGHOR, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warchief Mor'ghor - Aggro - Say Line 0"),
(@NPC_MORGHOR, 0, 1, 0, 0, 0, 100, 0, 3000, 5000, 60000, 65000, 11, 82033, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warchief Mor'ghor - IC - Cast Fel Ragamania"),
(@NPC_MORGHOR, 0, 2, 0, 0, 0, 100, 1, 8000, 8000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warchief Mor'ghor - IC - Say Line 1"),
(@NPC_MORGHOR, 0, 3, 0, 0, 0, 100, 0, 8000, 8000, 25000, 25000, 80, @NPC_MORGHOR*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warchief Mor'ghor - On Data set 1 1 - Run Script"),
(@NPC_MORGHOR*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_JUMP_TO, 3, 0, 0, 0, 0, 9, @NPC_DRAGONMAW_INVISIBLE_BUNNY, 0, 30, 0, 0, 0, 0, "Nepenthe-Warchief Mor'ghor - On Script - Cast Jump-to"),
(@NPC_MORGHOR*100, 9, 1, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 11, 82048, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warchief Mor'ghor - On Script - Cast Mor'ghor Slam"),
(@NPC_MORGHOR*100, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warchief Mor'ghor - On Script - Say Random Line 2"),
(@NPC_MORGHOR, 0, 4, 0, 0, 0, 100, 0, 22000, 26000, 28000, 32000, 11, 82036, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warchief Mor'ghor - IC - Cast Spinebuster"),
(@NPC_MORGHOR, 0, 5, 6, 6, 0, 100, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warchief Mor'ghor - On Death - Say Line 3"),
(@NPC_MORGHOR, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, @NPC_ZAELA_MORGHOR, 0, 50, 0, 0, 0, 0, "Nepenthe-Warchief Mor'ghor - On Death - Set Data 1 1 Zaela"),
(@NPC_ZAELA_MORGHOR, 0, 0, 0, 38, 0, 100, 0, 1, 1, 0, 0, 80, @NPC_ZAELA_MORGHOR*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Zaela - On Data set 1 1 - Run Script"),
(@NPC_ZAELA_MORGHOR*100, 9, 0, 0, 0, 0, 100, 0, 18000, 18000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Zaela - On Script - Say Line 0"),
(@NPC_ZAELA_MORGHOR*100, 9, 1, 0, 0, 0, 100, 0, 15000, 15000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Zaela - On Script - Say Line 1");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_MORGHOR, @NPC_ZAELA_MORGHOR);
DELETE FROM `creature_text` WHERE `entry` = @NPC_ZAELA_CHAPTER_II AND `groupid` IN (1, 2, 3);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_MORGHOR, 0, 0, "This pathetic revolution ends here!", 12, 0, 100, 0, 0, 0, "Warchief Mor'ghor"),
(@NPC_MORGHOR, 1, 0, "Pathetic worms. Prepare to face the Mor'ghor Slam!", 14, 0, 100, 0, 0, 0, "Warchief Mor'ghor"),
(@NPC_ZAELA_MORGHOR, 0, 0, "Mor'ghor! You should've stayed in Outland with the rest of your half-demon scum. There's no place for you here.", 12, 0, 100, 0, 0, 0, "Zaela"),
(@NPC_MORGHOR, 2, 0, "Prepare to be punished! Mor'ghor Slam!", 14, 0, 100, 0, 0, 0, "Warchief Mor'ghor"),
(@NPC_MORGHOR, 2, 1, "Rghaaaa! Face the fury of Mor'ghor!", 14, 0, 100, 0, 0, 0, "Warchief Mor'ghor"),
(@NPC_MORGHOR, 3, 0, "Zaela ... traitorous fool ... have you sold your soul to the Horde? Are you and I so different? Cast your lot with Hellscream, then. See where he takes you.", 12, 0, 100, 0, 0, 0, "Warchief Mor'ghor"),
(@NPC_ZAELA_MORGHOR, 1, 0, "Wherever the Horde takes us, we will keep our heads high and our blood pure. Good riddance, Mor'ghor. A new Dragonmaw dawns this day.", 12, 0, 100, 0, 0, 0, "Zaela"),
(@NPC_ZAELA_MORGHOR, 2, 0, "Hellscream, I am Zaela of the Dragonmaw. Your people have freed mine from tyranny. We are your instrument. The strength of the Dragonmaw is yours to command. For the Horde!", 12, 0, 100, 0, 0, 0, "Zaela");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = @SPELL_JUMP_TO AND `ConditionValue2` = @NPC_DRAGONMAW_INVISIBLE_BUNNY;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (82036, 82040);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, @SPELL_JUMP_TO, 0, 0, 31, 1, 3, @NPC_DRAGONMAW_INVISIBLE_BUNNY, 0, 0, 0, "", "Spell Jump-to targets Dragonmaw Invisible Bunny"),
(17, 0, 82036, 0, 0, 31, 0, 4, 0, 0, 0, 0, "", "Spell Spinebuster targets player"),
(17, 0, 82040, 0, 0, 31, 0, 4, 0, 0, 0, 0, "", "Spell Spinebuster targets player");
DELETE FROM `disables` WHERE `sourceType` = 0 AND `entry` IN (@SPELL_JUMP_TO, 82048, 82050);
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(0, @SPELL_JUMP_TO, 64, "", "", "Jump - Disable LOS"),
(0, 82048, 64, "", "", "Mor'ghor Slam - Disable LOS"),
(0, 82050, 64, "", "", "Mor'ghor Slam - Disable LOS");
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 82036;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(82036, 82040, 0, "Spinebuster");

-- [SQL] [Dino's report] Quests - Securing the Beach Head fixed
-- [SQL] [Dino's report] Quests - The Warchief Will be Pleased fixed
DELETE FROM `creature` WHERE `id` IN (@NPC_ARTESH, @NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(6628320, @NPC_ARTESH, 0, 1, @PHASE_CHAPTER_II, 0, 1, -4052.215, -6326.873, 38.173, 5.605, 120, 0, 0, 46, 0, 0, 0, 0, 0),
(622, @NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR, 0, 1, @PHASE_CHAPTER_II, 21072, 0, -4050.07, -6322.598, 38.173, 5.468, 120, 0, 0, 42, 0, 0, 0, 0, 0);
UPDATE `creature_template` SET `unit_flags` = 768, `InhabitType` = 3, `npcflag` = `npcflag`|16777216, `WDBVerified` = 15595 WHERE `entry` = @NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR;
DELETE FROM `creature_template_aura` WHERE `entry` = @NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR, @SPELL_PORTAL_TO_ORGRIMMAR_VISUAL),
(@NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR, @SPELL_GENERIC_QUEST_INVISIBILITY_2);
DELETE FROM `creature_template_bytes` WHERE `entry` = @NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(@NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR, 0, 65536),
(@NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR, 1, 1);
DELETE FROM `spell_area` WHERE `spell` = @SPELL_DRAGONMAW_PORTAL_VISIBILITY AND `quest_start` = @QUEST_MUDDIED_WATERS;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(@SPELL_DRAGONMAW_PORTAL_VISIBILITY, @AREA_DRAGONMAW_PORT, @QUEST_MUDDIED_WATERS, 0, 0, 0, 2, 1, 64, 11);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = @NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(@NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR, @SPELL_DRAGONMAW_PORTAL_TO_ORGRIMMAR, 3, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = @NPC_DRAGONMAW_PORTAL_TO_ORGRIMMAR;
DELETE FROM `gameobject` WHERE `id` IN (@GO_DRAGONMAW_PORTAL_TO_ORGRIMMAR_CHAPTER_II, @GO_DRAGONMAW_PORTAL_TO_ORGRIMMAR_DEFAULT);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(163332, @GO_DRAGONMAW_PORTAL_TO_ORGRIMMAR_DEFAULT, 0, 1, 1, -4038.4, -6314.7, 38.7043, -0.715584, 0, 0, -0.350207, 0.936672, 120, 255, 1),
(27, @GO_DRAGONMAW_PORTAL_TO_ORGRIMMAR_CHAPTER_II, 0, 1, @PHASE_CHAPTER_II, -4050.35, -6322.48, 38.1723, -1.23918, 0, 0, -0.580703, 0.814116, 120, 255, 1);

-- [SQL] [Dino's report] Quests - Traitor's Bait scripted
SET @NPC_SUSPICIOUS_PEON := 44160;
SET @NPC_SAURANOK_THE_MYSTIC := 44120;
SET @KILL_CREDIT_TRAITORS_BAIT := 44132;
SET @GOSSIP_SUSPICIOUS_PEON := 11804;
SET @GOSSIP_SUSPICIOUS_PEON_LAST := 11807;
SET @SPELL_SAURANOK_IS_VISIBLE := 82638;
SET @SPELL_QUEST_INVISIBILITY_1 := 84762;
SET @SPELL_VENGEFUL_STRIKE := 82611;
UPDATE `creature_template` SET `gossip_menu_id` = @GOSSIP_SUSPICIOUS_PEON, `npcflag` = `npcflag`|1, `AIName` = "SmartAI" WHERE `entry` = @NPC_SUSPICIOUS_PEON;
UPDATE `creature_template` SET `faction_A` = 2147, `faction_H` = 2147, `speed_run` = 1.14286, `dynamicflags` = 0, `InhabitType` = 3, `mechanic_immune_mask` = 550207487, `unit_flags` = 33536, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_SAURANOK_THE_MYSTIC;
DELETE FROM `creature` WHERE `id` = @NPC_SAURANOK_THE_MYSTIC;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(372907, @NPC_SAURANOK_THE_MYSTIC, 1, 1, 1, 0, 1, 1741.979492, -4277.605957, 101.786201, 0.826336, 60, 0, 0, 128992, 8726, 0, 0, 0, 0);
DELETE FROM `creature_template_aura` WHERE `entry` IN (@NPC_SUSPICIOUS_PEON, @NPC_SAURANOK_THE_MYSTIC);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_SAURANOK_THE_MYSTIC, @SPELL_QUEST_INVISIBILITY_1),
(@NPC_SUSPICIOUS_PEON, @SPELL_SAURANOK_IS_VISIBLE);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_SUSPICIOUS_PEON, @NPC_SAURANOK_THE_MYSTIC) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_SAURANOK_THE_MYSTIC*100 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_SUSPICIOUS_PEON, 0, 0, 1, 62, 0, 100, 0, @GOSSIP_SUSPICIOUS_PEON_LAST, 0, 0, 0, 85, @SPELL_SAURANOK_IS_VISIBLE, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Suspicious Peon - On Gossip Select - Cast Sauranok Is Visible"),
(@NPC_SUSPICIOUS_PEON, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 33, @KILL_CREDIT_TRAITORS_BAIT, 0, 0, 0, 0, 0, 21, 10, 0, 0, 0, 0, 0, 0, "Nepenthe-Suspicious Peon - On Gossip Select - KC"),
(@NPC_SUSPICIOUS_PEON, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 21, 10, 0, 0, 0, 0, 0, 0, "Nepenthe-Suspicious Peon - On Gossip Select - Close Gossip"),
(@NPC_SUSPICIOUS_PEON, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Suspicious Peon - On Gossip Select - Say Line 0"),
(@NPC_SUSPICIOUS_PEON, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, @NPC_SAURANOK_THE_MYSTIC, 0, 30, 0, 0, 0, 0, "Nepenthe-Suspicious Peon - On Gossip Select - Set data 1 1 Sauranok The Mystic"),
(@NPC_SAURANOK_THE_MYSTIC, 0, 0, 0, 38, 0, 100, 0, 1, 1, 60000, 60000, 80, @NPC_SAURANOK_THE_MYSTIC*100, 0, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - On data set 1 1 - Run Script"),
(@NPC_SAURANOK_THE_MYSTIC*100, 9, 0, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - On Script - Say Line 0"),
(@NPC_SAURANOK_THE_MYSTIC*100, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_VENGEFUL_STRIKE, 0, 0, 0, 0, 0, 9, @NPC_SUSPICIOUS_PEON, 0, 30, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - On Script - Cast Vengeful Strike"),
(@NPC_SAURANOK_THE_MYSTIC*100, 9, 2, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 21, 20, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - On Script - Say Line 1"),
(@NPC_SAURANOK_THE_MYSTIC*100, 9, 3, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 18, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - On Script - Become Attackable"),
(@NPC_SAURANOK_THE_MYSTIC*100, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 10, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - On Script - Attack Start"),
(@NPC_SAURANOK_THE_MYSTIC, 0, 1, 0, 0, 0, 100, 0, 4000, 8000, 12000, 16000, 11, 84829, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - IC - Cast Chain Lightning"),
(@NPC_SAURANOK_THE_MYSTIC, 0, 2, 0, 0, 0, 100, 1, 15000, 15000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - IC - Say Line 2"),
(@NPC_SAURANOK_THE_MYSTIC, 0, 3, 0, 0, 0, 100, 1, 28000, 28000, 0, 0, 11, 82548, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - IC - Cast Twilight Impunity"),
(@NPC_SAURANOK_THE_MYSTIC, 0, 4, 5, 0, 0, 100, 1, 29000, 29000, 0, 0, 11, 82531, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - IC - Cast Enveloping Darkness"),
(@NPC_SAURANOK_THE_MYSTIC, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - IC - Say Line 3"),
(@NPC_SAURANOK_THE_MYSTIC, 0, 6, 0, 0, 0, 100, 1, 36000, 36000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - IC - Say Line 4"),
(@NPC_SAURANOK_THE_MYSTIC, 0, 7, 8, 0, 0, 100, 1, 41000, 41000, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - IC - Say Line 5"),
(@NPC_SAURANOK_THE_MYSTIC, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 28, 82548, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - IC - Remove Aura Twilight Impunity"),
(@NPC_SAURANOK_THE_MYSTIC, 0, 9, 0, 61, 0, 100, 0, 0, 0, 0, 0, 28, 82531, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - IC - Remove Aura Enveloping Darkness"),
(@NPC_SAURANOK_THE_MYSTIC, 0, 10, 0, 6, 0, 100, 0, 0, 0, 0, 0, 28, @SPELL_SAURANOK_IS_VISIBLE, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sauranok the Mystic - On Death - Remove Aura Enveloping Darkness");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_SUSPICIOUS_PEON, @NPC_SAURANOK_THE_MYSTIC);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_SUSPICIOUS_PEON, 0, 0, "Wait, uh - you put words in my mouth! Not fair!", 12, 0, 100, 430, 0, 0, "Suspicious Peon"),
(@NPC_SAURANOK_THE_MYSTIC, 0, 0, "Silence, idiot.", 12, 0, 100, 0, 0, 0, "Sauranok the Mystic"),
(@NPC_SAURANOK_THE_MYSTIC, 1, 0, "Hear anything interesting, $N? Your little revelation about me is about to cost you your life.", 12, 0, 100, 0, 0, 0, "Sauranok the Mystic"),
(@NPC_SAURANOK_THE_MYSTIC, 2, 0, "The Twilight's Hammer has agents everywhere! Kill me and a dozen take my place!", 12, 0, 100, 0, 0, 0, "Sauranok the Mystic"),
(@NPC_SAURANOK_THE_MYSTIC, 3, 0, "My powers of sight... I beheld the future... I have seen what is to come...", 12, 0, 100, 16, 0, 0, "Sauranok the Mystic"),
(@NPC_SAURANOK_THE_MYSTIC, 4, 0, "This world unravels. If you could see the horrors I have seen...", 12, 0, 100, 0, 0, 0, "Sauranok the Mystic"),
(@NPC_SAURANOK_THE_MYSTIC, 5, 0, "To serve is madness, but defiance ... impossible!", 12, 0, 100, 0, 0, 0, "Sauranok the Mystic");
DELETE FROM `gossip_menu` WHERE `entry` IN (@GOSSIP_SUSPICIOUS_PEON, 11805, 11806, @GOSSIP_SUSPICIOUS_PEON_LAST, 11808);
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(@GOSSIP_SUSPICIOUS_PEON, 16553),
(@GOSSIP_SUSPICIOUS_PEON, 16554),
(11805, 16555),
(11806, 16556),
(@GOSSIP_SUSPICIOUS_PEON_LAST, 16557),
(11808, 16560);
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (@GOSSIP_SUSPICIOUS_PEON, 11805, 11806, @GOSSIP_SUSPICIOUS_PEON_LAST);
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(@GOSSIP_SUSPICIOUS_PEON, 0, 0, "Has a secret cult infiltrated the Orgrimmar skyway?", 1, 1, 11805, 0, 0, 0, ""),
(11805, 0, 0, "I didn't say Twilight's Hammer. YOU said Twilight's Hammer.", 1, 1, 11806, 0, 0, 0, ""),
(11806, 0, 0, "I know all about your cult master.", 1, 1, @GOSSIP_SUSPICIOUS_PEON_LAST, 0, 0, 0, ""),
(@GOSSIP_SUSPICIOUS_PEON_LAST, 0, 0, "So it's true? Sauranok IS guilty of treason!", 1, 1, 0, 0, 0, 0, "");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `ConditionValue1` = @QUEST_TRAITORS_BAIT;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, @GOSSIP_SUSPICIOUS_PEON, 0, 0, 0, 9, 0, @QUEST_TRAITORS_BAIT, 0, 0, 0, 0, "", "Show gossip if on quest");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = @SPELL_VENGEFUL_STRIKE;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, @SPELL_VENGEFUL_STRIKE, 0, 0, 31, 0, 3, @NPC_SUSPICIOUS_PEON, 0, 0, 0, "", "Spell Vengeful Strike targets Suspicious Peon");

-- [SQL] [Dino's report] Quests - Return to the Highlands fixed
DELETE FROM `creature` WHERE `id` = @NPC_ZAELA_DEFAULT;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(6397232, @NPC_ZAELA_DEFAULT, 0, 1, 1, 0, 1, -4080.55, -6420.02, 39.999, 1.133, 120, 0, 0, 85239, 0, 0, 0, 0, 0);


-- Alliance
-- [SQL] [Blue's report] Quests - Burnin' at Both Ends scripted
-- [SQL] Npcs - Innkeeper Teresa spawned
SET @NPC_CANNON_POWDER_BARREL := 49143;
SET @NPC_FARGO_FLINTLOCKE_PHASE_1 := 49020;
SET @NPC_THORDUN_HAMMERBLOW := 45172;
SET @NPC_LIGHTNING := 45754;
SET @NPC_LIGHTNING_VEHICLE := 45768;
SET @NPC_DOC_SCHWEITZER := 50360;
SET @NPC_INNKEEPER_TERESA := 49686;
SET @NPC_FARGO_FLINTLOCKE_PHASE_2 := 45168;
SET @NPC_AXEBITE_MARINE := 45175;
SET @NPC_HIGHBANK_SNIPER := 45368;
SET @NPC_SIEGE_TANK_COMMANDER := 45524;
SET @NPC_BELEAGURERED_ENGINEER := 45523;
SET @NPC_AXEBITE_GRUNT := 45187;
SET @NPC_HIGHBANK_SIEGE_TANK := 45526;
SET @NPC_EPHRAM_HARDSTONE := 45171;
SET @NPC_OPHELIA := 45183;
SET @NPC_OPHELIAS_TRUE_FORM := 45184;
SET @NPC_TALAA := 45173;
SET @NPC_MUDDIED_WATER_ELEMENTAL := 44011;
-- SET @NPC_HIGHBANK_PORTAL_TO_STORMWIND := ;
SET @KILL_CREDIT_1 := 45580;
SET @KILL_CREDIT_2 := 45581;
SET @KILL_CREDIT_WINGS_OVER_HIGHBANK := 45767;
SET @GO_CRATE := 193646;
SET @SPELL_INNER_FIRE := 48168;
SET @SPELL_PHASE_SHIFT_1 := 84676;
SET @SPELL_SEE_THORDUN_IN_THE_SHORES := 85426;
SET @SPELL_SEE_THORDUN_IN_HIGHBANK := 85427;
SET @SPELL_GENERIC_QUEST_INVISIBILITY_1 := 49414;
SET @SPELL_PERMANENT_FEIGN_DEATH := 70628;
SET @SPELL_SLAM := 79881;
SET @SPELL_ENRAGE := 63227;
SET @SPELL_FEIGN_DEATH := 29266;
SET @SPELL_OPHELIAS_HALO := 84388;
SET @SPELL_OPHELIAS_TRANSFORM := 84400;
SET @SPELL_ACIDIC_SPLASH := 32139;
SET @SPELL_FROST_NOVA := 79850;
SET @SPELL_FROSTBOLT := 79858;
SET @SPELL_ICE_LANCE := 79859;
SET @SPELL_SEE_PORTAL_IN_HIGHBANK := 85533;
SET @SPELL_HIGHBANK_PORTAL_TO_STORMWIND := 85546;
SET @SPELL_STORMWIND_PORTAL_TO_HIGHBANK := 85545;
SET @AREA_THE_HIGHBANK := 5140;
SET @AREA_TWILIGHT_SHORE := 5425;
SET @QUEST_WELCOME_TO_THE_HIGHBANK := 28596;
SET @QUEST_KULDRANS_WAITIN := 28599;
SET @QUEST_SIEGE_TANK_RESCUE := 27468;
SET @QUEST_THE_WAY_IS_OPEN := 27545;
SET @QUEST_WINGS_OVER_HIGHBANK := 27516;
SET @QUEST_ANY_PORTAL_IN_A_STORM := 27537;
SET @QUEST_BURNING_AT_BOTH_ENDS := 28597;
SET @QUEST_SIRENS_SONG := 27200;
SET @GOSSIP_THORDUN_HAMMERBLOW := 12055;
SET @GOSSIP_SIEGE_TANK_CONTROLLER := 12042;
DELETE FROM `spell_area` WHERE `spell` = @SPELL_PHASE_SHIFT_1 AND `quest_start` IN (@QUEST_KULDRANS_WAITIN, @QUEST_WINGS_OVER_HIGHBANK);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(@SPELL_PHASE_SHIFT_1, @AREA_TWILIGHT_SHORE, @QUEST_KULDRANS_WAITIN, @QUEST_THE_WAY_IS_OPEN, 0, 0, 2, 1, 64, 11),
(@SPELL_PHASE_SHIFT_1, @AREA_THE_HIGHBANK, @QUEST_WINGS_OVER_HIGHBANK, @QUEST_THE_WAY_IS_OPEN, 0, 0, 2, 1, 64, 11);
DELETE FROM `phase_definitions` WHERE `zoneId` = @ZONE_TWILIGHT_HIGHLANDS AND `worldMapAreaId` = @AREA_TWILIGHT_SHORE;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 25 AND `SourceGroup` = @ZONE_TWILIGHT_HIGHLANDS AND `ConditionValue1` IN (@QUEST_WELCOME_TO_THE_HIGHBANK, @QUEST_KULDRANS_WAITIN, @QUEST_SIEGE_TANK_RESCUE, @QUEST_THE_WAY_IS_OPEN);
UPDATE `creature_template` SET `faction_A` = 12, `faction_H` = 12, `npcflag` = 16777216, `speed_run` = 1, `mindmg` = 1, `baseattacktime` = 2000, `unit_flags` = 33280, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = 49143;
UPDATE `creature_template` SET `faction_A` = 1078, `faction_H` = 1078, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `unit_flags` = 33536, `InhabitType` = 3, `WDBVerified` = 15595, `AIName` = "SmartAI" WHERE `entry` = @NPC_FARGO_FLINTLOCKE_PHASE_1;
UPDATE `creature_template` SET `faction_A` = 1078, `faction_H` = 1078, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `unit_class` = 2, `unit_flags` = 33536, `InhabitType` = 3, `WDBVerified` = 15595, `AIName` = "SmartAI" WHERE `entry` = @NPC_DOC_SCHWEITZER;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = @NPC_CANNON_POWDER_BARREL;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(@NPC_CANNON_POWDER_BARREL, 91587, 3, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = @NPC_CANNON_POWDER_BARREL;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, @NPC_CANNON_POWDER_BARREL, 91587, 0, 35, 8, 0, @QUEST_BURNING_AT_BOTH_ENDS, 0, 0, 1, 0, "", "Forbidden rewarded quest for spellclick"),
(18, @NPC_CANNON_POWDER_BARREL, 91587, 0, 35, 9, 0, @QUEST_BURNING_AT_BOTH_ENDS, 0, 0, 0, 0, "", "Required quest active for spellclick");
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_CANNON_POWDER_BARREL, @NPC_FARGO_FLINTLOCKE_PHASE_1, @NPC_DOC_SCHWEITZER) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_CANNON_POWDER_BARREL, 0, 0, 1, 4, 0, 100, 0, 0, 0, 0, 0, 11, 91625, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Cannon Powder Barrel - Aggro - Cast Explode"),
(@NPC_CANNON_POWDER_BARREL, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Cannon Powder Barrel - Aggro - Despawn"),
(@NPC_CANNON_POWDER_BARREL, 0, 2, 0, 73, 0, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Cannon Powder Barrel - On Spellclick - Despawn"),
(@NPC_FARGO_FLINTLOCKE_PHASE_1, 0, 0, 0, 20, 0, 100, 0, @QUEST_BURNING_AT_BOTH_ENDS, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, @NPC_DOC_SCHWEITZER, 0, 50, 0, 0, 0, 0, 'Nepenthe-Fargo Flintlocke - On Quest Complete - Set data 1 1 "Doc" Schweitzer'),
(@NPC_DOC_SCHWEITZER, 0, 0, 0, 1, 0, 100, 0, 1000, 1000, 1800000, 1800000, 11, @SPELL_INNER_FIRE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Nepenthe-"Doc" Schweitzer - OOC - Cast Inner Fire'),
(@NPC_DOC_SCHWEITZER, 0, 1, 0, 38, 0, 100, 0, 1, 1, 20000, 20000, 1, 0, 3000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Nepenthe-"Doc" Schweitzer - On Data set 1 1 - Say Line 0'),
(@NPC_FARGO_FLINTLOCKE_PHASE_1, 0, 1, 0, 52, 0, 100, 0, 0, @NPC_DOC_SCHWEITZER, 0, 0, 1, 0, 3000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Fargo Flintlocke - On Text Over - Say Line 0"),
(@NPC_FARGO_FLINTLOCKE_PHASE_1, 0, 2, 0, 52, 0, 100, 0, 0, @NPC_FARGO_FLINTLOCKE_PHASE_1, 0, 0, 1, 1, 3000, 0, 0, 0, 0, 21, 10, 0, 0, 0, 0, 0, 0, "Nepenthe-Fargo Flintlocke - On Text Over - Say Line 1");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_DOC_SCHWEITZER, @NPC_FARGO_FLINTLOCKE_PHASE_1);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_DOC_SCHWEITZER, 0, 0, "Flintlocke, if we have a big giant cannon, why don't we just shoot ... a cannonball?", 12, 0, 100, 6, 3000, 0, '"Doc" Schweitzer'),
(@NPC_FARGO_FLINTLOCKE_PHASE_1, 0, 0, "Bah, predictable! They'll see it comin'!", 12, 0, 100, 0, 3000, 0, "Fargo Flintlocke"),
(@NPC_FARGO_FLINTLOCKE_PHASE_1, 1, 0, "But once ol' $N here blasts through their bulkhead in a hail of splintered wood, blood, and phlegm then starts crawlin' across the deck with both legs broken, oh aye, they'll not see THAT comin' by a sweet mile, no sir!", 12, 0, 100, 0, 3000, 0, "Fargo Flintlocke");
DELETE FROM `creature` WHERE `id` IN (@NPC_INNKEEPER_TERESA, @NPC_CANNON_POWDER_BARREL, 49252, @NPC_FARGO_FLINTLOCKE_PHASE_1, @NPC_DOC_SCHWEITZER);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(6398254, @NPC_INNKEEPER_TERESA, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4871.8, -6648.31, 10.854, 5.568, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397883, 49252, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4927.03, -6732.83, 5.395, 5.355, 120, 0, 0, 63, 0, 0, 0, 0, 0),
(6397882, @NPC_FARGO_FLINTLOCKE_PHASE_1, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4854.074, -6584.157, 10.238, 5.426, 120, 0, 0, 63, 0, 0, 0, 0, 0),
(6628282, @NPC_DOC_SCHWEITZER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4852.086, -6581.979, 9.418, 4.388, 120, 0, 0, 46, 0, 0, 0, 0, 0),
(198014, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4818.3, -6757.5, 35.4437, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198015, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4728.48, -6763.79, 44.5778, 5.09636, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198349, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4818.93, -6757.96, 35.4965, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198350, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4739.42, -6771, 7.38155, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198351, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4716.63, -6721.31, 28.6064, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198352, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4715.97, -6721.63, 28.6254, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198476, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4715.94, -6720.94, 28.559, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198614, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4740.2, -6771.32, 7.38155, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198615, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4818.25, -6758.42, 35.5322, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198740, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4919.25, -6631.6, 10.9131, 2.79253, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198745, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4690.39, -6655.55, 7.13562, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198746, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4689.76, -6654.91, 7.13562, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198747, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4690.68, -6654.76, 7.13562, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198794, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4881.15, -6667.18, 10.9167, 5.09636, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198795, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4883.35, -6584.32, 31.9966, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198796, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4899.81, -6665.54, 31.997, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198797, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4924.71, -6633.71, 31.9979, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198798, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4923.83, -6633.74, 31.9959, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198815, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4732.15, -6764.68, 44.5778, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198816, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4702.08, -6655.04, 44.3319, 5.61996, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198821, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4728.77, -6762.9, 44.5778, 4.11898, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198822, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4739.99, -6770.37, 7.38155, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198823, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4888.13, -6655.46, 31.9958, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198824, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4887.31, -6655.95, 31.9961, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198825, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4887.1, -6655.02, 31.9961, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198826, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4875.65, -6595.79, 31.9958, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198827, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4874.73, -6595.72, 31.9957, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198832, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4747.74, -6690.82, 9.23926, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198847, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4939.88, -6713.96, 7.95515, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198863, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4706.91, -6681.73, 9.49799, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198901, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4918.85, -6622.65, 19.0485, 5.09636, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198937, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4788.73, -6616.88, 5.21523, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198941, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4719.11, -6740.81, 9.45884, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(198942, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4744.5, -6718.87, 9.5001, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199006, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4827.17, -6713.45, 5.24048, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199091, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4800.04, -6743.96, 9.5001, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199092, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4793.23, -6754.02, 11.9007, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199093, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4831.2, -6728.15, 10.6507, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199141, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4823.28, -6652.9, 6.2331, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199145, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4863.63, -6635, 10.9381, 5.09636, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199146, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4862.73, -6635.21, 10.938, 3.80482, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199148, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4880.39, -6598.92, 10.9131, 1.41372, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199155, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4880.66, -6676.42, 9.50009, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199191, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4843.21, -6592.75, 9.50009, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199318, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4830.73, -6728.93, 10.6507, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199417, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4842.79, -6591.88, 9.50009, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199597, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4920.27, -6740.67, 5.68146, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199607, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4910.73, -6671.75, 9.49889, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(199608, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4919.67, -6667.68, 9.50009, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200167, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4867.65, -6593, 9.50009, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200200, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4909.53, -6745.12, 5.9175, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200202, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4877.96, -6739.21, 5.14242, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200204, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4865.89, -6717.35, 5.18372, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200206, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4808.31, -6713.04, 6.28528, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200207, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4802.71, -6708.49, 5.15447, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200208, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4889.27, -6689.73, 9.50009, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200209, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4851.63, -6660.31, 8.71979, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200210, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4866.38, -6669.94, 8.94481, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200225, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4835.57, -6625.91, 9.5001, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200226, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4842.21, -6609.77, 9.50009, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200227, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4845.46, -6577.3, 9.50009, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200228, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4842.31, -6610.69, 9.50009, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200229, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4813.94, -6588.54, 9.50009, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200230, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4788.87, -6730.48, 9.5001, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200231, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4830.62, -6748.53, 11.6099, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200232, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4861.83, -6730.49, 10.2179, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200233, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4874.41, -6701.11, 5.18473, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200267, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4729.3, -6643.44, 9.44088, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200429, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4723.05, -6706.04, 12.8999, 0, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200430, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4702.71, -6655.49, 44.3319, 5.28835, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200431, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4702.73, -6654.79, 44.3319, 1.90241, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200465, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4731.5, -6764.17, 44.5778, 5.75959, 300, 0, 0, 21, 0, 0, 0, 0, 0),
(200466, @NPC_CANNON_POWDER_BARREL, 0, 1, @PHASE_CHAPTER_I, 36384, 0, -4732.26, -6763.8, 44.5778, 5.09636, 300, 0, 0, 21, 0, 0, 0, 0, 0);
DELETE FROM `gameobject` WHERE `id` = @GO_CRATE;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(@OGUID+1, @GO_CRATE, 0, 1, 1|@PHASE_CHAPTER_I, -4854.181, -6584.154, 9.418, 0.7, 0, 0, 0.342827, 0.939398, 120, 0, 1, 0);

-- [SQL] [Blue's report] Quests - Aiming High set to autocomplete for now due to vehicle movement problems
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 49180, `RequiredNpcOrGo2` = 49212, `RequiredNpcOrGoCount1` = 1, `RequiredNpcOrGoCount2` = 1, `ObjectiveText1` = "Wait to be launched from Flintlocke's Cannon.", `ObjectiveText2` = "Destroy the Skyshredder", `WDBVerified` = 15595, `StartScript` = 28598 WHERE `Id` = 28598;
DELETE FROM `quest_start_scripts` WHERE `id` = 28598;
INSERT INTO `quest_start_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(28598, 3, 8, 49180, 1, 0, 0, 0, 0, 0),
(28598, 3, 8, 49212, 1, 0, 0, 0, 0, 0);
UPDATE `creature_template` SET `faction_A` = 694, `faction_H` = 694, `mindmg` = 500, `maxdmg` = 750, `attackpower` = 187, `dmg_multiplier` = 35, `unit_flags` = 32768, `InhabitType` = 3, `WDBVerified` = 15595 WHERE `entry` = 45167;
DELETE FROM `creature` WHERE `id` = 45167;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(6398499, 45167, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4907.56, -6606.02, 20.207, 5.287, 300, 0, 0, 426195, 0, 0, 0, 0, 0);
-- UPDATE `quest_template` SET `StartScript` = 0 WHERE `Id` = 28598;
-- DELETE FROM `quest_start_scripts` WHERE `id` = 28598;

-- [SQL] [Blue's report] Quests - Salvage Operation fixed
UPDATE `creature_template` SET `faction_A` = 1078, `faction_H` = 1078, `unit_flags` = 32768, `WDBVerified` = 15595 WHERE `entry` = 45170;
DELETE FROM `creature` WHERE `id` = 45170;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(6398759, 45170, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4916.22, -6616.91, 19.0459, 0.0174533, 120, 0, 0, 70946, 0, 0, 0, 0, 0, 5140);
UPDATE `gameobject_template` SET `flags` = 4, `WDBVerified` = 15595 WHERE `entry` = 205250;

-- [SQL] [Blue's report] Quests - Naga Reinforcements scripted
UPDATE `creature_template` SET `minlevel` = 84, `faction_A` = 2275, `faction_H` = 2275, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `unit_flags` = 32768, `flags_extra` = 0, `dynamicflags` = 0, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` IN (45179, 45182);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (45179, 45182) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(45179, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 11, 76892, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Blackscale Myrmidon - IC - Cast Serpentine Lunge"),
(45179, 0, 1, 0, 0, 0, 100, 0, 6000, 9000, 19000, 25000, 11, 13445, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Blackscale Myrmidon - IC - Cast Rend"),
(45182, 0, 0, 0, 1, 0, 100, 0, 1000, 1000, 1800000, 1800000, 11, 12544, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Blackscale Seacaller - OOC - Cast Frost Armor"),
(45182, 0, 1, 0, 0, 0, 100, 0, 6000, 9000, 14000, 16000, 11, 34447, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Blackscale Seacaller - IC - Cast Arcane Missiles");
DELETE FROM `creature` WHERE `id` IN (45179, 45182);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(6397667, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4904.67, -6497.01, -57.9175, 2.9388, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397668, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4782.89, -6453.19, -27.0236, 5.30803, 120, 3, 0, 70946, 0, 1, 0, 0, 0),
(6397669, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4917.24, -6353.49, -6.53683, 0.531559, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397670, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4980.04, -6408.12, -16.3394, 0.405894, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397671, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4972.7, -6372.01, -11.9492, 1.98454, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397672, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4980.91, -6342.86, -6.74463, 0.63366, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397673, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -5011.35, -6423.42, -24.3649, 0.680783, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397674, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4883.88, -6402.45, -19.3583, 4.61169, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397675, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4897, -6373.19, -8.94941, 1.43474, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397676, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4917.21, -6380.05, -8.15819, 4.75305, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397677, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -5018.86, -6502.8, -54.288, 3.45717, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397678, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4943.58, -6508.18, -71.5366, 6.23747, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397679, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4857.87, -6401.79, -21.4316, 6.23746, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397680, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4833.85, -6426.02, -26.6375, 4.70202, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397681, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -5056.58, -6465.72, -31.7385, 0.806447, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397682, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -5072.1, -6496.63, -47.3822, 1.52901, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397683, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -5047.98, -6516.61, -52.3871, 2.96237, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397684, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4853.19, -6442.75, -26.504, 3.34721, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397685, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4872.36, -6502.44, -65.8459, 3.24904, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397686, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4843.38, -6501.39, -66.2169, 3.26867, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397687, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4924.14, -6520.94, -54.2956, 3.48858, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397688, 45179, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4965.78, -6502.63, -74.6912, 3.36292, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6397689, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -5032.86, -6488.08, 0.0019016, 1.8486, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397514, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -5007.87, -6496.81, 0.000678116, 3.58629, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397515, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4978.21, -6500.53, 0.00295574, 2.84016, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397516, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4933.65, -6491.93, 0.00302109, 3.86511, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397517, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4793.98, -6517.03, -68.5696, 4.85961, 120, 3, 0, 56757, 19024, 1, 0, 0, 0),
(6397518, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4954.71, -6505.81, 0.00349687, 3.86118, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397519, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4992.47, -6493.03, 0.00245206, 2.80482, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397520, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4905.05, -6370.89, 0.000901052, 0.057885, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397521, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4954.34, -6367.56, 0.00199277, 6.08582, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397522, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4902.02, -6459.84, 0.00110998, 5.96016, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397523, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4914.27, -6459.12, 0.00435502, 0.835438, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397524, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4924.89, -6482.05, 0.000971417, 4.16356, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397525, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4847.23, -6428.08, 0.00150465, 4.7958, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397526, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -4993.05, -6381.61, 0.00177097, 1.62279, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397527, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -5029.83, -6464.72, 0.000337949, 0.949315, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397528, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -5038.12, -6475.55, 0.0015745, 1.88983, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397529, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -5042.43, -6455.63, 0.00182968, 2.66344, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397530, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -5025, -6494.75, 0.00154951, 3.22893, 120, 0, 0, 56757, 19024, 0, 0, 0, 0),
(6397531, 45182, 0, 1, 1|@PHASE_CHAPTER_I, 0, 1, -5031.24, -6505.21, 0.00967161, 4.9038, 120, 0, 0, 56757, 19024, 0, 0, 0, 0);

-- [SQL] [Blue's report] Quests - Siege Tank Rescue scripted
DELETE FROM `creature` WHERE `id` IN (@NPC_SIEGE_TANK_COMMANDER, @NPC_BELEAGURERED_ENGINEER, @NPC_HIGHBANK_SIEGE_TANK, @NPC_FARGO_FLINTLOCKE_PHASE_2, @NPC_AXEBITE_MARINE, @NPC_HIGHBANK_SNIPER);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(6397881, @NPC_FARGO_FLINTLOCKE_PHASE_2, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4611.676, -6496.633, 5.498, 1.739, 120, 0, 0, 96744, 0, 0, 0, 0, 0),
(198778, @NPC_HIGHBANK_SNIPER, 0, 1, @PHASE_CHAPTER_I, 34294, 1, -4607.54, -6485.53, 4.40499, 5.95157, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(198779, @NPC_HIGHBANK_SNIPER, 0, 1, @PHASE_CHAPTER_I, 34295, 1, -4609.69, -6491.42, 4.55902, 5.86431, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(198780, @NPC_HIGHBANK_SNIPER, 0, 1, @PHASE_CHAPTER_I, 34295, 1, -4608.33, -6488.06, 4.47586, 5.86431, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(198781, @NPC_HIGHBANK_SNIPER, 0, 1, @PHASE_CHAPTER_I, 34295, 1, -4629.87, -6505.96, 3.42273, 6.19592, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(198782, @NPC_HIGHBANK_SNIPER, 0, 1, @PHASE_CHAPTER_I, 34295, 1, -4629.53, -6509.26, 2.94281, 5.98648, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(198783, @NPC_HIGHBANK_SNIPER, 0, 1, @PHASE_CHAPTER_I, 34294, 1, -4630.33, -6514.38, 1.80867, 5.84685, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(198838, @NPC_HIGHBANK_SNIPER, 0, 1, @PHASE_CHAPTER_I, 34295, 1, -4610.93, -6494, 4.5943, 5.86431, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(197304, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4418.24, -6483.19, 4.39834, 5.88911, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197323, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4317.13, -6511.12, 3.34882, 2.98451, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197324, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4304.3, -6491.89, 3.15803, 3.1765, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197325, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4309.63, -6473.56, 4.686, 3.29493, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197346, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4301.16, -6455.84, 3.48681, 3.24631, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197364, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4470.23, -6524.21, 2.059, 5.85187, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197376, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4367.82, -6467.68, 3.18746, 2.13202, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197377, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4362.79, -6491.92, 4.48144, 2.65175, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197384, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4540.69, -6546.86, 4.92149, 1.90674, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197388, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4544.56, -6545.92, 4.79649, 0.7579, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197389, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4516.1, -6449.44, 10.983, 1.694, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197390, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4514.02, -6508.29, 3.64928, -2.84982, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197391, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4507.38, -6561.65, 3.24719, 2.95138, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197395, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4506.98, -6484.85, 4.60999, 2.74969, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197396, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4518.8, -6540.89, 4.13832, 1.61779, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197397, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4568.48, -6513.45, 5.06409, -2.80034, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197398, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4511.76, -6444.27, 11.983, -1.88219, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197399, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4515.93, -6449.78, 11.358, 0.586673, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197401, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4513.39, -6502.58, 3.45649, -1.55788, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197402, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4517, -6534.3, 2.8244, -2.16385, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197433, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4450.86, -6471.35, 7.06056, 1.84802, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197434, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4458.38, -6490.97, 2.62816, 0.96871, 300, 0, 0, 70946, 0, 2, 0, 0, 0),
(197436, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4445.07, -6572.01, 1.35455, 4.16451, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197437, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4378.14, -6534.7, 4.60675, 0.0312944, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197438, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4439.3, -6538.81, 2.40887, 3.42257, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197439, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4506.77, -6561.95, 3.28449, 2.05593, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197440, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4408.37, -6546.28, 2.79813, 0.0641065, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197441, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4355.17, -6514.88, 4.48861, 1.94914, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197443, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4356, -6520.32, 4.61361, 0.150788, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197445, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4357.84, -6539.77, 4.42671, 5.11711, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197462, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4379.55, -6386.48, 9.09009, 1.59813, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197467, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4311.88, -6421.1, 4.34737, 3.10669, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197472, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4328.47, -6401.25, 3.52798, 3.33358, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197474, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4380.06, -6390.58, 8.72754, 1.27988, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197475, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4351.25, -6386.58, 5.00603, 1.43993, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197477, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4361.62, -6409.92, 4.32986, 3.02813, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197482, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4315.19, -6445.33, 4.67482, 3.10669, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197484, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4334.97, -6447.1, 4.16531, 2.56063, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197487, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4353.2, -6444.89, 2.53941, 2.46685, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197489, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4328.43, -6496.5, 3.936, 2.28577, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197490, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34298, 1, -4386.2, -6443.16, 4.68762, 4.16996, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197497, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34300, 1, -4389.25, -6423.19, 6.80866, 3.93796, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(197499, @NPC_AXEBITE_MARINE, 0, 1, @PHASE_CHAPTER_I, 34299, 1, -4376.38, -6476.42, 2.93746, 5.56627, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(6398754, @NPC_SIEGE_TANK_COMMANDER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4705.678, -6290.208, 6.235, 3.718, 120, 0, 0, 96744, 0, 0, 0, 0, 0),
(6398755, @NPC_SIEGE_TANK_COMMANDER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4645.647, -6254.565, 5.746, 2.176, 120, 0, 0, 96744, 0, 0, 0, 0, 0),
(6398756, @NPC_SIEGE_TANK_COMMANDER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4622.14, -6201.011, 6.358, 2.197, 120, 0, 0, 96744, 0, 0, 0, 0, 0),
(6398757, @NPC_SIEGE_TANK_COMMANDER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4692.739, -6206.16, 6.521, 2.275, 120, 0, 0, 96744, 0, 0, 0, 0, 0),
(6398758, @NPC_SIEGE_TANK_COMMANDER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4737.952, -6239.571, 4.138, 5.414, 120, 0, 0, 96744, 0, 0, 0, 0, 0),
(665, @NPC_BELEAGURERED_ENGINEER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4747.429, -6224.012, 5.567, 4.953, 120, 0, 0, 53681, 0, 0, 0, 0, 0),
(6628079, @NPC_BELEAGURERED_ENGINEER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4632.192, -6209.467, 5.38, 5.936, 120, 0, 0, 53681, 0, 0, 0, 0, 0),
(6628080, @NPC_BELEAGURERED_ENGINEER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4637.101, -6254.467, 5.694, 4.459, 120, 0, 0, 53681, 0, 0, 0, 0, 0),
(6628081, @NPC_BELEAGURERED_ENGINEER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4678.208, -6213.281, 5.293, 3.057, 120, 0, 0, 53681, 0, 0, 0, 0, 0),
(6628082, @NPC_BELEAGURERED_ENGINEER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4753.929, -6237.12, 5.128, 0.431, 120, 0, 0, 53681, 0, 0, 0, 0, 0),
(6628083, @NPC_BELEAGURERED_ENGINEER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4650.142, -6265.87, 5.646, 0.175, 120, 0, 0, 53681, 0, 0, 0, 0, 0),
(6628084, @NPC_BELEAGURERED_ENGINEER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4689.523, -6292.001, 6.069, 2.61, 120, 0, 0, 53681, 0, 0, 0, 0, 0),
(6628085, @NPC_BELEAGURERED_ENGINEER, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4693.135, -6280.984, 5.654, 3.448, 120, 0, 0, 53681, 0, 0, 0, 0, 0),
(662, @NPC_HIGHBANK_SIEGE_TANK, 0, 1, @PHASE_CHAPTER_I, 0, 0, -4749.174, -6233.764, 5.004, 2.524, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6398072, @NPC_HIGHBANK_SIEGE_TANK, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4694.13, -6285.49, 6.233, 0.211, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6398073, @NPC_HIGHBANK_SIEGE_TANK, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4619.39, -6211.85, 6.246, 4.743, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6398074, @NPC_HIGHBANK_SIEGE_TANK, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4637.59, -6262.48, 6.024, 5.151, 120, 0, 0, 70946, 0, 0, 0, 0, 0),
(6398075, @NPC_HIGHBANK_SIEGE_TANK, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4683.81, -6212.83, 5.215, 5.368, 120, 0, 0, 70946, 0, 0, 0, 0, 0);
UPDATE `creature_template` SET `faction_A` = 1078, `faction_H` = 1078, `unit_flags` = 33536, `InhabitType` = 3, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_FARGO_FLINTLOCKE_PHASE_2;
UPDATE `creature_template` SET `minlevel` = 84, `maxlevel` = 84, `exp` = 3, `faction_A` = 2211, `faction_H` = 2211, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `unit_flags2` = 2048, `dynamicflags` = 0, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_AXEBITE_MARINE;
UPDATE `creature_template` SET `faction_A` = 2202, `faction_H` = 2202, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `rangeattacktime` = 2000, `unit_flags` = 32768, `InhabitType` = 3, `Armor_mod` = 1, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_HIGHBANK_SNIPER;
UPDATE `creature_template` SET `faction_A` = 1078, `faction_H` = 1078, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `unit_flags` = 33536, `flags_extra` = 2, `gossip_menu_id` = @GOSSIP_SIEGE_TANK_CONTROLLER, `npcflag` = `npcflag`|1, `InhabitType` = 3, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_SIEGE_TANK_COMMANDER;
UPDATE `creature_template` SET `faction_A` = 2211, `faction_H` = 2211, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `unit_flags` = 32768, `InhabitType` = 3, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_AXEBITE_GRUNT;
UPDATE `creature_template` SET `faction_A` = 12, `faction_H` = 12, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `unit_flags` = 512, `unit_flags2` = 0, `mechanic_immune_mask` = 16384, `InhabitType` = 3, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_HIGHBANK_SIEGE_TANK;
UPDATE `creature_template` SET `faction_A` = 2202, `faction_H` = 2202, `unit_flags` = 33296, `InhabitType` = 3, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_BELEAGURERED_ENGINEER;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_SIEGE_TANK_COMMANDER, @NPC_BELEAGURERED_ENGINEER, @NPC_HIGHBANK_SIEGE_TANK, @NPC_AXEBITE_GRUNT, @NPC_FARGO_FLINTLOCKE_PHASE_2, @NPC_AXEBITE_MARINE, @NPC_HIGHBANK_SNIPER) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_SIEGE_TANK_COMMANDER*100 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_SIEGE_TANK_COMMANDER, 0, 0, 1, 62, 0, 100, 0, @GOSSIP_SIEGE_TANK_CONTROLLER, 0, 0, 0, 33, @KILL_CREDIT_1, 0, 0, 0, 0, 0, 21, 10, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Gossip Select - KC 1"),
(@NPC_SIEGE_TANK_COMMANDER, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Gossip Select - Close Gossip"),
(@NPC_SIEGE_TANK_COMMANDER, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Gossip Select - Removed Gossip flag"),
(@NPC_SIEGE_TANK_COMMANDER, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Gossip Select - Say Line 0"),
(@NPC_SIEGE_TANK_COMMANDER, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_SIEGE_TANK_COMMANDER*100, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Gossip Select - Start Script"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 0, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 21, 10, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Boss Emote 1"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 1, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 66, 0, 0, 0, 0, 0, 0, 9, @NPC_HIGHBANK_SIEGE_TANK, 0, 10, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Face Highbank Siege Tank"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, @NPC_BELEAGURERED_ENGINEER, 0, 20, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Set Data 1 1 Beleagurered Engineer"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 3, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 12, @NPC_AXEBITE_GRUNT, 4, 120000, 0, 1, 0, 21, 20, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Summon Axebite Grunt"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_AXEBITE_GRUNT, 4, 120000, 0, 1, 0, 21, 20, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Summon Axebite Grunt"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 5, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 12, @NPC_AXEBITE_GRUNT, 4, 120000, 0, 1, 0, 21, 20, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Summon Axebite Grunt"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_AXEBITE_GRUNT, 4, 120000, 0, 1, 0, 21, 20, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Summon Axebite Grunt"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 7, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 12, @NPC_AXEBITE_GRUNT, 4, 120000, 0, 1, 0, 21, 20, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Summon Axebite Grunt"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 8, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 21, 10, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Say Line 2"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 9, 0, 0, 0, 100, 0, 10000, 10000, 0, 0, 1, 3, 0, 0, 0, 0, 0, 21, 10, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Boss Emote 3"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 10, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 1, 2, 0, 0, 0, 0, 9, @NPC_BELEAGURERED_ENGINEER, 0, 20, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Set Data 1 2 Beleagurered Engineer"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 11, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 21, 10, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Say Line 4"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 12, 0, 0, 0, 100, 0, 0, 0, 0, 0, 33, @KILL_CREDIT_2, 0, 0, 0, 0, 0, 21, 10, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - KC 2"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 13, 0, 0, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, @NPC_HIGHBANK_SIEGE_TANK, 0, 20, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Set Data 1 1 Siege Tank"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 14, 0, 0, 0, 100, 0, 0, 0, 0, 0, 29, 20, 0, @NPC_HIGHBANK_SIEGE_TANK, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Follow 20 yards"),
(@NPC_SIEGE_TANK_COMMANDER*100, 9, 15, 0, 0, 0, 100, 0, 0, 0, 0, 0, 41, 7000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Siege Tank Commander - On Script - Delayed Despawn"),
(@NPC_BELEAGURERED_ENGINEER, 0, 0, 0, 38, 0, 100, 0, 1, 1, 0, 0, 5, 233, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Beleagurered Engineer - On Data set 1 1 - Set Emote Work"),
(@NPC_BELEAGURERED_ENGINEER, 0, 1, 2, 38, 0, 100, 0, 1, 2, 0, 0, 5, 30, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Beleagurered Engineer - On Data set 1 2 - Remove Emote"),
(@NPC_BELEAGURERED_ENGINEER, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 46, 10, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Beleagurered Engineer - On Data set 1 2 - Move Forward 10 yards"),
(@NPC_BELEAGURERED_ENGINEER, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 7000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Beleagurered Engineer - On Data set 1 2 - Delayed Despawn"),
(@NPC_HIGHBANK_SIEGE_TANK, 0, 0, 1, 38, 0, 100, 0, 1, 1, 0, 0, 28, @SPELL_FEIGN_DEATH, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Highbank Siege Tank - On Data set 1 1 - Remove Aura Feign Death"),
(@NPC_HIGHBANK_SIEGE_TANK, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 94, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Highbank Siege Tank - On Data set 1 1 - Remove Dynamic Flag Dead"),
(@NPC_HIGHBANK_SIEGE_TANK, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 46, 60, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Highbank Siege Tank - On Data set 1 1 - Move Forward 60 yards"),
(@NPC_HIGHBANK_SIEGE_TANK, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 20000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Highbank Siege Tank - On Data set 1 1 - Delayed Despawn"),
(@NPC_AXEBITE_GRUNT, 0, 0, 0, 0, 0, 100, 0, 7000, 8000, 15000, 18000, 11, @SPELL_SLAM, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Axebite Grunt - IC - Cast Slam"),
(@NPC_AXEBITE_GRUNT, 0, 1, 0, 2, 0, 100, 1, 0, 30, 0, 0, 11, @SPELL_ENRAGE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Axebite Grunt - At 30% HP - Cast Enrage");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_SIEGE_TANK_COMMANDER, @NPC_FARGO_FLINTLOCKE_PHASE_2);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_SIEGE_TANK_COMMANDER, 0, 0, "Aye, protect the tank while the boys make repairs! I'll try to get her moving again...", 12, 0, 100, 0, 0, 0, "Siege Tank Commander"),
(@NPC_SIEGE_TANK_COMMANDER, 1, 0, "Defend the Siege Tank!", 41, 0, 100, 0, 0, 0, "Siege Tank Commander"),
(@NPC_SIEGE_TANK_COMMANDER, 2, 0, "Ahh, blast it. C'mon, c'mon already!", 12, 0, 100, 0, 0, 0, "Siege Tank Commander"),
(@NPC_SIEGE_TANK_COMMANDER, 3, 0, "Success! The Siege Tank is able to retreat.", 41, 0, 100, 0, 0, 0, "Siege Tank Commander"),
(@NPC_SIEGE_TANK_COMMANDER, 4, 0, "There! We got it! Let's get 'er outta here.", 12, 0, 100, 0, 0, 0, "Siege Tank Commander"),
(@NPC_FARGO_FLINTLOCKE_PHASE_2, 0, 0, "Can we fire some more cannons? I dunnae think we're firin' nearly enough cannons.", 12, 0, 100, 0, 0, 0, "Fargo Flintlocke"),
(@NPC_FARGO_FLINTLOCKE_PHASE_2, 1, 0, "More artillery... more! I never liked peninsulas.", 12, 0, 100, 0, 0, 0, "Fargo Flintlocke"),
(@NPC_FARGO_FLINTLOCKE_PHASE_2, 2, 0, "So long as we're sendin' troops up the beach, we should double-up the artillery-fire. You know, to help.", 12, 0, 100, 0, 0, 0, "Fargo Flintlocke"),
(@NPC_FARGO_FLINTLOCKE_PHASE_2, 3, 0, "Thas'it! Pulverize the beach! Leave nuthin' but ... sand.", 12, 0, 100, 0, 0, 0, "Fargo Flintlocke");
DELETE FROM `gossip_menu_option` WHERE `menu_id` = @GOSSIP_SIEGE_TANK_CONTROLLER;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES
(@GOSSIP_SIEGE_TANK_CONTROLLER, 0, "Here are some spare parts. I'll cover you while you make repairs!", 1, 1);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = @GOSSIP_SIEGE_TANK_CONTROLLER;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, @GOSSIP_SIEGE_TANK_CONTROLLER, 0, 0, 0, 9, 0, @QUEST_SIEGE_TANK_RESCUE, 0, 0, 0, 0, "", "Show gossip on quest");
DELETE FROM `creature_template_aura` WHERE `entry` = @NPC_HIGHBANK_SIEGE_TANK;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_HIGHBANK_SIEGE_TANK, @SPELL_FEIGN_DEATH);

-- WIP [SQL] [Blue's report] Quests - Scouting the Shore [A, H] scripted
SET @OGUID := 22;
UPDATE `gameobject_template` SET `flags` = 32, `WDBVerified` = 15595 WHERE `entry` IN (205356, 205357, 205355);
DELETE FROM `gameobject` WHERE `id` IN (205356, 205357, 205355);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@OGUID+0, 205356, 0, 1, 1, -4447.26, -6519.05, 13.0676, 0.0698118, 0, 0, 0.0348988, 0.999391, 300, 255, 1),
(@OGUID+1, 205356, 0, 1, 1, -4449.34, -6519.23, 13.0591, -3.05432, 0, 0, -0.999048, 0.0436191, 300, 255, 1),
(@OGUID+2, 205357, 0, 1, 1, -4448.18, -6519.12, 4.63514, 0.122173, 0, 0, 0.0610485, 0.998135, 300, 255, 1),
(@OGUID+3, 205355, 0, 1, 1, -4448.64, -6519.23, 10.9977, -3.08921, 0, 0, -0.999657, 0.0262017, 300, 255, 1),
(@OGUID+4, 205355, 0, 1, 1, -4447.87, -6519.13, 10.9683, 0.0698118, 0, 0, 0.0348988, 0.999391, 300, 255, 1);
UPDATE `quest_template` SET `SpecialFlags` = `SpecialFlags`|2 WHERE `Id` IN (27341, 27610);
-- custom
DELETE FROM `creature_template` WHERE `entry` = 341767;
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `modelid1`, `modelid2`, `modelid3`, `modelid4`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction_A`, `faction_H`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `rank`, `mindmg`, `maxdmg`, `dmgschool`, `attackpower`, `dmg_multiplier`, `baseattacktime`, `rangeattacktime`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `trainer_type`, `trainer_class`, `trainer_race`, `minrangedmg`, `maxrangedmg`, `rangedattackpower`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `resistance1`, `resistance2`, `resistance3`, `resistance4`, `resistance5`, `resistance6`, `spell1`, `spell2`, `spell3`, `spell4`, `spell5`, `spell6`, `spell7`, `spell8`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `InhabitType`, `HoverHeight`, `Health_mod`, `Mana_mod`, `Armor_mod`, `RacialLeader`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `movementId`, `RegenHealth`, `mechanic_immune_mask`, `flags_extra`, `ScriptName`, `WDBVerified`) VALUES
(341767, 0, 0, 0, 0, 0, 1126, 15880, 0, 0, 'Scouting bunny', '', '', 0, 1, 1, 0, 35, 35, 0, 1, 1.14286, 1, 0, 0, 0, 0, 0, 1, 2000, 2000, 1, 33555200, 2048, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 0, 3, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 15595);
DELETE FROM `creature_template_aura` WHERE `entry` = 341767;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(341767, 64573),
(341767, 52855);
DELETE FROM `creature_template_bytes` WHERE `entry` = 341767;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(341767, 0, 65536);
DELETE FROM `creature` WHERE `id` = 341767;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+53, 341767, 0, 1, 1, 0, 0, -4441.97, -6509.06, 12.49, 0.226557, 120, 0, 0, 42, 0, 0, 0, 0, 0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 341767 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(341767, 0, 0, 0, 1, 0, 100, 0, 1000, 1000, 60000, 60000, 15, 27341, 0, 0, 0, 0, 0, 21, 30, 0, 0, 0, 0, 0, 0, "Nepenthe-Scouting Bunny - Quest Complete"),
(341767, 0, 1, 0, 1, 0, 100, 0, 1000, 1000, 60000, 60000, 15, 27610, 0, 0, 0, 0, 0, 21, 30, 0, 0, 0, 0, 0, 0, "Nepenthe-Scouting Bunny - Quest Complete");

-- [SQL] [Blue's report] Quests - Wings Over Highbank scripted
UPDATE `creature_template` SET `faction_A` = 694, `faction_H` = 694, `gossip_menu_id` = @GOSSIP_THORDUN_HAMMERBLOW, `npcflag` = 3, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_THORDUN_HAMMERBLOW;
UPDATE `creature_template` SET `minlevel` = 84, `maxlevel` = 84, `exp` = 3, `faction_A` = 694, `faction_H` = 694, `speed_run` = 1.38571, `baseattacktime` = 2000, `unit_flags` = 768, `WDBVerified` = 15595 WHERE `entry` = @NPC_LIGHTNING;
UPDATE `creature_template` SET `minlevel` = 84, `maxlevel` = 84, `exp` = 3, `faction_A` = 694, `faction_H` = 694, `speed_run` = 1.38571, `baseattacktime` = 2000, `unit_flags` = 520, `VehicleId` = 1146, `WDBVerified` = 15595 WHERE `entry` = @NPC_LIGHTNING_VEHICLE;
DELETE FROM `gossip_menu` WHERE `entry` = @GOSSIP_THORDUN_HAMMERBLOW;
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(@GOSSIP_THORDUN_HAMMERBLOW, 16897),
(@GOSSIP_THORDUN_HAMMERBLOW, 16898),
(@GOSSIP_THORDUN_HAMMERBLOW, 16899);
DELETE FROM `npc_text` WHERE `ID` IN (16897, 16898, 16899);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `lang0`, `prob0`, `em0_0`, `em0_1`, `em0_2`, `em0_3`, `em0_4`, `em0_5`, `text1_0`, `text1_1`, `lang1`, `prob1`, `em1_0`, `em1_1`, `em1_2`, `em1_3`, `em1_4`, `em1_5`, `text2_0`, `text2_1`, `lang2`, `prob2`, `em2_0`, `em2_1`, `em2_2`, `em2_3`, `em2_4`, `em2_5`, `text3_0`, `text3_1`, `lang3`, `prob3`, `em3_0`, `em3_1`, `em3_2`, `em3_3`, `em3_4`, `em3_5`, `text4_0`, `text4_1`, `lang4`, `prob4`, `em4_0`, `em4_1`, `em4_2`, `em4_3`, `em4_4`, `em4_5`, `text5_0`, `text5_1`, `lang5`, `prob5`, `em5_0`, `em5_1`, `em5_2`, `em5_3`, `em5_4`, `em5_5`, `text6_0`, `text6_1`, `lang6`, `prob6`, `em6_0`, `em6_1`, `em6_2`, `em6_3`, `em6_4`, `em6_5`, `text7_0`, `text7_1`, `lang7`, `prob7`, `em7_0`, `em7_1`, `em7_2`, `em7_3`, `em7_4`, `em7_5`, `WDBVerified`) VALUES
(16897, "My bird! Lightning - they shot her! Those filthy beasts shot her from the sky!",'','0','1','0','5','0','15','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
(16898, "Poor Lightning. She's gonna need some time to recouperate.",'','0','1','0','274','0','1','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595'),
(16899, "Well then. Ready to fly?",'','0','1','0','6','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','','','0','0','0','0','0','0','0','0','15595');
DELETE FROM `gossip_menu_option` WHERE `menu_id` = @GOSSIP_THORDUN_HAMMERBLOW;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(@GOSSIP_THORDUN_HAMMERBLOW, 0, 0, "I'm ready. Let's go!", 1, 0, 0, 0, 0, 0, "");
DELETE FROM `creature` WHERE `id` IN (@NPC_THORDUN_HAMMERBLOW, @NPC_LIGHTNING, @NPC_LIGHTNING_VEHICLE);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
(6398905, @NPC_THORDUN_HAMMERBLOW, 0, 1, 1, 0, 1, -4901.62, -6606.95, 19.038, 0.151, 120, 0, 0, 96744, 0, 0, 0, 0, 0, 5140),
(6398904, @NPC_THORDUN_HAMMERBLOW, 0, 1, 1, 0, 1, -4542.86, -6019.91, 29.223, 4.608, 120, 0, 0, 96744, 0, 0, 0, 0, 0, 5425),
(@CGUID+54, @NPC_LIGHTNING, 0, 1, 1, 0, 0, -4471.71, -6003.69, 28.2767, 5.09636, 120, 3, 0, 44679, 0, 1, 0, 0, 0, 0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_THORDUN_HAMMERBLOW AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_THORDUN_HAMMERBLOW, 0, 0, 0, 19, 0, 100, 0, @QUEST_WINGS_OVER_HIGHBANK, 0, 0, 0, 33, @KILL_CREDIT_WINGS_OVER_HIGHBANK, 0, 0, 0, 0, 0, 21, 10, 0, 0, 0, 0, 0, 0, "Nepenthe-Thordun Hammerblow - On Quest Accept - KC");
DELETE FROM `creature_text` WHERE `entry` = @NPC_THORDUN_HAMMERBLOW;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_THORDUN_HAMMERBLOW, 0, 0, "Hop aboard, $N. Let's move!", 12, 0, 100, 0, 0, 0, "Thordun Hammerblow"),
(@NPC_THORDUN_HAMMERBLOW, 1, 0, "I hope you Alliance are here to give them Dragonmaw Orcs a good thumpin'.", 12, 0, 100, 0, 0, 0, "Thordun Hammerblow"),
(@NPC_THORDUN_HAMMERBLOW, 2, 0, "Stuff me like a haggis! Kurdran Wildhammer - in the flesh. He lives!", 12, 0, 100, 0, 0, 0, "Thordun Hammerblow"),
(@NPC_THORDUN_HAMMERBLOW, 3, 0, "You've got quite the setup here, friend. Come with me while I find out who's in charge.", 12, 0, 100, 0, 0, 0, "Thordun Hammerblow");
DELETE FROM `creature_template_aura` WHERE `entry` IN (@NPC_THORDUN_HAMMERBLOW, @NPC_LIGHTNING, @NPC_LIGHTNING_VEHICLE);
-- INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
-- (@NPC_THORDUN_HAMMERBLOW, @SPELL_GENERIC_QUEST_INVISIBILITY_1),
-- (@NPC_LIGHTNING, @SPELL_GENERIC_QUEST_INVISIBILITY_1),
-- (@NPC_LIGHTNING, @SPELL_PERMANENT_FEIGN_DEATH);
DELETE FROM `spell_area` WHERE `spell` = @SPELL_SEE_THORDUN_IN_THE_SHORES AND `quest_start` = @QUEST_WINGS_OVER_HIGHBANK;
DELETE FROM `spell_area` WHERE `spell` = @SPELL_SEE_THORDUN_IN_HIGHBANK AND `quest_start` = @QUEST_ANY_PORTAL_IN_A_STORM;
-- INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
-- (@SPELL_SEE_THORDUN_IN_THE_SHORES, @AREA_TWILIGHT_SHORE, @QUEST_WINGS_OVER_HIGHBANK, @QUEST_WINGS_OVER_HIGHBANK, 0, 0, 2, 1, 66, 11),
-- (@SPELL_SEE_THORDUN_IN_HIGHBANK, @AREA_THE_HIGHBANK, @QUEST_ANY_PORTAL_IN_A_STORM, 0, 0, 0, 2, 1, 66, 11);

-- [SQL] [Blue's report] Quests - Siren's Song scripted
UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @NPC_EPHRAM_HARDSTONE;
UPDATE `creature_template` SET `faction_A` = 14, `faction_H` = 14, `minlevel` = 84, `maxlevel` = 84, `AIName` = "SmartAI" WHERE `entry` = @NPC_OPHELIA;
DELETE FROM `creature` WHERE `id` = @NPC_EPHRAM_HARDSTONE;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+55, @NPC_EPHRAM_HARDSTONE, 0, 1, 1, 0, 0, -4965.03, -6441.64, 1.1721, 6.02541, 120, 0, 0, 38698, 0, 0, 0, 0, 0);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_EPHRAM_HARDSTONE, @NPC_OPHELIA) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_EPHRAM_HARDSTONE, 0, 0, 0, 19, 0, 100, 0, @QUEST_SIRENS_SONG, 0, 0, 0, 12, @NPC_OPHELIA, 6, 120000, 0, 0, 0, 8, 0, 0, 0, -4984.53, -6449.40, 0.62, 0.27, "Nepenthe-Ephram Hardstone - On Quest Accept - Summon Ophelia"),
(@NPC_OPHELIA, 0, 0, 0, 6, 0, 100, 0, 0, 0, 0, 0, 15, @QUEST_SIRENS_SONG, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ephram Hardstone - On Death - Quest Complete");
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 0, `RequiredNpcOrGoCount1` = 0, `SpecialFlags` = `SpecialFlags`|2 WHERE `Id` = @QUEST_SIRENS_SONG;
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_EPHRAM_HARDSTONE, @NPC_OPHELIA);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_EPHRAM_HARDSTONE, 0, 0, "Avert yer eyes! Don't look at her!", 12, 0, 100, 0, 0, 0, "Ephram Hardstone"),
(@NPC_EPHRAM_HARDSTONE, 1, 0, "Don't listen to her voice!", 12, 0, 100, 0, 0, 0, "Ephram Hardstone"),
(@NPC_EPHRAM_HARDSTONE, 2, 0, "Don't look at her... ruby red... soft... sensual lips! Oh...", 12, 0, 100, 0, 0, 0, "Ephram Hardstone"),
(@NPC_EPHRAM_HARDSTONE, 3, 0, "Eh - what? Who? What's going on?", 12, 0, 100, 0, 0, 0, "Ephram Hardstone"),
(@NPC_EPHRAM_HARDSTONE, 4, 0, "Here she comes. Oh, foul temptress of the sea...", 12, 0, 100, 0, 0, 0, "Ephram Hardstone"),
(@NPC_EPHRAM_HARDSTONE, 5, 0, "Hold fast, $c. This is for yer own protection.", 12, 0, 100, 0, 0, 0, "Ephram Hardstone"),
(@NPC_EPHRAM_HARDSTONE, 6, 0, "There! She reveals herself. Attack!", 12, 0, 100, 0, 0, 0, "Ephram Hardstone"),
(@NPC_OPHELIA, 0, 0, "You, too, shall serve!", 12, 0, 100, 0, 0, 0, "Ophelia");

-- /script PlaySoundFile("Sound\\Music\\cataclysm\\MUS_SirenQuest_EU01.mp3")

-- [SQL] [Blue's report] Quests - The Perfect Poultice fixed
-- [SQL] [Blue's report] [14556] Npcs - Talaa spawned
DELETE FROM `creature` WHERE `id` = @NPC_TALAA;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(6398789, @NPC_TALAA, 0, 1, @PHASE_CHAPTER_I, 0, 1, -4890.49, -6623.78, 10.891, 5.548, 120, 0, 0, 46, 0, 0, 0, 0, 0);
DELETE FROM `gameobject_loot_template` WHERE `entry` = 204880 AND `item` = 60337;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(204880, 60337, -100, 1, 0, 1, 1);
UPDATE `gameobject_template` SET `flags` = 4, `WDBVerified` = 15595 WHERE `entry` = 204880;
DELETE FROM `gameobject` WHERE `id` = 204880;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(163360, 204880, 0, 1, 1, -3711.81, -5947.37, 7.94538, 0, 0, 0, 0, 1, 300, 100, 1),
(163363, 204880, 0, 1, 1, -3763.44, -5890.69, 7.66639, 0, 0, 0, 0, 1, 300, 100, 1),
(163364, 204880, 0, 1, 1, -3765.97, -5919.71, 8.98937, 0, 0, 0, 0, 1, 300, 100, 1),
(163365, 204880, 0, 1, 1, -3745.94, -5951.33, 8.30742, 0, 0, 0, 0, 1, 300, 100, 1),
(163372, 204880, 0, 1, 1, -3792.05, -5973.64, 7.75324, -3.01943, 0, 0, -0.998135, 0.0610516, 300, 100, 1),
(163373, 204880, 0, 1, 1, -3761.45, -5974.77, 7.64287, -1.25664, 0, 0, -0.587785, 0.809017, 300, 100, 1),
(163376, 204880, 0, 1, 1, -3790.26, -5902.65, 7.37366, 0, 0, 0, 0, 1, 300, 100, 1),
(163380, 204880, 0, 1, 1, -3843.24, -6020.54, 7.28911, 1.27409, 0, 0, 0.594822, 0.803858, 300, 100, 1),
(163381, 204880, 0, 1, 1, -3778.2, -5999.14, 7.54342, 0, 0, 0, 0, 1, 300, 100, 1),
(163382, 204880, 0, 1, 1, -3823.46, -5959, 7.01463, 0, 0, 0, 0, 1, 300, 100, 1),
(163383, 204880, 0, 1, 1, -3804.29, -5991.78, 7.06689, 0, 0, 0, 0, 1, 300, 100, 1),
(163384, 204880, 0, 1, 1, -3794.94, -5955, 7.5273, 0, 0, 0, 0, 1, 300, 100, 1),
(163385, 204880, 0, 1, 1, -3769.9, -6026.18, 7.71173, 0, 0, 0, 0, 1, 300, 100, 1),
(163389, 204880, 0, 1, 1, -3932.09, -6137.45, 7.57419, 0, 0, 0, 0, 1, 300, 100, 1),
(163390, 204880, 0, 1, 1, -3910.98, -6087.73, 6.72601, 1.25664, 0, 0, 0.587785, 0.809017, 300, 100, 1),
(163391, 204880, 0, 1, 1, -3884.24, -6093.25, 6.85572, -1.0472, 0, 0, -0.5, 0.866025, 300, 100, 1),
(163392, 204880, 0, 1, 1, -3926.92, -6100.15, 7.5453, 0, 0, 0, 0, 1, 300, 100, 1),
(163393, 204880, 0, 1, 1, -3805.4, -6034.4, 7.55444, 0, 0, 0, 0, 1, 300, 100, 1),
(163394, 204880, 0, 1, 1, -3902.03, -6068.01, 7.13784, -1.8675, 0, 0, -0.803857, 0.594823, 300, 100, 1),
(163395, 204880, 0, 1, 1, -3849.67, -6074.65, 7.65498, 0, 0, 0, 0, 1, 300, 100, 1),
(163413, 204880, 0, 1, 1, -3806.17, -5924.15, 7.29698, 0, 0, 0, 0, 1, 300, 100, 1),
(163415, 204880, 0, 1, 1, -3872.09, -5976.26, 7.30709, -2.56563, 0, 0, -0.958819, 0.284016, 300, 100, 1),
(163416, 204880, 0, 1, 1, -3852.7, -5965.57, 7.31531, 0, 0, 0, 0, 1, 300, 100, 1),
(163418, 204880, 0, 1, 1, -3827.92, -5930.88, 7.37057, 0, 0, 0, 0, 1, 300, 100, 1),
(163420, 204880, 0, 1, 1, -3956.8, -6044.18, 7.28052, -2.9845, 0, 0, -0.996917, 0.0784662, 300, 100, 1),
(163421, 204880, 0, 1, 1, -3895.78, -5995.23, 7.62954, 1.27409, 0, 0, 0.594822, 0.803858, 300, 100, 1),
(163423, 204880, 0, 1, 1, -3943.47, -6027.71, 7.25165, 0, 0, 0, 0, 1, 300, 100, 1),
(163424, 204880, 0, 1, 1, -3907.48, -6138.81, 7.38442, -2.28638, 0, 0, -0.909961, 0.414694, 300, 100, 1),
(163425, 204880, 0, 1, 1, -3805.42, -6061.66, 7.52249, 2.72272, 0, 0, 0.978148, 0.207912, 300, 100, 1),
(163426, 204880, 0, 1, 1, -3879.44, -6033.44, 7.23747, 0, 0, 0, 0, 1, 300, 100, 1),
(163427, 204880, 0, 1, 1, -3824.62, -6081.08, 7.49628, 2.33874, 0, 0, 0.920505, 0.390732, 300, 100, 1),
(163428, 204880, 0, 1, 1, -3743.47, -5970.58, 7.51864, -1.65806, 0, 0, -0.737277, 0.675591, 300, 100, 1),
(163429, 204880, 0, 1, 1, -3732.31, -5981.28, 7.55229, -2.9845, 0, 0, -0.996917, 0.0784662, 300, 100, 1),
(163430, 204880, 0, 1, 1, -3706.54, -5922.77, 7.51977, 1.55334, 0, 0, 0.700909, 0.713251, 300, 100, 1),
(163458, 204880, 0, 1, 1, -3732.31, -5832.65, 8.09481, 0, 0, 0, 0, 1, 300, 100, 1),
(163481, 204880, 0, 1, 1, -3911.9, -5969.57, 7.8112, -1.5708, 0, 0, -0.707107, 0.707107, 300, 100, 1);

-- [SQL] [Blue's report] Quests - Any Portal in a Storm scripted
DELETE FROM `spell_area` WHERE `spell` = @SPELL_SEE_PORTAL_IN_HIGHBANK AND `quest_start` = @QUEST_ANY_PORTAL_IN_A_STORM;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(@SPELL_SEE_PORTAL_IN_HIGHBANK, @AREA_THE_HIGHBANK, @QUEST_ANY_PORTAL_IN_A_STORM, 0, 0, 0, 2, 1, 64, 11);
-- [SQL] [Dino's report] Quests - Muddied Waters scripted
UPDATE `creature_template` SET `minlevel` = 84, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `unit_flags` = 32768, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_MUDDIED_WATER_ELEMENTAL;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_MUDDIED_WATER_ELEMENTAL AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_MUDDIED_WATER_ELEMENTAL, 0, 0, 0, 0, 0, 100, 0, 6000, 9000, 11000, 15000, 11, 32011, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Muddied Water Elemental - IC - Cast Water Bolt"),
(@NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 0, 0, 0, 100, 0, 12000, 16000, 24000, 29000, 11, 39207, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Muddied Water Elemental - IC - Cast Water Spout");
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = -60 WHERE `item` = 60333;
DELETE FROM `creature` WHERE `id` = @NPC_MUDDIED_WATER_ELEMENTAL;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(196244, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3796.81, -5999.61, 7.33623, 2.00886, 300, 5, 0, 70946, 0, 1, 0, 0, 0),
(196245, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3765.41, -5975.75, 7.86885, 5.13053, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196246, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3849.31, -5982.13, 8.20747, 0.785398, 300, 5, 0, 70946, 0, 1, 0, 0, 0),
(196247, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3839.84, -6118.02, 9.84158, 0.951698, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196248, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3762.09, -6049.21, 9.49384, 4.82443, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196249, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3915, -6134.83, 6.78241, 4.93509, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196250, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3928.13, -6166.53, 8.65741, 1.69224, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196251, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3841.32, -6079.06, 6.77795, 0.245424, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196252, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3908.9, -6079.04, 7.24849, 6.17665, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196253, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3841.02, -6079.56, 6.77795, -0.273501, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196254, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3777.15, -6028.96, 8.57012, 0.520172, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196255, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3887.75, -6115.74, 8.34359, 4.70067, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196256, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3913.93, -6050.59, 9.67653, 2.12759, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196265, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3821.99, -5945.84, 7.51477, 3.77312, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196266, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3780.73, -5911.19, 7.76291, 1.5708, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196267, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3883.72, -5983.22, 7.73278, 5.48186, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196268, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3763.7, -5893.21, 8.04215, 4.29853, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196269, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3730.22, -5955.48, 7.61885, 2.08804, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196270, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3706.77, -5922.4, 7.54915, 3.52671, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196271, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3840.85, -5942.07, 8.60239, 1.67495, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196272, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3867.25, -6140.25, 9.84668, 0.621197, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196273, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3937.8, -5996.92, 9.91658, 1.30397, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196274, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3937.17, -5987, 8.05149, 2.29805, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196275, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3867.08, -6030.65, 8.53611, 1.09691, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196276, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3853.5, -6029.68, 8.25495, 5.00212, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196277, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3914.96, -5972.73, 7.93619, 2.90313, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196278, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3756.19, -5985.35, 7.61885, 1.71989, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196279, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3903.98, -6061, 7.55153, 1.35263, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196280, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3755.75, -5988.31, 7.59788, 3.45575, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196281, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3908.74, -6144.1, 7.28241, 0.241977, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196282, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3799.02, -5908.62, 7.27994, 3.45575, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196283, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3918.49, -6007.04, 7.80519, 1.37395, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196284, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3829.68, -6068.21, 7.61531, 3.45575, 300, 3, 0, 70946, 0, 1, 0, 0, 0),
(196343, @NPC_MUDDIED_WATER_ELEMENTAL, 0, 1, 1|@PHASE_CHAPTER_I|@PHASE_CHAPTER_II, 5489, 0, -3758.46, -6039.9, 9.61884, 5.26817, 300, 3, 0, 70946, 0, 1, 0, 0, 0);
/*DELETE FROM `creature_template_aura` WHERE `entry` = @NPC_HIGHBANK_PORTAL_TO_STORMWIND;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_HIGHBANK_PORTAL_TO_STORMWIND, @SPELL_PORTAL_TO_STORMWIND_VISUAL),
(@NPC_HIGHBANK_PORTAL_TO_STORMWIND, @SPELL_QUEST_INVISIBILITY_2);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = @NPC_HIGHBANK_PORTAL_TO_STORMWIND;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(@NPC_HIGHBANK_PORTAL_TO_STORMWIND, @SPELL_HIGHBANK_PORTAL_TO_STORMWIND, 3, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = @NPC_HIGHBANK_PORTAL_TO_STORMWIND;
DELETE FROM `gameobject` WHERE `id` IN (@GO_DRAGONMAW_PORTAL_TO_ORGRIMMAR_CHAPTER_II, @GO_DRAGONMAW_PORTAL_TO_ORGRIMMAR_DEFAULT);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(163332, @GO_DRAGONMAW_PORTAL_TO_ORGRIMMAR_DEFAULT, 0, 1, 1, -4038.4, -6314.7, 38.7043, -0.715584, 0, 0, -0.350207, 0.936672, 120, 255, 1),
(27, @GO_DRAGONMAW_PORTAL_TO_ORGRIMMAR_CHAPTER_II, 0, 1, @PHASE_CHAPTER_II, -4050.35, -6322.48, 38.1723, -1.23918, 0, 0, -0.580703, 0.814116, 120, 255, 1);*/

DELETE FROM `spell_target_position` WHERE `id` IN (89412, 93390, @SPELL_DRAGONMAW_PORTAL_TO_ORGRIMMAR, @SPELL_ORGRIMMAR_PORTAL_TO_DRAGONMAW, @SPELL_HIGHBANK_PORTAL_TO_STORMWIND, @SPELL_STORMWIND_PORTAL_TO_HIGHBANK);
INSERT INTO `spell_target_position` (`id`, `effIndex`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(89412, 0, 0, -3621.49, -4835.53, 83.9797, 4.73351),
(93390, 0, 0, -4947.77, -6707.57, 14.637, 5.34462),
(@SPELL_DRAGONMAW_PORTAL_TO_ORGRIMMAR, 0, 1, 2047.33, -4378.39, 99.0858, 3.94416),
(@SPELL_ORGRIMMAR_PORTAL_TO_DRAGONMAW, 0, 0, -4032.79, -6318.53, 38.6954, 4.57901),
(@SPELL_HIGHBANK_PORTAL_TO_STORMWIND, 0, 0, -8190.56, 416.829, 116.856, 2.61616),
(@SPELL_STORMWIND_PORTAL_TO_HIGHBANK, 0, 0, -4890.07, -6626.74, 10.2846, 5.41154);