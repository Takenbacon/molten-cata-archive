-- [SQL] [11613] Quests - An Improper Burial scripted
SET @NPC_SLAIN_AUCHENAI_WARRIOR := 21846;
SET @NPC_SLAIN_SHATAR_VINDICATOR := 21859;
SET @NPC_UNLIVING_GUARDIAN := 21869;
SET @SPELL_SHATARI_TORCH := 39189;
SET @SPELL_BURNING_CORPSE := 59216;
SET @SPELL_SUMMON_DRAENEI_GUARDIAN_SPIRIT := 37759;
SET @CGUID := 560037;
UPDATE `creature_template` SET `KillCredit1` = 0, `faction_A` = 190, `faction_H` = 190, `npcflag` = 0, `unit_flags` = 536904448, `AIName` = "SmartAI" WHERE `entry` IN (@NPC_SLAIN_AUCHENAI_WARRIOR, @NPC_SLAIN_SHATAR_VINDICATOR);
UPDATE `creature_template` SET `KillCredit1` = 0, `faction_A` = 190, `faction_H` = 190, `npcflag` = 0, `unit_flags` = 33587456, `AIName` = "SmartAI" WHERE `entry` = @NPC_UNLIVING_GUARDIAN;
UPDATE `creature_template` SET `InhabitType` = 3 WHERE `entry` = 21288;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_SLAIN_AUCHENAI_WARRIOR, @NPC_SLAIN_SHATAR_VINDICATOR, @NPC_UNLIVING_GUARDIAN);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_SLAIN_AUCHENAI_WARRIOR, @NPC_SLAIN_SHATAR_VINDICATOR, @NPC_UNLIVING_GUARDIAN) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@NPC_SLAIN_AUCHENAI_WARRIOR, 0, 0, 1, 8, 0, 100, 1, @SPELL_SHATARI_TORCH, 0, 0, 0, 11, @SPELL_BURNING_CORPSE, 3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Slain Auchenai Warrior - On Spellhit - Cast Burning Corpse"),
(@NPC_SLAIN_AUCHENAI_WARRIOR, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 33, @NPC_SLAIN_AUCHENAI_WARRIOR, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Slain Auchenai Warrior - On Spellhit - KC"),
(@NPC_SLAIN_AUCHENAI_WARRIOR, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_SUMMON_DRAENEI_GUARDIAN_SPIRIT, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Slain Auchenai Warrior - On Spellhit - Cast Bone Wastes - Summon Draenei Guardian Spirit"),
(@NPC_SLAIN_AUCHENAI_WARRIOR, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 15000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Slain Auchenai Warrior - On Spellhit - Delayed Despawn"),
(@NPC_SLAIN_SHATAR_VINDICATOR, 0, 0, 1, 8, 0, 100, 1, @SPELL_SHATARI_TORCH, 0, 0, 0, 11, @SPELL_BURNING_CORPSE, 3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Slain Sha'tar Vindicator - On Spellhit - Cast Burning Corpse"),
(@NPC_SLAIN_SHATAR_VINDICATOR, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 33, @NPC_SLAIN_SHATAR_VINDICATOR, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Slain Sha'tar Vindicator - On Spellhit - KC"),
(@NPC_SLAIN_SHATAR_VINDICATOR, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_SUMMON_DRAENEI_GUARDIAN_SPIRIT, 3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Slain Sha'tar Vindicator - On Spellhit - Cast Bone Wastes - Summon Draenei Guardian Spirit"),
(@NPC_SLAIN_SHATAR_VINDICATOR, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 15000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Slain Sha'tar Vindicator - On Spellhit - Delayed Despawn"),
(@NPC_UNLIVING_GUARDIAN, 0, 0, 1, 11, 0, 100, 0, 0, 0, 0, 0, 89, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Unliving Guardian - On Spawn - Set Random Movement"),
(@NPC_UNLIVING_GUARDIAN, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 90000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Unliving Guardian - On Spawn - Delayed Despawn");
DELETE FROM `creature` WHERE `id` IN (@NPC_SLAIN_AUCHENAI_WARRIOR, @NPC_SLAIN_SHATAR_VINDICATOR, @NPC_UNLIVING_GUARDIAN, 21288);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+0, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3759.02, 5140.4, -22.8351, 4.81711, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+1, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3766.29, 5062.47, -18.9817, 3.57792, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+2, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3818.08, 5200.43, -31.5223, 4.8718, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+3, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3775.88, 5309.44, -19.6361, 3.82722, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+4, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3664.7, 5334.58, -16.4224, 1.8111, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+5, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3720.4, 5173.08, -21.8238, 1.68937, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+6, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3702.82, 5117.23, -22.1201, 0.0180391, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+7, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3763.08, 5203.75, -23.3774, 5.53022, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+8, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3739.48, 5271.71, -16.0977, 0.523599, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+9, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3634.82, 5283.14, -21.9279, 4.5204, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+10, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3713.32, 5257.14, -20.3728, 3.82227, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+11, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3667.22, 5267.24, -21.4368, 0.069813, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+12, @NPC_SLAIN_AUCHENAI_WARRIOR, 530, 1, 1, 0, 1, -3676.18, 5180.65, -20.8835, 3.66519, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+13, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3750.03, 5125.17, -21.9827, 5.35816, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+14, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3753.17, 5078.65, -18.2274, 0.872665, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+15, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3770.83, 5121.01, -21.4213, 0.959931, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+16, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3764.99, 5095.88, -19.0595, 0.122173, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+17, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3733.21, 5061.52, -17.6918, 0.628318, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+18, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3691.36, 5070.68, -19.5598, 1.61318, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+19, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3721.33, 5012.92, -19.3268, 0.365971, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+20, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3813.62, 4996.97, -23.3086, 5.60536, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+21, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3842.4, 5081.57, -32.3513, 4.27961, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+22, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3809.31, 5144.94, -23.0407, 4.18615, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+23, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3756.38, 4409.36, -1.16078, 5.06878, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+24, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3691.57, 5220.81, -21.1431, 2.54818, 120, 0, 0, 6986, 0, 0, 0, 0, 0),
(@CGUID+25, @NPC_SLAIN_SHATAR_VINDICATOR, 530, 1, 1, 0, 1, -3783.05, 5215.14, -23.515, 1.76278, 120, 0, 0, 6986, 0, 0, 0, 0, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = @SPELL_SHATARI_TORCH;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, @SPELL_SHATARI_TORCH, 0, 0, 31, 0, 3, @NPC_SLAIN_AUCHENAI_WARRIOR, 0, 0, 0, "", "Sha'tari Torch targets Slain Auchenai Warrior"),
(13, 1, @SPELL_SHATARI_TORCH, 0, 1, 31, 0, 3, @NPC_SLAIN_SHATAR_VINDICATOR, 0, 0, 0, "", "Sha'tari Torch targets Slain Sha'tar Vindicator");