-- Move one of our custom trinity strings to the proper range to avoid conflicts with TC

UPDATE `trinity_strings` SET `entry` = 11009 WHERE `entry` = 363;
