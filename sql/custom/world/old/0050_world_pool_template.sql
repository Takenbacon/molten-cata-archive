-- Herbalism - Twilight Jasmine active spawns have been increased to 100 down from 45
SET @POOL_ENTRY := 13766;

DELETE FROM `pool_template` WHERE `entry` = @POOL_ENTRY;
INSERT INTO `pool_template` (`entry`, `max_limit`, `description`) VALUES
(@POOL_ENTRY,'100','Twilight Highlands Twilight Jasmine');