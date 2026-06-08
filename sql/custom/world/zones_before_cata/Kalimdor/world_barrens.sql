-- Venture Co. Mercenary
SET @ENTRY := 3282;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,9,0,100,0,5,30,2000,4000,11,6660,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Venture Co. Mercenary - Cast Shoot");

-- Savannah Huntress
SET @ENTRY := 3415;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,4000,5000,5000,11,16828,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Savannah Huntress - Cast Claw"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,2000,6000,8000,12000,11,1742,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Savannah Huntress - Cast Cower"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,2000,7000,5000,5000,11,14916,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Savannah Huntress - Cast Growl"),
(@ENTRY,@SOURCETYPE,3,0,4,0,100,0,0,0,0,0,11,24450,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Savannah Huntress - Cast Prowl");

-- Savannah Prowler
SET @ENTRY := 3425;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,4000,5000,5000,11,16828,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Savannah Prowler - Cast Claw"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,2000,6000,8000,12000,11,59881,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Savannah Prowler - Cast Rake"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,2000,7000,5000,5000,11,14916,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Savannah Prowler - Cast Growl"),
(@ENTRY,@SOURCETYPE,3,0,4,0,100,0,0,0,0,0,11,24450,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Savannah Prowler - Cast Prowl");

-- Hecklefang Hyena
SET @ENTRY := 4127;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,5000,5000,5000,11,17255,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Hecklefang Hyena - Cast Bite"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,6000,10000,5000,5000,11,17256,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Hecklefang Hyena - Cast Bite 2"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,2000,5000,10000,10000,11,1753,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Hecklefang Hyena - Cast Cower"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,0,2000,5000,10000,10000,11,14916,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Hecklefang Hyena - Cast Growl");

-- Sunscale Screecher
SET @ENTRY := 3255;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,5000,5000,5000,11,16828,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunscale Screecher - Cast Claw"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,2000,5000,5000,5000,11,16829,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunscale Screecher - Cast Claw 2"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,5000,10000,10000,10000,11,1742,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunscale Screecher - Cast Cower"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,0,1000,4000,10000,10000,11,1753,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunscale Screecher - Cast Cower 2");

-- Sunscale Scytheclaw
SET @ENTRY := 3256;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,60,0,1500,1500,2000,2000,11,3391,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Sunscale Scytheclaw - In Combat - Cast 'Thrash' (No Repeat)");

-- Southsea Cannoneer
SET @ENTRY := 3382;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,9,0,100,0,5,30,1000,4000,11,6660,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Southsea Cannoneer - Cast Shoot");
