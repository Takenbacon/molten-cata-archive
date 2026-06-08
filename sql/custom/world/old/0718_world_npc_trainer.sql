-- [SQL] [Blue's report] Warlock - Hellfire will now properly appear in spellbook (to fix existing players requires to execute a similar query to characters db)
UPDATE `npc_trainer` SET `spell` = 1949 WHERE `spell` = 85403;
-- [SQL] [Ed's report] [12026] Druid - Swipe (Bear Form) training level requirements corrected
UPDATE `npc_trainer` SET `reqlevel` = 18 WHERE `spell` = 779;