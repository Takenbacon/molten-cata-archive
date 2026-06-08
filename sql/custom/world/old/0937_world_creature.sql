-- [SQL] [Blue's report] [Internal] Npcs - Bloodscalp Hunter appearing in Stormwind has been removed
DELETE FROM `creature` WHERE `id` = 595 AND `guid` = 315092;