-- Matis the Cruel
SET @ENTRY := 17664;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,1,38,0,100,0,1,1,0,0,66,0,0,0,0,0,0,19,17853,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Data Set - Face Tracker of the Hand"),
(@ENTRY,@SOURCETYPE,1,2,61,0,100,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Data Set - Say Line 1"),
(@ENTRY,@SOURCETYPE,2,12,61,0,100,0,0,0,0,0,49,0,0,0,0,0,0,19,17853,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Data Set - Attack Tracker of the hand"),
(@ENTRY,@SOURCETYPE,3,0,9,0,100,0,5,30,4000,8000,11,6660,2,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Range - Cast Shoot"),
(@ENTRY,@SOURCETYPE,4,0,2,0,100,1,25,50,0,0,45,1,1,0,0,0,0,19,17853,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Between 25 - 50% HP - Set Data on Tracker of the Hand"),
(@ENTRY,@SOURCETYPE,5,6,38,0,100,0,2,2,0,0,90,3,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Data Set - Set Bytes 1"),
(@ENTRY,@SOURCETYPE,6,7,61,0,100,0,0,0,0,0,20,0,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Data Set - Disable Combat Movement"),
(@ENTRY,@SOURCETYPE,7,8,61,0,100,0,0,0,0,0,21,0,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Data Set - Disable Auto Attack"),
(@ENTRY,@SOURCETYPE,8,9,61,0,100,0,0,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Data Set - Say Line 2"),
(@ENTRY,@SOURCETYPE,9,10,61,0,100,0,25,50,0,0,45,2,2,0,0,0,0,19,17853,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Data Set - Set Data 2 2 Tracker of the Hand"),
(@ENTRY,@SOURCETYPE,10,11,61,0,100,0,0,0,0,0,11,31336,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Data Set - Cast Matis Captured DND"),
(@ENTRY,@SOURCETYPE,11,0,61,0,100,0,0,0,0,0,41,15000,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Data Set - Despawn After 15 Seconds"),
(@ENTRY,@SOURCETYPE,12,0,61,0,100,0,0,0,0,0,18,768,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Matis the Cruel - On Data Set - Set Invincibility HP");

-- Royal Blue Flutterer
SET @ENTRY := 17350;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,6000,15000,22000,11,36332,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Royal Blue Flutterer - Cast Rake");

-- Fenissa the Assassin
SET @ENTRY := 22060;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,11,0,100,1,0,0,0,0,11,34189,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Fenissa the Assassin - On Respawn - Cast 'Stealth' (No Repeat)"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,12000,15000,35000,45000,11,12540,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Fenissa the Assassin - Cast Gouge"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,2000,5000,8000,13000,11,19472,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Fenissa the Assassin - Cast Sinister Strike");

-- Sunhawk Agent
SET @ENTRY := 17610;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,3000,5000,12000,14000,11,7159,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Agent - Cast Backstab"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,10000,15000,35000,45000,11,15691,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Agent - Cast Eviscerate"),
(@ENTRY,@SOURCETYPE,2,0,4,0,100,0,0,0,0,0,11,31734,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Agent - Cast Mark of the Sunhawk"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,0,2000,4000,8000,10000,11,14873,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Agent - Cast Sinister Strike");

-- Sunhawk Saboteur
SET @ENTRY := 17609;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,31734,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Saboteur - Cast Mark of the Sunhawk"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,3000,6000,16000,23000,11,14443,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Saboteur - Cast Multi-Shot"),
(@ENTRY,@SOURCETYPE,2,0,9,0,100,0,5,25,2000,6000,11,6660,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Saboteur - Cast Shoot");

-- Myst Leecher
SET @ENTRY := 17523;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,1000,5000,50000,65000,11,31288,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Myst Leecher - Cast Leech Poison");

-- Myst Spinner
SET @ENTRY := 17522;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,1000,4000,15000,25000,11,745,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Myst Spinner - Cast Web");

-- Fouled Water Spirit
SET @ENTRY := 17358;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,3000,6000,15000,25000,11,31281,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Fouled Water Spirit - Cast Bloodbolt"),
(@ENTRY,@SOURCETYPE,1,0,4,0,100,0,0,0,0,0,11,31280,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Fouled Water Spirit - Cast Bloodmyst Chill");

-- Atoph the Bloodcursed
SET @ENTRY := 17715;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,4000,8000,25000,35000,11,11977,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Atoph the Bloodcursed - Cast Rend"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,4000,8000,12000,20000,11,11976,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Atoph the Bloodcursed - Cast Strike");

-- Bloodcursed Naga
SET @ENTRY := 17713;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,12544,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Bloodcursed Naga - Cast Frost Armor"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,5000,9000,15000,25000,11,20792,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Bloodcursed Naga - Cast Frostbolt");

-- Wrathscale Marauder
SET @ENTRY := 17334;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,13,0,100,0,14000,20000,0,0,11,12555,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Wrathscale Marauder - Cast Pummel");

-- Wrathscale Sorceress
SET @ENTRY := 17336;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,3000,7000,14000,20000,11,9672,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Wrathscale Sorceress - Cast Frostbolt");

-- Sunhawk Defender
SET @ENTRY := 17607;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,4000,8000,17000,25000,11,15284,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Defender - Cast Cleave"),
(@ENTRY,@SOURCETYPE,1,0,4,0,100,0,0,0,0,0,11,31734,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Defender - Cast Mark of the Sunhawk");

-- Sunhawk Pyromancer
SET @ENTRY := 17608;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,9,0,100,0,5,25,7000,15000,11,17174,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Pyromancer - Cast Concussive Shot"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,3000,8000,14000,18000,11,9053,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Pyromancer - Cast Fireball"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,2000,7000,20000,35000,11,11962,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Pyromancer - Cast Immolate"),
(@ENTRY,@SOURCETYPE,3,0,4,0,100,0,0,0,0,0,11,31734,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Pyromancer - Cast Mark of the Sunhawk");

-- Enraged Ravager
SET @ENTRY := 17527;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,15716,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Enraged Ravager - Cast Enrage"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,5000,10000,20000,35000,11,3242,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Enraged Ravager - Cast Ravage");

-- Mutated Tangler
SET @ENTRY := 17346;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,3000,6000,14000,20000,11,31287,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Mutated Tangler - Cast Entagling Roots");

-- Sunhawk Spy
SET @ENTRY := 17604;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,1000,6000,45000,60000,11,13730,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Spy - Cast Demoralizing Shout"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,2000,7000,15000,30000,11,9080,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Spy - Cast Hamstring"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,5000,10000,20000,45000,11,31827,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Spy - Cast Heroic Strike"),
(@ENTRY,@SOURCETYPE,3,0,4,0,100,0,0,0,0,0,11,31734,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunhawk Spy - Cast Mark of the Sunhawk");