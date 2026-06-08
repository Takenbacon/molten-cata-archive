DELETE FROM `trinity_string` WHERE `entry` IN (19, 11010, 11011);
INSERT INTO `trinity_string` (`entry`, `content_default`)
VALUES
  (19, 'Last server diff: %u'),
  (11010, 'Average server diff: %u'),
  (11011, 'Average server diff update interval: %u');
