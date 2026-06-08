-- [SQL] [Internal] Items - corrected flagsCustom field values which were corrupted
UPDATE `item_template` SET `flagsCustom` = '0';
UPDATE `item_template` SET `flagsCustom` = '1' WHERE `entry` IN ('9438', '9440', '9441', '20557', '22736', '31279',
'33183', '33176', '33184', '37664', '39878', '44623', '44625', '44626', '44632', '44717', '45280', '46104');
UPDATE `item_template` SET `duration` = '10800' WHERE `entry` = '45280';
UPDATE `item_template` SET `flagsCustom` = '2' WHERE `entry` = '18706';
UPDATE `item_template` SET `flagsCustom` = '4' WHERE `entry` IN ('50226', '50231', '50274');