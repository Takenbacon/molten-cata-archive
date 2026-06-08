-- [SQL] [Kysio's report] [14480] Items - Crystal Spire of Karabor heal will no longer benefit from spellpower
DELETE FROM `spell_bonus_data` WHERE `entry` = 40972;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(40972, 0, 0, 0, 0, "Crystal Spire of Karabor (item)");