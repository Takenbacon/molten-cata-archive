-- [SQL] [Kysio's report] Npcs - Ragged John deprecated gossip removed
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (2061, 2802);
UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` = 9563;