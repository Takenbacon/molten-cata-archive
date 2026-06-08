-- [SQL] [Internal] Events - Adjuster timer for blizzlike new year's eve
UPDATE `game_event` SET `start_time` = '2013-12-31 08:00:00' WHERE `description` LIKE '%year''s eve%';