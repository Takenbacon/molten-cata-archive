-- [SQL] [1008] Quests - The Purification of Quel'Delar (All versions) scripted
-- [SQL] [5655] Quests - Thalorien Dawnseeker scripted
SET @NPC_WARDEN_OF_THE_SUNWELL := 37523;
SET @NPC_SILVERMOON_BUILDER := 37707;
SET @NPC_SHATTERED_SUN_SENTRY := 37509;
SET @NPC_SHATTERED_SUN_WARRIOR := 37512;
SET @NPC_SUNWELL_ENTRANCE_BUNNY := 24936;
SET @NPC_SUNWELL_VISUAL_BUNNY := 37000;
SET @NPC_SUNWELL_CASTER_BUNNY := 37746;
SET @NPC_QUELDELAR_01 := 37745;
SET @NPC_QUELDELAR_02 := 37158;
SET @NPC_SUNWELL_HONOR_GUARD := 37781;
SET @NPC_LADY_LIADRIN := 38052;
SET @NPC_BLOOD_ELF_PILGRIM := 38047;
SET @NPC_HIGH_ELF_PILGRIM := 38048;
SET @NPC_SUNWELL_GUARDIAN := 36991;
SET @NPC_LORTHEMAR_THERON := 37764;
SET @NPC_CHAMBERLAIN_GALIROS := 38056;
SET @NPC_GRAND_MAGISTER_ROMMATH := 37763;
SET @NPC_CAPTAIN_AURIC_SUNCHASER := 37765;
SET @NPC_HALDURON_BRIGHTWING := 37527;
SET @NPC_THALORIEN_DAWNSEEKER_REMAINS := 37552;
SET @NPC_THALORIEN_DAWNSEEKER := 37205;
SET @NPC_SUNWELL_DEFENDER := 37211;
SET @NPC_MORLEN_COLDGRIP := 37542;
SET @NPC_SCOURGE_ZOMBIE := 37538;
SET @NPC_GHOUL_INVADER := 37539;
SET @NPC_CRYPT_RAIDER := 37541;
SET @GO_THALORIEN_DAWNSEEKER_REMAINS := 201718;
SET @GO_PORTAL_TO_DALARAN := 201797;
SET @GO_CLEANSED_QUELDELAR := 201794;
SET @GO_SPELLFOCUS_SUNWELL := 300249;
SET @ITEM_RESTORED_QUELDELAR := 49871;
SET @ITEM_EQUIP_QUELDELAR := 49767;
SET @EVENT_SCRIPT_ID := 22833;
SET @SPELL_SPOTLIGHT := 25824;
SET @SPELL_FEIGN_DEATH := 31261;
SET @SPELL_AOE_PING := 40153;
SET @SPELL_THALORIEN_DAWNSEEKER_CREDIT := 70265;
SET @SPELL_QUELDELAR_UNEQUIP_DISARM := 54159;
SET @SPELL_QUELDELAR_UNEQUIP_SMOKE := 67690;
SET @SPELL_SUNWELL_IGNITION := 71183;
SET @SPELL_SUNWELL_LIGHT_RAY_AURA := 70474;
SET @SPELL_SUNWELL_LIGHT_RAY := 70466;
SET @SPELL_TELEPORT_TO_DALARAN := 68328;
SET @SPELL_TELEPORT_INTO_SUNWELL := 70746;
SET @SPELL_QUELDELAR_PHASE_SHIFT := 70193;
SET @PHASE := 2048;
SET @GOSSIP_THALORIEN_DAWNSEEKER_REMAINS := 10908;
SET @GOSSIP_WARDEN_OF_THE_SUNWELL := 10963;
SET @NPC_TEXT_WARDEN_OF_THE_SUNWELL := 15239;
SET @NPC_TEXT_THALORIEN_DAWNSEEKER_REMAINS := 15155;
SET @SOUND_ID_THALORIEN_DAWNSEEKER := 16769;
SET @QUEST_THE_HALLS_OF_REFLECTION_HORDE := 24561;
SET @QUEST_THE_HALLS_OF_REFLECTION_ALLIANCE := 24480;
SET @QUEST_THALORIEN_DAWNSEEKER_HORDE := 24563;
SET @QUEST_THALORIEN_DAWNSEEKER_ALLIANCE := 24535;
SET @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID := 24598;
SET @QUEST_THE_PURIFICATION_OF_QUELDELAR_BLOOD_ELF_PRIEST := 24596;
SET @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_BLOOD_ELVES := 24594;
SET @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_HORDE := 24564;
SET @QUEST_THE_PURIFICATION_OF_QUELDELAR_ALLIANCE_PRIEST_SHAMAN_DRUID := 24595;
SET @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_ALLIANCE := 24553;
SET @EMOTE_READY1H := 375;
SET @UNIT_FLAG_UNATTACKABLE := 768;
SET @CGUID := 139650;
SET @OGUID := 135243;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `Health_mod` = 1, `Mana_mod` = 1, `exp` = 2, `npcflag` = 1, `gossip_menu_id` = @GOSSIP_WARDEN_OF_THE_SUNWELL, `AIName` = "SmartAI", `ScriptName` = "", `WDBVerified` = 15595 WHERE `entry` = @NPC_WARDEN_OF_THE_SUNWELL;
UPDATE `creature_template` SET `minlevel` = 70, `maxlevel` = 70, `scale` = 8.5, `InhabitType` = 3, `flags_extra` = 0, `unit_flags` = 33554688, `AIName` = "", `ScriptName` = "", `WDBVerified` = 15595 WHERE `entry` IN (@NPC_SUNWELL_VISUAL_BUNNY, @NPC_SUNWELL_CASTER_BUNNY);
UPDATE `creature_template` SET `KillCredit2` = 0, `minlevel` = 80, `maxlevel` = 80, `exp` = 2, `faction_A` = 1770, `faction_H` = 1770, `unit_flags` = 537166592, `npcflag` = 1, `gossip_menu_id` = @GOSSIP_THALORIEN_DAWNSEEKER_REMAINS, `AIName` = "SmartAI", `ScriptName` = "", `WDBVerified` = 15595 WHERE `entry` = @NPC_THALORIEN_DAWNSEEKER_REMAINS;
UPDATE `creature_template` SET `KillCredit2` = 0, `minlevel` = 80, `maxlevel` = 80, `exp` = 2, `faction_A` = 1770, `faction_H` = 1770, `mechanic_immune_mask` = 1, `npcflag` = 0, `AIName` = "SmartAI", `ScriptName` = "", `WDBVerified` = 15595 WHERE `entry` = @NPC_THALORIEN_DAWNSEEKER;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 2, `faction_A` = 1770, `faction_H` = 1770, `mindmg` = 391, `maxdmg` = 585, `attackpower` = 146, `baseattacktime` = 2000, `unit_flags` = @UNIT_FLAG_UNATTACKABLE, `dynamicflags` = 0, `AIName` = "SmartAI", `ScriptName` = "", `WDBVerified` = 15595 WHERE `entry` = @NPC_SUNWELL_DEFENDER;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 2, `faction_A` = 2102, `faction_H` = 2102, `speed_run` = 1.38571, `mindmg` = 420, `maxdmg` = 630, `attackpower` = 158, `dmg_multiplier` = 2, `baseattacktime` = 2000, `unit_flags` = @UNIT_FLAG_UNATTACKABLE, `dynamicflags` = 0, `type_flags` = 2048, `AIName` = "SmartAI", `ScriptName` = "", `WDBVerified` = 15595 WHERE `entry` = @NPC_MORLEN_COLDGRIP;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 2, `faction_A` = 2102, `faction_H` = 2102, `mindmg` = 420, `maxdmg` = 630, `attackpower` = 158, `dmg_multiplier` = 1, `baseattacktime` = 2000, `unit_flags` = @UNIT_FLAG_UNATTACKABLE, `dynamicflags` = 0, `flags_extra` = 64, `spell1` = 49861, `AIName` = "SmartAI", `ScriptName` = "", `WDBVerified` = 15595 WHERE `entry` = @NPC_SCOURGE_ZOMBIE;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 2, `faction_A` = 2102, `faction_H` = 2102, `speed_walk` = 0.777776, `mindmg` = 420, `maxdmg` = 630, `attackpower` = 158, `dmg_multiplier` = 1, `baseattacktime` = 2000, `unit_flags` = @UNIT_FLAG_UNATTACKABLE, `dynamicflags` = 0, `spell1` = 38056, `AIName` = "SmartAI", `ScriptName` = "", `WDBVerified` = 15595 WHERE `entry` = @NPC_GHOUL_INVADER;
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 2, `faction_A` = 2102, `faction_H` = 2102, `mindmg` = 420, `maxdmg` = 630, `attackpower` = 158, `dmg_multiplier` = 1, `baseattacktime` = 2000, `unit_flags` = @UNIT_FLAG_UNATTACKABLE, `dynamicflags` = 0, `spell1` = 31600, `AIName` = "SmartAI", `ScriptName` = "", `WDBVerified` = 15595 WHERE `entry` = @NPC_CRYPT_RAIDER;
UPDATE `creature` SET `spawndist` = 15, `MovementType` = 1 WHERE `id` = 25160;
DELETE FROM `creature` WHERE `id` IN (@NPC_WARDEN_OF_THE_SUNWELL, @NPC_SUNWELL_VISUAL_BUNNY, @NPC_SUNWELL_HONOR_GUARD, @NPC_SUNWELL_GUARDIAN, @NPC_GRAND_MAGISTER_ROMMATH, @NPC_LORTHEMAR_THERON, @NPC_CHAMBERLAIN_GALIROS, @NPC_BLOOD_ELF_PILGRIM, @NPC_QUELDELAR_01, @NPC_SUNWELL_CASTER_BUNNY, @NPC_SUNWELL_ENTRANCE_BUNNY, @NPC_LADY_LIADRIN, @NPC_HIGH_ELF_PILGRIM, @NPC_CAPTAIN_AURIC_SUNCHASER, @NPC_HALDURON_BRIGHTWING, @NPC_THALORIEN_DAWNSEEKER_REMAINS);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(@CGUID+0, @NPC_SUNWELL_VISUAL_BUNNY, 580, 1, @PHASE, 11686, 0, 1698.75, 628.204, 27.5339, 0, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+1, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1770.61, 648.495, 71.1944, 0.565743, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+2, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1772.54, 643.211, 71.1945, 0.450507, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+3, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1775.92, 629.524, 71.1929, 6.25613, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+4, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1777.93, 623.521, 71.1984, 0.81092, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+5, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1808.98, 653.23, 71.2052, 4.03738, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+6, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1794.58, 661.537, 71.193, 3.74189, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+7, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1782.07, 680.223, 71.1902, 3.62147, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+8, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1767.38, 697.057, 71.1902, 3.83222, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+9, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1760.56, 671.404, 71.1908, 0.598552, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+10, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1764.96, 663.647, 71.1908, 0.668802, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+11, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1748.42, 684.128, 71.1908, 0.729018, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+12, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1742.35, 688.704, 71.1908, 0.994966, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+13, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1748.92, 709.347, 71.1902, 4.28382, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+14, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1726.89, 716.368, 71.1902, 4.48453, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+15, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1704.97, 719.727, 71.0541, 4.68524, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+16, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1718.5, 699.614, 71.1908, 1.29931, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+17, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1727.39, 697.41, 71.1908, 1.28426, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+18, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1735.85, 698.529, 71.1907, 2.72978, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+19, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1742.26, 710.363, 71.1907, 2.71974, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+20, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1698.99, 611.246, 27.5409, 4.76466, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+21, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1710.52, 616.247, 27.4961, 5.41698, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+22, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1715.43, 627.563, 27.4613, 6.15962, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+23, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1686.59, 616.329, 27.5627, 3.86734, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+24, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1746.9, 647.107, 28.0503, 3.40985, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+25, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1719.5, 675.31, 28.0503, 4.20266, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+26, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1735.97, 663.826, 28.0503, 3.94174, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+27, @NPC_SUNWELL_GUARDIAN, 580, 1, @PHASE, 0, 0, 1654.2, 635.053, 28.0641, 6.20066, 120, 0, 0, 25200, 0, 0, 0, 0, 0),
(@CGUID+28, @NPC_SUNWELL_GUARDIAN, 580, 1, @PHASE, 0, 0, 1694.03, 673.948, 28.0503, 4.50465, 120, 0, 0, 25200, 0, 0, 0, 0, 0),
(@CGUID+29, @NPC_SUNWELL_GUARDIAN, 580, 1, @PHASE, 0, 0, 1744.46, 622.143, 28.0503, 2.98927, 120, 0, 0, 25200, 0, 0, 0, 0, 0),
(@CGUID+30, @NPC_SUNWELL_GUARDIAN, 580, 1, @PHASE, 0, 0, 1704.45, 585.078, 28.1107, 1.5341, 120, 0, 0, 25200, 0, 0, 0, 0, 0),
(@CGUID+31, @NPC_SUNWELL_GUARDIAN, 580, 1, @PHASE, 0, 0, 1677.64, 581.285, 30.6052, 1.0304, 120, 0, 0, 25200, 0, 0, 0, 0, 0),
(@CGUID+32, @NPC_SUNWELL_GUARDIAN, 580, 1, @PHASE, 0, 0, 1659.26, 593.015, 30.6079, 0.734346, 120, 0, 0, 25200, 0, 0, 0, 0, 0),
(@CGUID+33, @NPC_SUNWELL_GUARDIAN, 580, 1, @PHASE, 0, 0, 1646.66, 610.073, 30.603, 0.292777, 120, 0, 0, 25200, 0, 0, 0, 0, 0),
(@CGUID+34, @NPC_SUNWELL_GUARDIAN, 580, 1, @PHASE, 0, 0, 1629.92, 575.486, 33.3212, 0.52359, 120, 0, 0, 25200, 0, 0, 0, 0, 0),
(@CGUID+35, @NPC_SUNWELL_GUARDIAN, 580, 1, @PHASE, 0, 0, 1645.19, 558.197, 33.3212, 0.824659, 120, 0, 0, 25200, 0, 0, 0, 0, 0),
(@CGUID+36, @NPC_SUNWELL_GUARDIAN, 580, 1, @PHASE, 0, 0, 1681.93, 552.305, 33.3212, 2.81259, 120, 0, 0, 25200, 0, 0, 0, 0, 0),
(@CGUID+37, @NPC_SUNWELL_GUARDIAN, 580, 1, @PHASE, 0, 0, 1622.46, 614.249, 33.3212, 4.86074, 120, 0, 0, 25200, 0, 0, 0, 0, 0),
(@CGUID+38, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1673.05, 634.719, 28.0503, 4.54304, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+39, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1668.84, 635.901, 28.0503, 4.54304, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+40, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1663.19, 636.38, 28.0503, 4.62834, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+41, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1673.31, 628.829, 28.0503, 4.533, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+42, @NPC_SUNWELL_HONOR_GUARD, 580, 1, @PHASE, 0, 0, 1659.74, 629.095, 28.0503, 4.72368, 120, 0, 0, 37800, 0, 0, 0, 0, 0),
(@CGUID+43, @NPC_LORTHEMAR_THERON, 580, 1, @PHASE, 0, 0, 1664.92, 628.056, 28.0502, 4.56515, 120, 0, 0, 3976000, 101610, 0, 0, 0, 0),
(@CGUID+44, @NPC_GRAND_MAGISTER_ROMMATH, 580, 1, @PHASE, 0, 0, 1669.06, 627.667, 28.0502, 4.696, 120, 0, 0, 1988000, 67740, 0, 0, 0, 0),
(@CGUID+45, @NPC_CHAMBERLAIN_GALIROS, 580, 1, @PHASE, 0, 0, 1654.49, 626.212, 28.1077, 5.63921, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+46, @NPC_BLOOD_ELF_PILGRIM, 580, 1, @PHASE, 0, 0, 1628.28, 628.525, 32.7582, 5.93404, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+47, @NPC_BLOOD_ELF_PILGRIM, 580, 1, @PHASE, 0, 0, 1633.25, 627.959, 32.9284, 3.90981, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+48, @NPC_BLOOD_ELF_PILGRIM, 580, 1, @PHASE, 0, 0, 1629.37, 625.392, 33.0146, 0.830306, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+49, @NPC_BLOOD_ELF_PILGRIM, 580, 1, @PHASE, 0, 0, 1686.69, 589.818, 28.5398, 5.11705, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+50, @NPC_BLOOD_ELF_PILGRIM, 580, 1, @PHASE, 0, 0, 1691.31, 585.474, 28.1218, 3.19021, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+51, @NPC_BLOOD_ELF_PILGRIM, 580, 1, @PHASE, 0, 0, 1689.91, 588.584, 28.4521, 3.9479, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+52, @NPC_BLOOD_ELF_PILGRIM, 580, 1, @PHASE, 0, 0, 1687.74, 641.351, 27.6017, 5.28263, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+53, @NPC_BLOOD_ELF_PILGRIM, 580, 1, @PHASE, 0, 0, 1695.37, 644.117, 27.4532, 4.67709, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+54, @NPC_LADY_LIADRIN, 580, 1, @PHASE, 0, 0, 1686.8, 584.54, 29.0739, 1.08185, 120, 0, 0, 200, 0, 0, 0, 0, 0),
(@CGUID+55, @NPC_HIGH_ELF_PILGRIM, 580, 1, @PHASE, 0, 0, 1690.4, 642.041, 27.4415, 5.30772, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+56, @NPC_HIGH_ELF_PILGRIM, 580, 1, @PHASE, 0, 0, 1692.8, 643.078, 27.3744, 4.90127, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+57, @NPC_SUNWELL_ENTRANCE_BUNNY, 580, 1, @PHASE, 13069, 0, 1714.45, 711.955, 71.1898, 3.23653, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(@CGUID+58, @NPC_BLOOD_ELF_PILGRIM, 580, 1, @PHASE, 0, 0, 1671.55, 700.81, 59.7499, 3.41216, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+59, @NPC_BLOOD_ELF_PILGRIM, 580, 1, @PHASE, 0, 0, 1660.69, 707.617, 57.6391, 3.81358, 120, 0, 0, 1, 60, 0, 0, 0, 0),
(@CGUID+60, @NPC_CAPTAIN_AURIC_SUNCHASER, 580, 1, @PHASE, 0, 0, 1681.46, 617.828, 28.1391, 0.575489, 120, 0, 0, 12600, 0, 0, 0, 0, 0),
(@CGUID+61, @NPC_SUNWELL_CASTER_BUNNY, 580, 1, @PHASE, 17612, 0, 1703.29, 638.644, 27.8534, 3.67061, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(@CGUID+62, @NPC_SUNWELL_CASTER_BUNNY, 580, 1, @PHASE, 17612, 0, 1709.71, 632.393, 27.8611, 3.25413, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(@CGUID+63, @NPC_SUNWELL_CASTER_BUNNY, 580, 1, @PHASE, 17612, 0, 1707.48, 621.453, 27.8479, 2.74733, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(@CGUID+64, @NPC_SUNWELL_CASTER_BUNNY, 580, 1, @PHASE, 17612, 0, 1700.94, 617.823, 27.8388, 2.69715, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(@CGUID+65, @NPC_WARDEN_OF_THE_SUNWELL, 530, 1, @PHASE, 0, 0, 12556.6, -6779.59, 15.039, 0.223384, 120, 0, 0, 12600, 3994, 0, 0, 0, 0),
(@CGUID+66, @NPC_WARDEN_OF_THE_SUNWELL, 530, 1, @PHASE, 0, 0, 12556.7, -6769.64, 15.1005, 0.283409, 120, 0, 0, 12600, 3994, 0, 0, 0, 0),
(@CGUID+67, @NPC_HALDURON_BRIGHTWING, 530, 1, @PHASE, 0, 0, 12559.3, -6781.66, 14.9905, 0.888647, 120, 0, 0, 558900, 25240, 0, 0, 0, 0),
(@CGUID+68, @NPC_THALORIEN_DAWNSEEKER_REMAINS, 530, 1, @PHASE, 0, 0, 11791.317, -7066.362, 25.98, 4.964, 120, 0, 0, 37800, 23964, 0, 0, 0, 0);
DELETE FROM `creature_template_aura` WHERE `entry` IN (@NPC_THALORIEN_DAWNSEEKER_REMAINS, @NPC_MORLEN_COLDGRIP, @NPC_SUNWELL_VISUAL_BUNNY, @NPC_SUNWELL_CASTER_BUNNY);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_THALORIEN_DAWNSEEKER_REMAINS, @SPELL_FEIGN_DEATH),
(@NPC_THALORIEN_DAWNSEEKER_REMAINS, @SPELL_SPOTLIGHT),
(@NPC_MORLEN_COLDGRIP, 50689),
(@NPC_SUNWELL_VISUAL_BUNNY, @SPELL_SUNWELL_IGNITION),
(@NPC_SUNWELL_CASTER_BUNNY, @SPELL_SUNWELL_LIGHT_RAY_AURA);
DELETE FROM `creature_template_mount` WHERE `entry` = @NPC_MORLEN_COLDGRIP;
INSERT INTO `creature_template_mount` (`entry`, `mount`) VALUES
(@NPC_MORLEN_COLDGRIP, 25280); 
DELETE FROM `creature_equip_template` WHERE `entry` IN (@NPC_THALORIEN_DAWNSEEKER, @NPC_SUNWELL_DEFENDER, @NPC_MORLEN_COLDGRIP, @NPC_QUELDELAR_02);
INSERT INTO `creature_equip_template` (`entry`, `id`, `itemEntry1`, `itemEntry2`, `itemEntry3`) VALUES
(@NPC_THALORIEN_DAWNSEEKER, 1, @ITEM_EQUIP_QUELDELAR, NULL, NULL),
(@NPC_SUNWELL_DEFENDER, 1, 34285, 34285, 24319),
(@NPC_MORLEN_COLDGRIP, 1, 44249, NULL, NULL),
(@NPC_QUELDELAR_02, 1, @ITEM_EQUIP_QUELDELAR, NULL, NULL);
DELETE FROM `creature_bytes` WHERE `guid` IN (@CGUID+52, @CGUID+53, @CGUID+55, @CGUID+56);
INSERT INTO `creature_bytes` (`guid`, `index`, `bytes`) VALUES
(@CGUID+52, 0, 1),
(@CGUID+53, 0, 1),
(@CGUID+55, 0, 8),
(@CGUID+56, 0, 8);
DELETE FROM `gameobject_template` WHERE `entry` IN (@GO_SPELLFOCUS_SUNWELL, 300246, 401013, @GO_CLEANSED_QUELDELAR, @GO_PORTAL_TO_DALARAN);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `faction`, `flags`, `size`, `questItem1`, `questItem2`, `questItem3`, `questItem4`, `questItem5`, `questItem6`, `data0`, `data1`, `data2`, `data3`, `data4`, `data5`, `data6`, `data7`, `data8`, `data9`, `data10`, `data11`, `data12`, `data13`, `data14`, `data15`, `data16`, `data17`, `data18`, `data19`, `data20`, `data21`, `data22`, `data23`, `AIName`, `ScriptName`, `WDBVerified`) VALUES
(@GO_SPELLFOCUS_SUNWELL, 8, 299, "Sunwell", "", "", "", 0, 0, 1, 0, 0, 0, 0, 0, 0, 1641, 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "", "", 1),
(@GO_CLEANSED_QUELDELAR, 3, 9310, "Quel'Delar", "", "", "", 0, 20, 1.5, @ITEM_RESTORED_QUELDELAR, 0, 0, 0, 0, 0, 43, @GO_CLEANSED_QUELDELAR, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "", "", 12340),
(@GO_PORTAL_TO_DALARAN, 22, 8111, "Portal to Dalaran", "", "", "", 0, 0, 1, 0, 0, 0, 0, 0, 0, @SPELL_TELEPORT_TO_DALARAN, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "", "", 12340);
DELETE FROM `gameobject_loot_template` WHERE `item` = @ITEM_RESTORED_QUELDELAR;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(@GO_CLEANSED_QUELDELAR, @ITEM_RESTORED_QUELDELAR, -100, 1, 0, 1, 1);
DELETE FROM `gameobject` WHERE `id` IN (@GO_SPELLFOCUS_SUNWELL, 300246, 401013, @GO_CLEANSED_QUELDELAR, @GO_PORTAL_TO_DALARAN);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@OGUID+0, @GO_SPELLFOCUS_SUNWELL, 580, 1, @PHASE, 1694.95, 604.023, 28.149, 5.958, 0, 0, 0.162079, -0.986778, 120, 100, 1),
(@OGUID+1, @GO_CLEANSED_QUELDELAR, 580, 1, @PHASE, 1694.95, 604.023, 28.149, 5.958, 0, 0, 0.162079, -0.986778, -120, 100, 1),
(@OGUID+2, @GO_PORTAL_TO_DALARAN, 580, 1, @PHASE, 1734.9, 595.374, 28.0503, 5.41844, 0, 0, 0.419024, -0.907975, 120, 100, 1),
(@OGUID+3, @GO_PORTAL_TO_DALARAN, 580, 1, @PHASE, 1665.36, 663.08, 28.0503, 2.36247, 0, 0, 0.925075, 0.379784, 120, 100, 1);
DELETE FROM `event_scripts` WHERE `id` = @EVENT_SCRIPT_ID;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`) VALUES
(@EVENT_SCRIPT_ID, 0, 9, @OGUID+1, 300, 0, 0, 0, 0, 0);
DELETE FROM `gossip_menu` WHERE `entry` IN (@NPC_THALORIEN_DAWNSEEKER_REMAINS, @GOSSIP_THALORIEN_DAWNSEEKER_REMAINS, @GOSSIP_WARDEN_OF_THE_SUNWELL);
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
(@GOSSIP_THALORIEN_DAWNSEEKER_REMAINS, @NPC_TEXT_THALORIEN_DAWNSEEKER_REMAINS+0),
(@GOSSIP_WARDEN_OF_THE_SUNWELL, @NPC_TEXT_WARDEN_OF_THE_SUNWELL+0),
(@GOSSIP_WARDEN_OF_THE_SUNWELL, @NPC_TEXT_WARDEN_OF_THE_SUNWELL+1);
DELETE FROM `npc_text` WHERE `id` IN (@NPC_TEXT_THALORIEN_DAWNSEEKER_REMAINS+0, @NPC_TEXT_WARDEN_OF_THE_SUNWELL+0, @NPC_TEXT_WARDEN_OF_THE_SUNWELL+1);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `lang0`, `prob0`, `em0_0`, `em0_1`, `em0_2`, `em0_3`, `em0_4`, `em0_5`, `text1_0`, `text1_1`, `lang1`, `prob1`, `em1_0`, `em1_1`, `em1_2`, `em1_3`, `em1_4`, `em1_5`, `text2_0`, `text2_1`, `lang2`, `prob2`, `em2_0`, `em2_1`, `em2_2`, `em2_3`, `em2_4`, `em2_5`, `text3_0`, `text3_1`, `lang3`, `prob3`, `em3_0`, `em3_1`, `em3_2`, `em3_3`, `em3_4`, `em3_5`, `text4_0`, `text4_1`, `lang4`, `prob4`, `em4_0`, `em4_1`, `em4_2`, `em4_3`, `em4_4`, `em4_5`, `text5_0`, `text5_1`, `lang5`, `prob5`, `em5_0`, `em5_1`, `em5_2`, `em5_3`, `em5_4`, `em5_5`, `text6_0`, `text6_1`, `lang6`, `prob6`, `em6_0`, `em6_1`, `em6_2`, `em6_3`, `em6_4`, `em6_5`, `text7_0`, `text7_1`, `lang7`, `prob7`, `em7_0`, `em7_1`, `em7_2`, `em7_3`, `em7_4`, `em7_5`, `WDBVerified`) VALUES
(@NPC_TEXT_THALORIEN_DAWNSEEKER_REMAINS+0, "These appear to be the remains of Thalorien Dawnseeker, the last wielder of Quel'Delar.", "", 0, 1, 0, 1, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0,0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, 15595),
(@NPC_TEXT_WARDEN_OF_THE_SUNWELL+0, "Only those who have the ranger general's approval may enter the Sunwell Plateau.", "Only those who have the ranger general's approval may enter the Sunwell Plateau.", 0, 1, 0, 1, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0,0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, 12340),
(@NPC_TEXT_WARDEN_OF_THE_SUNWELL+1, "I will escort you into the Sunwell when you're ready.", "I will escort you into the Sunwell when you're ready.", 0, 1, 0, 1, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0,0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, "", "", 0, 0, 0, 0, 0, 0, 0, 0, 12340);
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (@NPC_THALORIEN_DAWNSEEKER_REMAINS, @GOSSIP_THALORIEN_DAWNSEEKER_REMAINS, @GOSSIP_WARDEN_OF_THE_SUNWELL);
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES
(@GOSSIP_THALORIEN_DAWNSEEKER_REMAINS, 0, 0, "Examine the remains.", 1, 1),
(@GOSSIP_WARDEN_OF_THE_SUNWELL, 0, 0, "I'm ready to enter the Sunwell.", 1, 1);
DELETE FROM `gossip_scripts` WHERE `id` = @NPC_THALORIEN_DAWNSEEKER_REMAINS;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_THALORIEN_DAWNSEEKER_REMAINS, @NPC_THALORIEN_DAWNSEEKER, @NPC_SUNWELL_DEFENDER, @NPC_MORLEN_COLDGRIP, @NPC_SCOURGE_ZOMBIE, @NPC_GHOUL_INVADER, @NPC_CRYPT_RAIDER, @NPC_LADY_LIADRIN, @NPC_WARDEN_OF_THE_SUNWELL, @NPC_CHAMBERLAIN_GALIROS, @NPC_SUNWELL_HONOR_GUARD, @NPC_LORTHEMAR_THERON, @NPC_GRAND_MAGISTER_ROMMATH, @NPC_CAPTAIN_AURIC_SUNCHASER);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_THALORIEN_DAWNSEEKER_REMAINS, @NPC_THALORIEN_DAWNSEEKER, @NPC_SUNWELL_DEFENDER, @NPC_MORLEN_COLDGRIP, @NPC_SCOURGE_ZOMBIE, @NPC_GHOUL_INVADER, @NPC_CRYPT_RAIDER, @NPC_LADY_LIADRIN, @NPC_WARDEN_OF_THE_SUNWELL, @NPC_CHAMBERLAIN_GALIROS, @NPC_SUNWELL_HONOR_GUARD, @NPC_LORTHEMAR_THERON, @NPC_GRAND_MAGISTER_ROMMATH, @NPC_CAPTAIN_AURIC_SUNCHASER) AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_CHAMBERLAIN_GALIROS*100, @NPC_THALORIEN_DAWNSEEKER*100, @NPC_SUNWELL_DEFENDER*100, @NPC_MORLEN_COLDGRIP*100, @NPC_THALORIEN_DAWNSEEKER*101) AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@NPC_THALORIEN_DAWNSEEKER_REMAINS, 0, 0, 0, 62, 0, 100, 0, @GOSSIP_THALORIEN_DAWNSEEKER_REMAINS, 0, 120000, 120000, 12, @NPC_THALORIEN_DAWNSEEKER, 8, 0, 0, 0, 0, 8, 0, 0, 0, 11795.246094, -7072.280273, 26.329590, 5.754023, "Nepenthe-Thalorien Dawnseeker - On gossip select - Summon Thalorien Dawnseeker"), -- Thalorien Dawnseeker
(@NPC_THALORIEN_DAWNSEEKER_REMAINS, 0, 1, 0, 62, 0, 100, 0, @GOSSIP_THALORIEN_DAWNSEEKER_REMAINS, 0, 120000, 120000, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On gossip select - Close gossip"),
(@NPC_THALORIEN_DAWNSEEKER_REMAINS, 0, 2, 0, 62, 0, 100, 0, @GOSSIP_THALORIEN_DAWNSEEKER_REMAINS, 0, 120000, 120000, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On gossip select - Remove Gossip NpcFlag"),
(@NPC_THALORIEN_DAWNSEEKER, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_THALORIEN_DAWNSEEKER*100, 0, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - Just Summoned - Start Script 1"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SUNWELL_DEFENDER, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 11806.836, -7077.443, 26.086, 2.344, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Summon Sunwell Defender"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SUNWELL_DEFENDER, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 11802.845, -7080.855, 26.151, 2.270, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Summon Sunwell Defender"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SUNWELL_DEFENDER, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 11805.415, -7078.557, 26.102, 2.262, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Summon Sunwell Defender"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SUNWELL_DEFENDER, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 11804.166, -7079.762, 26.085, 2.262, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Summon Sunwell Defender"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SUNWELL_DEFENDER, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 11801.471, -7081.860, 26.177, 2.266, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Summon Sunwell Defender"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SUNWELL_DEFENDER, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 11805.028, -7075.390, 25.771, 2.411, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Summon Sunwell Defender"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SUNWELL_DEFENDER, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 11803.773, -7076.438, 25.855, 2.304, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Summon Sunwell Defender"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 7, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SUNWELL_DEFENDER, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 11802.566, -7077.515, 26.043, 2.302, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Summon Sunwell Defender"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 8, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SUNWELL_DEFENDER, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 11801.167, -7078.827, 26.167, 2.258, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Summon Sunwell Defender"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SUNWELL_DEFENDER, 3, 120000, 0, 0, 0, 8, 0, 0, 0, 11799.792, -7080.014, 26.201, 2.352, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Summon Sunwell Defender"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 10, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Say Line 0"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 11, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Say Line 1"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 12, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Say Line 2"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 13, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Say Line 3"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 14, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, @SPELL_AOE_PING, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Cast AoE Ping"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 15, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 5, 66, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Emote Salute"), -- end of text towards sunwell defenders which withdraw in 2 seconds
(@NPC_SUNWELL_DEFENDER, 0, 0, 0, 8, 0, 100, 0, @SPELL_AOE_PING, 0, 0, 0, 80, @NPC_SUNWELL_DEFENDER*100, 0, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sunwell Defender - On Spellhit - Start Script"),
(@NPC_SUNWELL_DEFENDER*100, 9, 0, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 5, 66, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sunwell Defender - On Script - Emote Salute"),
(@NPC_SUNWELL_DEFENDER*100, 9, 1, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 66, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0.023839, "Nepenthe-Sunwell Defender - On Script - Set Orientation"),
(@NPC_SUNWELL_DEFENDER*100, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sunwell Defender - On Script - Set Run"),
(@NPC_SUNWELL_DEFENDER*100, 9, 3, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 11986.193359, -7068.730469, 38.139629, 0.023839, "Nepenthe-Sunwell Defender - On Script - Move to Pos"),
(@NPC_SUNWELL_DEFENDER*100, 9, 4, 0, 0, 0, 100, 0, 10000, 10000, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Sunwell Defender - On Script - Despawn"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 16, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 11794.162109, -7070.793457, 26.214043, 2.255155, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Move to Pos"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 17, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 11786.656250, -7063.110840, 25.771124, 2.341548, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Move to Pos"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 18, 0, 0, 0, 100, 0, 0, 0, 0, 0, 101, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 11786.656250, -7063.110840, 25.771124, 2.341548, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Set Home Pos"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 19, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 12, @NPC_MORLEN_COLDGRIP, 1, 180000, 0, 0, 0, 8, 0, 0, 0, 11767.529297, -7049.107422, 25.226686, 5.748925, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Summon Morlen Coldgrip"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 20, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 17, @EMOTE_READY1H, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Emote StateReady1H"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 21, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Say Line 4"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 22, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Yell Line 5"),
(@NPC_THALORIEN_DAWNSEEKER*100, 9, 23, 0, 0, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 1 - Set Run"),
(@NPC_MORLEN_COLDGRIP, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_MORLEN_COLDGRIP*100, 0, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - Just Summoned - Start Script"),
(@NPC_MORLEN_COLDGRIP*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 20, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Script - Disable Autoattack"),
(@NPC_MORLEN_COLDGRIP*100, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Script - Stop Combat Movement"),
(@NPC_MORLEN_COLDGRIP*100, 9, 2, 0, 0, 0, 100, 0, 22000, 22000, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Script - Say Line 0"),
(@NPC_MORLEN_COLDGRIP*100, 9, 3, 0, 0, 0, 100, 0, 7000, 7000, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Script - Say Line 1"),
(@NPC_MORLEN_COLDGRIP*100, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SCOURGE_ZOMBIE, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11769.778, -7070.701, 23.931, 6.239, "Nepenthe-Morlen Coldgrip - On Script - Summon Scourge Zombie"),
(@NPC_MORLEN_COLDGRIP*100, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SCOURGE_ZOMBIE, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11769.919, -7067.470, 24.037, 6.239, "Nepenthe-Morlen Coldgrip - On Script - Summon Scourge Zombie"),
(@NPC_MORLEN_COLDGRIP*100, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SCOURGE_ZOMBIE, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11770.075, -7063.904, 24.154, 6.239, "Nepenthe-Morlen Coldgrip - On Script - Summon Scourge Zombie"),
(@NPC_MORLEN_COLDGRIP*100, 9, 7, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SCOURGE_ZOMBIE, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11770.239, -7060.148, 24.315, 6.239, "Nepenthe-Morlen Coldgrip - On Script - Summon Scourge Zombie"),
(@NPC_MORLEN_COLDGRIP*100, 9, 8, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_SCOURGE_ZOMBIE, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11770.386, -7056.805, 24.500, 6.239, "Nepenthe-Morlen Coldgrip - On Script - Summon Scourge Zombie"),
(@NPC_SCOURGE_ZOMBIE, 0, 0, 1, 1, 0, 100, 1, 1000, 1000, 0, 0, 19, @UNIT_FLAG_UNATTACKABLE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Scourge Zombie - OOC - Set Attackable"),
(@NPC_SCOURGE_ZOMBIE, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Scourge Zombie - OOC - Set Run"),
(@NPC_SCOURGE_ZOMBIE, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 11986.193359, -7068.730469, 38.139629, 0.023839, "Nepenthe-Scourge Zombie - OOC - Move to Pos"),
(@NPC_SCOURGE_ZOMBIE, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 11, @NPC_THALORIEN_DAWNSEEKER, 50, 0, 0, 0, 0, 0, "Nepenthe-Scourge Zombie - OOC - Attack Start"),
(@NPC_SCOURGE_ZOMBIE, 0, 4, 0, 0, 0, 100, 0, 1000, 6000, 11000, 15000, 11, 49861, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Scourge Zombie - IC - Cast Infected Bite"),
(@NPC_THALORIEN_DAWNSEEKER, 0, 1, 0, 0, 0, 100, 0, 5000, 7000, 15000, 15000, 11, 67541, 3, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - IC - Cast Bladestorm"),
(@NPC_THALORIEN_DAWNSEEKER, 0, 2, 0, 0, 0, 100, 0, 2000, 2000, 13000, 13000, 11, 67542, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - IC - Cast Mortal Strike"),
(@NPC_THALORIEN_DAWNSEEKER, 0, 3, 0, 0, 0, 100, 0, 19000, 19000, 19000, 19000, 11, 67716, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - IC - Cast Whirlwind"),
(@NPC_THALORIEN_DAWNSEEKER, 0, 4, 0, 0, 0, 100, 0, 1000, 1000, 8000, 8000, 11, 57846, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - IC - Cast Heroic Strike"),
(@NPC_MORLEN_COLDGRIP*100, 9, 9, 0, 0, 0, 100, 0, 19000, 19000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Script - Say Line 2"),
(@NPC_MORLEN_COLDGRIP*100, 9, 10, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_GHOUL_INVADER, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11769.778, -7070.701, 23.931, 6.239, "Nepenthe-Morlen Coldgrip - On Script - Summon Ghoul Invader"),
(@NPC_MORLEN_COLDGRIP*100, 9, 11, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_GHOUL_INVADER, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11769.919, -7067.470, 24.037, 6.239, "Nepenthe-Morlen Coldgrip - On Script - Summon Ghoul Invader"),
(@NPC_MORLEN_COLDGRIP*100, 9, 12, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_GHOUL_INVADER, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11770.075, -7063.904, 24.154, 6.239, "Nepenthe-Morlen Coldgrip - On Script - Summon Ghoul Invader"),
(@NPC_MORLEN_COLDGRIP*100, 9, 13, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_GHOUL_INVADER, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11770.239, -7060.148, 24.315, 6.239, "Nepenthe-Morlen Coldgrip - On Script - Summon Ghoul Invader"),
(@NPC_MORLEN_COLDGRIP*100, 9, 14, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_GHOUL_INVADER, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11770.386, -7056.805, 24.500, 6.239, "Nepenthe-Morlen Coldgrip - On Script - Summon Ghoul Invader"),
(@NPC_GHOUL_INVADER, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 19, @UNIT_FLAG_UNATTACKABLE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ghoul Invader - Just Summoned - Set Attackable"),
(@NPC_GHOUL_INVADER, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ghoul Invader - Just Summoned - Set Run"),
(@NPC_GHOUL_INVADER, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 11986.193359, -7068.730469, 38.139629, 0.023839, "Nepenthe-Ghoul Invader - Just Summoned - Move to Pos"),
(@NPC_GHOUL_INVADER, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 11, @NPC_THALORIEN_DAWNSEEKER, 50, 0, 0, 0, 0, 0, "Nepenthe-Ghoul Invader - Just Summoned - Attack Start"),
(@NPC_GHOUL_INVADER, 0, 4, 0, 0, 0, 100, 0, 3500, 5700, 12000, 17500, 11, 38056, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Ghoul Invader - IC - Cast Flesh Rip"),
(@NPC_MORLEN_COLDGRIP*100, 9, 15, 0, 0, 0, 100, 0, 24000, 24000, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Script - Say Line 3"),
(@NPC_MORLEN_COLDGRIP*100, 9, 16, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_CRYPT_RAIDER, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11761.882, -7056.384, 25.185, 6.149, "Nepenthe-Morlen Coldgrip - On Script - Summon Crypt Raider"),
(@NPC_MORLEN_COLDGRIP*100, 9, 17, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_CRYPT_RAIDER, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11760.977, -7063.072, 25.252, 6.149, "Nepenthe-Morlen Coldgrip - On Script - Summon Crypt Raider"),
(@NPC_MORLEN_COLDGRIP*100, 9, 18, 0, 0, 0, 100, 0, 0, 0, 0, 0, 12, @NPC_CRYPT_RAIDER, 1, 120000, 0, 0, 0, 8, 0, 0, 0, 11760.029, -7070.071, 24.528, 6.149, "Nepenthe-Morlen Coldgrip - On Script - Summon Crypt Raider"),
(@NPC_CRYPT_RAIDER, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 19, @UNIT_FLAG_UNATTACKABLE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Crypt Raider - Just Summoned - Set Attackable"),
(@NPC_CRYPT_RAIDER, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Crypt Raider - Just Summoned - Set Run"),
(@NPC_CRYPT_RAIDER, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 11986.193359, -7068.730469, 38.139629, 0.023839, "Nepenthe-Crypt Raider - Just Summoned - Move to Pos"),
(@NPC_CRYPT_RAIDER, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 11, @NPC_THALORIEN_DAWNSEEKER, 50, 0, 0, 0, 0, 0, "Nepenthe-Crypt Raider - Just Summoned - Attack Start"),
(@NPC_CRYPT_RAIDER, 0, 4, 5, 4, 0, 100, 0, 0, 0, 0, 0, 11, 31600, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Crypt Raider - On Aggro - Cast Crypt Scarabs"),
(@NPC_CRYPT_RAIDER, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Crypt Raider - On Aggro - Stop Combat Movement"),
(@NPC_CRYPT_RAIDER, 0, 6, 0, 0, 0, 100, 0, 3000, 6000, 9000, 12000, 11, 31600, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Crypt Raider - IC - Cast Crypt Scarabs"),
(@NPC_MORLEN_COLDGRIP*100, 9, 19, 0, 0, 0, 100, 0, 32000, 32000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Script - Say Line 4"),
(@NPC_MORLEN_COLDGRIP*100, 9, 20, 0, 0, 0, 100, 0, 0, 0, 0, 0, 19, @UNIT_FLAG_UNATTACKABLE, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Script - Set Attackable"),
(@NPC_MORLEN_COLDGRIP*100, 9, 21, 0, 0, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Script - Set Run"),
(@NPC_MORLEN_COLDGRIP*100, 9, 22, 0, 0, 0, 100, 0, 0, 0, 0, 0, 20, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Script - Enable Autoattack"),
(@NPC_MORLEN_COLDGRIP*100, 9, 23, 0, 0, 0, 100, 0, 0, 0, 0, 0, 21, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Script - Enable Combat Movement"),
(@NPC_MORLEN_COLDGRIP*100, 9, 24, 0, 0, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 11986.193359, -7068.730469, 38.139629, 0.023839, "Nepenthe-Morlen Coldgrip - On Script - Move to Pos"),
(@NPC_MORLEN_COLDGRIP*100, 9, 25, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 49, 0, 0, 0, 0, 0, 0, 11, @NPC_THALORIEN_DAWNSEEKER, 50, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Script - Attack Start"),
(@NPC_MORLEN_COLDGRIP, 0, 1, 0, 0, 0, 100, 0, 2000, 3000, 9000, 15000, 11, 50688, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - IC - Cast Plague Strike"),
(@NPC_MORLEN_COLDGRIP, 0, 2, 0, 6, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 11, @NPC_THALORIEN_DAWNSEEKER, 50, 0, 0, 0, 0, 0, "Nepenthe-Morlen Coldgrip - On Death - Set Data 1 Thalorien Dawnseeker"),
(@NPC_THALORIEN_DAWNSEEKER, 0, 5, 6, 38, 0, 100, 0, 1, 1, 0, 0, 11, @SPELL_THALORIEN_DAWNSEEKER_CREDIT, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Data Set - KC"),
(@NPC_THALORIEN_DAWNSEEKER, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_THALORIEN_DAWNSEEKER*101, 0, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Data Set - Start Script 2"),
(@NPC_THALORIEN_DAWNSEEKER, 0, 7, 0, 6, 0, 100, 0, 0, 0, 0, 0, 81, 1, 0, 0, 0, 0, 0, 11, @NPC_THALORIEN_DAWNSEEKER_REMAINS, 50, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Death - Set back Gossip NpcFlag"),
(@NPC_THALORIEN_DAWNSEEKER*101, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 2 - Set Run"),
(@NPC_THALORIEN_DAWNSEEKER*101, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 11786.656250, -7063.110840, 25.771124, 2.341548, "Nepenthe-Thalorien Dawnseeker - On Script 2 - Move to Pos"),
(@NPC_THALORIEN_DAWNSEEKER*101, 9, 2, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 1, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 2 - Say Line 6"),
(@NPC_THALORIEN_DAWNSEEKER*101, 9, 3, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 1, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 2 - Say Line 7"),
(@NPC_THALORIEN_DAWNSEEKER*101, 9, 4, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 11, @SPELL_QUELDELAR_UNEQUIP_DISARM, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 2 - Cast Unequip Quel'Delar"),
(@NPC_THALORIEN_DAWNSEEKER*101, 9, 5, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 1, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 2 - Say Line 8"),
(@NPC_THALORIEN_DAWNSEEKER*101, 9, 6, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 1, 9, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 2 - Say Line 9"), -- end of text
(@NPC_THALORIEN_DAWNSEEKER*101, 9, 7, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 90, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 2 - Set bytes Kneel"),
(@NPC_THALORIEN_DAWNSEEKER*101, 9, 8, 0, 0, 0, 100, 0, 0, 0, 0, 0, 81, 1, 0, 0, 0, 0, 0, 11, @NPC_THALORIEN_DAWNSEEKER_REMAINS, 50, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 2 - Set back Gossip NpcFlag"),
(@NPC_THALORIEN_DAWNSEEKER*101, 9, 9, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Thalorien Dawnseeker - On Script 2 - Despawn"),
(@NPC_WARDEN_OF_THE_SUNWELL, 0, 0, 0, 62, 0, 100, 0, @GOSSIP_WARDEN_OF_THE_SUNWELL, 0, 0, 0, 85, @SPELL_TELEPORT_INTO_SUNWELL, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warden of the Sunwell - On Gossip Select - Cast Teleport Into Sunwell"), -- The Purification of Quel'Delar
(@NPC_WARDEN_OF_THE_SUNWELL, 0, 1, 0, 62, 0, 100, 0, @GOSSIP_WARDEN_OF_THE_SUNWELL, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Warden of the Sunwell - On Gossip Select - Close Gossip"),
(@NPC_CHAMBERLAIN_GALIROS, 0, 0, 1, 10, 0, 100, 0, 1, 30, 180000, 180000, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Chamberlain Galiros - On LoS - Yell Line 0"),
(@NPC_CHAMBERLAIN_GALIROS, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 80, @NPC_CHAMBERLAIN_GALIROS*100, 0, 2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Chamberlain Galiros - On LoS - Start Script"),
(@NPC_CHAMBERLAIN_GALIROS*100, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Chamberlain Galiros - On Script - Say Line 0"),
(@NPC_SUNWELL_HONOR_GUARD, 0, 0, 0, 10, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Chamberlain Galiros - On LoS - Yell Line 0");
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_THALORIEN_DAWNSEEKER_REMAINS, @NPC_THALORIEN_DAWNSEEKER, @NPC_MORLEN_COLDGRIP, @NPC_LADY_LIADRIN, @NPC_BLOOD_ELF_PILGRIM, @NPC_WARDEN_OF_THE_SUNWELL, @NPC_CHAMBERLAIN_GALIROS, @NPC_SUNWELL_HONOR_GUARD, @NPC_LORTHEMAR_THERON, @NPC_GRAND_MAGISTER_ROMMATH, @NPC_CAPTAIN_AURIC_SUNCHASER);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_THALORIEN_DAWNSEEKER, 0, 0, "We must defend the Sunwell from the enemy at all costs.", 12, 0, 100, 1, 0, @SOUND_ID_THALORIEN_DAWNSEEKER+0, "Thalorien Dawnseeker"), -- Thalorien Dawnseeker
(@NPC_THALORIEN_DAWNSEEKER, 1, 0, "I am ordering you to withdraw to the Sunwell proper to help prepare the defenses.", 12, 0, 100, 25, 0, @SOUND_ID_THALORIEN_DAWNSEEKER+1, "Thalorien Dawnseeker"),
(@NPC_THALORIEN_DAWNSEEKER, 2, 0, "I will make my stand here and buy you as much time as I am able. Use it well and make our prince proud.", 12, 0, 100, 1, 0, @SOUND_ID_THALORIEN_DAWNSEEKER+2, "Thalorien Dawnseeker"),
(@NPC_THALORIEN_DAWNSEEKER, 3, 0, "It has been a great honor to fight beside you in defense of our land and our people.", 12, 0, 100, 2, 0, @SOUND_ID_THALORIEN_DAWNSEEKER+3, "Thalorien Dawnseeker"),
(@NPC_THALORIEN_DAWNSEEKER, 4, 0, "You, stranger... you are not one of my soldiers. Will you stay and stand with me to face the enemy?", 12, 0, 100, 1, 0, @SOUND_ID_THALORIEN_DAWNSEEKER+4, "Thalorien Dawnseeker"),
(@NPC_THALORIEN_DAWNSEEKER, 5, 0, "Listen well, Scourge defilers. None of you will reach the Sunwell so long as I stand!", 14, 0, 100, 15, 0, @SOUND_ID_THALORIEN_DAWNSEEKER+5, "Thalorien Dawnseeker"),
(@NPC_MORLEN_COLDGRIP, 0, 0, "You will fall as your lands and your city have before you. My lord will win a great victory here, and none will remember your name!", 14, 0, 100, 1, 0, 0, "Morlen Coldgrip"),
(@NPC_MORLEN_COLDGRIP, 1, 0, "Forward!", 14, 0, 100, 25, 0, 0, "Morlen Coldgrip"),
(@NPC_MORLEN_COLDGRIP, 2, 0, "Ghouls, slay this pathetic high elf!", 14, 0, 100, 0, 0, 0, "Morlen Coldgrip"),
(@NPC_MORLEN_COLDGRIP, 3, 0, "You will fall before the might of the Scourge. Crypt raiders, attack!", 14, 0, 100, 0, 0, 0, "Morlen Coldgrip"),
(@NPC_MORLEN_COLDGRIP, 4, 0, "I shall kill you myself!", 14, 0, 100, 0, 0, 0, "Morlen Coldgrip"),
(@NPC_THALORIEN_DAWNSEEKER, 6, 0, "I... I wasn't meant to survive this attack.", 12, 0, 100, 0, 0, @SOUND_ID_THALORIEN_DAWNSEEKER+6, "Thalorien Dawnseeker"),
(@NPC_THALORIEN_DAWNSEEKER, 7, 0, "Why has this happened? Why have you come here?", 12, 0, 100, 0, 0, @SOUND_ID_THALORIEN_DAWNSEEKER+7, "Thalorien Dawnseeker"),
(@NPC_THALORIEN_DAWNSEEKER, 8, 0, "It's Quel'Delar! You possess the sword!", 12, 0, 100, 0, 0, @SOUND_ID_THALORIEN_DAWNSEEKER+8, "Thalorien Dawnseeker"),
(@NPC_THALORIEN_DAWNSEEKER, 9, 0, "I don't know how, but the blade has chosen you to be its new wielder. Take it with my blessing, and wield it against the Scourge as I once did.", 12, 0, 100, 0, 0, @SOUND_ID_THALORIEN_DAWNSEEKER+9, "Thalorien Dawnseeker"),
(@NPC_LADY_LIADRIN, 0, 0, "My brothers and sisters, words cannot describe what I felt upon seeing the Sunwell rekindled.", 12, 0, 100, 0, 0, 0, "Lady Liadrin"), -- The Purification of Quel'Delar
(@NPC_LADY_LIADRIN, 1, 0, "In that moment, the Light revealed to me the truth of the terrible things I had done.", 12, 0, 100, 0, 0, 0, "Lady Liadrin"),
(@NPC_LADY_LIADRIN, 2, 0, "Our people had walked a dark path and mine was among the darkest of them all.", 12, 0, 100, 0, 0, 0, "Lady Liadrin"),
(@NPC_LADY_LIADRIN, 3, 0, "But the Light showed me that I was not lost. It helped me to find the strength to survive in spite of all that had happened and all the evil I had wrought.", 12, 0, 100, 0, 0, 0, "Lady Liadrin"),
(@NPC_LADY_LIADRIN, 4, 0, "It is a strength that we sin'dorei all share. It is a strength we will need to free ourselves of the addiction ravaging our people.", 12, 0, 100, 0, 0, 0, "Lady Liadrin"),
(@NPC_LADY_LIADRIN, 5, 0, "It will be the most difficult battle we have ever faced, but our resolve and the power of the Sunwell will sustain us until we have been restored to our greatness.", 12, 0, 100, 0, 0, 0, "Lady Liadrin"),
(@NPC_BLOOD_ELF_PILGRIM, 0, 0, "Well said, my lady. We sin'dorei will be free and we shall be great again!", 12, 0, 100, 0, 0, 0, "Blood Elf Pilgrim"),
(@NPC_CHAMBERLAIN_GALIROS, 0, 0, "My lord and ladies, I present $N, bearer of Quel'Delar.", 14, 0, 100, 0, 0, 0, "Chamberlain Galiros"),
(@NPC_SUNWELL_HONOR_GUARD, 0, 0, "Can that really be Quel'Delar?", 12, 0, 100, 0, 0, 0, "Sunwell Honor Guard"),
(@NPC_LORTHEMAR_THERON, 0, 0, "We shall see.", 12, 0, 100, 0, 0, 0, "Lor'Themar Theron"),
(@NPC_GRAND_MAGISTER_ROMMATH, 0, 0, "Look at it, Lor'Themar. It is certainly Quel'Delar.", 12, 0, 100, 0, 0, 0, "Grand Magister Rommath"),
(@NPC_LORTHEMAR_THERON, 1, 0, "It indeed is Quel'Delar. I had not thought I'd live to see the day when Thalorien Dawnseeker's legendary sword would be restored to us.", 12, 0, 100, 0, 0, 0, "Lor'Themar Theron"),
(@NPC_LORTHEMAR_THERON, 2, 0, "You are a hero and an inspiration to the sin'dorei, $N, a symbol of our endurance in the face of tragedy and treachery.", 12, 0, 100, 0, 0, 0, "Lor'Themar Theron"),
(@NPC_GRAND_MAGISTER_ROMMATH, 1, 0, "The regent speaks truly, $N. Thalorien's sacrifice could not prevent the fall of this very Sunwell.", 12, 0, 100, 0, 0, 0, "Grand Magister Rommath"),
(@NPC_GRAND_MAGISTER_ROMMATH, 2, 0, "When you found the sword, it was broken and abandoned, much like Silvermoon after Kael'thas' betrayal.", 12, 0, 100, 0, 0, 0, "Grand Magister Rommath"),
(@NPC_GRAND_MAGISTER_ROMMATH, 3, 0, "Let Quel'Delar be a sign that we will never give up, that we will face any enemy without fear.", 12, 0, 100, 0, 0, 0, "Grand Magister Rommath"),
(@NPC_CAPTAIN_AURIC_SUNCHASER, 0, 0, "Quel'Delar is not held in high esteem by the sin'dorei alone. It holds a place in the heart of all children of Silvermoon.", 12, 0, 100, 0, 0, 0, "Captain Auric Sunchaser"),
(@NPC_CAPTAIN_AURIC_SUNCHASER, 1, 0, "This blade has been returned to us for a reason, my lords. Now is the time to rally behind the bearer of Quel'Delar and avenge the destruction of Silvermoon and the Sunwell.", 12, 0, 100, 0, 0, 0, "Captain Auric Sunchaser"),
(@NPC_GRAND_MAGISTER_ROMMATH, 4, 0, "Reclaim the sword, $N, and bear it through that portal to Dalaran. Archmage Aethas Sunreaver will be waiting to congratulate you.", 12, 0, 100, 0, 0, 0, "Grand Magister Rommath");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (14, 15) AND `SourceGroup` IN (@NPC_THALORIEN_DAWNSEEKER_REMAINS, @GOSSIP_THALORIEN_DAWNSEEKER_REMAINS, @GOSSIP_WARDEN_OF_THE_SUNWELL);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, @GOSSIP_THALORIEN_DAWNSEEKER_REMAINS, 0, 0, 9, @QUEST_THALORIEN_DAWNSEEKER_ALLIANCE, 0, 0, 0, "", "Only show gossip menu if player is on quest"),
(15, @GOSSIP_THALORIEN_DAWNSEEKER_REMAINS, 0, 1, 9, @QUEST_THALORIEN_DAWNSEEKER_HORDE, 0, 0, 0, "", "Only show gossip menu if player is on quest"),
(14, @GOSSIP_WARDEN_OF_THE_SUNWELL, @NPC_TEXT_WARDEN_OF_THE_SUNWELL+0, 0, 9, @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID, 0, 0, 0, "", "Only show gossip menu if player is on quest"),
(14, @GOSSIP_WARDEN_OF_THE_SUNWELL, @NPC_TEXT_WARDEN_OF_THE_SUNWELL+0, 1, 9, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_BLOOD_ELVES, 0, 0, 0, "", "Only show gossip menu if player is on quest"),
(14, @GOSSIP_WARDEN_OF_THE_SUNWELL, @NPC_TEXT_WARDEN_OF_THE_SUNWELL+0, 2, 9, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_HORDE, 0, 0, 0, "", "Only show gossip menu if player is on quest"),
(14, @GOSSIP_WARDEN_OF_THE_SUNWELL, @NPC_TEXT_WARDEN_OF_THE_SUNWELL+0, 3, 9, @QUEST_THE_PURIFICATION_OF_QUELDELAR_ALLIANCE_PRIEST_SHAMAN_DRUID, 0, 0, 0, "", "Only show gossip menu if player is on quest"),
(14, @GOSSIP_WARDEN_OF_THE_SUNWELL, @NPC_TEXT_WARDEN_OF_THE_SUNWELL+0, 4, 9, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_ALLIANCE, 0, 0, 0, "", "Only show gossip menu if player is on quest"),
(14, @GOSSIP_WARDEN_OF_THE_SUNWELL, @NPC_TEXT_WARDEN_OF_THE_SUNWELL+1, 0, 9, @QUEST_THE_PURIFICATION_OF_QUELDELAR_BLOOD_ELF_PRIEST, 0, 0, 0, "", "Only show gossip menu if player is on quest"),
(15, @GOSSIP_WARDEN_OF_THE_SUNWELL, 0, 0, 9, @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID, 0, 0, 0, "", "Only show gossip option if player is on quest"),
(15, @GOSSIP_WARDEN_OF_THE_SUNWELL, 0, 1, 9, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_BLOOD_ELVES, 0, 0, 0, "", "Only show gossip option if player is on quest"),
(15, @GOSSIP_WARDEN_OF_THE_SUNWELL, 0, 2, 9, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_HORDE, 0, 0, 0, "", "Only show gossip option if player is on quest"),
(15, @GOSSIP_WARDEN_OF_THE_SUNWELL, 0, 3, 9, @QUEST_THE_PURIFICATION_OF_QUELDELAR_ALLIANCE_PRIEST_SHAMAN_DRUID, 0, 0, 0, "", "Only show gossip option if player is on quest"),
(15, @GOSSIP_WARDEN_OF_THE_SUNWELL, 0, 4, 9, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_ALLIANCE, 0, 0, 0, "", "Only show gossip option if player is on quest"),
(15, @GOSSIP_WARDEN_OF_THE_SUNWELL, 0, 5, 9, @QUEST_THE_PURIFICATION_OF_QUELDELAR_BLOOD_ELF_PRIEST, 0, 0, 0, "", "Only show gossip option if player is on quest");
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = @SPELL_QUELDELAR_UNEQUIP_DISARM;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(@SPELL_QUELDELAR_UNEQUIP_DISARM, @SPELL_QUELDELAR_UNEQUIP_SMOKE, 0, "Quel'Delar unequip casts Smoke visual");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = @SPELL_SUNWELL_LIGHT_RAY;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 0, @SPELL_SUNWELL_LIGHT_RAY, 0, 31, 1, @NPC_QUELDELAR_01, 0, 0, "", "Sunwell Light Ray targets Quel'Delar");
DELETE FROM `spell_target_position` WHERE `id` IN (@SPELL_TELEPORT_INTO_SUNWELL, @SPELL_TELEPORT_TO_DALARAN);
INSERT INTO `spell_target_position`(`id`, `effIndex`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(@SPELL_TELEPORT_INTO_SUNWELL, 0, 580, 1788.911865, 648.928284, 71.204185, 2.171664),
(@SPELL_TELEPORT_TO_DALARAN, 0, 571, 5807.75, 588.24, 661.93, 1.7031);
-- Phasing
DELETE FROM `spell_area` WHERE `spell` = @SPELL_QUELDELAR_PHASE_SHIFT;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(@SPELL_QUELDELAR_PHASE_SHIFT, 4075, @QUEST_THE_HALLS_OF_REFLECTION_HORDE, 0, 1, 64, 0),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4075, @QUEST_THE_HALLS_OF_REFLECTION_ALLIANCE, 0, 1, 64, 0),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4075, @QUEST_THALORIEN_DAWNSEEKER_HORDE, 0, 1, 74, 0),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4075, @QUEST_THALORIEN_DAWNSEEKER_ALLIANCE, 0, 1, 74, 0),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4075, @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID, @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4075, @QUEST_THE_PURIFICATION_OF_QUELDELAR_BLOOD_ELF_PRIEST, @QUEST_THE_PURIFICATION_OF_QUELDELAR_BLOOD_ELF_PRIEST, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4075, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_BLOOD_ELVES, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_BLOOD_ELVES, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4075, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_HORDE, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_HORDE, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4075, @QUEST_THE_PURIFICATION_OF_QUELDELAR_ALLIANCE_PRIEST_SHAMAN_DRUID, @QUEST_THE_PURIFICATION_OF_QUELDELAR_ALLIANCE_PRIEST_SHAMAN_DRUID, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4075, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_ALLIANCE, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_ALLIANCE, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4080, @QUEST_THE_HALLS_OF_REFLECTION_HORDE, 0, 1, 64, 0),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4080, @QUEST_THE_HALLS_OF_REFLECTION_ALLIANCE, 0, 1, 64, 0),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4080, @QUEST_THALORIEN_DAWNSEEKER_HORDE, 0, 1, 74, 0),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4080, @QUEST_THALORIEN_DAWNSEEKER_ALLIANCE, 0, 1, 74, 0),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4080, @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID, @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4080, @QUEST_THE_PURIFICATION_OF_QUELDELAR_BLOOD_ELF_PRIEST, @QUEST_THE_PURIFICATION_OF_QUELDELAR_BLOOD_ELF_PRIEST, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4080, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_BLOOD_ELVES, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_BLOOD_ELVES, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4080, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_HORDE, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_HORDE, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4080, @QUEST_THE_PURIFICATION_OF_QUELDELAR_ALLIANCE_PRIEST_SHAMAN_DRUID, @QUEST_THE_PURIFICATION_OF_QUELDELAR_ALLIANCE_PRIEST_SHAMAN_DRUID, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4080, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_ALLIANCE, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_ALLIANCE, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4094, @QUEST_THE_HALLS_OF_REFLECTION_HORDE, 0, 1, 64, 0),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4094, @QUEST_THE_HALLS_OF_REFLECTION_ALLIANCE, 0, 1, 64, 0),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4094, @QUEST_THALORIEN_DAWNSEEKER_HORDE, 0, 1, 74, 0),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4094, @QUEST_THALORIEN_DAWNSEEKER_ALLIANCE, 0, 1, 74, 0),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4094, @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID, @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4094, @QUEST_THE_PURIFICATION_OF_QUELDELAR_BLOOD_ELF_PRIEST, @QUEST_THE_PURIFICATION_OF_QUELDELAR_BLOOD_ELF_PRIEST, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4094, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_BLOOD_ELVES, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_BLOOD_ELVES, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4094, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_HORDE, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_HORDE, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4094, @QUEST_THE_PURIFICATION_OF_QUELDELAR_ALLIANCE_PRIEST_SHAMAN_DRUID, @QUEST_THE_PURIFICATION_OF_QUELDELAR_ALLIANCE_PRIEST_SHAMAN_DRUID, 1, 11, 64),
(@SPELL_QUELDELAR_PHASE_SHIFT, 4094, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_ALLIANCE, @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_ALLIANCE, 1, 11, 64);
-- Class requirements
-- Cata
UPDATE `quest_template` SET `RequiredClasses` = 1104, `Method` = 2, `StartScript` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID WHERE `id` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID;
UPDATE `quest_template` SET `RequiredClasses` = 16, `Method` = 2, `StartScript` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID WHERE `id` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_BLOOD_ELF_PRIEST;
UPDATE `quest_template` SET `RequiredClasses` = 431, `Method` = 2, `StartScript` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID WHERE `id` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_BLOOD_ELVES;
UPDATE `quest_template` SET `RequiredClasses` = 431, `Method` = 2, `StartScript` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID WHERE `id` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_HORDE;
UPDATE `quest_template` SET `RequiredClasses` = 1104, `Method` = 2, `StartScript` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID WHERE `id` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_ALLIANCE_PRIEST_SHAMAN_DRUID;
UPDATE `quest_template` SET `RequiredClasses` = 431, `Method` = 2, `StartScript` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID WHERE `id` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_REST_OF_THE_ALLIANCE;
-- autocomplete for now
DELETE FROM `quest_start_scripts` WHERE `id` = @QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID;
INSERT INTO `quest_start_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`) VALUES 
(@QUEST_THE_PURIFICATION_OF_QUELDELAR_HORDE_PRIEST_SHAMAN_DRUID, 2, 17, @ITEM_RESTORED_QUELDELAR, 1);