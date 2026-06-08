-- [SQL] [Implex' report] [9851] Quests - Tides of Darkness (Both factions) fixed
-- [SQL] Quests - Marking the Fallen (Both factions) fixed
SET @NPC_STONARD_OGRE := 46765;
SET @NPC_STONARD_WARRIOR := 46166;
SET @NPC_STONARD_WARLOCK := 46770;
SET @NPC_MARSHTIDE_KNIGHT := 46414;
SET @NPC_BLOODMIRE_PORTAL_BUNNY := 46771;
SET @NPC_FALLEN_MARSHTIDE_FOOTMAN := 46881;
SET @NPC_FALLEN_STONARD_WARRIOR := 46882;
SET @KILL_CREDIT_ALLIANCE := 46909;
SET @KILL_CREDIT_HORDE := 46913;
SET @SPELL_FIST_OF_STONE := 4955;
SET @SPELL_MARKED_FOR_RETRIEVAL_ALLIANCE := 87293;
SET @SPELL_MARKED_FOR_RETRIEVAL_HORDE := 87296;
SET @SPELL_FEIGN_DEATH := 29266;
SET @SPELL_SUMMON_IMP := 11939;
SET @SPELL_RITUAL_OF_SUMMONING_PORTAL := 87116;
SET @SPELL_GREEN_PORTAL_STATE := 33339;
SET @SPELL_CURSE_OF_WEAKNESS := 11980;
SET @SPELL_SHADOW_BOLT := 9613;
SET @CGUID := 41937;
UPDATE `creature_template` SET `faction_A` = 2201, `faction_H` = 2201, `mindmg` = 86, `maxdmg` = 130, `attackpower` = 32, `baseattacktime` = 2000, `AIName` = "SmartAI" WHERE `entry` = @NPC_STONARD_OGRE;
UPDATE `creature_template` SET `speed_run` = 1.38571, `mindmg` = 85, `maxdmg` = 127, `attackpower` = 32, `WDBVerified` = 15595 WHERE `entry` = @NPC_MARSHTIDE_KNIGHT;
UPDATE `creature_template` SET `minlevel` = 53, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_STONARD_WARRIOR;
UPDATE `creature_template` SET `mindmg` = 63, `maxdmg` = 95, `dmg_multiplier` = 1.4, `baseattacktime` = 2000, `unit_class` = 8, `unit_flags` = 32768, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_STONARD_WARLOCK;
UPDATE `creature_template` SET `minlevel` = 53, `maxlevel` = 54, `faction_A` = 29, `faction_H` = 29, `baseattacktime` = 2000, `unit_flags` = 33554432, `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` = @NPC_BLOODMIRE_PORTAL_BUNNY;
UPDATE `creature_template` SET `AIName` = "SmartAI", `WDBVerified` = 15595 WHERE `entry` IN (@NPC_FALLEN_MARSHTIDE_FOOTMAN, @NPC_FALLEN_STONARD_WARRIOR);
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_STONARD_OGRE, @NPC_STONARD_WARRIOR, @NPC_STONARD_WARLOCK, @NPC_BLOODMIRE_PORTAL_BUNNY, @NPC_FALLEN_MARSHTIDE_FOOTMAN, @NPC_FALLEN_STONARD_WARRIOR);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_STONARD_OGRE, @NPC_STONARD_WARRIOR, @NPC_STONARD_WARLOCK, @NPC_BLOODMIRE_PORTAL_BUNNY, @NPC_FALLEN_MARSHTIDE_FOOTMAN, @NPC_FALLEN_STONARD_WARRIOR) AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_STONARD_OGRE, 0, 1, 0, 0, 0, 100, 0, 7000, 7000, 12000, 14000, 11, @SPELL_FIST_OF_STONE, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stonard Ogre - IC - Cast Fist Of Stone"),
(@NPC_STONARD_WARLOCK, 0, 1, 0, 11, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_SUMMON_IMP, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stonard Warlock - On Spawn - Cast Summon Imp"),
(@NPC_STONARD_WARLOCK, 0, 2, 0, 1, 0, 100, 1, 6000, 6000, 120000, 120000, 11, @SPELL_RITUAL_OF_SUMMONING_PORTAL, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stonard Warlock - OOC - Cast Ritual of Summoning Portal"),
(@NPC_STONARD_WARLOCK, 0, 3, 0, 0, 0, 100, 0, 2000, 2000, 50000, 50000, 11, @SPELL_CURSE_OF_WEAKNESS, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stonard Warlock - IC - Cast Curse of Weakness"),
(@NPC_STONARD_WARLOCK, 0, 4, 0, 0, 0, 100, 0, 7000, 8000, 14000, 16000, 11, @SPELL_SHADOW_BOLT, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Stonard Warlock - IC - Cast Shadow Bolt"),
(@NPC_BLOODMIRE_PORTAL_BUNNY, 0, 0, 0, 11, 0, 100, 0, 0, 0, 0, 0, 3, 0, 11686, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bloodmire Portal Bunny - On Spawn - Set Invisible model"),
(@NPC_BLOODMIRE_PORTAL_BUNNY, 0, 1, 0, 1, 0, 100, 1, 2000, 2000, 120000, 120000, 11, @SPELL_GREEN_PORTAL_STATE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bloodmire Portal Bunny - OOC - Cast Green Portal State"),
(@NPC_BLOODMIRE_PORTAL_BUNNY, 0, 2, 0, 1, 0, 100, 0, 90000, 90000, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Bloodmire Portal Bunny - OOC - Despawn"),
(@NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 0, 1, 8, 0, 100, 1, @SPELL_MARKED_FOR_RETRIEVAL_ALLIANCE, 0, 0, 0, 33, @KILL_CREDIT_ALLIANCE, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Fallen Marshtide Footman - On Spellhit - KC"),
(@NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 3000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Fallen Marshtide Footman - On Spellhit - Despawn"),
(@NPC_FALLEN_STONARD_WARRIOR, 0, 0, 1, 8, 0, 100, 1, @SPELL_MARKED_FOR_RETRIEVAL_HORDE, 0, 0, 0, 33, @KILL_CREDIT_HORDE, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Fallen Stonard Warrior - On Spellhit - KC"),
(@NPC_FALLEN_STONARD_WARRIOR, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 3000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Fallen Stonard Warrior - On Spellhit - Despawn");
DELETE FROM `creature` WHERE `id` IN (@NPC_STONARD_OGRE, @NPC_STONARD_WARLOCK, @NPC_FALLEN_MARSHTIDE_FOOTMAN, @NPC_FALLEN_STONARD_WARRIOR);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+0, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10223.2, -3432.35, 23.791, 0.768137, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+1, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10232.7, -3463.78, 24.3102, 2.20149, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+2, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10243.6, -3483.03, 21.0991, 1.09408, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+3, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10272.7, -3503.15, 19.2389, 1.31085, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+4, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10273.4, -3530.31, 19.0192, 5.47739, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+5, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10264.7, -3553.57, 18.5086, 2.24547, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+6, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10270.3, -3590.98, 22.8265, 1.23309, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+7, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10292.7, -3584.45, 19.0601, 5.8748, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+8, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10328.2, -3593.43, 18.6289, 0.278831, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+9, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10341.5, -3549, 18.9064, 4.26473, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+10, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10322, -3504.91, 22.7523, 4.26473, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+11, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10308.9, -3475.59, 23.2494, 4.50821, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+12, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10202.7, -3455.46, 23.3161, 3.18716, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+13, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10277.5, -3467.76, 17.4181, 3.14004, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+14, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10350.2, -3494.54, 21.9143, 0.536444, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+15, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10394.1, -3463.43, 18.6313, 6.10885, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+16, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10363, -3406, 21.6796, 5.14673, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+17, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10337.8, -3377.77, 22.7553, 1.49463, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+18, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10330.3, -3341.04, 22.3723, 4.65586, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+19, @NPC_STONARD_OGRE, 0, 1, 1, 0, 0, -10297.6, -3383.09, 22.6563, 4.82472, 120, 0, 0, 5887, 0, 0, 0, 0, 0),
(@CGUID+20, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10297.2, -3494.97, 22.7213, 2.37036, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+21, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10355.3, -3503.46, 23.5897, 3.70947, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+22, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10352.1, -3542.13, 19.8418, 6.18739, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+23, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10374, -3564.84, 20.2208, 0.48933, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+24, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10423.9, -3533.29, 19.8062, 1.6046, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+25, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10418.8, -3501.66, 22.3293, 0.139827, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+26, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10419, -3469.98, 23.3562, 0.628345, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+27, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10411, -3424.03, 18.9044, 0.781497, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+28, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10384, -3396.04, 21.9174, 0.785424, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+29, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10349, -3385.6, 22.8031, 0.408434, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+30, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10341.3, -3419.04, 19.7645, 4.93233, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+31, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10340.6, -3442.4, 19.8416, 3.51076, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+32, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10293.6, -3468.04, 21.6374, 0.208155, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+33, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10259.8, -3466.07, 22.6844, 5.5685, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+34, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10239.2, -3434.47, 22.5958, 5.23863, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+35, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10268.6, -3433.04, 18.7055, 2.42298, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+36, @NPC_STONARD_WARLOCK, 0, 1, 1, 0, 0, -10292.1, -3417.61, 19.5231, 1.17027, 120, 0, 0, 3925, 4896, 0, 0, 0, 0),
(@CGUID+37, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10274.8, -3624.41, 22.8805, 4.04916, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+38, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10318.3, -3642.86, 22.0732, 1.97222, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+39, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10249.2, -3645.18, 22.5746, 0.733038, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+40, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10227.2, -3672.24, 24.1417, 2.54818, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+41, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10290, -3512.73, 23.033, 4.64258, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+42, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10343.1, -3523.45, 22.473, 5.42797, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+43, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10312.2, -3596.19, 17.5266, 6.02139, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+44, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10219.8, -3616.25, 24.5863, 1.43117, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+45, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10252.8, -3552.66, 21.8044, 5.61996, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+46, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10314.5, -3481.5, 22.1977, 5.2709, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+47, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10321.9, -3615.19, 19.5457, 0.383972, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+48, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10216, -3550.09, 22.1594, 2.23402, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+49, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10244.5, -3589.93, 25.6311, 2.54818, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+50, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10241.8, -3524.47, 17.4574, 4.45059, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+51, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10268.9, -3541.81, 17.1136, 4.97419, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+52, @NPC_FALLEN_STONARD_WARRIOR, 0, 1, 1, 0, 0, -10348.7, -3584.66, 21.8182, 0.0523599, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+53, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10230.2, -3577.74, 24.4249, 3.31613, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+54, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10322.8, -3508.13, 22.4203, 4.99164, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+55, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10352.2, -3488.44, 22.1528, 2.58309, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+56, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10294.9, -3543.42, 21.2915, 4.38078, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+57, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10284.5, -3478.23, 19.1623, 3.92699, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+58, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10273.9, -3649.48, 23.2207, 6.21337, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+59, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10188.3, -3590.49, 17.4729, 5.65487, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+60, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10283, -3583.35, 19.8416, 0.0872665, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+61, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10320.9, -3457.24, 22.8438, 5.96903, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+62, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10234.7, -3609.9, 24.869, 2.80998, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+63, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10352.7, -3554.32, 17.4574, 5.68977, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+64, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10223.4, -3644.61, 23.0993, 2.23402, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+65, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10265.7, -3516.92, 19.002, 2.96706, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+66, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10291.5, -3422.12, 18.0196, 1.93731, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+67, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10323.7, -3578.7, 17.5454, 1.8326, 120, 0, 0, 4906, 0, 0, 0, 0, 0),
(@CGUID+68, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 1, 1, 0, 0, -10348.7, -3422.63, 17.5989, 0.436332, 120, 0, 0, 4906, 0, 0, 0, 0, 0);
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` IN (@NPC_STONARD_OGRE, @NPC_STONARD_WARRIOR, @NPC_MARSHTIDE_KNIGHT, @NPC_STONARD_WARLOCK, @NPC_FALLEN_MARSHTIDE_FOOTMAN, @NPC_FALLEN_STONARD_WARRIOR);
DELETE FROM `creature_template_aura` WHERE `entry` IN (@NPC_FALLEN_MARSHTIDE_FOOTMAN, @NPC_FALLEN_STONARD_WARRIOR);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_FALLEN_MARSHTIDE_FOOTMAN, @SPELL_FEIGN_DEATH),
(@NPC_FALLEN_STONARD_WARRIOR, @SPELL_FEIGN_DEATH);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (@SPELL_MARKED_FOR_RETRIEVAL_ALLIANCE, @SPELL_MARKED_FOR_RETRIEVAL_HORDE);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, @SPELL_MARKED_FOR_RETRIEVAL_ALLIANCE, 0, 0, 31, 0, 3, @NPC_FALLEN_MARSHTIDE_FOOTMAN, 0, 0, 0, "", "Marked for Retrieval must target Fallen Marshtide Footman"),
(13, 1, @SPELL_MARKED_FOR_RETRIEVAL_ALLIANCE, 0, 0, 1, 0, @SPELL_MARKED_FOR_RETRIEVAL, 0, 0, 1, 0, "", "Marked for Retrieval - Fallen Marshtide Footman cannot already have the marker aura"),
(13, 1, @SPELL_MARKED_FOR_RETRIEVAL_HORDE, 0, 0, 31, 0, 3, @NPC_FALLEN_STONARD_WARRIOR, 0, 0, 0, "", "Marked for Retrieval must target Fallen Stonard Warrior"),
(13, 1, @SPELL_MARKED_FOR_RETRIEVAL_HORDE, 0, 0, 1, 0, @SPELL_MARKED_FOR_RETRIEVAL, 0, 0, 1, 0, "", "Marked for Retrieval - Fallen Stonard Warrior cannot already have the marker aura");