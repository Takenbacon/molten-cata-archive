-- [SQL] [10563] Quests - Those That Couldn't Let Go scripted
SET @NPC_WITHDRAWN_SOUL := 45166;
SET @SPELL_HOLY_THURIBLE := 84375;
SET @SPELL_SPIRIT_BURST := 85424;
DELETE FROM `creature` WHERE `id` = @NPC_WITHDRAWN_SOUL;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(209983, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1020.39, -1666.83, 65.5106, 5.41075, 120, 5, 0, 1, 0, 1, 0, 0, 0),
(209984, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1054.11, -1664.02, 61.9675, 2.90271, 120, 5, 0, 1, 0, 1, 0, 0, 0),
(209985, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1021.47, -1682.02, 64.6726, 6.13993, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(209987, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1082.88, -1704.57, 65.142, 5.83013, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(209989, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1142.9, -1707.07, 62.7489, 4.30905, 120, 5, 0, 1, 0, 1, 0, 0, 0),
(209990, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1164.8, -1717.2, 61.8641, 1.69166, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(210119, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1213.97, -1727.6, 67.6548, 2.65971, 120, 5, 0, 1, 0, 1, 0, 0, 0),
(210121, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1177.46, -1719.77, 62.1664, 2.63601, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(210123, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1150.98, -1721.47, 62.4891, 1.03525, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(210124, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1023.11, -1737.19, 64.3598, 2.66718, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(210125, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1056.1, -1741.75, 63.0937, 1.53985, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(210126, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1025.89, -1703.44, 63.6909, 5.59221, 120, 5, 0, 1, 0, 1, 0, 0, 0),
(210127, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1055.19, -1715.54, 66.8915, 0.339184, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(210128, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1069.18, -1742.3, 63.0558, 1.59944, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(210129, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1061.35, -1749.57, 62.7659, 1.46916, 120, 5, 0, 1, 0, 1, 0, 0, 0),
(210131, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1075.55, -1742.51, 62.7735, 1.66693, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(210132, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1144.2, -1760.73, 61.9601, 2.01304, 120, 5, 0, 1, 0, 1, 0, 0, 0),
(210133, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1083.37, -1746.47, 63.6707, 3.81269, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(210134, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1182.57, -1764.7, 62.8823, 3.91776, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(210135, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1208.98, -1751.32, 63.7414, 5.36623, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(210191, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1186.72, -1770.01, 62.3604, 3.93479, 120, 5, 0, 1, 0, 1, 0, 0, 0),
(210193, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1191.57, -1775.77, 62.0152, 0.653253, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(210197, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1076.02, -1747.38, 62.7515, 4.80852, 120, 5, 0, 1, 0, 1, 0, 0, 0),
(210198, @NPC_WITHDRAWN_SOUL, 0, 1, 1, 0, 0, 1075.36, -1769.99, 63.8852, 3.14345, 120, 0, 0, 1, 0, 0, 0, 0, 0);
UPDATE `creature_template` SET `minlevel` = 35, `speed_walk` = 1.11111, `mindmg` = 47, `maxdmg` = 69, `attackpower` = 17, `baseattacktime` = 2000, `unit_flags` = 32768, `AIName` = "SmartAI", `mechanic_immune_mask` = 8388624, `WDBVerified` = 15595 WHERE `entry` = @NPC_WITHDRAWN_SOUL;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_WITHDRAWN_SOUL;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_WITHDRAWN_SOUL AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_WITHDRAWN_SOUL, 0, 0, 1, 8, 0, 20, 0, @SPELL_HOLY_THURIBLE, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Withdrawn Soul - On Spellhit - Set Phase 1"),
(@NPC_WITHDRAWN_SOUL, 0, 1, 2, 61, 1, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Withdrawn Soul - On Spellhit - Yell Random Line 0"),
(@NPC_WITHDRAWN_SOUL, 0, 2, 0, 61, 1, 100, 0, 0, 0, 0, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Withdrawn Soul - On Spellhit - Set Hostile"),
(@NPC_WITHDRAWN_SOUL, 0, 3, 0, 0, 1, 100, 0, 3000, 7000, 12000, 15000, 11, @SPELL_SPIRIT_BURST, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Withdrawn Soul - On Phase 1 - Cast Spirit Burst"),
(@NPC_WITHDRAWN_SOUL, 0, 4, 5, 8, 0, 80, 0, @SPELL_HOLY_THURIBLE, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Withdrawn Soul - On Spellhit - Set Phase 2"),
(@NPC_WITHDRAWN_SOUL, 0, 5, 6, 61, 2, 100, 0, 0, 0, 0, 0, 33, @NPC_WITHDRAWN_SOUL, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Withdrawn Soul - On Spellhit - KC"),
(@NPC_WITHDRAWN_SOUL, 0, 6, 7, 61, 2, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Withdrawn Soul - On Spellhit - Say Random Line 1"),
(@NPC_WITHDRAWN_SOUL, 0, 7, 0, 61, 2, 100, 0, 0, 0, 0, 0, 41, 3000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Withdrawn Soul - On Spellhit - Despawn");
DELETE FROM `creature_text` WHERE `entry` = @NPC_WITHDRAWN_SOUL;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_WITHDRAWN_SOUL, 0, 0, "Fool!", 14, 0, 100, 0, 0, 0, "Withdrawn Soul"),
(@NPC_WITHDRAWN_SOUL, 0, 1, "Get away from here!", 14, 0, 100, 0, 0, 0, "Withdrawn Soul"),
(@NPC_WITHDRAWN_SOUL, 0, 2, "Who are you? What have you done to me?", 14, 0, 100, 0, 0, 0, "Withdrawn Soul"),
(@NPC_WITHDRAWN_SOUL, 0, 3, "You thoughtless $r! You'll pay for your interference!", 14, 0, 100, 0, 0, 0, "Withdrawn Soul"),
(@NPC_WITHDRAWN_SOUL, 1, 0, "I must be going now...", 12, 0, 100, 0, 0, 0, "Withdrawn Soul"),
(@NPC_WITHDRAWN_SOUL, 1, 1, "I've waited here for too long. Time to say goodbye.", 12, 0, 100, 0, 0, 0, "Withdrawn Soul"),
(@NPC_WITHDRAWN_SOUL, 1, 2, "I... I think I'm ready to leave now.", 12, 0, 100, 0, 0, 0, "Withdrawn Soul"),
(@NPC_WITHDRAWN_SOUL, 1, 3, "Well, I've said my goodbyes. Time to move on.", 12, 0, 100, 0, 0, 0, "Withdrawn Soul");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (@SPELL_HOLY_THURIBLE);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, @SPELL_HOLY_THURIBLE, 0, 0, 31, 1, 3, @NPC_WITHDRAWN_SOUL, 0, 0, 0, 0, "", "Holy Thurible targets Withdrawn Soul");