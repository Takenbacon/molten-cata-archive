-- [SQL] [Implex' report] [11952] Npcs - Thomas Miller will now have a better script
SET NAMES utf8;
SET @NPC_THOMAS_MILLER := 3518;
SET @CGUID := 255070;
UPDATE `creature_template` SET `speed_walk` = 1, `AIName` = "SmartAI" WHERE `entry` = @NPC_THOMAS_MILLER;
DELETE FROM `creature` WHERE `id` = @NPC_THOMAS_MILLER;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+0, @NPC_THOMAS_MILLER, 0, 1, 1, 0, 1, -8831.81, 543.054, 96.854, 3.51, 120, 0, 0, 656, 0, 2, 0, 0, 0);
DELETE FROM `waypoint_scripts` WHERE `id` BETWEEN 271 AND 274;
DELETE FROM `db_script_string` WHERE `entry` BETWEEN 2000005099 AND 2000005102;
DELETE FROM `waypoint_data` WHERE `id` IN (@CGUID+0, @CGUID+0*10);
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `delay`, `move_flag`, `action`, `action_chance`, `wpguid`) VALUES
(@CGUID+0, 1, -8831.81, 543.054, 96.8538, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 2, -8831.28, 543.109, 96.8344, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 3, -8823.8, 554.302, 95.1343, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 4, -8816.18, 563.58, 94.1516, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 5, -8812.27, 575.284, 94.8673, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 6, -8798.45, 588.131, 97.2749, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 7, -8781.38, 601.002, 97.395, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 8, -8770.7, 609.208, 97.2416, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 9, -8761.96, 617.745, 99.1796, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 10, -8757.63, 628.577, 102.216, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 11, -8759.15, 642.457, 103.654, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 12, -8770.64, 661.869, 103.528, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 13, -8787.04, 680.217, 102.245, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 14, -8804.12, 683.305, 100.683, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 15, -8815.72, 680.448, 98.2183, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 16, -8831.55, 674.228, 98.3358, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 17, -8843.12, 667.22, 97.8051, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 18, -8852.2, 659.229, 96.9603, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 19, -8841.74, 637.862, 95.1661, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 20, -8834.06, 634.756, 94.3203, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 21, -8817.96, 641.332, 94.2293, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 22, -8811.88, 634.469, 94.2293, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 23, -8813.45, 625.373, 94.1306, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 24, -8827.66, 620.367, 94.2332, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 25, -8846.61, 601.6, 92.6069, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 26, -8859.18, 589.015, 92.709, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 27, -8874.99, 572.27, 93.4734, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 28, -8883.26, 572.174, 92.8046, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 29, -8886.9, 579.094, 92.9168, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 30, -8889.38, 585.29, 93.3191, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 31, -8869.45, 596.649, 92.4409, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 32, -8860.44, 601.856, 92.161, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 33, -8847.27, 610.523, 92.6533, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 34, -8837.06, 617.396, 93.0252, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 35, -8834.75, 618.401, 93.3229, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 36, -8827.87, 621.207, 94.1001, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 37, -8809.26, 603.528, 96.2749, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 38, -8806.62, 593.729, 97.1852, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 39, -8820.32, 573.328, 94.1915, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 40, -8830.69, 558.865, 94.8851, 0, 0, 0, 0, 100, 0),
(@CGUID+0, 41, -8834.06, 549.867, 96.194, 0, 0, 0, 0, 100, 0);
DELETE FROM `creature_path` WHERE `guid` IN (@CGUID+0, @CGUID+0*10);
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@CGUID+0, @CGUID+0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_THOMAS_MILLER AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_THOMAS_MILLER, 0, 0, 0, 1, 0, 100, 0, 4000, 9000, 25000, 30000, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thomas Miller - OOC - Say Random Line 0");
DELETE FROM `creature_text` WHERE `entry` = @NPC_THOMAS_MILLER;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_THOMAS_MILLER, 0, 0, "Fresh bread for sale!", 12, 0, 100, 0, 0, 0, "Thomas Miller"),
(@NPC_THOMAS_MILLER, 0, 1, "Freshly baked bread for sale!", 12, 0, 100, 0, 0, 0, "Thomas Miller"),
(@NPC_THOMAS_MILLER, 0, 2, "Rolls, buns and bread. Baked fresh!", 12, 0, 100, 0, 0, 0, "Thomas Miller"),
(@NPC_THOMAS_MILLER, 0, 3, "Warm, wholesome bread!", 12, 0, 100, 0, 0, 0, "Thomas Miller");
DELETE FROM `locales_creature_text` WHERE `entry` = @NPC_THOMAS_MILLER;
INSERT INTO `locales_creature_text` (`entry`, `groupid`, `id`, `text_loc1`, `text_loc2`, `text_loc3`, `text_loc4`, `text_loc5`, `text_loc6`, `text_loc7`, `text_loc8`) VALUES
(@NPC_THOMAS_MILLER, 0, 0, NULL, "Pain frais !", "Frisches Brot zu verkaufen!", NULL, NULL, NULL, NULL, "Свежий хлеб!"),
(@NPC_THOMAS_MILLER, 0, 1, NULL, "Pain frais, tout juste sorti du four !", "Frisch gebackenes Brot zu verkaufen!", NULL, NULL, NULL, NULL, "Свежевыпеченный хлеб!"),
(@NPC_THOMAS_MILLER, 0, 2, NULL, "Brioches, petits pains et miches. Tout frais, sortis du four !", "Brötchen, Kuchen und Brot.", NULL, NULL, NULL, NULL, "Хлеб, батоны, булочки!"),
(@NPC_THOMAS_MILLER, 0, 3, NULL, "Du pain bien chaud, bien nourrissant !", "Warmes, bekömmliches Brot!", NULL, NULL, NULL, NULL, "Горячий, вкусный хлеб!");