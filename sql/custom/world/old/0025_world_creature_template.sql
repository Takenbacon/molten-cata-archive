-- Npcs - Skadir Longboatsman and Skadir Raider will now have the correct amount of health
UPDATE `creature_template` SET `minlevel` = 68 WHERE `entry` IN (25521, 25522);