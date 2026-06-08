-- [SQL] [Blue's report] Professions - Formula: Enchant Weapon - Executioner added to Dealer Jadyan
DELETE FROM `npc_vendor` WHERE `entry` = 19536 AND `item` = 78348;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `type`) VALUES
(19536, 0, 78348, 0, 0, 0, 1);