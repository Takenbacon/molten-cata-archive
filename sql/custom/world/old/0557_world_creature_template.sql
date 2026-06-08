-- [SQL] Exploits - Moonstalker Matriarch will no longer be mind-controllable, this prevents a mass spawn
UPDATE `creature_template` SET `mechanic_immune_mask` = 1 WHERE `entry` = 2071;