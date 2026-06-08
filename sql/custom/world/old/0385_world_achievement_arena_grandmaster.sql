-- [SQL] [2311] Achievement - Gurubashi Arena Grand Master fixed
UPDATE `creature_template` SET `gossip_menu_id` = '5921' WHERE `entry` = '14508';
DELETE FROM `gossip_menu` WHERE `entry` = '5921' AND `text_id` = '7074';
INSERT INTO `gossip_menu` (`entry`, `text_id`) VALUES
('5921', '7074');
UPDATE `item_template` SET `flagsCustom` = `flagsCustom`|'2' WHERE `entry` = '18706';
UPDATE `quest_template` SET `SpecialFlags` = `SpecialFlags`|'1' WHERE `Id` = '7838';