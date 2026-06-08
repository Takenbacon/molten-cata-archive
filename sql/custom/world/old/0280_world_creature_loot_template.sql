-- [SQL] [Kaer's report] Quests - Up to Snuff: Snuff dropchances corrected
UPDATE `creature_template` SET `minlevel` = '32', `npcflag` = '2', `speed_run` = '1.14286', `attackpower` = '15', `mingold` = '124', `maxgold` = '125' WHERE `entry` = '43454';
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = '-80' WHERE `item` = '3910';