-- [SQL] [10574] Fishing Daily Quests - A Slippery Snack scripted
SET @NPC_BABY_OCTOPUS := 53522;
SET @SPELL_PICKUP_BABY_OCTOPUS_CREATE_ITEM := 99340;
SET @SPELL_PICKUP_BABY_OCTOPUS_DUMMY := 99339;
SET @CGUID := 4123;
SET @QUEST_A_SLIPPERY_SNACK := 29325;
DELETE FROM `creature` WHERE `id` = @NPC_BABY_OCTOPUS;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+0, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8536.13, 655.214, -46.1752, 0.128574, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+1, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8484.83, 657.794, -48.642, 6.15258, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+2, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8247.59, 1143.01, -12.9072, 6.08578, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+3, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8284.11, 1151.88, -19.2041, 1.24353, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+4, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8389.21, 1136.62, -8.1755, 1.30426, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+5, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8391.42, 1182.36, -25.2541, 5.99556, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+6, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8585.85, 719.878, -15.6596, 2.96114, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+7, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8577.43, 674.67, -18.0673, 2.83799, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+8, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8148.2, 802.84, -21.9986, 4.71923, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+9, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8383.17, 807.69, -15.6856, 0.0293961, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+10, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8185.93, 862.676, -17.5568, 0.0932297, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+11, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8281.48, 794.995, -15.6845, 3.32122, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+12, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8241.73, 821.799, -13.3781, 3.10916, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+13, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8318, 788.026, -15.6862, 3.92205, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+14, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8356.61, 819.902, -15.669, 2.73217, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+15, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8376.49, 775.417, -15.6853, 2.9403, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+16, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8431.58, 749.787, -15.7093, 2.50048, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+17, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8412.89, 794.593, -15.6853, 1.90357, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+18, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8525.74, 741.353, -4.68627, 1.83289, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+19, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8468.37, 746.444, -15.2617, 2.57116, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+20, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8507.69, 721.627, -14.4644, 2.44943, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+21, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8540.82, 715.09, -15.4876, 2.03709, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+22, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8550.81, 622.107, -43.4385, 0.737258, 180, 8, 0, 204, 0, 1, 0, 0, 0),
(@CGUID+23, @NPC_BABY_OCTOPUS, 1, 1, 1, 0, 0, 8501.96, 617.061, -46.8919, 1.98604, 180, 8, 0, 204, 0, 1, 0, 0, 0);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = @NPC_BABY_OCTOPUS;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(@NPC_BABY_OCTOPUS, @SPELL_PICKUP_BABY_OCTOPUS_CREATE_ITEM, 10, 0),
(@NPC_BABY_OCTOPUS, @SPELL_PICKUP_BABY_OCTOPUS_DUMMY, 1, 0);
UPDATE `creature_template` SET `npcflag` = 16777216, `unit_flags` = 768, `family` = 0, `type` = 1, `HoverHeight` = 1.65, `flags_extra` = 64, `InhabitType` = 7, `AIName` = "", `WDBVerified` = 15595 WHERE `entry` = @NPC_BABY_OCTOPUS;
DELETE FROM `smart_scripts` WHERE  `entryorguid` = @NPC_BABY_OCTOPUS;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = @NPC_BABY_OCTOPUS;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, @NPC_BABY_OCTOPUS, @SPELL_PICKUP_BABY_OCTOPUS_CREATE_ITEM, 0, 0, 8, 0, @QUEST_A_SLIPPERY_SNACK, 0, 0, 1, 0, "", "Show Spellclick if player has quest"),
(18, @NPC_BABY_OCTOPUS, @SPELL_PICKUP_BABY_OCTOPUS_CREATE_ITEM, 0, 0, 9, 0, @QUEST_A_SLIPPERY_SNACK, 0, 0, 0, 0, "", "Forbidden rewarded quest for spellclick"),
(18, @NPC_BABY_OCTOPUS, @SPELL_PICKUP_BABY_OCTOPUS_DUMMY, 0, 0, 8, 0, @QUEST_A_SLIPPERY_SNACK, 0, 0, 1, 0, "", "Show Spellclick if player has quest"),
(18, @NPC_BABY_OCTOPUS, @SPELL_PICKUP_BABY_OCTOPUS_DUMMY, 0, 0, 9, 0, @QUEST_A_SLIPPERY_SNACK, 0, 0, 0, 0, "", "Forbidden rewarded quest for spellclick");
DELETE FROM `creature_model_info` WHERE `modelid` IN (38377, 38378);
INSERT INTO `creature_model_info` (`modelid`, `bounding_radius`, `combat_reach`, `gender`, `modelid_other_gender`) VALUES
(38377, 0.1155, 0.33, 2, 0),
(38378, 0.1155, 0.33, 2, 0);
-- misc
UPDATE `creature_template` SET `speed_run` = 1.14286, `InhabitType` = 7, `WDBVerified` = 15595 WHERE `entry` = 40726;
UPDATE `creature_template` SET `exp` = 3, `mindmg` = 420, `maxdmg` = 630, `attackpower` = 157, `baseattacktime` = 2000, `unit_flags` = 33024, `WDBVerified` = 15595 WHERE `entry` = 40759;
UPDATE `creature_template` SET `exp` = 3, `mindmg` = 420, `maxdmg` = 630, `attackpower` = 157, `baseattacktime` = 2000, `WDBVerified` = 15595 WHERE `entry` = 39313;
UPDATE `creature_template` SET `exp` = 3, `mindmg` = 420, `maxdmg` = 630, `attackpower` = 157, `dmg_multiplier` = 35, `baseattacktime` = 2000, `WDBVerified` = 15595 WHERE `entry` = 40737;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 3, `mindmg` = 420, `maxdmg` = 630, `attackpower` = 157, `baseattacktime` = 2000, `WDBVerified` = 15595 WHERE `name` = "Stormwind Seal" AND `entry` != 51476;
DELETE FROM `creature_template_aura` WHERE `entry` IN (40758, 41765);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(40758, 77911),
(40758, 29266),
(41765, 77911),
(41765, 29266);