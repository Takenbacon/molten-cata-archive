-- [SQL] [Alexandru's fix] Npcs - Furious Hyjal Warden will now behave like a city guard
UPDATE `creature_template` SET `faction_A` = 2309, `faction_H` = 2309, `mindmg` = 30000, `maxdmg` = 50000, `attackpower` = 20000, `dmg_multiplier` = 3, `dynamicflags` = 0, `mechanic_immune_mask` = 2147483647, `flags_extra` = 32768 WHERE `entry` = 43427;
DELETE FROM `creature_template_aura` WHERE `entry` = 43427;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(43427, 18950);