-- Quests - Only one from Shattrath City fishing and cooking dailies will available each day
SET @POOL_ID := 352;
DELETE FROM `pool_template` WHERE `entry` IN (@POOL_ID, @POOL_ID+1);
INSERT INTO `pool_template` (`entry`, `max_limit`, `description`) VALUES
(@POOL_ID,'1', 'The Rokk <Master of Cooking> - Daily Quests'),
(@POOL_ID+1,'1', 'Old Man Barlowned - Daily Quests');
DELETE FROM `pool_quest` WHERE `entry` IN ('11377','11379','11380','11381') AND `pool_entry` = @POOL_ID;
DELETE FROM `pool_quest` WHERE `entry` IN ('11665','11666','11667','11668','11669') AND `pool_entry` = @POOL_ID+1;
INSERT INTO `pool_quest` (`entry`,`pool_entry`,`description`) VALUES
('11377',@POOL_ID, 'Revenge is Tasty'),
('11379',@POOL_ID, 'Super Hot Stew'),
('11380',@POOL_ID, 'Manalicious'),
('11381',@POOL_ID, 'Soup for the Soul'),
('11665',@POOL_ID+1, 'Crocolisks in the City'),
('11666',@POOL_ID+1, 'Bait Bandits'),
('11667',@POOL_ID+1, 'The One That Got Away'),
('11668',@POOL_ID+1, 'Shrimpin Aint Easy'),
('11669',@POOL_ID+1, 'Felblood Fillet');