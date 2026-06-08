-- [SQL] [11938] Quests - The Bachelorette fixed
-- [SQL] Quests - Something Bold fixed
-- [SQL] Quests - Something Stewed fixed
UPDATE `creature_template` SET `faction_A` = 2339, `faction_H` = 2339, `speed_run` = 1.35714, `unit_flags` = 33024, `WDBVerified` = 15595 WHERE `entry` = 48530;
UPDATE `creature` SET `phaseMask` = 1, `curhealth` = 70946 WHERE `id` = 48530;
-- Quests - Words and Music By... (requires scripting)
UPDATE `creature_template` SET `faction_A` = 2339, `faction_H` = 2339, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `unit_flags` = 32768, `WDBVerified` = 15595 WHERE `entry` = 48366;
DELETE FROM `creature` WHERE `id` = 48366;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(223412, 48366, 0, 1, 1, 36124, 0, -2772.72, -5315.03, 173.999, 4.5204, 120, 0, 0, 85239, 0, 0, 0, 0, 0);
-- Quests - Something Stolen (with this it will work when GOs can be spawned on transports)
UPDATE `creature_template` SET `faction_A` = 2160, `faction_H` = 2160, `speed_run` = 1.35714, `mindmg` = 550, `maxdmg` = 950, `attackpower` = 36, `dmg_multiplier` = 7, `baseattacktime` = 2000, `WDBVerified` = 15595 WHERE `entry` = 46764;
UPDATE `gameobject_template` SET `flags` = 40, `WDBVerified` = 15595 WHERE `entry` = 206328;
UPDATE `gameobject_template` SET `flags` = 4, `WDBVerified` = 15595 WHERE `entry` = 207162;
DELETE FROM `gameobject` WHERE `id` = 207162;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(75693, 207162, 762, 1, 1, 4.262000, -11.636000, -17.823999, 3.421000, 0, 0, 0, 0, 120, 255, 1, 0);
-- Something Bold
UPDATE `gameobject_template` SET `flags` = 4, `WDBVerified` = 15595 WHERE `entry` = 207158;
DELETE FROM `gameobject_loot_template` WHERE `item` = 64317;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(207158, 64317, -100, 1, 0, 1, 1);
DELETE FROM `gameobject` WHERE `id` = 207158;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(41719, 207158, 0, 1, 1, -2954.38, -5189.27, 134.254, -2.53072, 0, 0, -0.953716, 0.300708, 120, 100, 1),
(41720, 207158, 0, 1, 1, -2987.26, -6220.67, 90.8915, -2.93214, 0, 0, -0.994521, 0.104536, 120, 100, 1),
(41721, 207158, 0, 1, 1, -2912.55, -6154.58, 92.6332, -2.53072, 0, 0, -0.953716, 0.300708, 120, 100, 1),
(41722, 207158, 0, 1, 1, -2891.35, -6080.67, 91.4631, -2.53072, 0, 0, -0.953716, 0.300708, 120, 100, 1),
(41723, 207158, 0, 1, 1, -3239.84, -5815.49, 115.492, -1.55334, 0, 0, -0.700909, 0.713251, 120, 100, 1),
(41724, 207158, 0, 1, 1, -3368.08, -5806.92, 58.6458, -2.53072, 0, 0, -0.953716, 0.300708, 120, 100, 1),
(41725, 207158, 0, 1, 1, -3314.87, -5963.68, 113.85, -2.53072, 0, 0, -0.953716, 0.300708, 120, 100, 1),
(41726, 207158, 0, 1, 1, -3342.82, -5758.4, 56.5502, -1.76278, 0, 0, -0.771624, 0.636079, 120, 100, 1);
-- Something Stewed
UPDATE `creature_template` SET `minlevel` = 82, `exp` = 3, `faction_A` = 1999, `faction_H` = 1999, `unit_flags` = 32768, `InhabitType` = 3, `flags_extra` = 0, `WDBVerified` = 15595 WHERE `entry` = 46971;
UPDATE `creature_template` SET `minlevel` = 84, `faction_A` = 2000, `faction_H` = 2000, `unit_flags` = 67141632, `InhabitType` = 3, `flags_extra` = 0, `WDBVerified` = 15595 WHERE `entry` = 46970;
UPDATE `creature_template` SET `minlevel` = 84, `faction_A` = 2358, `faction_H` = 2358, `dynamicflags` = 0, `InhabitType` = 3, `flags_extra` = 0, `WDBVerified` = 15595 WHERE `entry` = 46153;
-- Quests linking
UPDATE `quest_template` SET `PrevQuestId` = 28407, `NextQuestId` = 28655, `ExclusiveGroup` = -28413 WHERE `Id` IN (28408, 28409, 28410, 28411, 28413);
UPDATE `quest_template` SET `NextQuestIdChain` = 27377 WHERE `Id` = 27376;