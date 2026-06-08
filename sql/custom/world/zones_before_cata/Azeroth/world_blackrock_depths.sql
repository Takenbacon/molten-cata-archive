-- Anvilrage Overseer
SET @ENTRY := 8889;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=7 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,2000,6000,5000,8000,11,15580,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Overseer - Cast Strike");

-- Anvilrage Warden
SET @ENTRY := 8890;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,2000,7000,5000,8000,11,19644,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Warden - Cast Strike"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,4000,7000,5000,10000,11,24317,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Warden - Cast Sunder Armor");

UPDATE `creature_template` SET `DamageModifier`=2 WHERE `entry`=8921;

-- Anvilrage Guardsman
SET @ENTRY := 8891;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=7 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,4000,8000,15000,20000,11,27581,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Guardsman - Cast Disarm"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,2000,8000,15000,20000,11,34510,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Guardsman - Cast Stun"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,2000,6000,5000,10000,11,30901,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Guardsman - Cast Sunder Armor");

-- Anvilrage Footman
SET @ENTRY := 8892;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=7 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,13,0,100,2,7000,12000,0,0,11,29560,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Footman - Cast Kick"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,2000,6000,5000,7000,11,19644,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Footman - Cast Strike");

-- Twilight's Hammer Torturer
SET @ENTRY := 8912;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=7 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,2000,6000,20000,30000,11,14032,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Twilights Hammer Torturer - Cast Shadow Word Pain"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,3000,7000,6000,10000,11,10933,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Twilights Hammer Torturer - Cast Smite");

UPDATE `creature_template` SET `DamageModifier`=7 WHERE `entry`=9018;

-- Fireguard
SET @ENTRY := 8909;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=6 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,2000,7000,5000,10000,11,10149,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Fireguard - Cast Fireball");

-- Lord Roccor
SET @ENTRY := 9025;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=6 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,8000,8000,8000,18000,11,13729,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Lord Roccor - In Combat - Cast 'Flame Shock'"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,7000,7000,12000,12000,11,13728,0,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Lord Roccor - In Combat - Cast 'Earth Shock'"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,2000,8000,10000,15000,11,6524,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Lord Roccor - In Combat - Cast 'Ground Tremor'"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,2,5000,10000,10000,15000,11,20170,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Lord Roccor - In Combat - Cast 'Stun'");

UPDATE `creature_template` SET `DamageModifier`=2 WHERE `entry`=8928;

UPDATE `creature_template` SET `DamageModifier`=2 WHERE `entry`=8927;

UPDATE `creature_template` SET `DamageModifier`=2 WHERE `entry`=8926;

UPDATE `creature_template` SET `DamageModifier`=2 WHERE `entry`=8932;

UPDATE `creature_template` SET `DamageModifier`=2 WHERE `entry`=8925;

UPDATE `creature_template` SET `DamageModifier`=2 WHERE `entry`=8933;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=9028;

UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=9031;
UPDATE `creature_loot_template` SET `GroupId`=0 WHERE `entry`=9031;
UPDATE `creature_loot_template` SET `Chance`=30, `GroupId`=1 WHERE `item`=11675 AND `entry`=9031;
UPDATE `creature_loot_template` SET `Chance`=30, `GroupId`=1 WHERE `item`=11677 AND `entry`=9031;
UPDATE `creature_loot_template` SET `Chance`=20, `GroupId`=1 WHERE `item`=11678 AND `entry`=9031;
UPDATE `creature_loot_template` SET `Chance`=20, `GroupId`=1 WHERE `item`=11731 AND `entry`=9031;

-- Eviscerator
SET @ENTRY := 9029;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET AIName="SmartAI", `DamageModifier`=9 WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,2,1,70,20000,30000,11,7121,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Eviscerator - Cast Anti-Magic Shield"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,2000,6000,6000,10000,11,11660,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Eviscerator - Cast Shadow Bolt"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,2000,8000,20000,25000,11,14331,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Eviscerator - Cast Vicious Rend");
UPDATE `creature_loot_template` SET `Chance`=25 WHERE `entry`=@ENTRY AND `item` IN (11686, 11685, 11730, 11679);

-- Ok'thor the Breaker
SET @ENTRY := 9030;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI", `DamageModifier`=5 WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,3000,7000,10000,10000,11,15254,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Ok'thor the Breaker - Cast Arcane Bolt"),
(@ENTRY,@SOURCETYPE,1,0,9,0,100,2,0,5,12000,17000,11,15453,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Ok'thor the Breaker - Cast Arcane Explosion"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,10000,15000,20000,30000,11,13323,0,0,0,0,0,24,0,0,0,0.0,0.0,0.0,0.0,"Ok'thor the Breaker - Cast Polymorph"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,2,4000,8000,15000,20000,11,13747,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Ok'thor the Breaker - Cast Slow");
UPDATE `creature_loot_template` SET `Chance`=30 WHERE `entry`=@ENTRY AND `item` IN (11662, 11665);
UPDATE `creature_loot_template` SET `Chance`=20 WHERE `entry`=@ENTRY AND `item` IN (11824, 11728);

-- Hedrum the Creeper
SET @ENTRY := 9032;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=8 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,2,0,0,0,0,11,15475,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Hedrum the Creeper - Cast Baneful Poison"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,4000,10000,15000,30000,11,3609,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Hedrum the Creeper - Cast Paralyzing Poison"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,4000,10000,10000,20000,11,15474,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Hedrum the Creeper - Cast Web Explosion");

UPDATE `creature_template` SET `DamageModifier`=8.5 WHERE `entry`=9027;

-- Theldren
SET @ENTRY := 16059;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=6, `minlevel`=60, `maxlevel`=60 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,2,0,0,0,0,11,27578,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Theldren - Cast Battle Shout"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,2000,7000,35000,40000,11,27579,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Theldren - Cast Demoralizing Shout"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,2000,8000,15000,25000,11,27581,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Theldren - Cast Disarm"),
(@ENTRY,@SOURCETYPE,3,0,2,0,100,2,1,70,4000,7000,11,15503,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Theldren - Cast Drink Healing Potion");

-- Lefty
SET @ENTRY := 16049;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=4 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,3,0,30,0,0,11,15503,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Lefty - Cast Drink Healing Potion"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,3000,7000,10000,15000,11,27672,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Lefty - Cast Initiate Secret Technique"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,4000,8000,10000,14000,11,11428,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Lefty - Cast Knockdown"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,2,5000,7000,10000,15000,11,27620,0,0,0,0,0,6,0,0,0,0.0,0.0,0.0,0.0,"Lefty - Cast Snap Kick");

UPDATE `creature_loot_template` SET `Chance`=20 WHERE `Entry`=9028 AND `item` IN (11722, 22270);
UPDATE `creature_loot_template` SET `Chance`=30 WHERE `Entry`=9028 AND `item` IN (11702, 11703);

-- Rotfang
SET @ENTRY := 16050;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=3.5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,9000,12000,8000,10000,11,15691,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Rotfang - Cast Eviscerate"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,5000,7000,10000,15000,11,15610,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Rotfang - Cast Kick"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,2000,4000,3000,5000,11,15581,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Rotfang - Cast Sinister Strike"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,2,3000,6000,35000,40000,11,14897,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Rotfang - Cast Slowing Poison");

