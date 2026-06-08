-- [SQL] [Kaer's report] Professions - First Aid: Angela Leifeld will now replace Shaina Fuller as of current patch
DELETE FROM `creature` WHERE `id` = '2327';
UPDATE `creature_template` SET `speed_walk` = '1', `speed_run` = '1.14286', `mindmg` = '45', `maxdmg` = '68', `attackpower` = '17', `trainer_type` = '2' WHERE `entry` = '56796';
UPDATE `creature` SET `curhealth` = '1342' WHERE `id` = '56796';