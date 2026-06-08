-- [SQL] [Implex' report] [11362] Quests - Drowned Sorrows fixed
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` IN (2595, 2596);