-- Malgen Longspear
SET @ENTRY := 16052;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=3.5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,3000,7000,9000,12000,11,27632,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Malgen Longspear - Cast Aimed Shot"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,2000,5000,5000,7000,11,27634,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Malgen Longspear - Cast Concussive Shot"),
(@ENTRY,@SOURCETYPE,2,0,2,0,100,3,0,30,0,0,11,15503,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Malgen Longspear - Cast Drink Healing Potion"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,2,4000,8000,9000,15000,11,18651,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Malgen Longspear - Cast Multi-Shot"),
(@ENTRY,@SOURCETYPE,4,0,0,0,100,2,3000,1000,10000,17000,11,27633,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Malgen Longspear - Cast Wing Clip"),
(@ENTRY,@SOURCETYPE,5,6,25,0,100,2,0,0,0,0,41,0,0,0,0,0,0,11,16095,100,0,0.0,0.0,0.0,0.0,"Malgen Longspear - Cast Summon Gnashjaw"),
(@ENTRY,@SOURCETYPE,6,0,61,0,100,2,0,0,0,0,11,19561,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Malgen Longspear - Cast Summon Gnashjaw");

-- Gnashjaw
UPDATE `creature_template` SET `DamageModifier`=1.5 WHERE `entry`=16095;

-- Va'jashni
SET @ENTRY := 16055;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=3.5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,7000,12000,6000,8000,11,27608,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Va'jashni - Cast Flash Heal"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,1000,2000,32000,34000,11,27605,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Va'jashni - Cast Power Word Shield"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,5000,8000,17000,23000,11,23895,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Va'jashni - Cast Renew"),
(@ENTRY,@SOURCETYPE,3,0,74,0,100,2,0,30,6000,8000,11,27608,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,"Va'jashni - Cast Flash Heal"),
(@ENTRY,@SOURCETYPE,4,0,74,0,100,2,0,50,32000,34000,11,27605,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,"Va'jashni - Cast Power Word Shield"),
(@ENTRY,@SOURCETYPE,5,0,74,0,100,2,0,80,17000,23000,11,23895,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,"Va'jashni - Cast Renew"),
(@ENTRY,@SOURCETYPE,6,0,0,0,100,2,2000,4000,20000,25000,11,30898,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Va'jashni - Cast Shadow Word Pain"),
(@ENTRY,@SOURCETYPE,7,0,0,0,100,2,6000,8000,15000,17000,11,15090,0,0,0,0,0,11,0,30,0,0.0,0.0,0.0,0.0,"Va'jashni - Cast Dispel Magic");

-- Volida
SET @ENTRY := 16058;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=3.5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,5000,7000,15000,20000,11,27618,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Volida - Cast Blizzard"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,1000,3000,10000,15000,11,12557,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Volida - Cast Cone of Cold"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,6000,10000,6000,8000,11,10181,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Volida - Cast Frostbolt"),
(@ENTRY,@SOURCETYPE,3,0,2,0,100,2,1,20,31000,31000,11,45438,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Volida - Cast Ice Block"),
(@ENTRY,@SOURCETYPE,4,0,2,0,100,3,0,20,0,0,11,15503,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Volida - Cast Drink Healing Potion");

-- Korv
SET @ENTRY := 16053;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=2.5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,3,0,20,0,0,11,15503,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Korv - Cast Drink Healing Potion"),
(@ENTRY,@SOURCETYPE,1,0,4,0,100,2,0,0,0,0,11,15786,2,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Korv - Cast Earthbind Totem"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,5000,9000,12000,22000,11,27623,2,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Korv - Cast Fire Nova Totem"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,2,2000,5000,8000,12000,11,21401,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Korv - Cast Frost Shock"),
(@ENTRY,@SOURCETYPE,4,0,0,0,100,2,3000,9000,7000,13000,11,27626,0,0,0,0,0,6,0,0,0,0.0,0.0,0.0,0.0,"Korv - Cast Purge"),
(@ENTRY,@SOURCETYPE,5,0,0,0,100,2,10000,10000,7000,10000,11,27624,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Korv - Cast Lesser Healing Wave"),
(@ENTRY,@SOURCETYPE,6,0,74,0,100,2,0,50,7000,15000,11,27624,0,0,0,0,0,7,0,0,0,0.0,0.0,0.0,0.0,"Korv - Cast Lesser Healing Wave");

-- Arena Spectator
SET @ENTRY := 8916;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=1.5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,2,0,0,0,0,11,9128,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Arena Spectator - Cast Battle Shout"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,2000,6000,7000,10000,11,9053,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Arena Spectator - Cast Fireball"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,4000,7000,7000,12000,11,9613,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Arena Spectator - Cast Shadow Bolt"),
(@ENTRY,@SOURCETYPE,3,0,9,0,100,2,5,30,2000,4000,11,6660,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Arena Spectator - Cast Shoot");

-- Anvilrage Soldier
SET @ENTRY := 8893;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=7 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,2000,7000,12000,15000,11,14030,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Soldier - Cast Hooked Net"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,3000,5000,8000,12000,11,27991,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Soldier - Cast Sunder Armor");

-- Anvilrage Medic
SET @ENTRY := 8894;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=7 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,7000,10000,5000,7000,11,15586,0,0,0,0,0,11,9033,40,0,0.0,0.0,0.0,0.0,"Anvilrage Medic - Cast Heal"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,4000,7000,6000,10000,11,15587,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Medic - Cast Mind Blast"),
(@ENTRY,@SOURCETYPE,2,0,4,0,100,2,0,0,0,0,11,13864,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Medic - Cast Power Word Fortitude"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,2,3000,7000,5000,10000,11,15585,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Medic - Cast Prayer of Healing");

-- Shadowforge Citizen
SET @ENTRY := 8902;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=1.5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,3000,6000,5000,10000,11,40505,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Shadowforge Citizen - Cast Cleave"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,3000,7000,5000,10000,11,11642,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Shadowforge Citizen - Cast Heal"),
(@ENTRY,@SOURCETYPE,2,0,9,0,100,2,5,30,2000,4000,11,15547,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Shadowforge Citizen - Cast Shoot"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,2,2000,5000,6000,10000,11,13446,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Shadowforge Citizen - Cast Strike");

-- Shadowforge Peasant
SET @ENTRY := 8896;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=1.5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,4000,7000,5000,10000,11,9053,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Shadowforge Peasant - Cast Fireball"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,4000,8000,5000,10000,11,11642,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Shadowforge Peasant - Cast Heal"),
(@ENTRY,@SOURCETYPE,2,0,9,0,100,2,5,30,2000,4000,11,6660,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Shadowforge Peasant - Cast Shoot"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,2,4000,7000,6000,10000,11,13584,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Shadowforge Peasant - Cast Strike");

-- Twilight Emissary
SET @ENTRY := 8913;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=7 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,60,2,3000,5000,8000,12000,11,13748,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Twilight Emissary - Cast Arcane Bolt"),
(@ENTRY,@SOURCETYPE,1,0,0,0,60,2,6000,10000,5000,8000,11,12466,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Twilight Emissary - Cast Fireball"),
(@ENTRY,@SOURCETYPE,2,0,0,0,60,2,7000,10000,6000,10000,11,15043,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Twilight Emissary - Cast Frostbolt"),
(@ENTRY,@SOURCETYPE,3,0,4,0,100,2,0,0,0,0,11,15288,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Twilight Emissary - Cast Fury of Ragnaros");

-- Twilight Bodyguard
SET @ENTRY := 8914;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=7 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,7000,15000,12000,20000,11,15615,0,0,0,0,0,6,0,0,0,0.0,0.0,0.0,0.0,"Twilight Bodyguard - Cast Pummel"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,3000,7000,12000,20000,11,13902,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Twilight Bodyguard - Cast Fist of Ragnaros");

-- Blazing Fireguard
SET @ENTRY := 8910;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=6 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,3000,7000,5000,10000,11,13341,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Blazing Fireguard - Cast Fire Blast"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,2000,8000,25000,40000,11,12742,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Blazing Fireguard - Cast Immolate"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,4000,8000,10000,12000,11,15241,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Blazing Fireguard - Cast Scorch");

-- Bloodhound Mastiff
SET @ENTRY := 8922;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=1 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,5000,10000,8000,15000,11,7140,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Bloodhound Mastiff - Cast Expose Weakness"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,5000,10000,5000,10000,11,15608,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Bloodhound Mastiff - Cast Ravenous Claw");

-- Doomforge Craftsman
SET @ENTRY := 8897;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=1 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,7000,15000,10000,20000,11,9143,0,0,0,0,0,6,0,0,0,0.0,0.0,0.0,0.0,"Doomforge Craftsman - Cast Bomb"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,2000,8000,25000,30000,11,13951,0,0,0,0,0,11,0,20,0,0.0,0.0,0.0,0.0,"Doomforge Craftsman - Cast Rebuild"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,3000,7000,5000,10000,11,15619,2,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Doomforge Craftsman - Cast Throw Wrench");

-- Pyromancer Loregrain
UPDATE `creature_template` SET `DamageModifier`=7 WHERE `entry`=9024;

-- Anvilrage Officer
SET @ENTRY := 8895;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=7 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,2,1,20,100000,100000,11,13874,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Officer - Cast Divine Shield"),
(@ENTRY,@SOURCETYPE,1,0,4,0,100,2,0,0,0,0,11,9128,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Avilrage Officer - Cast Battle Shout"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,5000,7000,5000,10000,11,25292,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Avilrage Officer - Cast Holy Light");

-- Verek
UPDATE `creature_loot_template` SET `Chance`=50, `GroupId`=1 WHERE `entry`=9042 AND `item` IN (22242, 11755);

-- Fineous Darkvire
SET @ENTRY := 9056;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,3,0,0,0,0,11,8258,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Fineous Darkvire - On Aggro - Cast 'Devotion Aura' (Phase 1) (No Repeat) (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,1,0,2,0,100,3,1,60,7000,10000,11,15493,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Fineous Darkvire - Between 0-60% Health - Cast 'Holy Light' (Phase 1) (No Repeat) (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,3000,3000,6000,8500,11,13953,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Fineous Darkvire - In Combat - Cast 'Holy Strike' (Phase 1) (No Repeat) (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,2,12000,12000,7000,7000,11,11978,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Fineous Darkvire - In Combat - Cast 'Kick' (Phase 1) (No Repeat) (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,4,0,2,0,100,3,0,20,0,0,11,15346,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Fineous Darkvire - Between 0-20% Health - Cast 'Seal of Reckoning' (Phase 1) (No Repeat) (Normal Dungeon)");

-- Bael'gar
UPDATE `creature_template` SET `DamageModifier`=6 WHERE `entry`=9024;

-- Spawn of Bael'gar
UPDATE `creature_template` SET `DamageModifier`=2 WHERE `entry`=9436;

-- Anvilrage Marshal
SET @ENTRY := 8898;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=6 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,2,0,0,0,0,11,10293,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Marshal - Cast Devotion Aura"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,8000,10000,6000,10000,11,25292,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Marshal - Cast Holy Light"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,4000,8000,5000,10000,11,17143,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Marshal - Cast Holy Strike");

-- Doomforge Dragoon
SET @ENTRY := 8899;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,9,0,100,2,1,5,4000,7000,11,15496,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Doomforge Dragoon - Cast Cleave"),
(@ENTRY,@SOURCETYPE,1,0,9,0,100,2,5,30,2000,4000,11,15620,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Doomforge Dragoon - Cast Shoot"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,5000,8000,6000,10000,11,15495,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Doomforge Dragoon - Cast Explosive Shot");

-- Anvilrage Reservist
UPDATE `creature_template` SET `DamageModifier`=1 WHERE `entry`=8901;

-- General Angerforge
UPDATE `creature_template` SET `DamageModifier`=6 WHERE `entry`=9033;

-- Weapon Technician
SET @ENTRY := 8920;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=1 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,4000,8000,5000,10000,11,7896,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Weapon Technician - Cast Exploding Shot"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,2000,5000,5000,10000,11,12551,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Weapon Technician - Cast Frost Shot"),
(@ENTRY,@SOURCETYPE,2,0,9,0,100,2,5,30,5000,10000,11,14443,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Weapon Technician - Cast Multi-Shot"),
(@ENTRY,@SOURCETYPE,3,0,9,0,100,2,5,30,2000,4000,11,15620,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Weapon Technician - Cast Shoot");

-- Doomforge Arcanasmith
SET @ENTRY := 8900;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=1 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,4000,7000,6000,10000,11,13748,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Doomforge Arcanasmith - Cast Arcane Bolt"),
(@ENTRY,@SOURCETYPE,1,0,9,0,100,2,1,5,4000,8000,11,13745,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Doomforge Arcanasmith - Cast Arcane Explosion");

-- Golem Lord Argelmach
UPDATE `creature_template` SET `DamageModifier`=6 WHERE `entry`=8983;

-- Wrath Hammer Construct
SET @ENTRY := 8907;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=6 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,3000,6000,5000,10000,11,15575,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Wrath Hammer Construct - Cast Flame Cannon"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,5000,10000,5000,10000,11,10966,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Wrath Hammer Construct - Cast Uppercut");

-- Blackbreath Crony
SET @ENTRY := 9541;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,3000,6000,4000,8000,11,15581,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Blackbreath Crony - Cast Sinister Strike"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,8000,10000,8000,10000,11,15583,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Blackbreath Crony - Cast Rupture");

-- Phalanx
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=9502;

-- Hurley Blackbreath
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=9537;

-- Molten War Golem
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=8908;

-- Doom'rel
UPDATE `creature_template` SET `DamageModifier`=6 WHERE `entry`=9039;

-- Ragereaver Golem
SET @ENTRY := 8906;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=6 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,2,0,0,0,0,11,12795,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Ragereaver Golem - Cast Frenzy"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,3000,7000,5000,10000,11,26415,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Ragereaver Golem - Cast Shock");

-- Dope'rel
UPDATE `creature_template` SET `DamageModifier`=6 WHERE `entry`=9040;

-- Vile'rel
SET @ENTRY := 9036;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,0,0,3400,4800,11,15587,64,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vile'rel - In Combat CMC - Cast 'Mind Blast' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,1,0,2,0,100,2,1,80,60000,120000,11,11974,1,0,0,0,0,11,0,25,0,0.0,0.0,0.0,0.0,"Vile'rel - In Combat - Cast 'Power Word: Shield' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,2,0,2,0,100,2,1,70,15000,20000,11,15585,1,0,0,0,0,11,0,25,0,0.0,0.0,0.0,0.0,"Vile'rel - In Combat - Cast 'Prayer of Healing' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,3,0,2,0,100,2,0,50,16000,20000,11,15586,1,0,0,0,0,11,0,25,0,0.0,0.0,0.0,0.0,"Vile'rel - Between 0-50% Health - Cast 'Heal' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,4,0,21,0,100,3,0,0,0,0,34,4,2,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Vile'rel - On Reached Home - Set Instance Data 4 to 2 (No Repeat) (Normal Dungeon)");

-- Seeth'rel
UPDATE `creature_template` SET `DamageModifier`=5 WHERE entry=9038;

-- Anger'rel
UPDATE `creature_template` SET `DamageModifier`=5 WHERE entry=9035;

-- Gloom'rel
UPDATE `creature_template` SET `DamageModifier`=5 WHERE entry=9037;

-- Shadowforge Flame Keeper
UPDATE `creature_template` SET `DamageModifier`=1 WHERE entry=9956;

-- Hate'rel
SET @ENTRY := 9034;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,0,0,3400,4800,11,15232,64,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Hate'rel - In Combat CMC - Cast 'Shadow Bolt'(Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,1,0,9,0,100,2,0,5,5000,7000,11,15580,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Hate'rel - Within 0-5 Range - Cast 'Strike' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,9000,14000,40000,48000,11,15232,1,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Hate'rel - In Combat - Cast 'Shadow Bolt' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,2,14000,17000,15000,20000,11,15232,1,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Hate'rel - In Combat - Cast 'Shadow Bolt' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,4,0,21,0,100,3,0,0,0,0,34,4,2,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Hate'rel - On Reached Home - Set Instance Data 4 to 2 (Phase 1) (No Repeat) (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,5,0,0,0,100,2,4000,6000,35000,45000,11,12040,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Hate'rel - Cast Shadow Shield");

-- Shadowforge Senator
SET @ENTRY := 8904;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=1 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,5000,10000,5000,10000,11,14034,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Shadowforge Senator - Cast Fireball"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,6000,8000,10000,10000,11,15498,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Shadowforge Senator - Cast Holy Smite"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,2,5000,5000,8000,15000,11,12471,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Shadowforge Senator - Cast Shadow Bolt"),
(@ENTRY,@SOURCETYPE,3,0,9,0,100,2,5,30,2000,4000,11,15547,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Shadowforge Senator - Cast Shoot");

-- Anvilrage Captain
SET @ENTRY := 8903;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=6 WHERE `entry`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,2,0,0,0,0,11,13730,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Captain - Cast Demoralizing Shout"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,3000,6000,10000,15000,11,13737,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Captain - Cast Mortal Strike"),
(@ENTRY,@SOURCETYPE,2,0,13,0,100,2,10000,20000,0,0,11,11972,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Captain - Cast Shield Bash"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,2,3000,7000,10000,20000,11,12169,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Anvilrage Captain - Cast Shield Block");

-- Emperor Dagran Thaurissan
UPDATE `creature_template` SET `DamageModifier`=6 WHERE `entry`=9019;

-- Panzor the Invincible
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=8923;

-- Watchman Doomgrip
UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=9476;

-- Dark Keeper Pelver
SET @ENTRY := 9443;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,2,0,0,0,0,11,12544,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Dark Keeper Pelver - Out of Combat - Cast 'Frost Armor' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,2000,5000,5000,10000,11,12675,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Dark Keeper Pelver - In Combat CMC - Cast 'Frostbolt' (Normal Dungeon)");

-- Dark Keeper Ofgut
SET @ENTRY := 9442;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,2000,5000,5000,10000,11,15230,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Dark Keeper Ofgut - In Combat CMC - Cast 'Arcane Bolt' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,4000,7000,15000,25000,11,7121,1,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Dark Keeper Ofgut - In Combat - Cast 'Anti-Magic Shield' (Normal Dungeon)");

-- Dark Keeper Zimrel
SET @ENTRY := 9441;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,1000,1000,12000,17000,11,17139,1,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Dark Keeper Zimrel - In Combat - Cast 'Power Word: Shield' (Phase 1) (No Repeat) (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,3000,3000,3000,3000,11,15238,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Dark Keeper Zimrel - In Combat - Cast 'Holy Smite' (Phase 1) (No Repeat) (Normal Dungeon)");

-- Dark Keeper Uggel
SET @ENTRY := 9439;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,1000,1000,2400,3800,11,15232,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Dark Keeper Uggel - In Combat CMC - Cast 'Shadow Bolt' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,5000,7000,12000,18000,11,14875,0,0,0,0,0,5,0,0,0,0.0,0.0,0.0,0.0,"Dark Keeper Uggel - In Combat - Cast 'Curse of Agony' (Normal Dungeon)");

-- Dark Keeper Bethek
SET @ENTRY := 9438;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,5000,8000,6000,8000,11,15228,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Dark Keeper Bethek - In Combat CMC - Cast 'Fireball' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,3000,5000,15000,20000,11,12738,1,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Dark Keeper Bethek - In Combat - Cast 'Amplify Damage' (Normal Dungeon)");

-- Dark Keeper Vorfalk
SET @ENTRY := 9437;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=5 WHERE `entry`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,2000,5000,5000,10000,11,15234,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Dark Keeper Vorfalk - In Combat CMC - Cast 'Lightning Bolt' (Normal Dungeon)"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,2,6000,9000,10000,10000,11,15306,1,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Dark Keeper Vorfalk - In Combat - Cast 'Shock' (Normal Dungeon)");

-- Snokh Blackspine:

SET @npc	:= 16051;

UPDATE `creature_template` SET `DamageModifier` = 3.5, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 1000, 1000, 6000, 7000, 11, 15241, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Snokh Blackspine - On IC - Cast Scorch"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 4000, 4000, 8000, 9000, 11, 11829, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Snokh Blackspine - On IC - Cast Flamestrike"),
(@npc, 0, 2, 0, 0, 0, 100, 0, 7000, 9000, 12000, 15000, 11, 23039, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Snokh Blackspine - On IC - Cast Blast Wave"),
(@npc, 0, 3, 0, 0, 0, 100, 0, 12000, 15000, 20000, 25000, 11, 13323, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, "Snokh Blackspine - On IC - Cast Polymorph"),
(@npc, 0, 4, 0, 0, 0, 100, 0, 6000, 8000, 10000, 15000, 11, 17273, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Snokh Blackspine - On IC - Cast Pyroblast"),
(@npc, 0, 5, 0, 2, 0, 100, 1, 0, 20, 0, 0, 11, 15503, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Snokh Blackspine - On HP 20% - Cast Drink Healing Potion"),
(@npc, 0, 6, 0, 63, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 60, 0, 0, 0, 0, 0, 0, "Snokh Blackspine - On Just Summoned - Attack"),
(@npc, 0, 7, 0, 6, 0, 100, 0, 0, 0, 0, 0, 63, 1, 1, 0, 0, 0, 0, 20, 181058, 90, 0, 0, 0, 0, 0, "Snokh Blackspine - On death - Add +1 to the gob counter");


-- Rezznik

SET @npc	:= 16054;

UPDATE `creature_template` SET `DamageModifier` = 3, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 15, 0, 100, 0, 30, 8000, 8000, 0, 11, 27677, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Rezznik - On Friendly CC - Recombobulate"),
(@npc, 0, 1, 0, 0, 0, 100, 0, 7000, 9000, 12000, 22000, 11, 27603, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Rezznik - On IC - Goblin Dragon Gun"),
(@npc, 0, 2, 0, 0, 0, 100, 0, 10000, 10000, 20000, 20000, 11, 8209, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Rezznik - On IC - Explosive Sheep"),
(@npc, 0, 3, 0, 0, 0, 100, 0, 5000, 5000, 7000, 7000, 11, 19784, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Rezznik - On IC - Cast Dark Iron Bomb"),
(@npc, 0, 4, 0, 0, 0, 100, 0, 10000, 15000, 61000, 61000, 11, 19784, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Rezznik - On IC - Cast Summon Arcanite Dragonling"),
(@npc, 0, 5, 0, 2, 0, 100, 0, 1, 20, 40000, 60000, 11, 15503, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Rezznik - On HP 20% - Cast Drink Healing Potion"),
(@npc, 0, 6, 0, 63, 0, 100, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 21, 60, 0, 0, 0, 0, 0, 0, "Rezznik - On Just Summoned - Attack"),
(@npc, 0, 7, 0, 6, 0, 100, 0, 0, 0, 0, 0, 63, 1, 1, 0, 0, 0, 0, 20, 181058, 90, 0, 0, 0, 0, 0, "Rezznik - On death - Add +1 to the gob counter");

-- -- Explosive Sheep

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = 2675;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 2675 AND `source_type` = 0;
INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(2675, 0, 0, 0, 60, 0, 100, 1, 2000, 2000, 0, 0, 49, 0, 0, 0, 0, 0, 0, 18, 200, 0, 0, 0, 0, 0, 0, "Explosive Sheep - On Update - Attack Start"),
(2675, 0, 2, 0, 9, 0, 100, 0, 0, 3, 0, 0, 11, 4050, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Explosive Sheep - On Target in Range - Cast Explosive Sheep"),
(2675, 0, 3, 0, 60, 0, 100, 0, 60000, 60000, 0, 0, 11, 4050, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Explosive Sheep - On Update - Cast Explosive Sheep");

-- Warbringer Construct:

/*
	Only the ones that are inside the vault should be intargetable, so I set condition for the SAI that renders them like that.
*/

SET @entry	:= 8905;
SET @type	:= 0;
SET @id		:= 1;
SET @go		:= 174555;

DELETE FROM `conditions` WHERE `SourceEntry` = @entry AND `SourceTypeOrReferenceId` = 22;

INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
(22, @id +1, @entry, @type, 0, 30, 1, @go, 30, 0, 0, 0, 0, '', "Warbringer Construct SAI Condition");


-- Ambassador Flamelash:

/*
	Damage Mod.
*/

SET @npc	:= 9156;

UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = @npc;


-- Blackrock Portrait:

/*
	When you click on one random nameplate out of six, it should summon a boss at a certain place.
*/

SET @portrait	:= 164819;
SET @entry		:= @portrait *100;
SET @plate1		:= 164825;
SET @pelver		:= 9443;
SET @plate2		:= 164824;
SET @ofgut		:= 9442;
SET @plate3		:= 164823;
SET @zimrel		:= 9441;
SET @plate4		:= 164822;
SET @uggel		:= 9439;
SET @plate5		:= 164821;
SET @bethek		:= 9438;
SET @plate6		:= 164820;
SET @vorfalk	:= 9437;
SET @guard		:= 9445;

UPDATE `gameobject_template` SET `AIName` = "SmartGameObjectAI" WHERE `entry` IN (@portrait, @plate1, @plate2, @plate3, @plate4, @plate5, @plate6);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@portrait, @plate1, @plate2, @plate3, @plate4, @plate5, @plate6) AND `source_type` = 1;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@entry, @entry +1, @entry +2, @entry +3, @entry +4, @entry +5) AND `source_type` = 9;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
-- Portrait:
(@portrait, 1, 0, 0, 70, 0, 100, 1, 2, 0, 0, 0, 87, @entry, @entry +1, @entry +2, @entry +3, @entry +4, @entry +5, 1, 0, 0, 0, 0, 0, 0, 0, "Dark Keeper Portrait - On State Changed - Random action list"),
(@entry, 9, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 50, @plate1, 999990, 0, 0, 0, 0, 8, 0, 0, 0, 831.54, -339.529, -46.682, 0.802851, "Dark Keeper Portrait - Action List - Summon Dark Keeper Nameplate"),
(@entry, 9, 1, 0, 0, 0, 100, 1, 2000, 2000, 0, 0, 106, 16, 0, 0, 0, 0, 0, 20, @plate1, 20, 0, 0, 0, 0, 0, "Dark Keeper Portrait - action list - Remove Nameplate Flags"),
(@entry +1, 9, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 50, @plate2, 999990, 0, 0, 0, 0, 8, 0, 0, 0, 831.54, -339.529, -46.682, 0.802851, "Dark Keeper Portrait - Action List - Summon Dark Keeper Nameplate"),
(@entry +1, 9, 1, 0, 0, 0, 100, 1, 2000, 2000, 0, 0, 106, 16, 0, 0, 0, 0, 0, 20, @plate2, 20, 0, 0, 0, 0, 0, "Dark Keeper Portrait - action list - Remove Nameplate Flags"),
(@entry +2, 9, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 50, @plate3, 999990, 0, 0, 0, 0, 8, 0, 0, 0, 831.54, -339.529, -46.682, 0.802851, "Dark Keeper Portrait - Action List - Summon Dark Keeper Nameplate"),
(@entry +2, 9, 1, 0, 0, 0, 100, 1, 2000, 2000, 0, 0, 106, 16, 0, 0, 0, 0, 0, 20, @plate3, 20, 0, 0, 0, 0, 0, "Dark Keeper Portrait - action list - Remove Nameplate Flags"),
(@entry +3, 9, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 50, @plate4, 999990, 0, 0, 0, 0, 8, 0, 0, 0, 831.54, -339.529, -46.682, 0.802851, "Dark Keeper Portrait - Action List - Summon Dark Keeper Nameplate"),
(@entry +3, 9, 1, 0, 0, 0, 100, 1, 2000, 2000, 0, 0, 106, 16, 0, 0, 0, 0, 0, 20, @plate4, 20, 0, 0, 0, 0, 0, "Dark Keeper Portrait - action list - Remove Nameplate Flags"),
(@entry +4, 9, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 50, @plate5, 999990, 0, 0, 0, 0, 8, 0, 0, 0, 831.54, -339.529, -46.682, 0.802851, "Dark Keeper Portrait - Action List - Summon Dark Keeper Nameplate"),
(@entry +4, 9, 1, 0, 0, 0, 100, 1, 2000, 2000, 0, 0, 106, 16, 0, 0, 0, 0, 0, 20, @plate5, 20, 0, 0, 0, 0, 0, "Dark Keeper Portrait - action list - Remove Nameplate Flags"),
(@entry +5, 9, 0, 0, 0, 0, 100, 1, 0, 0, 0, 0, 50, @plate6, 999990, 0, 0, 0, 0, 8, 0, 0, 0, 831.54, -339.529, -46.682, 0.802851, "Dark Keeper Portrait - Action List - Summon Dark Keeper Nameplate"),
(@entry +5, 9, 1, 0, 0, 0, 100, 1, 2000, 2000, 0, 0, 106, 16, 0, 0, 0, 0, 0, 20, @plate6, 20, 0, 0, 0, 0, 0, "Dark Keeper Portrait - action list - Remove Nameplate Flags"),
-- Nameplates:
-- -- 1:
(@plate1, 1, 0, 1, 64, 0, 100, 1, 0, 0, 0, 0, 12, @pelver, 7, 0, 0, 0, 0, 8, 0, 0, 0, 804.041, -247.345, -43.3029, 2.60616, "Dark Keeper Nameplate - On Gossip Hello - Summon Dark Keeper Pelver"),
(@plate1, 1, 1, 2, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 805.992, -246.46, -43.3029, 2.52525, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
(@plate1, 1, 2, 0, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 803.904, -249.408, -43.3029, 2.52525, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
-- -- 2:
(@plate2, 1, 0, 1, 64, 0, 100, 1, 0, 0, 0, 0, 12, @ofgut, 7, 0, 0, 0, 0, 8, 0, 0, 0, 659.373, 2.65909, -60.0585, 0.990563, "Dark Keeper Nameplate - On Gossip Hello - Summon Dark Keeper Ofgut"),
(@plate2, 1, 1, 2, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 661.902, 2.76951, -60.0585, 0.990563, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
(@plate2, 1, 2, 3, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 658.681, 5.29951, -60.0585, 0.990563, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
(@plate2, 1, 3, 4, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 659.792, -0.450377, -60.0585, 0.990563, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
(@plate2, 1, 4, 0, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 656.213, 2.17197, -60.0585, 0.99056, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
-- -- 3:
(@plate3, 1, 0, 1, 64, 0, 100, 1, 0, 0, 0, 0, 12, @zimrel, 7, 0, 0, 0, 0, 8, 0, 0, 0, 545.018, -214.379, -35.5465, 0.339364, "Dark Keeper Nameplate - On Gossip Hello - Summon Dark Keeper Zimrel"),
(@plate3, 1, 1, 2, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 546.018, -217.407, -35.5704, 0.505293, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
(@plate3, 1, 2, 0, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 543.337, -211.984, -35.5118, 0.40162, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
-- -- 4:
(@plate4, 1, 0, 1, 64, 0, 100, 1, 0, 0, 0, 0, 12, @uggel, 7, 0, 0, 0, 0, 8, 0, 0, 0, 888.483, -361.707, -49.9358, 0.612107, "Dark Keeper Nameplate - On Gossip Hello - Summon Dark Keeper Uggel"),
(@plate4, 1, 1, 2, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 886.982, -360.478, -49.9358, 0.612107, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
(@plate4, 1, 2, 0, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 888.82, -363.746, -49.9358, 0.612107, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
-- -- 5:
(@plate5, 1, 0, 1, 64, 0, 100, 1, 0, 0, 0, 0, 12, @bethek, 7, 0, 0, 0, 0, 8, 0, 0, 0, 812.246, -348.875, -50.5781, 0.710542, "Dark Keeper Nameplate - On Gossip Hello - Summon Dark Keeper Bethek"),
(@plate5, 1, 1, 2, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 812.575, -351.318, -50.5781, 0.713424, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
(@plate5, 1, 2, 0, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 809.895, -348.221, -50.5781, 0.713424, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
-- -- 6:
(@plate6, 1, 0, 1, 64, 0, 100, 1, 0, 0, 0, 0, 12, @vorfalk, 7, 0, 0, 0, 0, 8, 0, 0, 0, 914.055, -164.125, -49.7607, 2.16251, "Dark Keeper Nameplate - On Gossip Hello - Summon Dark Keeper Vorfalk"),
(@plate6, 1, 1, 2, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 912.515, -166.48, -49.7607, 2.22296, "Dark Keeper Nameplate - On Link - Summon Dark Guard"),
(@plate6, 1, 2, 0, 61, 0, 100, 1, 0, 0, 0, 0, 12, @guard, 7, 0, 0, 0, 0, 8, 0, 0, 0, 916.782, -163.222, -49.7607, 2.22296, "Dark Keeper Nameplate - On Link - Summon Dark Guard");


-- Dope'rel:

/*
	- Fixing target for his Gouge;
*/

SET @npc	:= 9040;
SET @gouge	:= 12540;

UPDATE `smart_scripts` SET `target_type` = 17, `target_param1` = 0, `target_param2` = 5 WHERE `entryorguid` = @npc AND `action_type` = 11 AND `action_param1` = @gouge;


-- Ambassador Flamelash:

/*
	- Flamelash's Aggro Text.
	- Summon Group for Burning Spirit.
	- Spell Target Condition for Burning Spirit.
	- Burning Spirits SAI.
*/

SET @flame	:= 9156;
SET @spirit	:= 9178;
SET @spell	:= 13489;


-- Text:

DELETE FROM `creature_text` WHERE `entry` = @flame;

INSERT INTO `creature_text`
(`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`)
VALUES
(@flame, 0, 0, "Your reign of terror ends now! Face your doom, mortals!", 14, 0, 100, 0, 0, 0, 4699, 0, "Ambassador Flamelash - On Aggro");


-- Summon Group:

DELETE FROM `creature_summon_groups` WHERE `summonerId` = @flame;

INSERT INTO `creature_summon_groups`
(`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`)
VALUES
(@flame, 0, 0, @spirit, 978.344, -240.967, -61.9462, -2.35619, 2, 60000),
(@flame, 0, 0, @spirit, 1029.22, -257.987, -61.9462, -2.35619, 2, 60000),
(@flame, 0, 0, @spirit, 574.311, -243.547, -35.6289, 1.19555, 2, 60000),
(@flame, 0, 0, @spirit, 995.262, -257.966, -61.9462, -2.35619, 2, 60000),
(@flame, 0, 0, @spirit, 1046.23, -241.007, -61.9462, -2.35619, 2, 60000),
(@flame, 0, 0, @spirit, 1012.31, -207.095, -61.9462, -2.35619, 2, 60000),
(@flame, 0, 0, @spirit, 1012.28, -274.911, -61.9462, -2.35619, 2, 60000);


-- Spell Condition:

DELETE FROM `conditions` WHERE `SourceEntry` = @spell AND `SourceTypeOrReferenceId` = 13;

INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
(13, 2, @spell, 0, 0, 31, 0, 3, @flame, 0, 0, 0, 0, '', "Burning Spirit Spell Implicit Target Entry");


-- SAI:

UPDATE `creature_template` SET `AIName` = "SmartAI", `ScriptName` = '', `faction` = 54 WHERE `entry` = @spirit;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @spirit AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@spirit, 0, 0, 1, 63, 0, 100, 0, 0, 0, 0, 0, 29, 2, 0, 0, 0, 0, 0, 11, @flame, 100, 0, 0, 0, 0, 0, "Burning Spirit - On Just Created - Follow Ambassador Flamelash"),
(@spirit, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 8, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Burning Spirit - On Link - React Defensive"),
(@spirit, 0, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Burning Spirit - On IC - Set Event Phase to 1"),
(@spirit, 0, 3, 0, 1, 1, 100, 0, 0, 0, 1000, 1000, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Burning Spirit - On OOC (Phase 1) - Follow Ambassador Flamelash");



-- Mistress Nagmara:

/*
	- Condition for gossip.
	- Gossip script.
*/

SET @npc		:= 9500;
SET @gossip		:= 2076;
SET @quest		:= 4201;	-- The Love Potion.
SET @love		:= 14928;	-- Nagmara's Love Potion.
SET @hearts		:= 15064;
SET @rocknot	:= 9503;	-- Private Rocknot.
SET @vanish		:= 15341;	-- Nagmara's Vanish.
SET @door		:= 170571;
SET @guid		:= (SELECT `guid` FROM `creature` WHERE `id` = @npc LIMIT 1);
SET @path 		:= @guid * 10;

-- -- Condition:

DELETE FROM `conditions` WHERE `SourceGroup` = @gossip AND `SourceTypeOrReferenceId` = 15;

INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
(15, @gossip, 0, 0, 0, 8, 0, @quest, 0, 0, 0, 0, 0, '', "Mistress Nagmara Gossip Condition");

-- -- Waypoints:

DELETE FROM `waypoint_data` WHERE `id` = @path;

DELETE FROM `waypoints` WHERE `entry` = @npc;

INSERT INTO `waypoints`
(`entry`, `pointid`, `position_x`, `position_y`, `position_z`, `point_comment`)
VALUES
(@npc, 1, 868.316, -202.803, -43.7035, "Mistress Nagmara - Patrol Waypoint"),
(@npc, 2, 862.011, -213.808, -43.7035, "Mistress Nagmara - Patrol Waypoint"),
(@npc, 3, 869.18, -201.151, -43.7035, "Mistress Nagmara - Patrol Waypoint"),
(@npc, 4, 876.73, -190.959, -43.7035, "Mistress Nagmara - Patrol Waypoint"),
(@npc, 5, 894.625, -191.886, -43.7035, "Mistress Nagmara - Patrol Waypoint"),
(@npc, 6, 879.334, -192.75, -43.7035, "Mistress Nagmara - Patrol Waypoint"),
(@npc, 7, 871.198, -197.966, -43.7035, "Mistress Nagmara - Patrol Waypoint"),
(@npc, 8, 866.826, -204.465, -43.7035, "Mistress Nagmara - Patrol Waypoint");

-- -- SAI:

UPDATE `creature_template` SET `AIName` = "SmartAI", `MovementType` = 0 WHERE `entry` = @npc;

UPDATE `creature` SET `MovementType` = 0 WHERE `guid` = @guid;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 63, 0, 100, 1, 0, 0, 0, 0, 53, 0, @npc, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Just Created - Start Patrol (No Repeat)"),
(@npc, 0, 1, 2, 62, 0, 100, 0, @gossip, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Gossip Select - Close Gossip"),
(@npc, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Set Event Phase to 1"),
(@npc, 0, 3, 4, 61, 1, 100, 0, 0, 0, 0, 0, 54, 120000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Stop WP"),
(@npc, 0, 4, 5, 61, 1, 100, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Remove NPCFLAG"),
(@npc, 0, 5, 6, 61, 1, 100, 0, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Set Run to Off"),
(@npc, 0, 6, 7, 61, 1, 100, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 889.3345, -194.7432, -43.7026, 0, "Mistress Nagmara - On Link - Move to Pos"),
(@npc, 0, 7, 8, 34, 1, 100, 0, 0, 1, 0, 0, 66, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 5.26, "Mistress Nagmara - On Movement Inform - Set Orientation"),
(@npc, 0, 8, 9, 61, 1, 100, 0, 0, 0, 0, 0, 67, 1, 2500, 2500, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Create Timed Event"),
(@npc, 0, 9, 10, 61, 1, 100, 0, 0, 0, 0, 0, 67, 2, 3000, 3000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Create Timed Event"),
(@npc, 0, 10, 11, 61, 1, 100, 0, 0, 0, 0, 0, 67, 3, 12000, 12000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Create Timed Event"),
(@npc, 0, 11, 12, 61, 1, 100, 0, 0, 0, 0, 0, 67, 4, 22000, 22000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Create Timed Event"),
(@npc, 0, 12, 13, 61, 1, 100, 0, 0, 0, 0, 0, 67, 5, 32000, 32000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Create Timed Event"),
(@npc, 0, 13, 14, 61, 1, 100, 0, 0, 0, 0, 0, 67, 6, 34000, 34000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Create Timed Event"),
(@npc, 0, 14, 15, 61, 1, 100, 0, 0, 0, 0, 0, 67, 7, 40000, 40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Create Timed Event"),
(@npc, 0, 15, 16, 61, 1, 100, 0, 0, 0, 0, 0, 11, @love, 0, 0, 0, 0, 0, 11, @rocknot, 3, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Cast Nagmara's Love Potion"),
(@npc, 0, 16, 0, 59, 1, 100, 0, 1, 0, 0, 0, 11, @hearts, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Cast Nagmara + Rocknot"),
(@npc, 0, 17, 0, 59, 1, 100, 0, 2, 0, 0, 0, 69, 2, 0, 0, 0, 0, 0, 8, 0, 0, 0, 873.4839, -196.7496, -43.7026, 0, "Mistress Nagmara - On Timed Event - Move to Pos"),
(@npc, 0, 18, 0, 59, 1, 100, 0, 3, 0, 0, 0, 69, 3, 0, 0, 0, 0, 0, 8, 0, 0, 0, 862.6367, -212.2727, -43.7026, 0, "Mistress Nagmara - On Timed Event - Move to Pos"),
(@npc, 0, 19, 0, 59, 1, 100, 0, 4, 0, 0, 0, 69, 4, 0, 0, 0, 0, 0, 8, 0, 0, 0, 870.0720, -227.5370, -43.7026, 0, "Mistress Nagmara - On Timed Event - Move to Pos"),
(@npc, 0, 20, 0, 59, 1, 100, 0, 5, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 20, @door, 20, 0, 0, 0, 0, 0, "Mistress Nagmara - On Timed Event - Open Door"),
(@npc, 0, 21, 0, 59, 1, 100, 0, 6, 0, 0, 0, 69, 5, 0, 0, 0, 0, 0, 8, 0, 0, 0, 872.4265, -231.4569, -43.7522, 0, "Mistress Nagmara - On Timed Event - Move to Pos"),
(@npc, 0, 22, 23, 59, 1, 100, 0, 7, 0, 0, 0, 11, @vanish, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Timed Event - Cast Vanish"),
(@npc, 0, 23, 24, 61, 1, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 19, @rocknot, 20, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Despawn Rocknot"),
(@npc, 0, 24, 0, 61, 1, 100, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mistress Nagmara - On Link - Despawn Self");


-- Ring of Law (Alternate):

/*
	Arena Spoils:
	- GameObject Missing.
*/

SET @go    = 181074;
SET @guid  = (SELECT max(guid) FROM `gameobject`);

DELETE FROM `gameobject` WHERE `id` = @go;

DELETE FROM `gameobject_template` WHERE `entry` = @go;

INSERT INTO `gameobject_template`
(`entry`, `type`, `displayId`, `name`, `data0`, `data1`, `data11`, `data13`, `data15`)
VALUES
(@go, 3, 10, "Arena Spoils", 43, @go, 1, 1, 1);

DELETE FROM `gameobject_loot_template` WHERE `Entry` = @go;

INSERT INTO `gameobject_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
VALUES
(@go, 22330, 0, 40, 0, 1, 0, 1, 1, "Arena Spoils"),
(@go, 22317, 0, 27, 0, 1, 0, 1, 1, "Arena Spoils"),
(@go, 22318, 0, 24, 0, 1, 0, 1, 1, "Arena Spoils"),
(@go, 22305, 0, 3, 0, 1, 0, 1, 1, "Arena Spoils");


/*
	Conditions for the Flag.
*/

SET @flagsummon		:= 27517;
SET @grimstone		:= 10096;
	
DELETE FROM `conditions` WHERE `SourceEntry` = @flagsummon AND `SourceTypeOrReferenceId` = 17;

INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
(17, 0, @flagsummon, 0, 0, 29, 0, @grimstone, 100, 0, 0, 0, 0, '', "Summon Theldrin Spell Condition");


-- Lost Thunderbrew Recipe (Quest)

-- -- Hurley Blackbreath
DELETE FROM creature WHERE id IN (9537, 9541);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `flags_extra`, `VerifiedBuild`) VALUES 
(NULL, 9537, 230, 1584, 1584, 1, 1, 0, 1, 878.121, -153.074, -49.76, 0.527783, 300, 0, 0, 13070, 0, 0, 0, 0, 0, 0, 0),
(NULL, 9541, 230, 1584, 1584, 1, 1, 0, 1, 879.018, -155.273, -49.7591, 0.57177, 300, 0, 0, 7359, 0, 0, 0, 0, 0, 0, 0),
(NULL, 9541, 230, 1584, 1584, 1, 1, 0, 1, 876.961, -151.796, -49.7591, 0.499513, 300, 0, 0, 7359, 0, 0, 0, 0, 0, 0, 0),
(NULL, 9541, 230, 1584, 1584, 1, 1, 0, 1, 876.535, -154.334, -49.7586, 0.339292, 300, 0, 0, 7359, 0, 0, 0, 0, 0, 0, 0);

UPDATE `creature_template` SET `AIName` = "SmartAI", `unit_flags` = 131330 WHERE `entry` = 9537;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 9537 AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(9537, 0, 0, 1, 11, 0, 100, 0, 0, 0, 0, 0, 18, 131330, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - On Spawn - Set Unit Flags"),
(9537, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 47, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - Linked with Previous Event - Set Invisible"),
(9537, 0, 2, 0, 38, 0, 100, 0, 1, 1, 0, 0, 23, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - On Data Set - Increment Phase"),
(9537, 0, 3, 4, 38, 2, 100, 0, 1, 1, 0, 0, 47, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - On Data Set - Set Visible"),
(9537, 0, 4, 6, 61, 0, 100, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, 9541, 0, 200, 0, 0, 0, 0, "Hurley Blackbreath - Linked with Previous Event - Set Data"),
(9537, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - Linked with Previous Event - Say"),
(9537, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 53, 0, 9537, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - Linked with Previous Event - Start WP"),
(9537, 0, 8, 9, 40, 0, 100, 0, 3, 0, 0, 0, 101, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - On Reached WP 3 - Set Home Position"),
(9537, 0, 9, 19, 61, 0, 100, 0, 0, 0, 0, 0, 19, 131330, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - Linked with Previous Event - Remove Unit Flags"),
(9537, 0, 19, 10, 61, 0, 100, 0, 0, 0, 0, 0, 19, 131330, 0, 0, 0, 0, 0, 9, 9541, 0, 200, 0, 0, 0, 0, "Hurley Blackbreath - Linked with Previous Event - Remove Unit Flags"),
(9537, 0, 10, 15, 61, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - Linked with Previous Event - Say"),
(9537, 0, 11, 0, 2, 0, 100, 0, 0, 30, 30000, 45000, 11, 14872, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - On Less than 30% HP - Cast Drunken Rage"),
(9537, 0, 12, 0, 9, 0, 100, 0, 0, 5, 10000, 15000, 11, 9573, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - On Range - Cast Flame Breath"),
(9537, 0, 13, 0, 0, 0, 100, 0, 5000, 6000, 10000, 14000, 11, 26211, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - IC - Cast Hamstring"),
(9537, 0, 14, 0, 0, 0, 100, 0, 5000, 8000, 8000, 13000, 11, 16856, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Hurley Blackbreath - IC - Cast Mortal Strike"),
(9537, 0, 15, 0, 61, 0, 100, 0, 0, 0, 0, 0, 89, 3, 0, 0, 0, 0, 0, 9, 9541, 0, 200, 0, 0, 0, 0, "Hurley Blackbreath - Linked with Previous Event - Set Random Movement");

-- -- Blackbreath Crony

UPDATE `creature_template` SET `AIName` = "SmartAI", `unit_flags` = 131330 WHERE `entry` = 9541;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 9541 AND `source_type` = 0;

INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(9541, 0, 0, 1, 11, 0, 100, 0, 0, 0, 0, 0, 18, 131330, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Blackbreath Crony - On Spawn - Set Unit Flags"),
(9541, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 47, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Blackbreath Crony - Linked with Previous Event - Set Invisible"),
(9541, 0, 2, 4, 38, 0, 100, 1, 1, 1, 0, 0, 47, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Blackbreath Crony - On Data Set - Set Visible");

-- -- Formation

SET @Blackbreath	:= (SELECT `guid` FROM `creature` WHERE `id` = 9537 LIMIT 1);
SET @guid1			:= (SELECT `guid` FROM `creature` WHERE `id` = 9541 LIMIT 0, 1);
SET @guid2			:= (SELECT `guid` FROM `creature` WHERE `id` = 9541 LIMIT 1, 1);
SET @guid3			:= (SELECT `guid` FROM `creature` WHERE `id` = 9541 LIMIT 2, 1);

DELETE FROM `creature_formations` WHERE `leaderGUID` = @Blackbreath;

INSERT INTO `creature_formations`
(`leaderGUID`, `memberGUID`, `dist`, `angle`, `groupAI`, `turnaroundType`)
VALUES
(@Blackbreath, @guid1, 5, 60, 2, 1),
(@Blackbreath, @guid2, 5, 0, 2, 1),
(@Blackbreath, @guid3, 5, 300, 2, 1),
(@Blackbreath, @Blackbreath, 0, 0, 2, 0);

-- -- GO SAI:

DELETE FROM `smart_scripts` WHERE `entryorguid` = 164911 AND `source_type` = 1;

INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(164911, 1, 0, 0, 70, 0, 100, 0, 1, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 9, 9537, 0, 200, 0, 0, 0, 0, "Thunderbrew Lager Keg - On State Changed - Set Data");


-- Eitrigg's Wisdom (Quest)

UPDATE `creature_template` SET `gossip_menu_id` = 21312 WHERE `entry` = 3144;

UPDATE `gossip_menu` SET `text_id` = 3573 WHERE `entry` = 21312;


-- Panzor the Invincible

SET @guid		:= (SELECT max(guid) FROM `creature`) +1;
SET @oldguid	:= (SELECT `guid` FROM `creature` WHERE `id` = 8923 LIMIT 1);
SET @entry		:= (SELECT max(entry) FROM `pool_template`) +1;

DELETE FROM `pool_template` WHERE `entry` IN (SELECT `pool_entry` FROM `pool_creature` WHERE `guid` IN (@guid, @oldguid));

DELETE FROM `pool_creature` WHERE `guid` IN (@guid, @oldguid);

INSERT INTO `pool_template`
(`entry`, `max_limit`, `description`)
VALUES
(@entry, 1, "Panzor the Invincible");

INSERT INTO `pool_creature`
(`guid`, `pool_entry`, `chance`, `description`)
VALUES
(@guid, @entry, 20, "Panzor the Invincible");

DELETE FROM `creature` WHERE `id` = 8923;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@guid, 8923, 230, 1584, 1584, 1, 1, 0, 0, 1088.2351, -161.8278, -65.3074, 0.8022, 7200, 0, 0, 0, 0, 2, 0, 0, 0);

DELETE FROM `waypoint_data` WHERE `id` = @guid;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@guid, 1, 1114.4509, -135.3783, -74.3588, 0, 0, 0, 0, 100),
(@guid, 2, 1159.0469, -130.7553, -74.3644, 0, 0, 0, 0, 100),
(@guid, 3, 1180.2901, -149.9173, -74.3658, 0, 0, 0, 0, 100),
(@guid, 4, 1198.0933, -172.0152, -74.3307, 0, 0, 0, 0, 100),
(@guid, 5, 1180.2901, -149.9173, -74.3658, 0, 0, 0, 0, 100),
(@guid, 6, 1159.0469, -130.7553, -74.3644, 0, 0, 0, 0, 100),
(@guid, 7, 1114.4509, -135.3783, -74.3588, 0, 0, 0, 0, 100),
(@guid, 8, 1088.2351, -161.8278, -65.3074, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` = @guid;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@guid, @guid);

-- Boss Immunities

UPDATE `creature_template` SET `mechanic_immune_mask` = 617299803 WHERE `entry` IN 
(
	9018, 9319, 9025, 9028, 9031, 9029, 9027, 9032, 9030, 16059, 16052, 16051, 16049, 16053, 16050,
	16058, 16055, 16054, 9024, 9017, 9042, 9041, 9476, 9056, 9016, 9033, 8983, 9537, 9502, 9156,
	9039, 9040, 9034, 9036, 9038, 9035, 9037, 9938, 9019, 8929, 9437, 9438, 9439, 9441, 9442, 9443
);