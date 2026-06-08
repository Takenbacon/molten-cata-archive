CREATE TABLE `rated_bg_game_detail` (
  `game_id` int(10) unsigned NOT NULL,
  `member_guid` int(10) unsigned NOT NULL,
  `team_id` int(10) unsigned NOT NULL,
  `change_type` tinyint(3) unsigned NOT NULL,
  `personal_change` int(11) NOT NULL,
  `matchmaking_change` int(11) NOT NULL,
  `damage_done` int(10) unsigned NOT NULL,
  `healing_done` int(10) unsigned NOT NULL,
  `killing_blows` int(10) unsigned NOT NULL,
  `deaths` int(10) unsigned NOT NULL,
  PRIMARY KEY (`game_id`,`member_guid`),
  KEY `idx__member_guid` (`member_guid`),
  CONSTRAINT `fk__rated_bg_game_detail__rated_bg_game_summary` FOREIGN KEY (`game_id`) REFERENCES `rated_bg_game_summary` (`game_id`) ON DELETE CASCADE,
  CONSTRAINT `fk__rated_bg_game_detail__characters` FOREIGN KEY (`member_guid`) REFERENCES `characters` (`guid`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8 ROW_FORMAT=DYNAMIC;
