/*---------------------------------------------------------------------------------------------------------------*/
/*                                           HALLS OF LIGHTNING                                                  */
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Trash spawn time
UPDATE `creature` SET `spawntimesecs`= 7200 WHERE `map`=602 AND `id`IN 
(32258,28947,28961,28965,29240,30298,15214,29048,28547,28823,28826,28578,
 28579,28835,28580,28836,28581,28837,28582,28838,28583,28584,28920);
-- Bosses spawn time
UPDATE `creature` SET `spawntimesecs`= 86400 WHERE `map`=602 AND `id`IN 
(28546,28586,28587,28923);
-- Bosses immunities
UPDATE `creature_template` SET `mechanic_immune_mask`= 650854271 WHERE `entry` IN (28546,28586,28587,28923,31533,31536,31537,31538);
-- Others
 UPDATE `creature_template` SET `DamageModifier` = 25 WHERE `entry` = 28587; -- Volkhan Normal Mode Melee Hit Nerfed
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Stormforged Mender
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_stormforged_mender' WHERE `entry` = 28582;
DELETE FROM `smart_scripts` WHERE `entryorguid`=28582;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Stormforged Tactician
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 28581;

DELETE FROM `smart_scripts` WHERE `entryorguid`=28581 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(28581, 0, 0, 0, 0, 0, 100, 2, 0, 9000, 11000, 14000, 11, 52778, 6, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Stormforged Tactician - In Combat - Cast Welding Beam"),
(28581, 0, 1, 0, 0, 0, 100, 4, 0, 9000, 11000, 14000, 11, 59166, 6, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Stormforged Tactician - In Combat - Cast Welding Beam"),
(28581, 0, 2, 0, 2, 0, 100, 6, 0, 50, 15000, 27000, 11, 59085, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Stormforged Tactician - Between 0-50% Health - Cast Arc Weld");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Hardened Steel Skycaller
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 28580;

DELETE FROM `smart_scripts` WHERE `entryorguid`=28580 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(28580, 0, 0, 0, 0, 0, 100, 2, 0, 0, 2300, 2500, 11, 16100, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hardened Steel Skycaller - In Combat - Cast Shoot"),
(28580, 0, 1, 0, 0, 0, 100, 4, 0, 0, 2300, 2500, 11, 61515, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hardened Steel Skycaller - In Combat - Cast Shoot (Heroic)"),
(28580, 0, 2, 0, 0, 0, 100, 2, 9000, 12000, 15000, 20000, 11, 52754, 64, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Hardened Steel Skycaller - In Combat - Cast Impact Shot"),
(28580, 0, 3, 0, 0, 0, 100, 4, 9000, 12000, 15000, 20000, 11, 59148, 64, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Hardened Steel Skycaller - In Combat - Cast Impact Shot (Heroic)"),
(28580, 0, 4, 0, 0, 0, 100, 2, 7000, 12000, 12000, 18000, 11, 52755, 64, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Hardened Steel Skycaller - In Combat - Cast Impact Multi-Shot"),
(28580, 0, 5, 0, 0, 0, 100, 4, 7000, 12000, 12000, 18000, 11, 59147, 64, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Hardened Steel Skycaller - In Combat - Cast Impact Multi-Shot (Heroic)"),
(28580, 0, 6, 0, 9, 0, 100, 6, 0, 5, 4000, 6000, 11, 61507, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Hardened Steel Skycaller - 0-5 Range - Cast Disengage");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Slag
UPDATE `creature_template` SET `resistance3`=10000, `AIName`="SmartAI" WHERE `entry`=28585;

DELETE FROM `smart_scripts` WHERE `entryorguid`=28585 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(28585, 0, 0, 0, 0, 0, 100, 2, 5000, 10000, 25000, 30000, 11, 61509, 36, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Slag - In Combat - Cast Melt Armor"),
(28585, 0, 1, 0, 0, 0, 100, 4, 5000, 10000, 25000, 30000, 11, 61510, 36, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Slag - In Combat - Cast Melt Armor (Heroic)"),
(28585, 0, 2, 0, 6, 0, 100, 3, 0, 0, 0, 0, 11, 23113, 7, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Slag - On Just Died - Cast Blast Wave"),
(28585, 0, 3, 0, 6, 0, 100, 5, 0, 0, 0, 0, 11, 22424, 7, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Slag - On Just Died - Cast Blast Wave (Heroic)"),
(28585, 0, 4, 0, 23, 0, 100, 6, 34308, 0, 0, 0, 75, 34308, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Slag - If Has No Aura - Cast Damage Immunity: Nature");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Titanium Siegebreaker
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 28961;

DELETE FROM `smart_scripts` WHERE `entryorguid`=28961 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(28961, 0, 0, 0, 1, 0, 100, 7, 1, 1, 0, 0, 28, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Siegebreaker - Out of Combat - Remove Auras"),
(28961, 0, 1, 2, 1, 0, 100, 7, 2, 2, 0, 0, 11, 16245, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Siegebreaker - Out of Combat - Cast Freeze Animation"),
(28961, 0, 2, 0, 61, 0, 100, 6, 0, 0, 0, 0, 18, 33588032, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Siegebreaker - Out of Combat - Set Flags"),
(28961, 0, 3, 4, 10, 0, 15, 6, 0, 15, 0, 0, 19, 33555200, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Siegebreaker - OOC LoS - Remove Unattackable Flags"),
(28961, 0, 4, 0, 61, 0, 100, 6, 0, 0, 0, 0, 28, 16245, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Siegebreaker - On Aggro - Remove Freeze Animation"),
(28961, 0, 5, 0, 2, 0, 100, 2, 0, 40, 10000, 15000, 11, 52891, 7, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Siegebreaker - Between 0-40% Health - Cast Blade Turning"),
(28961, 0, 6, 0, 2, 0, 100, 4, 0, 40, 10000, 15000, 11, 59173, 7, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Siegebreaker - Between 0-40% Health - Cast Blade Turning (Heroic)"),
(28961, 0, 7, 0, 2, 0, 100, 7, 0, 50, 0, 0, 11, 19134, 2, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Titanium Siegebreaker - Between 0-50% Health - Cast Frightening Shout"),
(28961, 0, 8, 0, 0, 0, 100, 6, 10000, 13000, 14000, 17000, 11, 52890, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Titanium Siegebreaker - In Combat - Cast Penetrating Strike"),
(28961, 0, 9, 0, 2, 0, 100, 6, 0, 85, 8000, 12000, 11, 52896, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Siegebreaker - Between 0-85% Health - Cast Spell Damping");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Titanium Thunderer
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 28965;

DELETE FROM `smart_scripts` WHERE `entryorguid`=28965 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(28965, 0, 0, 0, 1, 0, 100, 7, 1, 1, 0, 0, 28, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - Out of Combat - Remove Auras"),
(28965, 0, 1, 2, 1, 0, 100, 7, 2, 2, 0, 0, 11, 16245, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - Out of Combat - Cast Freeze Animation"),
(28965, 0, 2, 0, 61, 0, 100, 6, 0, 0, 0, 0, 18, 33588032, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - Out of Combat - Set Flags"),
(28965, 0, 3, 4, 10, 0, 15, 6, 0, 15, 0, 0, 19, 33555200, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - OOC LoS - Remove Unattackable Flags"),
(28965, 0, 4, 0, 61, 0, 100, 6, 0, 0, 0, 0, 28, 16245, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - On Aggro - Remove Freeze Animation"),
(28965, 0, 5, 0, 2, 0, 100, 2, 0, 40, 10000, 15000, 11, 52879, 6, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - Between 0-40% Health - Cast Deflection"),
(28965, 0, 6, 0, 2, 0, 100, 4, 0, 40, 10000, 15000, 11, 59181, 6, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - Between 0-40% Health - Cast Deflection (Heroic)"),
(28965, 0, 7, 0, 23, 0, 20, 2, 52879, 1, 2000, 2000, 11, 52883, 6, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - If Has Aura - Cast Counterattack"),
(28965, 0, 8, 0, 23, 0, 20, 4, 59181, 1, 2000, 2000, 11, 52883, 6, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - If Has Aura - Cast Counterattack (Heroic)"),
(28965, 0, 9, 0, 9, 0, 100, 2, 8, 30, 2300, 2500, 11, 52904, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - Range - Cast Throw"),
(28965, 0, 10, 0, 9, 0, 100, 4, 8, 30, 2300, 2500, 11, 59179, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - Range - Cast Throw (Heroic)"),
(28965, 0, 11, 0, 9, 0, 100, 2, 8, 30, 9000, 12000, 11, 52885, 64, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - Range - Cast Deadly Throw"),
(28965, 0, 12, 0, 9, 0, 100, 4, 8, 30, 9000, 12000, 11, 59180, 64, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Titanium Thunderer - Range - Cast Deadly Throw (Heroic)");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Cyclone
UPDATE `creature_template` SET `resistance3`=10000, `AIName`="SmartAI" WHERE `entry`=28825;

DELETE FROM `smart_scripts` WHERE `entryorguid`=28825 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(28825, 0, 0, 0, 23, 0, 100, 6, 34308, 0, 0, 0, 75, 34308, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Cyclone - If Has No Aura - Cast Damage Immunity: Nature");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Storming Vortex
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 28547;

DELETE FROM `smart_scripts` WHERE `entryorguid`=28547 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(28547, 0, 0, 0, 0, 0, 100, 2, 0, 0, 3400, 4800, 11, 53044, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Storming Vortex - In Combat - Cast Lightning Bolt"),
(28547, 0, 1, 0, 0, 0, 100, 4, 0, 0, 3400, 4800, 11, 59169, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Storming Vortex - In Combat - Cast Lightning Bolt (Heroic)"),
(28547, 0, 2, 0, 9, 0, 100, 6, 0, 5, 9000, 18000, 11, 60236, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Storming Vortex - Within 0-5 Range - Cast Cyclone");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Stormforged Construct
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 28835;

DELETE FROM `smart_scripts` WHERE `entryorguid`=28835 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(28835, 0, 0, 0, 0, 0, 100, 2, 4000, 7000, 1000, 14000, 11, 53167, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Stormforged Construct - In Combat - Cast Forked Lightning"),
(28835, 0, 1, 0, 0, 0, 100, 4, 4000, 7000, 9000, 14000, 11, 59152, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Stormforged Construct - In Combat - Cast Forked Lightning (Heroic)"),
(28835, 0, 2, 0, 9, 0, 100, 2, 5, 35, 12000, 18000, 11, 61596, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Stormforged Construct - Range - Cast Runic Focus"),
(28835, 0, 3, 0, 9, 0, 100, 4, 5, 35, 12000, 18000, 11, 61579, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Stormforged Construct - Range - Cast Runic Focus (Heroic)"),
(28835, 0, 4, 0, 2, 0, 100, 2, 0, 75, 11000, 15000, 11, 53068, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Stormforged Construct - Between 0-75% Health - Cast Rune Punch"),
(28835, 0, 5, 0, 2, 0, 100, 4, 0, 75, 11000, 15000, 11, 59151, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Stormforged Construct - Between 0-75% Health - Cast Rune Punch (Heroic)");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Titanium Vanguard
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`= 28838;

DELETE FROM `smart_scripts` WHERE `entryorguid`=28838 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(28838, 0, 0, 0, 9, 0, 100, 2, 5, 30, 20000, 25000, 11, 53059, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Titanium Vanguard - Within 5-30 Range - Cast Poison Tipped Spear"),
(28838, 0, 1, 0, 9, 0, 100, 4, 5, 30, 20000, 25000, 11, 59178, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Titanium Vanguard - Within 5-30 Range - Cast Poison Tipped Spear (Heroic)"),
(28838, 0, 2, 0, 9, 0, 100, 6, 8, 25, 12000, 15000, 11, 58619, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, "Titanium Vanguard - Within 8-25 Range - Cast Charge");
/*---------------------------------------------------------------------------------------------------------------*/
 
/*---------------------------------------------------------------------------------------------------------------*/
-- Brittle Golem
UPDATE `creature_template` SET `unit_flags`=163842 WHERE `entry`=28681;
/*---------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------*/
-- Heroic loot
DELETE FROM `creature_loot_template` WHERE `entry` IN (30979,30967,30966,30968,30977,30974,30964,30983,30978,30971,30975,30976,30981,30972,30980,30982,30973);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(30964, 37705, 0, 27.7, 0, 1, 0, 2, 4, NULL),
(30964, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30964, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30964, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30964, 39512, 0, 71, 0, 1, 0, 2, 4, NULL),
(30964, 39513, 0, 17.7, 0, 1, 0, 1, 1, NULL),
(30964, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30966, 26040, 26040, 33.4, 0, 1, 0, 1, 1, NULL),
(30966, 33445, 0, 4.2, 0, 1, 0, 1, 1, NULL),
(30966, 33454, 0, 7.8, 0, 1, 0, 1, 1, NULL),
(30966, 37000, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(30966, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30966, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30966, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30966, 39152, 0, 1, 0, 1, 0, 1, 1, NULL),
(30966, 43852, 0, 17.1, 0, 1, 0, 1, 1, NULL),
(30966, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30967, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(30967, 26040, 26040, 35.2, 0, 1, 0, 1, 1, NULL),
(30967, 33428, 0, 1, 0, 1, 0, 1, 1, NULL),
(30967, 33445, 0, 4.9, 0, 1, 0, 1, 1, NULL),
(30967, 33454, 0, 8.2, 0, 1, 0, 1, 1, NULL),
(30967, 36997, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(30967, 36999, 0, 1.6, 0, 1, 0, 1, 1, NULL),
(30967, 37000, 0, 1, 0, 1, 0, 1, 1, NULL),
(30967, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30967, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30967, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30967, 39152, 0, 1.4, 0, 1, 0, 1, 1, NULL),
(30967, 43852, 0, 15.5, 0, 1, 0, 1, 1, NULL),
(30967, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30968, 26040, 26040, 33.3, 0, 1, 0, 1, 1, NULL),
(30968, 33445, 0, 4.4, 0, 1, 0, 1, 1, NULL),
(30968, 33454, 0, 6.1, 0, 1, 0, 1, 1, NULL),
(30968, 36997, 0, 1.4, 0, 1, 0, 1, 1, NULL),
(30968, 37000, 0, 1.4, 0, 1, 0, 1, 1, NULL),
(30968, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30968, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30968, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30968, 43852, 0, 17.2, 0, 1, 0, 1, 1, NULL),
(30968, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30971, 26040, 26040, 15.7, 0, 1, 0, 1, 1, NULL),
(30971, 36816, 0, 2.2, 0, 1, 0, 1, 1, NULL),
(30971, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30971, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30971, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30971, 39209, 0, 67.5, 0, 1, 0, 3, 5, NULL),
(30971, 39210, 0, 16.2, 0, 1, 0, 2, 4, NULL),
(30971, 43852, 0, 9, 0, 1, 0, 1, 1, NULL),
(30971, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30972, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(30972, 26040, 26040, 30.4, 0, 1, 0, 1, 1, NULL),
(30972, 33427, 0, 1.4, 0, 1, 0, 1, 1, NULL),
(30972, 33445, 0, 2.6, 0, 1, 0, 1, 1, NULL),
(30972, 33454, 0, 7.5, 0, 1, 0, 1, 1, NULL),
(30972, 36999, 0, 2.8, 0, 1, 0, 1, 1, NULL),
(30972, 37000, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(30972, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30972, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30972, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30972, 43852, 0, 17.3, 0, 1, 0, 1, 1, NULL),
(30972, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30973, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30973, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30973, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30974, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(30974, 26040, 26040, 32.4, 0, 1, 0, 1, 1, NULL),
(30974, 33423, 0, 1, 0, 1, 0, 1, 1, NULL),
(30974, 33445, 0, 3.5, 0, 1, 0, 1, 1, NULL),
(30974, 33454, 0, 9, 0, 1, 0, 1, 1, NULL),
(30974, 36999, 0, 1, 0, 1, 0, 1, 1, NULL),
(30974, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30974, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30974, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30974, 43852, 0, 20.3, 0, 1, 0, 1, 1, NULL),
(30974, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30975, 26040, 26040, 32.4, 0, 1, 0, 1, 1, NULL),
(30975, 33445, 0, 3.9, 0, 1, 0, 1, 1, NULL),
(30975, 33454, 0, 8.1, 0, 1, 0, 1, 1, NULL),
(30975, 36997, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(30975, 36999, 0, 2, 0, 1, 0, 1, 1, NULL),
(30975, 37000, 0, 1.9, 0, 1, 0, 1, 1, NULL),
(30975, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30975, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30975, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30975, 43852, 0, 17.9, 0, 1, 0, 1, 1, NULL),
(30975, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30976, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(30976, 26040, 26040, 31.7, 0, 1, 0, 1, 1, NULL),
(30976, 33425, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(30976, 33429, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(30976, 33445, 0, 2.9, 0, 1, 0, 1, 1, NULL),
(30976, 33454, 0, 7.5, 0, 1, 0, 1, 1, NULL),
(30976, 36997, 0, 2.1, 0, 1, 0, 1, 1, NULL),
(30976, 37000, 0, 1.7, 0, 1, 0, 1, 1, NULL),
(30976, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30976, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30976, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30976, 43852, 0, 18.9, 0, 1, 0, 1, 1, NULL),
(30976, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30977, 26040, 26040, 33.3, 0, 1, 0, 1, 1, NULL),
(30977, 33445, 0, 3.3, 0, 1, 0, 1, 1, NULL),
(30977, 33454, 0, 9.7, 0, 1, 0, 1, 1, NULL),
(30977, 36999, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(30977, 37000, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(30977, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30977, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30977, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30977, 43852, 0, 18.1, 0, 1, 0, 1, 1, NULL),
(30977, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30978, 37700, 0, 30, 0, 1, 0, 2, 4, NULL),
(30978, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30978, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30978, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30978, 39512, 0, 72.4, 0, 1, 0, 2, 4, NULL),
(30978, 39513, 0, 17.6, 0, 1, 0, 1, 1, NULL),
(30978, 42107, 0, 33, 1, 1, 0, 1, 1, NULL),
(30978, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30979, 37700, 0, 28.1, 0, 1, 0, 2, 4, NULL),
(30979, 39512, 0, 70.3, 0, 1, 0, 2, 4, NULL),
(30979, 39513, 0, 18.5, 0, 1, 0, 1, 1, NULL),
(30979, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30980, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(30980, 26040, 26040, 32.2, 0, 1, 0, 1, 1, NULL),
(30980, 33426, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(30980, 33445, 0, 2.8, 0, 1, 0, 1, 1, NULL),
(30980, 33454, 0, 6.8, 0, 1, 0, 1, 1, NULL),
(30980, 36999, 0, 1.6, 0, 1, 0, 1, 1, NULL),
(30980, 37000, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(30980, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30980, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30980, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30980, 43852, 0, 16.6, 0, 1, 0, 1, 1, NULL),
(30980, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30981, 26001, 26001, 6, 0, 1, 1, 1, 1, NULL),
(30981, 26040, 26040, 31, 0, 1, 0, 1, 1, NULL),
(30981, 33423, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(30981, 33445, 0, 4.6, 0, 1, 0, 1, 1, NULL),
(30981, 33454, 0, 8.3, 0, 1, 0, 1, 1, NULL),
(30981, 36997, 0, 1.4, 0, 1, 0, 1, 1, NULL),
(30981, 37000, 0, 2.2, 0, 1, 0, 1, 1, NULL),
(30981, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30981, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30981, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30981, 43852, 0, 18.1, 0, 1, 0, 1, 1, NULL),
(30981, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30982, 26040, 26040, 32.4, 0, 1, 0, 1, 1, NULL),
(30982, 33445, 0, 3.7, 0, 1, 0, 1, 1, NULL),
(30982, 33454, 0, 7.6, 0, 1, 0, 1, 1, NULL),
(30982, 36997, 0, 1.3, 0, 1, 0, 1, 1, NULL),
(30982, 36999, 0, 1.2, 0, 1, 0, 1, 1, NULL),
(30982, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30982, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30982, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30982, 43852, 0, 19.6, 0, 1, 0, 1, 1, NULL),
(30982, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL),
(30983, 36997, 0, 1.1, 0, 1, 0, 1, 1, NULL),
(30983, 37702, 0, 26.3, 0, 1, 0, 2, 4, NULL),
(30983, 37856, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30983, 37857, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30983, 37858, 0, 0.3, 0, 1, 0, 1, 1, NULL),
(30983, 39512, 0, 70.4, 0, 1, 0, 2, 4, NULL),
(30983, 39513, 0, 16.8, 0, 1, 0, 2, 4, NULL),
(30983, 42107, 0, 33, 1, 1, 0, 1, 1, NULL),
(30983, 45912, 0, 0.1, 0, 1, 0, 1, 1, NULL);

DELETE FROM `conditions` WHERE `SourceEntry` IN (52387, 59528) AND `SourceTypeOrReferenceId` = 13;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 52387, 0, 0, 31, 0, 3, 28695, 0, 0, 0, 0, '', "Heat - Force to target: Molten Golem"),
(13, 1, 59528, 0, 0, 31, 0, 3, 28695, 0, 0, 0, 0, '', "Heat - Force to target: Molten Golem");

DELETE FROM `spell_script_names` WHERE `spell_id` IN (52441);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(52441, 'spell_cool_down');

-- Trashes drop chance edit
UPDATE `reference_loot_template` SET `Chance` = 0.005 WHERE `entry` IN (35000,35001);

