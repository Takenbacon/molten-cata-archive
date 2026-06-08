/*---------------------------------------------------------------------------------------------------------------*/ 
/*                                              ORGRIMMAR                                                        */
/*---------------------------------------------------------------------------------------------------------------*/
-- Warchief’s Blessing (questID 13189)

UPDATE `creature` SET `position_z` = 43.613037 WHERE `id` = 4949;

DELETE FROM `creature_text` WHERE `entry` = 4949;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(4949, 0, 0, "Horde, hear the call of your Warchief!", 14, 1, 100, 22, 0, 0, 31687, 0, "Thrall"),
(4949, 1, 0, "Today marks the first of many defeats for the Scourge! Death knights, once in service of the Lich King, have broken free of his grasp and formed a new alliance against his tyranny!", 14, 1, 100, 22, 0, 0, 31688, 0, "Thrall"),
(4949, 2, 0, "You will welcome these former heroes of the Horde and treat them with the respect that you would give to any ally of Orgrimmar!", 14, 1, 100, 22, 0, 0, 31689, 0, "Thrall"),
(4949, 3, 0, "For the Horde!", 14, 1, 100, 4, 0, 0, 31690, 0, "Thrall");