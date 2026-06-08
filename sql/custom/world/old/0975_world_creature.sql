-- [SQL] [Blue's report] [Internal] Tol Barad - Horde quest givers which should appear when your faction won Tol Barad despawned
DELETE FROM `creature` WHERE `guid` IN (500249, 15457916, 15458481);
-- [SQL] [Blue's report] General - Halls of Reflection Gates removed from Tol Barad bridge
DELETE FROM `gameobject` WHERE `guid` IN (191138, 191131) AND `id` = 201760;