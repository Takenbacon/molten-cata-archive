-- Blackwood Shaman
SET @ENTRY := 2171;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,0,1,70,8000,10000,11,913,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Blackwood Shaman - Cast Healing Wave"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,4000,8000,12000,16000,11,9532,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Blackwood Shaman - Cast Lightning Bolt"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,2000,8000,16000,20000,11,2606,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Blackwood Shaman - Cast Shock");

-- Blackwood Ursa
SET @ENTRY := 2170;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,0,1,80,16000,20000,11,1058,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Blackwood Ursa - Cast Rejuvenation");

-- Greymist Seer
SET @ENTRY := 2203;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,0,1,70,8000,14000,11,547,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Greymist Seer - Cast Healing Wave"),
(@ENTRY,@SOURCETYPE,1,0,4,0,100,0,0,0,0,0,11,324,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Greymist Seer - Cast Lightning Shield"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,4000,6000,8000,14000,11,26364,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Greymist Seer - Cast Lightning Shield 2");

-- Greymist Netter
SET @ENTRY := 2204;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,5000,10000,15000,25000,11,12024,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Greymist Netter - Cast Net");

-- Firecaller Radison
SET @ENTRY := 2192;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,5915,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Firecaller Radison - Cast Crazed"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,2000,5000,12000,20000,11,11969,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Firecaller Radison - Cast Fire Nova"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,2000,6000,16000,20000,11,20793,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Firecaller Radison - Cast Fireball");

-- Twilight Thug
SET @ENTRY := 2339;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,5242,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Twilight Thug - Cast Battle Shout"),
(@ENTRY,@SOURCETYPE,1,0,4,0,100,0,0,0,0,0,11,7165,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Twilight Thug - Cast Battle Stance"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,4000,8000,14000,20000,11,6713,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Twilight Thug - Cast Disarm");

-- Twilight Disciple
SET @ENTRY := 2338;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,0,1,70,7000,14000,11,2054,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Twilight Disciple - Cast Heal"),
(@ENTRY,@SOURCETYPE,1,0,2,0,100,0,1,90,16000,20000,11,6074,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Twilight Disciple - Cast Renew");

-- Greymist Warrior
SET @ENTRY := 2205;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,0,0,0,0,0,11,5242,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Greymist Warrior - Cast Battle Shout");

-- Greymist Hunter
SET @ENTRY := 2206;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,9,0,100,0,5,30,2000,5000,11,10277,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Greymist Hunter - Cast Throw");

-- Stormscale Wave Rider
SET @ENTRY := 2179;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,5000,8000,10000,17000,11,13586,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Stormscale Wave Rider - Cast Aqua Jet");

-- Stormscale Siren
SET @ENTRY := 2180;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,2,0,100,0,1,50,10000,20000,11,11642,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Stormscale Siren - Cast Heal"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,5000,8000,16000,20000,11,9734,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Stormscale Siren - Cast Holy Smite");