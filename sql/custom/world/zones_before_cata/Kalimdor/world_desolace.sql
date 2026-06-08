-- Khan Hratha
SET @ENTRY := 5402;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,9128,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Khan Hratha - Cast Battle Shout"),
(@ENTRY,@SOURCETYPE,1,0,9,0,100,0,0,5,5000,10000,11,15496,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Khan Hratha - Cast Cleave");

-- Maraudine Khan Advisor
SET @ENTRY := 6070;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,5000,12000,18000,11,12548,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Khan Advisor - Cast Frost Shock"),
(@ENTRY,@SOURCETYPE,1,0,2,0,100,0,1,70,8000,10000,11,11986,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Khan Advisor - Cast Healing Wave");

-- Maraudine Khan Guard
SET @ENTRY := 6069;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,7164,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Khan Guard - Cast Defensive Stance"),
(@ENTRY,@SOURCETYPE,1,0,13,0,100,0,6000,15000,0,0,11,11972,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Khan Guard - Cast Shield Bash"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,2000,4000,6000,10000,11,11971,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Khan Guard - Cast Sunder Armor");

-- Maraudine Stormer
SET @ENTRY := 4658;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,7000,12000,24000,35000,11,9654,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Stormer - Cast Jumping Lightning"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,2000,5000,20000,30000,11,8293,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Stormer - Cast Lightning Cloud"),
(@ENTRY,@SOURCETYPE,2,0,4,0,100,0,0,0,0,0,11,8788,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Stormer - Cast Lightning Shield");

-- Maraudine Scout
SET @ENTRY := 4654;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,9,0,100,0,5,30,2000,6000,11,6660,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Scout - Cast Shoot");

-- Maraudine Mauler
SET @ENTRY := 4656;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,5000,5000,10000,11,3391,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Mauler - Cast Thrash");

-- Maraudine Windchaser
SET @ENTRY := 4657;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,0,1,70,8000,13000,11,11986,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Windchaser - Cast Healing Wave"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,6000,8000,14000,20000,11,9532,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Windchaser - Cast Lightning Bolt");

-- Maraudine Wrangler
SET @ENTRY := 4655;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,6000,25000,45000,11,8379,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Wrangler - Cast Disarm"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,3000,5000,10000,15000,11,6533,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Maraudine Wrangler - Cast Net");

-- Outcast Necromancer
SET @ENTRY := 11559;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,1,0,0,0,0,11,18166,0,0,0,0,0,0,0,0,0,0.0,0.0,0.0,0.0,"Outcast Necromancer - Cast Summon Magram Ravager"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,7000,10000,17000,25000,11,20298,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Outcast Necromancer - Cast Shadow Bolt");

-- Slitherblade Naga
SET @ENTRY := 4711;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,7947,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Naga - Cast Localized Toxin");

-- Slitherblade Tidehunter
SET @ENTRY := 4716;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,4000,6000,8000,15000,11,865,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Tidehunter - Cast Frost Nova"),
(@ENTRY,@SOURCETYPE,1,0,9,0,100,0,5,30,2000,5000,11,10277,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Tidehunter - Cast Throw");

-- Slitherblade Sea Witch
SET @ENTRY := 4719;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,5000,8000,30000,45000,11,27618,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Sea Witch - Cast Blizzard"),
(@ENTRY,@SOURCETYPE,1,0,4,0,100,0,0,0,0,0,11,12544,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Sea Witch - Cast Frost Armor");

-- Slitherblade Razortail
SET @ENTRY := 4715;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,8393,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Razortail - Cast Barbs"),
(@ENTRY,@SOURCETYPE,1,0,4,0,100,0,0,0,0,0,11,7947,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Razortail - Cast Localized Toxin");

-- Lord Kragaru
SET @ENTRY := 12369;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,9,0,100,0,0,5,3000,4000,11,15496,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Lord Kragaru - Within 0-5 Range - Cast 'Cleave'"),
(@ENTRY,@SOURCETYPE,1,0,13,0,100,0,10000,15000,0,0,11,12555,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Lord Kragaru - Target Casting - Cast 'Pummel'");

-- Slitherblade Sorceress
SET @ENTRY := 4712;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,12544,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Sorceress - Cast Frost Armor"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,1000,2000,6000,10000,11,20819,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Sorceress - Cast Frostbolt");

-- Slitherblade Warrior
SET @ENTRY := 4713;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,7165,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Warrior - Cast Battle Stance"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,1000,7000,15000,25000,11,9080,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Warrior - Cast Hamstring"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,5000,8000,61000,68000,11,7947,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Warrior - Cast Localized Toxin"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,0,1000,4000,7000,14000,11,11977,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Warrior - Cast Rend");

-- Slitherblade Myrmidon
SET @ENTRY := 4714;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,7947,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Myrmidon - Cast Localized Toxin");

-- Slitherblade Oracle
SET @ENTRY := 4718;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,0,1,70,34000,40000,11,5605,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Oracle - Cast Healing Ward"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,4000,8000,15000,25000,11,11436,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slitherblade Oracle - Cast Slow");

-- Raging Thunder Lizard
SET @ENTRY := 4726;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,8599,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Raging Thunder Lizard - Cast Enrage"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,2000,3000,7000,14000,11,20536,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Raging Thunder Lizard - Cast Lightning Breath"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,8000,12000,15000,20000,11,5401,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Raging Thunder Lizard - Cast Lizard Bolt");

-- Dread Swoop
SET @ENTRY := 4692;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,5000,10000,20000,11,5708,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Dread Swoop - Cast Swoop");

-- Scorpashi Snapper
SET @ENTRY := 4696;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,5416,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Scorpashi Snapper - Cast Venom Sting");

-- Kolkar Battle Lord
SET @ENTRY := 4636;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,1,4,0,100,0,0,0,0,0,11,7165,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Kolkar Battle Lord - Cast Battle Stance"),
(@ENTRY,@SOURCETYPE,1,0,61,0,100,0,0,0,0,0,11,8258,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Kolkar Battle Lord - Cast Devotion Aura"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,4000,7000,9000,14000,11,25710,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Kolkar Battle Lord - Cast Heroic Strike");

-- Magram Mauler
SET @ENTRY := 4645;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,6000,8000,14000,11,3391,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Magram Mauler - Cast Thrash");

-- Magram Wrangler
SET @ENTRY := 4640;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,6000,8000,16000,11,6533,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Magram Wrangler - Cast Net");

-- Magram Windchaser
SET @ENTRY := 4641;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,0,1,70,8000,14000,11,959,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Magram Windchaser - Cast Healing Wave"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,3000,7000,14000,20000,11,9532,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Magram Windchaser - Cast Lightning Bolt");