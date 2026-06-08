-- [SQL] Raids - Icecrown Citadel: Tweaked dropchances of some 264 bind on equip epics which were dropping too often (Refs #4363)
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 8 WHERE `ChanceOrQuestChance` = 25 AND `mincountOrRef` = -50452;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 5 WHERE `ChanceOrQuestChance` = 15 AND `mincountOrRef` = -50452;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 3 WHERE `ChanceOrQuestChance` = 10 AND `mincountOrRef` = -50452;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 1 WHERE `ChanceOrQuestChance` = 5 AND `mincountOrRef` = -50452;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.8 WHERE `ChanceOrQuestChance` = 3 AND `mincountOrRef` = -50452;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.5 WHERE `ChanceOrQuestChance` = 2 AND `mincountOrRef` = -50452;
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = 0.3 WHERE `ChanceOrQuestChance` = 1 AND `mincountOrRef` = -50452;