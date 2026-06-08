DELETE FROM `trinity_string` WHERE `entry` IN (11012, 11013, 11014);
INSERT INTO `trinity_string` (`entry`, `content_default`, `content_loc1`, `content_loc2`, `content_loc3`, `content_loc4`, `content_loc5`, `content_loc6`, `content_loc7`, `content_loc8`)
VALUES
  (11012, 'Team is currently fighting. Try again later', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL),
  (11013, 'Team with given name is not found', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL),
  (11014, 'Team disbanded', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
