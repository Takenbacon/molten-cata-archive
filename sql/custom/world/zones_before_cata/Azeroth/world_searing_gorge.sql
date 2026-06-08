UPDATE `creature_template` SET `DamageModifier`=5 WHERE `entry`=8281;


-- Trade Master Kovic
SET @ENTRY := 8444;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,5000,8000,14000,11,9053,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Trade Master Kovic - Cast Fireball");

-- Smoldar
SET @ENTRY := 8278;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI",`DamageModifier`=10 WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,6000,10000,18000,25000,11,5213,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Smoldar - Cast Molten Metal");

-- Glassweb Spider
SET @ENTRY := 5856;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,5000,10000,25000,30000,11,744,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Glassweb Spider - Cast Poison"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,5000,10000,14000,20000,11,6751,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Glassweb Spider - Cast Weak Poison"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,8000,12000,14000,16000,11,745,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Glassweb Spider - Cast Web");

-- Shleipnarr
SET @ENTRY := 8280;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI", `DamageModifier`=6 WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,1000,5000,8000,15000,11,13321,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Shleipnarr - Cast Mana Burn");

-- Searing Lava Spider
SET @ENTRY := 5857;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,5000,14000,25000,11,6751,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Searing Lava Spider - Cast Weak Poison"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,6000,10000,7000,12000,11,745,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Searing Lava Spider - Cast Web");

-- Twilight Fire Guard
SET @ENTRY := 5861;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,1000,4000,7000,10000,11,11988,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Twilight Fire Guard - Cast Fireball Volley");

-- Twilight Geomancer
SET @ENTRY := 5862;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,2000,4000,8000,15000,11,9053,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Twilight Geomancer - Cast Fireball"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,7000,14000,12000,20000,11,11990,4,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Twilight Geomancer - Cast Rain of Fire");

-- Greater Lava Spider
SET @ENTRY := 5858;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,1000,3000,8000,15000,11,11985,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Greater Lava Spider - Cast Fireball"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,3000,6000,15000,25000,11,6751,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Great Lava Spider - Cast Weak Poison");

-- Inferno Elemental
SET @ENTRY := 5852;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,3000,5000,10000,15000,11,10733,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Inferno Elemental - Cast Flame Spray");

-- Slave Master Blackheart
SET @ENTRY := 8283;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,5000,8000,12000,15000,11,6533,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slave Master Blackheart - Cast Net"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,5000,10000,10000,15000,11,6660,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Slave Master Blackheart - Cast Shoot");

-- Heavy War Golem
SET @ENTRY := 5854;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,5000,10000,10000,20000,11,12612,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Heavy War Golem - Cast Stomp"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,2000,5000,10000,15000,11,5568,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Heavy War Golem - Cast Trample");

-- Magma Elemental
SET @ENTRY := 5855;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,4000,8000,10000,15000,11,11970,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Magma Elemental - Cast Fire Nova");