-- [SQL] [Implex' report] [11729] Quests - Hero's Call: Badlands! fixed
DELETE FROM `creature_template_aura` WHERE `entry` = 48704;
DELETE FROM `creature_aura` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 48704);