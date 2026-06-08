/*---------------------------------------------------------------------------------------------------------------*/
/*                                             	 HALLS OF STONE                                                  */
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Trashes spawn time
UPDATE `creature` SET `spawntimesecs`=7200 WHERE `map`=599 AND `id`IN 
(32258,27960,27961,27962,27963,27964,27965,2110,27966,27969,27970,27971,27972,
 27973,28234,28235,28055,28824,28070,30897,30898,30899,28130,22515,28149);
-- Bosses spawn time
UPDATE `creature` SET `spawntimesecs`=86400 WHERE `map`=599 AND `id`IN 
(27975,27977,27978);
-- Bosses immunities
UPDATE `creature_template` SET `mechanic_immune_mask`=650854271 WHERE `entry` IN (27975,27977,27978,31381,31384,31386);
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Dark Rune Elementalist
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 27962;
 
DELETE FROM `smart_scripts` WHERE `entryorguid`=27962 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(27962, 0, 0, 0, 0, 0, 100, 2, 0, 0, 2000, 2500, 11, 53314, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Elementalist - In Combat - Cast Lightning Bolt"),
(27962, 0, 1, 0, 0, 0, 100, 4, 0, 0, 2000, 2500, 11, 59024, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Elementalist - In Combat - Cast Lightning Bolt (Heroic)"),
(27962, 0, 2, 0, 23, 0, 100, 2, 51776, 0, 0, 0, 11, 51776, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Elementalist - If Has No Aura - Cast Lightning Shield"),
(27962, 0, 3, 0, 23, 0, 100, 4, 59025, 0, 0, 0, 11, 59025, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Elementalist - If Has No Aura - Cast Lightning Shield (Heroic)"),
(27962, 0, 4, 0, 2, 0, 100, 6, 0, 30, 60000, 60000, 11, 32693, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Elementalist - Between 0-30%hp - Cast Arcane Haste"),
(27962, 0, 5, 0, 0, 0, 100, 6, 4000, 6000, 25000, 25000, 11, 51475, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Elementalist - In Combat - Cast Summon Air Elemental");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Dark Rune Theurgist
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 27963;

DELETE FROM `smart_scripts` WHERE `entryorguid`=27963 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(27963, 0, 0, 0, 0, 0, 100, 2, 0, 0, 3400, 4800, 11, 15801, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Theurgist - In Combat - Cast Lightning Bolt"),
(27963, 0, 1, 0, 0, 0, 100, 4, 0, 0, 3400, 4800, 11, 35010, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Theurgist - In Combat - Cast Lightning Bolt (Heroic)"),
(27963, 0, 2, 0, 0, 0, 100, 2, 5000, 9000, 9000, 12000, 11, 53167, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Theurgist - In Combat - Cast Forked Lightning"),
(27963, 0, 3, 0, 0, 0, 100, 4, 5000, 9000, 9000, 12000, 11, 59152, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Theurgist - In Combat - Cast Forked Lightning (Heroic)"),
(27963, 0, 4, 0, 2, 0, 100, 0, 0, 40, 60000, 90000, 11, 51484, 33, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Theurgist - Between 0-40% Health - Cast Iron Might");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Dark Rune Shaper
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 27965;

DELETE FROM `smart_scripts` WHERE `entryorguid`=27965 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(27965, 0, 0, 0, 1, 0, 100, 6, 2000, 2000, 4000, 4000, 11, 50563, 0, 0, 0, 0, 0, 19, 28055, 50, 0, 0, 0, 0, 0, "Dark Rune Shaper - Out Of Combat - Cast Carve Stone"),
(27965, 0, 1, 0, 9, 0, 100, 2, 0, 40, 9000, 11000, 11, 51496, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Shaper - Within 0-40 Range - Cast Chiseling Ray"),
(27965, 0, 2, 0, 9, 0, 100, 4, 0, 40, 9000, 11000, 11, 59034, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Shaper - Within 0-40 Range - Cast Chiseling Ray  (Heroic)");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Channel Target
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 28055;

DELETE FROM `smart_scripts` WHERE `entryorguid`=28055 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(28055, 0, 0, 0, 8, 0, 100, 6, 50563, 0, 0, 0, 75, 50549, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Channel Target - On Spellhit - Add Aura"),
(28055, 0, 1, 0, 23, 0, 100, 6, 50563, 0, 0, 0, 28, 50549, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Channel Target - On Missing Aura - Remove Aura");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Lesser Air Elemental
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 28384;

DELETE FROM `smart_scripts` WHERE `entryorguid`=28384 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(28384, 0, 0, 0, 1, 0, 100, 6, 100, 100, 100, 100, 49, 0, 0, 0, 0, 0, 0, 21, 40, 0, 0, 0, 0, 0, 0, "Lesser Air Elemental - Out of Combat - Looking for Enemies"),
(28384, 0, 1, 0, 0, 0, 100, 6, 0, 0, 3000, 3500, 11, 15801, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Lesser Air Elemental - In Combat - Cast Lightning Bolt");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Dark Rune Protector
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 27983;

DELETE FROM `smart_scripts` WHERE `entryorguid`=27983 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(27983, 0, 0, 0, 0, 0, 100, 6, 4000, 6000, 5000, 12000, 11, 42724, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Protector - In Combat - Cast Cleave"),
(27983, 0, 1, 0, 9, 0, 100, 6, 5, 30, 10000, 20000, 11, 22120, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Protector - 5-30 Range - Cast Charge");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Dark Rune Stormcaller
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 27984;

DELETE FROM `smart_scripts` WHERE `entryorguid`=27984 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(27984, 0, 0, 0, 0, 0, 100, 2, 0, 0, 3000, 3500, 11, 12167, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Stormcaller - In Combat - Cast Lightning Bolt"),
(27984, 0, 1, 0, 0, 0, 100, 4, 0, 0, 3000, 3500, 11, 59863, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Stormcaller - In Combat - Cast Lightning Bolt (Heroic)"),
(27984, 0, 2, 0, 0, 0, 100, 2, 9000, 11000, 9000, 11000, 11, 15654, 32, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Stormcaller - In Combat - Cast Shadow Word Pain"),
(27984, 0, 3, 0, 0, 0, 100, 4, 9000, 11000, 9000, 11000, 11, 59864, 32, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Dark Rune Stormcaller - In Combat - Cast Shadow Word Pain (Heroic)");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Iron Golem Custodian
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 27985;

DELETE FROM `smart_scripts` WHERE `entryorguid`=27985 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(27985, 0, 0, 0, 0, 0, 100, 2, 5000, 7000, 15000, 20000, 11, 12734, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Iron Golem Custodian - In Combat - Cast Ground Smash"),
(27985, 0, 1, 0, 0, 0, 100, 4, 5000, 7000, 15000, 20000, 11, 59865, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Iron Golem Custodian - In Combat - Cast Ground Smash (Heroic)"),
(27985, 0, 2, 0, 0, 0, 100, 6, 2000, 5000, 9000, 12000, 11, 33661, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Iron Golem Custodian - In Combat - Cast Crush Armor");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Forged Iron Dwarf
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 27982;

DELETE FROM `smart_scripts` WHERE (`entryorguid`=27982 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(27982, 0, 0, 0, 0, 0, 100, 2, 3000, 6000, 8000, 13000, 11, 50895, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Forged Iron Dwarf - In Combat - Cast Lightning Tether"),
(27982, 0, 1, 0, 0, 0, 100, 4, 3000, 6000, 8000, 13000, 11, 59851, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Forged Iron Dwarf - In Combat - Cast Lightning Tether (Heroic)");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Forged Iron Trogg
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 27979;

DELETE FROM `smart_scripts` WHERE `entryorguid`=27979 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(27979, 0, 0, 0, 0, 0, 100, 2, 0, 0, 2000, 2500, 11, 50900, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Forged Iron Trogg - In Combat - Cast Lightning Shock"),
(27979, 0, 1, 0, 0, 0, 100, 4, 0, 0, 2000, 2500, 11, 59852, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Forged Iron Trogg - In Combat - Cast Lightning Shock (Heroic)");
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Iron Sludge
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 28165;

DELETE FROM `smart_scripts` WHERE `entryorguid`=28165 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(28165, 0, 0, 0, 0, 0, 100, 2, 0, 0, 5000, 5000, 11, 50838, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Iron Sludge - In Combat - Cast Toxic Volley"),
(28165, 0, 1, 0, 0, 0, 100, 4, 0, 0, 5000, 5000, 11, 59853, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Iron Sludge - In Combat - Cast Toxic Volley (Heroic)");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Heroic items loot from trash
DELETE FROM `creature_loot_template` WHERE `entry` IN (31377,31378,31372,31376,31374,31375,31371,31373,31385,31387,31383);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(31371, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(31372, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(31373, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(31374, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(31375, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(31376, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(31377, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(31378, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(31383, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(31385, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(31387, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(31371, 26012, 26012, 0.5, 0, 1, 1, 1, 1, NULL),
(31371, 37671, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31371, 37672, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31371, 37673, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31372, 37671, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31372, 37672, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31372, 37673, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31373, 37671, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31373, 37672, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31373, 37673, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31374, 26012, 26012, 0.5, 0, 1, 1, 1, 1, NULL),
(31374, 37671, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31374, 37672, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31374, 37673, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31375, 37671, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31375, 37672, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31375, 37673, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31376, 26010, 26010, 0.5, 0, 1, 1, 1, 1, NULL),
(31376, 26012, 26012, 0.5, 0, 1, 1, 1, 1, NULL),
(31376, 26013, 26013, 0.5, 0, 1, 1, 1, 1, NULL),
(31376, 37671, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31376, 37672, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31376, 37673, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31377, 26011, 26011, 0.5, 0, 1, 1, 1, 1, NULL),
(31378, 26012, 26012, 0.5, 0, 1, 1, 1, 1, NULL),
(31378, 37671, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31378, 37672, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31378, 37673, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31383, 37671, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31383, 37672, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31383, 37673, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31385, 26013, 26013, 0.5, 0, 1, 1, 1, 1, NULL),
(31385, 37671, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31385, 37672, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31385, 37673, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31387, 37671, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31387, 37672, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31387, 37673, 0, 0.5, 0, 1, 0, 1, 1, NULL),
(31375, 33428, 0, 1, 0, 1, 0, 1, 1, NULL),
(31376, 35682, 0, 1, 0, 1, 0, 1, 1, NULL),
(31371, 33398, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(31371, 33422, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(31371, 33427, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(31371, 36031, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(31371, 37000, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(31373, 39152, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(31376, 35683, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(31376, 36242, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(31377, 35681, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(31377, 35683, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(31377, 39152, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(31383, 36817, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(31376, 36042, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(31377, 36243, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(31377, 36565, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(31378, 35683, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(31378, 36678, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(31385, 36817, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(31387, 33384, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(31374, 35683, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(31374, 36030, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(31374, 37091, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(31375, 35681, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(31375, 35682, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(31376, 36369, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(31383, 33366, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(31372, 33427, 0, 1.4, 0, 1, 0, 1, 1, NULL),
(31373, 35682, 0, 1.4, 0, 1, 0, 1, 1, NULL),
(31371, 33426, 0, 1.5, 0, 1, 0, 1, 1, NULL),
(31371, 33431, 0, 1.5, 0, 1, 0, 1, 1, NULL),
(31371, 36997, 0, 1.5, 0, 1, 0, 1, 1, NULL),
(31374, 24727, 24727, 1.5, 0, 1, 0, 1, 1, NULL),
(31383, 33423, 0, 1.5, 0, 1, 0, 1, 1, NULL),
(31372, 35681, 0, 1.6, 0, 1, 0, 1, 1, NULL),
(31375, 35683, 0, 1.6, 0, 1, 0, 1, 1, NULL),
(31387, 35681, 0, 1.6, 0, 1, 0, 1, 1, NULL),
(31377, 33424, 0, 1.7, 0, 1, 0, 1, 1, NULL),
(31371, 36999, 0, 1.9, 0, 1, 0, 1, 1, NULL),
(31385, 36152, 0, 2, 0, 1, 0, 1, 1, NULL),
(31375, 33445, 0, 2.2, 0, 1, 0, 1, 1, NULL),
(31385, 35683, 0, 2.2, 0, 1, 0, 1, 1, NULL),
(31373, 33445, 0, 2.4, 0, 1, 0, 1, 1, NULL),
(31372, 33397, 0, 2.8, 0, 1, 0, 1, 1, NULL),
(31373, 33417, 0, 3, 0, 1, 0, 1, 1, NULL),
(31373, 33422, 0, 3.1, 0, 1, 0, 1, 1, NULL),
(31373, 33424, 0, 3.1, 0, 1, 0, 1, 1, NULL),
(31387, 36817, 0, 3.2, 0, 1, 0, 1, 1, NULL),
(31374, 33445, 0, 3.3, 0, 1, 0, 1, 1, NULL),
(31374, 33454, 0, 3.6, 0, 1, 0, 1, 1, NULL),
(31371, 33445, 0, 3.7, 0, 1, 0, 1, 1, NULL),
(31378, 33445, 0, 3.7, 0, 1, 0, 1, 1, NULL),
(31372, 33445, 0, 3.8, 0, 1, 0, 1, 1, NULL),
(31377, 33445, 0, 4.5, 0, 1, 0, 1, 1, NULL),
(31376, 33445, 0, 4.9, 0, 1, 0, 1, 1, NULL),
(31378, 33454, 0, 4.9, 0, 1, 0, 1, 1, NULL),
(31378, 33422, 0, 5.9, 0, 1, 0, 1, 1, NULL),
(31371, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(31371, 26002, 26002, 6, 0, 1, 1, 1, 1, NULL),
(31372, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(31372, 26002, 26002, 6, 0, 1, 1, 1, 1, NULL),
(31373, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(31373, 26002, 26002, 6, 0, 1, 1, 1, 1, NULL),
(31375, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(31377, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(31378, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(31383, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(31383, 26002, 26002, 6, 0, 1, 1, 1, 1, NULL),
(31387, 26002, 26002, 6, 0, 1, 1, 1, 1, NULL),
(31375, 33454, 0, 6.5, 0, 1, 0, 1, 1, NULL),
(31376, 33454, 0, 6.5, 0, 1, 0, 1, 1, NULL),
(31372, 33454, 0, 6.7, 0, 1, 0, 1, 1, NULL),
(31373, 33454, 0, 7.4, 0, 1, 0, 1, 1, NULL),
(31371, 33454, 0, 7.5, 0, 1, 0, 1, 1, NULL),
(31377, 33454, 0, 8.1, 0, 1, 0, 1, 1, NULL),
(31371, 33447, 0, 8.2, 0, 1, 0, 1, 1, NULL),
(31383, 36816, 0, 8.8, 0, 1, 0, 1, 1, NULL),
(31385, 36816, 0, 10, 0, 1, 0, 1, 1, NULL),
(31387, 36816, 0, 12.7, 0, 1, 0, 1, 1, NULL),
(31373, 43852, 0, 12.8, 0, 1, 0, 1, 1, NULL),
(31375, 43852, 0, 13, 0, 1, 0, 1, 1, NULL),
(31378, 43852, 0, 13.2, 0, 1, 0, 1, 1, NULL),
(31387, 39210, 0, 13.3, 0, 1, 0, 2, 4, NULL),
(31377, 43852, 0, 13.4, 0, 1, 0, 1, 1, NULL),
(31372, 43852, 0, 13.6, 0, 1, 0, 1, 1, NULL),
(31385, 39210, 0, 14.4, 0, 1, 0, 2, 4, NULL),
(31371, 43852, 0, 14.6, 0, 1, 0, 1, 1, NULL),
(31376, 43852, 0, 15.4, 0, 1, 0, 1, 1, NULL),
(31383, 39210, 0, 15.6, 0, 1, 0, 2, 4, NULL),
(31374, 43852, 0, 19.7, 0, 1, 0, 1, 1, NULL),
(31371, 26040, 26040, 26.2, 0, 1, 0, 1, 1, NULL),
(31377, 26040, 26040, 26.4, 0, 1, 0, 1, 1, NULL),
(31373, 26040, 26040, 29.9, 0, 1, 0, 1, 1, NULL),
(31374, 26040, 26040, 31.5, 0, 1, 0, 1, 1, NULL),
(31376, 26040, 26040, 32.1, 0, 1, 0, 1, 1, NULL),
(31378, 26040, 26040, 32.7, 0, 1, 0, 1, 1, NULL),
(31375, 26040, 26040, 32.8, 0, 1, 0, 1, 1, NULL),
(31372, 26040, 26040, 33.7, 0, 1, 0, 1, 1, NULL),
(31387, 39209, 0, 58.7, 0, 1, 0, 3, 5, NULL),
(31383, 39209, 0, 61.7, 0, 1, 0, 3, 5, NULL),
(31385, 39209, 0, 63.2, 0, 1, 0, 3, 5, NULL);

UPDATE `creature_template` SET `flags_extra` = 130, `InhabitType` = 4, `MovementType` = 0, `modelid2` = 27401 WHERE `entry` = 30899;
UPDATE `creature_template` SET `flags_extra` = 1 WHERE `entry` = 28234;
UPDATE `creature_template` SET AIName = "SmartAI" WHERE `entry` IN (27979, 27982);
UPDATE `creature_template` SET DamageModifier = 45 WHERE `entry` = 28587;
UPDATE `creature_template` SET DamageModifier = 55 WHERE `entry` = 31536;
DELETE FROM `creature` WHERE `id` IN (30898, 30897, 30899, 28234) AND `position_z` > 230;
UPDATE `creature` SET `spawndist` = 0 WHERE id = 30899;
UPDATE `creature` SET `spawntimesecs` = 5 WHERE id = 28070;
DELETE FROM `conditions` WHERE `SourceEntry` IN (51136, 59867) AND `SourceTypeOrReferenceId` = 13;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 51136, 0, 0, 31, 0, 3, 30899, 0, 0, 0, 0, '', "Searing Gaze - Force to target: Abedneum"),
(13, 1, 59867, 0, 0, 31, 0, 3, 30899, 0, 0, 0, 0, '', "Searing Gaze - Force to target: Abedneum");
DELETE FROM `spell_script_names` WHERE `spell_id` IN(51136, 59867, 51288);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(51288, 'spell_kill_tribunal_add'),
(51136, 'spell_searing_gaze'),
(59867, 'spell_searing_gaze');

-- Trashes drop chance edit
UPDATE `reference_loot_template` SET `Chance` = 0.005 WHERE `entry` IN (35000,35001);

