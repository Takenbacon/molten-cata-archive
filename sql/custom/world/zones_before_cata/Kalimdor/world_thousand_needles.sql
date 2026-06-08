-- Grimtotem Geomancer
SET @ENTRY := 10760;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,5000,7000,10000,11,20811,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Grimtotem Geomancer - Cast Fireball"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,7000,10000,9000,14000,11,20813,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Grimtotem Geomancer - Cast Flamestrike"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,2000,6000,14000,17000,11,11436,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Grimtotem Geomancer - Cast Slow");

-- Grimtotem Stomper
SET @ENTRY := 10759;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,8000,10000,14000,11,8046,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Grimtotem Stomper - Cast Earth Shock");

-- Grimtotem Reaver
SET @ENTRY := 10761;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,8000,25000,30000,11,15280,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Grimtotem Reaver - Cast Cleave Armor"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,2000,5000,3000,6000,11,17281,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Grimtotem Reaver - Cast Crusader Strike");

-- Grimtotem Bandit
SET @ENTRY := 10758;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,5000,8000,25000,40000,11,13534,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Grimtotem Bandit - Cast Disarm"),
(@ENTRY,@SOURCETYPE,1,0,13,0,100,0,20000,20000,0,0,11,34802,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Grimtotem Bandit - Cast Kick");