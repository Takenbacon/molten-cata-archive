-- [SQL] [Gackt's report] Exploits - Peacebloom and Silverbloom respawn timer corrected
UPDATE `gameobject` SET `spawntimesecs` = 180 WHERE `id` IN (1617, 1618, 3724, 3725);