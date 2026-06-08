-- [SQL] [Kaer's report] Npcs - Desmond Chadsworth faction corrected
UPDATE `creature_template` SET `minlevel` = '84', `maxlevel` = '84', `unit_flags` = '32768', `mingold` = '0', `maxgold` = '0', `InhabitType` = '3' WHERE `entry` = '50038';
UPDATE `creature_template` SET `faction_A` = '12', `faction_H` = '12' WHERE `entry` = '47118';