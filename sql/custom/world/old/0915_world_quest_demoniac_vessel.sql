-- [SQL] [Blue's report] Quests - Demoniac Vessel: quest items will now always drop while on quest
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = -100 WHERE `item` IN (57178, 57179);