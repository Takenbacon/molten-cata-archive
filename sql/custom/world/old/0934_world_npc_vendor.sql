-- [SQL] [12934] Npcs - Fradd Swiftgear will now have items for sale
UPDATE `creature_template` SET `faction_A` = 875, `faction_H` = 875, `mindmg` = 30, `maxdmg` = 44, `attackpower` = 11, `baseattacktime` = 2000, `unit_flags` = 33280, `npcflag` = 131, `WDBVerified` = 15595 WHERE `entry` = 41435;
DELETE FROM `npc_vendor` WHERE `entry` = 41435;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `type`) VALUES
(41435, 0, 2880, 0, 0, 0, 1),
(41435, 0, 2901, 0, 0, 0, 1),
(41435, 0, 3466, 0, 0, 0, 1),
(41435, 0, 4357, 4, 3600, 0, 1),
(41435, 0, 4361, 2, 3600, 0, 1),
(41435, 0, 4363, 1, 3600, 0, 1),
(41435, 0, 4364, 2, 3600, 0, 1),
(41435, 0, 4371, 2, 3600, 0, 1),
(41435, 0, 4382, 1, 3600, 0, 1),
(41435, 0, 4389, 1, 3600, 0, 1),
(41435, 0, 4399, 0, 0, 0, 1),
(41435, 0, 4400, 0, 0, 0, 1),
(41435, 0, 4404, 2, 3600, 0, 1),
(41435, 0, 5956, 0, 0, 0, 1),
(41435, 0, 10647, 0, 0, 0, 1),
(41435, 0, 10648, 0, 0, 0, 1),
(41435, 0, 14639, 1, 3600, 0, 1),
(41435, 0, 39684, 0, 0, 0, 1),
(41435, 0, 40533, 0, 0, 0, 1);