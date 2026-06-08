-- [SQL] [Implex' leveling report] Quests - Easy Pickings fixed
UPDATE `creature_template` SET `faction_A` = '2325', `faction_H` = '2325', `mindmg` = '550', `maxdmg` = '950', `attackpower` = '36', `dmg_multiplier` = '7', `unit_flags` = '32768' WHERE `entry` IN ('47458', '47490');
UPDATE `creature` SET `phaseMask` = '1' WHERE `id` IN ('47490', '47458');