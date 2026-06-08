-- [SQL] [Internal] Exploits - Quests: The Captive Scouts disabled until gold exploit with factionchange of non-completed quest is fixed
DELETE FROM `disables` WHERE `sourceType` = 1 AND `entry` = 29217;
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(1, 29217, 0, "", "", "The Captive Scouts Disabled");
UPDATE `quest_template` SET `SpecialFlags` = 2 WHERE `Id` = 29217;