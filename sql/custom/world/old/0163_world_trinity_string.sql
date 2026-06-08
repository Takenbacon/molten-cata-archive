DELETE FROM `trinity_string` WHERE `entry` BETWEEN 11003 AND 11008;
INSERT INTO `trinity_string` (`entry`, `content_default`, `content_loc1`, `content_loc2`, `content_loc3`, `content_loc4`, `content_loc5`, `content_loc6`, `content_loc7`, `content_loc8`)
VALUES
  (11003, '|cffff0000 %s has been banned for %s. Reason: %s.', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL),
  (11004, '|cffff0000 %s has been banned permanently. Reason %s.', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL),
  (11005, '|cffff0000 Account %s has been banned for %s. Reason %s.', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL),
  (11006, '|cffff0000 Account %s has been banned permanently. Reason %s.', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL),
  (11007, '|cffff0000 IP %s has been banned for %s. Reason: %s.', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL),
  (11008, '|cffff0000 IP %s has been banned permanently. Reason %s', NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
