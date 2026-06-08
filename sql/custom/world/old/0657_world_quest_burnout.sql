-- [SQL] [Implex' report] [11569] Quests - Burnout scripted
SET @NPC_OIL_GUSHER := 48317;
SET @SPELL_OIL_GEYSER := 89807;
SET @SPELL_THROW_BOMB := 89892;
SET @SPELL_FLAME_GEYSER := 89833;
UPDATE `creature_template` SET `minlevel` = 50, `maxlevel` = 50, `unit_flags` = 33554432, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_OIL_GUSHER;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_OIL_GUSHER AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_OIL_GUSHER, 0, 0, 1, 8, 0, 100, 0, @SPELL_THROW_BOMB, 0, 120000, 120000, 33, @NPC_OIL_GUSHER, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Oil Gusher - On Spellhit - KC"),
(@NPC_OIL_GUSHER, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 28, @SPELL_OIL_GEYSER, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Oil Gusher - On Spellhit - Remove Oil Geyser"),
(@NPC_OIL_GUSHER, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_FLAME_GEYSER, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Oil Gusher - On Spellhit - Cast Flame Geyser"),
(@NPC_OIL_GUSHER, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 15000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Oil Gusher - On Spellhit - Timed Despawn");
DELETE FROM `creature` WHERE `id` = @NPC_OIL_GUSHER;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(40786, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6517.84, -1520.28, 433.911, 4.41568, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40787, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6577.51, -1587.33, 489.656, 1.48353, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40788, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6753.14, -1562.31, 481.061, 1.48353, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40789, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6612.67, -1514.78, 476.4, 1.48353, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40790, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6675.09, -1607.31, 475.729, 3.83972, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40791, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6651.43, -1574.99, 475.604, 5.86431, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40792, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6685.05, -1545.34, 473.328, 1.48353, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40793, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6497.23, -1430.81, 437.23, 2.70526, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40794, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6521.87, -1490.89, 439.104, 5.60251, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40795, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6718.69, -1588.28, 474.979, 5.5676, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40796, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6692.11, -1471.4, 473.796, 5.81195, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40797, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6648.34, -1403.06, 466.73, 1.50098, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40798, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6655, -1455.64, 470.233, 1.48353, 120, 0, 0, 2215, 0, 0, 0, 0, 0),
(40799, @NPC_OIL_GUSHER, 1, 1, 1, 11686, 0, 6552.38, -1453.33, 441.539, 1.48353, 120, 0, 0, 2215, 0, 0, 0, 0, 0);
DELETE FROM `creature_template_aura` WHERE `entry` = @NPC_OIL_GUSHER;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_OIL_GUSHER, @SPELL_OIL_GEYSER);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = @SPELL_THROW_BOMB;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 0, @SPELL_THROW_BOMB, 0, 0, 31, 1, 3, @NPC_OIL_GUSHER, 0, 0, 0, "", "Throw Bomb targets Oil Gusher");