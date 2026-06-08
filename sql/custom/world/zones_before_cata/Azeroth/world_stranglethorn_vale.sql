-- Mosh'Ogg Shaman
SET @ENTRY := 679;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE creature_template SET AIName="SmartAI" WHERE entry=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,0,10000,30000,60000,120000,11,6742,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Moshogg Shaman - Cast Bloodlust"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,6000,10000,12000,18000,11,12058,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Moshogg Shaman - Cast Chain Lightning"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,7000,14000,45000,60000,11,11899,0,0,0,0,0,0,0,0,0,0.0,0.0,0.0,0.0,"Moshogg Shaman - Cast Healing Ward");