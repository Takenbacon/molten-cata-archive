-- [SQL] [Kaer's report] Quests - Gaining the Advantage: Nether Residue will only drop while on quest
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = '-50' WHERE `item` = '35229';
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance` = '-50' WHERE `item` = '35229';
UPDATE `skinning_loot_template` SET `ChanceOrQuestChance` = '-50' WHERE `item` = '35229';