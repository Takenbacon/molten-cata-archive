ALTER TABLE `rated_bg_game_detail` ADD COLUMN `personal_rating` INT(10) UNSIGNED NOT NULL AFTER `change_type`, ADD COLUMN `matchmaking_rating` INT(10) UNSIGNED NOT NULL AFTER `personal_change`;
