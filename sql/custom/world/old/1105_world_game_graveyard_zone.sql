ALTER TABLE `game_graveyard_zone` ADD `minPhaseMask` int(10) unsigned NOT NULL default '0' AFTER `faction`; 
ALTER TABLE `game_graveyard_zone` ADD `maxPhaseMask` int(10) unsigned NOT NULL default '0' AFTER `minPhaseMask`;
