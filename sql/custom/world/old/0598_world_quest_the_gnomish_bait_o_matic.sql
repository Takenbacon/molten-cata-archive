-- [SQL] [Implex' report] [10134] Fishing Daily Quests - The Gnomish Bait-o-Matic scripted
SET @GO_RAT_TRAP := 208864;
SET @ITEM_RAT_TRAP := 69980;
UPDATE `item_template` SET `description` = "" WHERE `entry` = @ITEM_RAT_TRAP;
UPDATE `gameobject_template` SET `flags` = 4, `questItem1` = @ITEM_RAT_TRAP, `data1` = @GO_RAT_TRAP, `WDBVerified` = 15595 WHERE `entry` = @GO_RAT_TRAP;
DELETE FROM `gameobject_loot_template` WHERE `item` = @ITEM_RAT_TRAP;
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(@GO_RAT_TRAP, @ITEM_RAT_TRAP, -100, 1, 0, 1, 1);
DELETE FROM `gameobject` WHERE `id` = @GO_RAT_TRAP;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(433, @GO_RAT_TRAP, 369, 1, 1, 9.72706, -23.8436, -13.8634, 0, 0, 0, 0, 1, 120, 255, 1),
(428, @GO_RAT_TRAP, 369, 1, 1, -18.2265, -5.19707, -4.29737, 0, 0, 0, 0, 1, 120, 255, 1),
(421, @GO_RAT_TRAP, 369, 1, 1, -18.8099, 28.2515, -4.29737, 0, 0, 0, 0, 1, 120, 255, 1),
(415, @GO_RAT_TRAP, 369, 1, 1, 37.1682, 44.6562, -4.29735, 0, 0, 0, 0, 1, 120, 255, 1),
(412, @GO_RAT_TRAP, 369, 1, 1, 16.4415, 46.0751, -4.29735, 0, 0, 0, 0, 1, 120, 255, 1),
(411, @GO_RAT_TRAP, 369, 1, 1, 21.2457, 17.0886, -4.29735, 0, 0, 0, 0, 1, 120, 255, 1),
(405, @GO_RAT_TRAP, 369, 1, 1, -0.59951, 33.5891, -13.8634, 0, 0, 0, 0, 1, 120, 255, 1),
(404, @GO_RAT_TRAP, 369, 1, 1, 14.7183, -37.3092, -4.29735, 0, 0, 0, 0, 1, 120, 255, 1),
(403, @GO_RAT_TRAP, 369, 1, 1, 21.6501, -15.2516, -4.29736, 0, 0, 0, 0, 1, 120, 255, 1),
(397, @GO_RAT_TRAP, 369, 1, 1, 40.0194, -25.9875, -4.29735, 0, 0, 0, 0, 1, 120, 255, 1),
(394, @GO_RAT_TRAP, 369, 1, 1, -77.9571, 45.4724, -4.29735, 0, 0, 0, 0, 1, 120, 255, 1),
(390, @GO_RAT_TRAP, 369, 1, 1, -81.3202, 22.3011, -4.29735, 0, 0, 0, 0, 1, 120, 255, 1),
(388, @GO_RAT_TRAP, 369, 1, 1, -80.1594, -5.48501, -4.29735, 0, 0, 0, 0, 1, 120, 255, 1),
(385, @GO_RAT_TRAP, 369, 1, 1, -55.1646, -37.4373, -4.29735, 0, 0, 0, 0, 1, 120, 255, 1),
(384, @GO_RAT_TRAP, 369, 1, 1, -65.4945, -11.3181, -4.29735, 0, 0, 0, 0, 1, 120, 255, 1),
(383, @GO_RAT_TRAP, 369, 1, 1, -63.6921, -15.5929, -4.29735, 0, 0, 0, 0, 1, 120, 255, 1),
(374, @GO_RAT_TRAP, 369, 1, 1, -62.2987, 0.438471, -4.29735, 0, 0, 0, 0, 1, 120, 255, 1),
(371, @GO_RAT_TRAP, 369, 1, 1, -25.8131, -24.3896, -4.29737, 0, 0, 0, 0, 1, 120, 255, 1);