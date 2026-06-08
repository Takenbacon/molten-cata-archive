-- Vilebranch Headhunter
SET @ENTRY := 2641;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,5000,8000,20000,25000,11,7357,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vilebranch Headhunter - Cast Poisonous Stab"),
(@ENTRY,@SOURCETYPE,1,0,9,0,100,0,5,25,3000,6000,11,10277,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vilebranch Headhunter - Cast Throw");

-- Hitah'ya the Keeper
SET @ENTRY := 10802;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,0,1,70,17000,20000,11,23895,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Hitahya the Keeper - Cast Renew"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,3000,6000,8000,17000,11,9613,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Hitahya the Keeper - Cast Shadow Bolt"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,3000,5000,20000,28000,11,11639,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Hitahya the Keeper - Cast Shadow Word Pain");

-- Vilebranch Aman'zasi Guard
SET @ENTRY := 2648;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,1000,3000,7000,15000,11,8242,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vilebranch Amanzasi Guard - Cast Shield Slam");

-- Vilebranch Blood Drinker
SET @ENTRY := 2646;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,5000,8000,10000,15000,11,11015,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vilebranch Blood Drinker - Cast Blood Leech");

-- Vilebranch Soul Eater
SET @ENTRY := 2647;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,0,1,65,5000,10000,11,7154,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Vilebranch Soul Eater - Cast Dark Offering"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,6000,8000,10000,15000,11,11016,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vilebranch Soul Eater - Cast Soul Bite");

-- Vilebranch Hideskinner
SET @ENTRY := 2644;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,3000,6000,7000,13000,11,7159,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vilebranch Hideskinner - Cast Backstab");

-- Vilebranch Shadow Hunter
SET @ENTRY := 2645;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,5000,10000,12000,18000,11,9657,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Vilebranch Shadow Hunter - Cast Shadow Shell"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,3000,6000,8000,14000,11,14032,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vilebranch Shadow Hunter - Cast Shadow Word Pain"),
(@ENTRY,@SOURCETYPE,2,0,9,0,100,0,5,25,5000,8000,11,15547,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vilebranch Shadow Hunter - Cast Shoot");

-- Vilebranch Shadowcaster
SET @ENTRY := 2642;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,3000,6000,7000,10000,11,9613,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vilebranch Shadowcaster - Cast Shadow Bolt"),
(@ENTRY,@SOURCETYPE,1,0,4,0,100,0,0,0,0,0,11,7289,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Vilebranch Shadowcaster - Cast Shrink");

-- Witherbark Venomblood
SET @ENTRY := 2652;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,3235,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Witherbark Venomblood - Cast Rancid Blood");

-- Witherbark Hideskinner
SET @ENTRY := 2651;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,3000,5000,7000,15000,11,8721,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Witherbark Hideskinner - Cast Backstab");

-- Witherbark Sadist
SET @ENTRY := 2653;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,7165,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Witherbark Sadist - Cast Battle Stance"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,3000,6000,5000,8000,11,25710,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Witherbark Sadist - Cast Heroic Strike");

-- Witherbark Broodguard
SET @ENTRY := 2686;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,6000,25000,45000,11,744,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Witherbark Broodguard - Cast Poison");

-- Witherbark Caller
SET @ENTRY := 2654;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,5000,7000,10000,11,20825,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Witherbark Caller - Cast Shadow Bolt"),
(@ENTRY,@SOURCETYPE,1,0,4,0,100,0,0,0,0,0,11,11017,0,0,0,0,0,0,0,0,0,0.0,0.0,0.0,0.0,"Witherbark Caller - Cast Summon Witherbark Felhunter");