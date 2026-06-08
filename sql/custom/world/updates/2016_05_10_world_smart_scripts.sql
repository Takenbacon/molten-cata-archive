-- Araj the Summoner SAI
SET @ENTRY := 1852;
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,0,6,0,100,0,0,0,0,0,11,18661,3,0,0,0,0,1,0,0,0,0,0,0,0,"Araj the Summoner - On Just Died - Cast 'Araj's Phylactery'"),
(@ENTRY,0,1,0,0,0,100,0,18000,24000,20000,35000,11,17231,1,0,0,0,0,1,0,0,0,0,0,0,0,"Araj the Summoner - In Combat - Cast 'Summon Illusory Wraith'"),
(@ENTRY,0,2,3,4,0,100,0,0,0,0,0,21,0,0,0,0,0,0,1,0,0,0,0,0,0,0,"Araj the Summoner - On Aggro - Disable Combat Movement"),
(@ENTRY,0,3,4,61,0,100,0,0,0,0,0,11,15497,0,0,0,0,0,2,0,0,0,0,0,0,0,"Araj the Summoner - On Aggro - Cast 'Frostbolt'"),
(@ENTRY,0,4,0,61,0,100,0,0,0,0,0,22,1,0,0,0,0,0,0,0,0,0,0,0,0,0,"Araj the Summoner - On Aggro - Set Event Phase 1"),
(@ENTRY,0,5,0,0,1,100,0,3400,4700,3400,4700,11,15497,0,0,0,0,0,2,0,0,0,0,0,0,0,"Araj the Summoner - In Combat - Cast 'Frostbolt' (Phase 1)"),
(@ENTRY,0,6,7,3,1,100,0,10,20,0,0,22,2,0,0,0,0,0,0,0,0,0,0,0,0,0,"Araj the Summoner - Between 10-20% Mana - Set Event Phase 2 (Phase 1)"),
(@ENTRY,0,7,0,61,0,100,0,10,20,0,0,21,1,0,0,0,0,0,0,0,0,0,0,0,0,0,"Araj the Summoner - Between 10-20% Mana - Enable Combat Movement (Phase 1)"),
(@ENTRY,0,8,9,3,2,100,0,30,100,0,0,22,1,0,0,0,0,0,0,0,0,0,0,0,0,0,"Araj the Summoner - Between 30-100% Mana - Set Event Phase 1 (Phase 2)"),
(@ENTRY,0,9,0,61,0,100,0,30,100,0,0,21,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"Araj the Summoner - Between 30-100% Mana - Disable Combat Movement (Phase 2)"),
(@ENTRY,0,10,11,2,0,100,0,1,15,0,0,22,4,0,0,0,0,0,0,0,0,0,0,0,0,0,"Araj the Summoner - Between 1-15% Health - Set Event Phase 4"),
(@ENTRY,0,11,12,61,0,100,0,1,15,0,0,21,1,0,0,0,0,0,0,0,0,0,0,0,0,0,"Araj the Summoner - Between 1-15% Health - Enable Combat Movement"),
(@ENTRY,0,12,0,61,0,100,1,1,15,0,0,25,1,0,0,0,0,0,0,0,0,0,0,0,0,0,"Araj the Summoner - Between 1-15% Health - Flee For Assist"),
(@ENTRY,0,13,0,7,0,100,0,0,0,0,0,22,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"Araj the Summoner - On Evade - Set Event Phase 0"),
(@ENTRY,0,14,0,0,0,90,0,5000,5000,13000,13000,11,15532,0,0,0,0,0,1,0,0,0,0,0,0,0,"Araj the Summoner - In Combat - Cast 'Frost Nova'");
