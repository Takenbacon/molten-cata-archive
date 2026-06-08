ALTER TABLE `game_event`
	ADD COLUMN `announce` TINYINT(3) UNSIGNED NULL DEFAULT '2' AFTER `world_event`;