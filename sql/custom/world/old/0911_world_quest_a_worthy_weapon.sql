-- [SQL] [10946] Quests - A Worthy Weapon scripted
SET @NPC_MAIDEN_OF_DRAK_MAR := 33273;
SET @GO_SPELLFOCUS := 300009;
SET @GO_DRAK_MAR_LILY_PAD := 194239;
SET @GO_BLADE_OF_DRAK_MAR := 194238;
SET @EVENT_SCRIPT_ID := 20990;
SET @OGUID := 6068;
UPDATE `creature_template` SET `InhabitType` = 4, `hoverheight` = 1065353216, `AIName` = "SmartAI", `ScriptName` = "" WHERE `entry` = @NPC_MAIDEN_OF_DRAK_MAR;
DELETE FROM `creature_template_bytes` WHERE `entry` = @NPC_MAIDEN_OF_DRAK_MAR;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(@NPC_MAIDEN_OF_DRAK_MAR, 0, 1); -- sitting
DELETE FROM `event_scripts` WHERE `id` = @EVENT_SCRIPT_ID;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `x`, `y`, `z`, `o`) VALUES
(@EVENT_SCRIPT_ID, 0, 10, @NPC_MAIDEN_OF_DRAK_MAR, 42000, 4602.977, -1600.141, 156.7834, 0.7504916);
UPDATE `gameobject_template` SET `flags` = 32 WHERE `entry` = @GO_DRAK_MAR_LILY_PAD;
UPDATE `gameobject_template` SET `flags` = 4 WHERE `entry` = @GO_BLADE_OF_DRAK_MAR;
DELETE FROM `gameobject` WHERE `id` = @GO_SPELLFOCUS;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@OGUID+0, @GO_SPELLFOCUS, 571, 1, 1, 4606.72, -1606.91, 156.659, 1.62734, 0.0, 0.0, 0.726811, 0.686837, 120, 0, 1),
(@OGUID+1, @GO_SPELLFOCUS, 571, 1, 1, 4596.78, -1606.69, 156.659, 1.5488, 0.0, 0.0, 0.699286, 0.714842, 120, 0, 1),
(@OGUID+2, @GO_SPELLFOCUS, 571, 1, 1, 4597.1, -1594.08, 156.658, 1.53702, 0.0, 0.0, 0.695063, 0.718949, 120, 0, 1),
(@OGUID+3, @GO_SPELLFOCUS, 571, 1, 1, 4608.33, -1592.98, 156.658, 0.162569, 0.0, 0.0, 0.0811951, 0.996698, 120, 0, 1),
(@OGUID+4, @GO_SPELLFOCUS, 571, 1, 1, 4602.78, -1600.05, 156.658, 4.08564, 0.0, 0.0, 0.890651, -0.454688, 120, 0, 1);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_MAIDEN_OF_DRAK_MAR;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_MAIDEN_OF_DRAK_MAR AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_MAIDEN_OF_DRAK_MAR*100 AND `source_type` = 9 AND `id` BETWEEN 0 AND 5;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_MAIDEN_OF_DRAK_MAR, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_MAIDEN_OF_DRAK_MAR*100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Maiden of Drak'Mar - On spawn - Run script"),
(@NPC_MAIDEN_OF_DRAK_MAR*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 50, @GO_DRAK_MAR_LILY_PAD, 42000, 0, 0, 0, 0, 8, 0, 0, 0, 4602.977, -1600.141, 156.7834, 0,  "Nepenthe-Maiden of Drak'Mar - On script - Summon GO Drak'Mar Lily Pad"),
(@NPC_MAIDEN_OF_DRAK_MAR*100, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Maiden of Drak'Mar - On script - Say 0"),
(@NPC_MAIDEN_OF_DRAK_MAR*100, 9, 2, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Maiden of Drak'Mar - On script - Say 1"),
(@NPC_MAIDEN_OF_DRAK_MAR*100, 9, 3, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Maiden of Drak'Mar - On script - Say 2"),
(@NPC_MAIDEN_OF_DRAK_MAR*100, 9, 4, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Maiden of Drak'Mar - On script - Say 3"),
(@NPC_MAIDEN_OF_DRAK_MAR*100, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 50, @GO_BLADE_OF_DRAK_MAR, 20000, 0, 0, 0, 0, 8, 0, 0, 0, 4603.351, -1599.288, 156.8822, 2.234018, "Nepenthe-Maiden of Drak'Mar - On script - Summon GO Blade of Drak'Mar");
DELETE FROM `creature_text` WHERE `entry` = @NPC_MAIDEN_OF_DRAK_MAR AND `groupid` BETWEEN 0 AND 3;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_MAIDEN_OF_DRAK_MAR, 0, 0, "Are those winter hyacinths? For me?", 12, 0, 0, 0, 0, 0, "Maiden of Drak'Mar"),
(@NPC_MAIDEN_OF_DRAK_MAR, 1, 0, "It's been so long since a traveler has come here bearing flowers.", 12, 0, 0, 0, 0, 0, "Maiden of Drak'Mar"),
(@NPC_MAIDEN_OF_DRAK_MAR, 2, 0, "The lake has been too lonely these past years. The travelers stopped coming and evil came to these waters.", 12, 0, 0, 0, 0, 0, "Maiden of Drak'Mar"),
(@NPC_MAIDEN_OF_DRAK_MAR, 3, 0, "Your gift is a rare kindness, traveler. Please take this blade with my gratitude. Long ago, another traveler left it here, but I have little use for it.", 12, 0, 0, 0, 0, 0, "Maiden of Drak'Mar");