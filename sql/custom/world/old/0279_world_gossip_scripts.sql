-- [SQL] [Kaer's report] Npcs - Kirk Maxwell will now provide Miniwing in case you lost it
UPDATE `gossip_menu_option` SET `action_script_id` = '9821' WHERE `menu_id` = '9821' AND `id` = '2';
DELETE FROM `gossip_scripts` WHERE `id` = '9821';
INSERT INTO `gossip_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`) VALUES 
('9821', '0', '17', '31760', '1');