-- [SQL] [Kaer's report] Quests - Some Assembly Required fixed
UPDATE `creature_template` SET `minlevel` = '26' WHERE `entry` = '1152';
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = '-60' WHERE `item` = '4104';