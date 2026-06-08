UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=4851;

UPDATE `creature_template` SET `DamageModifier`=1.2 WHERE `entry`=7175;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=4850;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=6906;
UPDATE `creature_loot_template` SET `Chance`=20 WHERE `item`=9401 AND `entry`=6906;
UPDATE `creature_loot_template` SET `Chance`=80 WHERE `item`=9400 AND `entry`=6906;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=6907;
UPDATE `creature_loot_template` SET `Chance`=20 WHERE `item`=9394 AND `entry`=6907;
UPDATE `creature_loot_template` SET `Chance`=80 WHERE `item`=9398 AND `entry`=6907;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=6908;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=6910;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=7228;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=4861;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=4863;

UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=7078;

UPDATE `creature_template` SET `DamageModifier`=4 WHERE `entry`=4847;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=7030;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=7023;

UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=7209;

UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=7405;

-- Stonevault Brawler
SET @ENTRY := 4855;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,2000,4000,4000,5000,11,3391,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Stonevault Brawler - In Combat - Cast 'Thrash' (No Repeat) (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,1,2,2,0,100,2,0,30,120000,120000,11,8599,1,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Stonevault Brawler - Between 0-30% Health - Cast 'Enrage' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,2,0,61,0,100,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Stonevault Brawler - Between 0-30% Health - Say Line 0 (Normal Dungeon)");

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=4853;

-- Stonevault Mauler
SET @ENTRY := 7320;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,2000,4000,4000,5000,11,3391,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Stonevault Mauler - In Combat - Cast 'Thrash' (No Repeat) (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,1,2,2,0,100,2,0,30,120000,120000,11,8269,1,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Stonevault Mauler - Between 0-30% Health - Cast 'Frenzy' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,2,0,61,0,100,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Stonevault Mauler - Between 0-30% Health - Say Line 0 (Normal Dungeon)");

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=7022;

UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=7011;

UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=7012;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=4860;

-- Ancient Stone Keeper
SET @ENTRY := 7206;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,5000,5000,15000,15000,11,10094,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Ancient Stone Keeper - In Combat - Cast 'Sand Storms' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,10000,10000,25000,25000,11,10132,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Ancient Stone Keeper - In Combat - Cast 'Sand Storms' (Normal Dungeon)");

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=7290;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=4849;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=7291;

UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=7396;

UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=7397;

UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=7077;

UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=7309;

UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=7076;

UPDATE `creature_loot_template` SET `GroupId`=0, `Chance`=40 WHERE `item`=9416;
UPDATE `creature_loot_template` SET `GroupId`=0, `Chance`=20 WHERE `item`=9415;
UPDATE `creature_loot_template` SET `GroupId`=0, `Chance`=40 WHERE `item`=9414;


/*
	Stonevault Ambusher / Stonevault Cave Lurker.
	Should cast Backstab when behind target.
*/

SET @ambusher	:= 7175;
SET @lurker		:= 4850;
SET @backstab	:= 8721;

UPDATE `smart_scripts` SET `event_type` = 67, `event_param2` = 2, `event_param3` = 0, `event_param4` = 0 WHERE `action_type` = 11 AND `action_param1` = @backstab AND `entryorguid` IN (@lurker, @ambusher);

-- -- -- -- --

/*
	Jadespine Basilisk.
*/

SET @basilisk	:= 4863;
SET @reflect	:= 9906;	-- Reflection.
SET @sleep		:= 3636;	-- Crystalline Slumber.

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @basilisk;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @basilisk AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@basilisk, 0, 0, 0, 0, 0, 100, 0, 7000, 9000, 40000, 40000, 11, @sleep, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Jadespine Basilisk - On IC - Cast Crystalline Slumber Every 40 Secs"),
(@basilisk, 0, 1, 0, 0, 0, 100, 0, 5000, 7000, 15000, 15000, 11, @reflect, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Jadespine Basilisk - On IC - Cast Reflection Every 15 Secs");

-- -- -- -- --

/*
	Earthen Guardian.
*/

SET @guard		:= 7076;
SET @whirl		:= 17207;	-- Whirlind.
SET @destroyed	:= 10666;	-- Earthen Guards Destroyed.

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @guard;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @guard AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@guard, 0, 0, 0, 0, 0, 100, 0, 9000, 12000, 9000, 12000, 11, @whirl, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthen Guardian - On IC - Cast Whirlind Every 9 to 12 Secs"),
(@guard, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 11, @destroyed, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthen Guardian - On Death - Cast Earthen Guards Destroyed");

-- -- -- -- --

/* 
	Earthen Guards Destroyed.
*/

SET @destroyed	:= 10666;	-- Earthen Guards Destroyed.

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` IN (7077, 7309);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (7077, 7309) AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(7077, 0, 0, 0, 6, 0, 100, 0, 0, 0, 0, 0, 11, @destroyed, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthen Hallshaper - On Death - Cast Earthen Guards Destroyed"),
(7309, 0, 0, 0, 6, 0, 100, 0, 0, 0, 0, 0, 11, @destroyed, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Earthen Custodian - On Death - Cast Earthen Guards Destroyed");

-- -- -- -- -- 

/*
	Vault Warder.
*/

SET @warder		:= 10120;
SET @trample	:= 17207;
SET @destroyed	:= 10666;	-- Earthen Guards Destroyed.

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @warder;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @warder AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@warder, 0, 0, 0, 0, 0, 100, 0, 9000, 12000, 9000, 12000, 11, @trample, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Vault Warder - On IC - Cast Whirlind Every 9 to 12 Secs"),
(@warder, 0, 1, 0, 6, 0, 100, 0, 0, 0, 0, 0, 11, @destroyed, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Vault Warder - On Death - Cast Earthen Guards Destroyed");

-- -- -- -- --

/*
	Grimlok:
	Every time he tries to cast Shrink (11892), it gets interrupted by either (8292) or (9532).
*/

SET @npc	:= 4854;

UPDATE `smart_scripts` SET `action_param2` = 0 WHERE `entryorguid` = @npc AND `action_type` = 11 AND `action_param1` IN (6742, 8143, 8292, 9532);
UPDATE `smart_scripts` SET `action_param2` = 32 WHERE `entryorguid` = @npc AND `action_type` = 11 AND `action_param1` = 11892;


-- -- -- -- -- 

-- Boss Immunities

UPDATE `creature_template` SET `mechanic_immune_mask` = 617299803 WHERE `entry` IN (6910, 6908, 6906, 6907, 7228, 7023, 7206, 7291, 4854, 2748);