-- [SQL] [Kaer's request] Molten stream announce
-- WotLK
DELETE FROM `db_autoannouncements` WHERE `entry` = 2;
-- INSERT INTO `db_autoannouncements` (`entry`, `content_default`) VALUES
-- (2, "|cffb1cbfaMolten TV is now LIVE and streaming various in-game PvP and PvE events 24/7 on www.twitchtv.com/moltenwow.|r");
-- Cata
DELETE FROM `autobroadcast` WHERE `entry` = 2;
-- INSERT INTO `autobroadcast` (`entry`, `content_default`) VALUES
-- (2, "|cffb1cbfaMolten TV is now LIVE and streaming various in-game PvP and PvE events 24/7 on www.twitchtv.com/moltenwow.|r");