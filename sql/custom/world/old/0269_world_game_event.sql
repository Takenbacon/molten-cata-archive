-- [SQL] Events - All event timers have been corrected for 2013
UPDATE `game_event` SET `start_time` = '2013-12-15 08:00:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '525600', `length` = '25920', `description` = 'Feast of Winter Veil' WHERE `eventEntry` = '2';
UPDATE `game_event` SET `start_time` = '2013-12-25 05:00:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '525600', `length` = '11700', `description` = 'Winter Veil: Gifts' WHERE `eventEntry` = '70';
UPDATE `game_event` SET `start_time` = '2013-11-18 01:00:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '545760', `length` = '10019', `description` = 'Pilgrim\'s Bounty' WHERE `eventEntry` = '41';
UPDATE `game_event` SET `start_time` = '2013-11-01 01:00:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '525600', `length` = '1440', `description` = 'Day of the Dead' WHERE `eventEntry` = '40';
UPDATE `game_event` SET `start_time` = '2013-10-18 00:00:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '525600', `length` = '20160', `description` = 'Hallow\'s End' WHERE `eventEntry` = '12';
UPDATE `game_event` SET `start_time` = '2013-09-20 02:00:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '525600', `length` = '24478', `description` = 'Brewfest' WHERE `eventEntry` = '26';
UPDATE `game_event` SET `start_time` = '2013-09-19 00:01:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '525600', `length` = '1440', `description` = 'Pirates\' Day' WHERE `eventEntry` = '32';
UPDATE `game_event` SET `start_time` = '2013-09-06 00:01:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '525600', `length` = '10080', `description` = 'Harvest Festival' WHERE `eventEntry` = '11';
UPDATE `game_event` SET `start_time` = '2013-06-21 02:00:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '525600', `length` = '20160', `description` = 'Midsummer Fire Festival' WHERE `eventEntry` = '1';
UPDATE `game_event` SET `start_time` = '2013-04-29 00:01:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '525600', `length` = '10078', `description` = 'Children\'s Week' WHERE `eventEntry` = '10';
UPDATE `game_event` SET `start_time` = '2013-04-01 00:01:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '525600', `length` = '10078', `description` = 'Noblegarden' WHERE `eventEntry` = '9';
UPDATE `game_event` SET `start_time` = '2013-01-22 08:00:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '525600', `length` = '30240', `description` = 'Lunar Festival' WHERE `eventEntry` = '7';
UPDATE `game_event` SET `start_time` = '2013-02-05 00:01:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '525600', `length` = '20160', `description` = 'Love is in the Air' WHERE `eventEntry` = '8';
UPDATE `game_event` SET `start_time` = '2013-02-03 00:01:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '131040', `length` = '8639', `description` = 'Darkmoon Faire in Terokkar Forest' WHERE `eventEntry` = '3';
UPDATE `game_event` SET `start_time` = '2013-03-03 00:01:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '131040', `length` = '8639', `description` = 'Darkmoon Faire in Elwynn Forest' WHERE `eventEntry` = '4';
UPDATE `game_event` SET `start_time` = '2013-01-06 00:01:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '131040', `length` = '8639', `description` = 'Darkmoon Faire in Mulgore' WHERE `eventEntry` = '5';
UPDATE `game_event` SET `start_time` = '2013-02-28 00:01:00', `end_time` = '2020-12-31 19:00:00', `occurence` = '131040', `length` = '4320', `description` = 'Darkmoon Faire Building in Elwynn Forest' WHERE `eventEntry` = '31';
-- Add some christmas gifts to the right event
REPLACE INTO `game_event_gameobject` SELECT '70',`guid` FROM `gameobject` WHERE `id` IN ('180746', '178429', '178430', '178431', '178432', '178433');