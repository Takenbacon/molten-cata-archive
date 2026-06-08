-- [SQL] [Alexandru's fix] Npcs - Ramkahen Guardian will now behave like a city guard
UPDATE `creature_template` SET `faction_A` = 2359, `faction_H` = 2359, `speed_walk` = 1, `speed_run` = 1.7, `mindmg` = 8642, `maxdmg` = 13579, `attackpower` = 20000, `dmg_multiplier` = 10, `flags_extra` = 32768, `mechanic_immune_mask` = 652951551 WHERE `entry` = 48883;
DELETE FROM `creature_template_aura` WHERE `entry` = 48883;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(48883, 18950);

-- [SQL] [Alexandru's fix] [14364] Npcs - Brackenwall Enforcer will now behave like a city guard
UPDATE `creature_template` SET `exp` = 1, `faction_A` = 85, `faction_H` = 85, `unit_flags` = 0, `speed_run` = 1.7, `mindmg` = 246, `maxdmg` = 642, `attackpower` = 875, `dmg_multiplier` = 5, `mechanic_immune_mask` = 652951551, `flags_extra` = 32768 WHERE `entry` = 10036;
DELETE FROM `creature_aura` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 10036);
DELETE FROM `creature_template_aura` WHERE `entry` = 10036;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(10036, 18950);

-- [SQL] [Alexandru's fix] Npcs - Mudsprocket Bruiser will now behave like a city guard
UPDATE `creature_template` SET `mindmg` = 9753, `maxdmg` = 13579, `attackpower` = 20000, `dmg_multiplier` = 10, `mechanic_immune_mask` = 652951551, `flags_extra` = 32768 WHERE `entry` = 23636;
DELETE FROM `creature_template_aura` WHERE `entry` = 23636;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(23636, 18950);

-- [SQL] [Alexandru's fix] Npcs - Gadgetzan Bruiser will now behave like a city guard
UPDATE `creature_template` SET `mindmg` = 9753, `maxdmg` = 13579, `attackpower` = 20000, `dmg_multiplier` = 10, `mechanic_immune_mask` = 652951551, `flags_extra` = 32768 WHERE `entry` = 9460;
DELETE FROM `creature_template_aura` WHERE `entry` = 9460;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(9460, 18950);