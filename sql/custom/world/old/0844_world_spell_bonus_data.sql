-- [SQL] [Blue's report] [13263] Warrior - Victory Rush will no longer scale with spellpower (Code by Slava)
DELETE FROM `spell_bonus_data` WHERE `entry` = 34428;
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(34428, -1, -1, -1, -1, "Victory Rush - prevent any scaling");