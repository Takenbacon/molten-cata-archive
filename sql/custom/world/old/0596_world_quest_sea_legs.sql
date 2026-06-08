-- [SQL] [10828] Quests - Sea Legs fixed
-- [SQL] [9871] Quests - Sea Legs buff will now be active after completing Sea Legs quest
SET @NPC_ERUNAK_STONESPEAKER := 36915;
SET @GO_SALTWATER_STAR := 205989;
SET @GO_CONCH_SHELL := 202560;
SET @SPELL_SEA_LEGS := 73701;
SET @QUEST_SEA_LEGS_ALLIANCE := 24432;
SET @QUEST_SEA_LEGS_HORDE := 25929;
SET @CGUID := 41936;
SET @OGUID := 49501;
UPDATE `creature_template` SET `exp` = 3, `npcflag` = 65671, `WDBVerified` = 15595 WHERE `entry` = @NPC_ERUNAK_STONESPEAKER;
DELETE FROM `creature` WHERE `id` = @NPC_ERUNAK_STONESPEAKER;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@CGUID+0, @NPC_ERUNAK_STONESPEAKER, 0, 1, 1, 0, 1, -4455.17, 3803.01, -81.9119, 1.5541, 90, 0, 0, 30951, 7988, 0, 0, 0, 0);
DELETE FROM `spell_area` WHERE `spell` = @SPELL_SEA_LEGS;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(@SPELL_SEA_LEGS, 4815, @QUEST_SEA_LEGS_ALLIANCE, 0, 1, 64, 0),
(@SPELL_SEA_LEGS, 5144, @QUEST_SEA_LEGS_ALLIANCE, 0, 1, 64, 0),
(@SPELL_SEA_LEGS, 5145, @QUEST_SEA_LEGS_ALLIANCE, 0, 1, 64, 0),
(@SPELL_SEA_LEGS, 5146, @QUEST_SEA_LEGS_ALLIANCE, 0, 1, 64, 0),
(@SPELL_SEA_LEGS, 4815, @QUEST_SEA_LEGS_HORDE, 0, 1, 64, 0),
(@SPELL_SEA_LEGS, 5144, @QUEST_SEA_LEGS_HORDE, 0, 1, 64, 0),
(@SPELL_SEA_LEGS, 5145, @QUEST_SEA_LEGS_HORDE, 0, 1, 64, 0),
(@SPELL_SEA_LEGS, 5146, @QUEST_SEA_LEGS_HORDE, 0, 1, 64, 0);
UPDATE `gameobject_template` SET `flags` = 4, `WDBVerified` = 15595 WHERE `entry` = @GO_SALTWATER_STAR;
UPDATE `gameobject_template` SET `castBarCaption` = "Collecting", `flags` = 4, `size` = 5, `data14` = 19676, `data3` = 0, `WDBVerified` = 15595 WHERE `entry` = @GO_CONCH_SHELL;
DELETE FROM `gameobject` WHERE `id` IN (@GO_SALTWATER_STAR, @GO_CONCH_SHELL);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(@OGUID+0, @GO_SALTWATER_STAR, 0, 1, 1, -4646, 3880.12, -108.762, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+1, @GO_SALTWATER_STAR, 0, 1, 1, -4551.46, 3905.77, -98.7674, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+2, @GO_SALTWATER_STAR, 0, 1, 1, -4624.66, 3999.64, -78.6793, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+3, @GO_SALTWATER_STAR, 0, 1, 1, -4722.08, 3973.41, -101.94, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+4, @GO_SALTWATER_STAR, 0, 1, 1, -4540.74, 3914.15, -93.6901, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+5, @GO_SALTWATER_STAR, 0, 1, 1, -4539.85, 3872.16, -103.771, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+6, @GO_SALTWATER_STAR, 0, 1, 1, -4459.96, 3841.99, -97.6264, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+7, @GO_SALTWATER_STAR, 0, 1, 1, -4499.62, 3855.34, -98.9896, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+8, @GO_SALTWATER_STAR, 0, 1, 1, -4518.83, 3856.12, -101.922, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+9, @GO_SALTWATER_STAR, 0, 1, 1, -4481.16, 3864.7, -96.0523, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+10, @GO_SALTWATER_STAR, 0, 1, 1, -4566.97, 3894.75, -102.267, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+11, @GO_SALTWATER_STAR, 0, 1, 1, -4588.1, 3846.03, -110.034, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+12, @GO_SALTWATER_STAR, 0, 1, 1, -4575.27, 3867.09, -106.873, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+13, @GO_SALTWATER_STAR, 0, 1, 1, -4600.53, 3872.11, -102.768, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+14, @GO_SALTWATER_STAR, 0, 1, 1, -4665.27, 3911.29, -108.368, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+15, @GO_SALTWATER_STAR, 0, 1, 1, -4595.77, 3904.33, -97.8264, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+16, @GO_SALTWATER_STAR, 0, 1, 1, -4612.32, 3875.47, -102.167, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+17, @GO_SALTWATER_STAR, 0, 1, 1, -4555.88, 3926.46, -95.0437, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+18, @GO_SALTWATER_STAR, 0, 1, 1, -4466.39, 3816.24, -103.028, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+19, @GO_SALTWATER_STAR, 0, 1, 1, -4674.36, 3977.31, -99.5274, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+20, @GO_SALTWATER_STAR, 0, 1, 1, -4589.37, 3937.11, -93.7714, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+21, @GO_SALTWATER_STAR, 0, 1, 1, -4530.88, 3813.23, -108.378, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+22, @GO_SALTWATER_STAR, 0, 1, 1, -4491.02, 3827.61, -102.588, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+23, @GO_SALTWATER_STAR, 0, 1, 1, -4571.49, 3967.93, -90.7951, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+24, @GO_SALTWATER_STAR, 0, 1, 1, -4552.48, 3967.82, -89.962, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+25, @GO_SALTWATER_STAR, 0, 1, 1, -4495.3, 3776.38, -109.976, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+26, @GO_SALTWATER_STAR, 0, 1, 1, -4617.09, 3934.5, -98.6797, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+27, @GO_SALTWATER_STAR, 0, 1, 1, -4620.37, 3947.13, -97.9108, 0.59341, 0, 0, 0.292371, 0.956305, 180, 100, 1),
(@OGUID+28, @GO_SALTWATER_STAR, 0, 1, 1, -4490.6, 3803.13, -106.504, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+29, @GO_SALTWATER_STAR, 0, 1, 1, -4522.17, 3794.33, -108.719, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+30, @GO_SALTWATER_STAR, 0, 1, 1, -4522.42, 3768.68, -113.129, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+31, @GO_SALTWATER_STAR, 0, 1, 1, -4554.83, 3947.28, -90.002, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+32, @GO_SALTWATER_STAR, 0, 1, 1, -4584.64, 3958.21, -91.6543, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+33, @GO_SALTWATER_STAR, 0, 1, 1, -4539.27, 3960.74, -88.7615, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+34, @GO_SALTWATER_STAR, 0, 1, 1, -4472.6, 3775.71, -109.952, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+35, @GO_SALTWATER_STAR, 0, 1, 1, -4425.04, 3782.74, -106.993, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+36, @GO_SALTWATER_STAR, 0, 1, 1, -4438.61, 3765.51, -110.055, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+37, @GO_CONCH_SHELL, 0, 1, 1, -4605.55, 3888.36, -100.848, 0, 0, 0, 0, 1, 180, 100, 1),
(@OGUID+38, @GO_CONCH_SHELL, 0, 1, 1, -4522.27, 3805.65, -109.009, 0, 0, 0, 0, 1, 180, 100, 1);
-- misc
UPDATE `creature` SET `modelid` = 21342 WHERE `id` = 39848;
UPDATE `gameobject_template` SET `flags` = 4, `WDBVerified` = 15595 WHERE `entry` IN (203392, 203393, 203394);
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance` = -100 WHERE `item` IN (56243, 56244, 56245);
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 3, `faction_A` = 2205, `faction_H` = 2205, `mindmg` = 500, `maxdmg` = 750, `attackpower` = 187, `dmg_multiplier` = 18, `unit_flags` = 33587456, `WDBVerified` = 15595 WHERE `entry` = 51276;
UPDATE `creature` SET `spawndist` = 0, `MovementType` = 0 WHERE `id` = 51276;