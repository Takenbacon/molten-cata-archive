-- [SQL] [Kysio's report] Warrior - Heroic Throw training level requirement corrected
UPDATE `npc_trainer` SET `spellcost` = 3600, `reqlevel` = 20 WHERE `spell` = 57755;