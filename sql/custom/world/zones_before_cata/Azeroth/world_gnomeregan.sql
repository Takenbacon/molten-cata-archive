-- Irradiated Pillager
UPDATE `creature_template` SET `DamageModifier`=6 WHERE `entry`=4275;

-- Caverndeep Burrower
UPDATE `creature_template` SET `DamageModifier`=6 WHERE `entry`=6206;

-- Caverndeep Ambusher
UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=6207;

-- Grubbis
UPDATE `creature_template` SET `DamageModifier`=4 WHERE `entry`=7361;

-- Chomper
UPDATE `creature_template` SET `DamageModifier`=3 WHERE `entry`=6215;



-- Mekgineer Thermaplugg (7800) - Gnomeregan

SET @therma		:= 7800;
SET @bomb 		:= 7915;
SET @detonate	:= 11504;
SET @activate	:= 11511;
SET @face1		:= 142211;
SET @button1	:= 142214;
SET @face2		:= 142210;
SET @button2	:= 142215;
SET @face3		:= 142209;
SET @button3	:= 142216;
SET @face4		:= 142208;
SET @button4	:= 142217;
SET @face5		:= 142213;
SET @button5	:= 142218;
SET @face6		:= 142212;
SET @button6	:= 142219;
SET @entry		:= @therma *100;

DELETE FROM `spell_script_names` WHERE `spell_id` = @activate;

INSERT INTO `spell_script_names`
(`spell_id`, `ScriptName`)
VALUES
(@activate, "spell_thermaplugg_activate_bomb");

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` IN (@therma, @bomb);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@therma, @bomb) AND `source_type` = 0;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@entry +1, @entry +2, @entry +3, @entry +4, @entry +5, @entry +6) AND `source_type` = 9;

UPDATE `gameobject_template` SET `AIName` = "SmartGameObjectAI" WHERE `entry` IN (@face1, @face2, @face3, @face4, @face5, @face6, @button1, @button2, @button3, @button4, @button5, @button6);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@face1, @face2, @face3, @face4, @face5, @face6, @button1, @button2, @button3, @button4, @button5, @button6) AND `source_type` = 1;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
-- Thermaplugg:
(@therma, 0, 0, 0, 4, 0, 100, 3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mekgineer Thermaplugg - On Aggro - Say Line 0"),
(@therma, 0, 1, 0, 5, 0, 100, 2, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mekgineer Thermaplugg - On Killed Unit - Say Line 3"),
(@therma, 0, 2, 0, 0, 0, 100, 2, 40000, 40000, 40000, 60000, 11, 11130, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Mekgineer Thermaplugg - In Combat - Cast 'Knock Away'"),
(@therma, 0, 3, 0, 0, 0, 100, 2, 15000, 15000, 15000, 35000, 11, 10101, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Mekgineer Thermaplugg - In Combat - Cast 'Knock Away'"),
(@therma, 0, 4, 0, 0, 0, 100, 0, 30000, 30000, 30000, 30000, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mekgineer Thermaplugg - In Combat - Say Line 2 (Normal Dungeon)"),
(@therma, 0, 5, 0, 0, 0, 100, 2, 20000, 20000, 40000, 65000, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mekgineer Thermaplugg - In Combat - Say Line 1 (Normal Dungeon)"),
(@therma, 0, 6, 7, 0, 0, 100, 0, 3000, 3000, 25000, 35000, 32, 0, 0, 0, 0, 0, 0, 15, 0, 200, 0, 0, 0, 0, 0, "Mekgineer Thermaplugg - On Link - Deactivate Bomb Dispensers"),
(@therma, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 11, @activate, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Mekgineer Thermaplugg - On IC - Randomize Bomb Dispenser"),
(@therma, 0, 8, 9, 1, 0, 100, 0, 1000, 1000, 0, 0, 32, 0, 0, 0, 0, 0, 0, 15, 0, 200, 0, 0, 0, 0, 0, "Mekgineer Thermaplugg - On OOC - Deactivate Bomb Dispensers"),
(@therma, 0, 9, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 11, @bomb, 200, 0, 0, 0, 0, 0, "Mekgineer Thermaplugg - On Link - Despawn Walking Bombs"),
(@therma, 0, 10, 11, 6, 0, 100, 0, 0, 0, 0, 0, 32, 0, 0, 0, 0, 0, 0, 15, 0, 200, 0, 0, 0, 0, 0, "Mekgineer Thermaplugg - On Death - Deactivate Bomb Dispensers"),
(@therma, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 11, @bomb, 200, 0, 0, 0, 0, 0, "Mekgineer Thermaplugg - On Link - Despawn Walking Bombs"),
-- Gnome Faces:
(@face1, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gnome Face - On Active - Set Event Phase to 1"),
(@face1, 1, 1, 0, 70, 0, 100, 0, 1, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gnome Face - On Ready - Set Event Phase to 2"),
(@face1, 1, 2, 0, 1, 1, 100, 0, 2000, 2000, 12000, 12000, 12, @bomb, 6, 3000, 0, 0, 0, 8, 0, 0, 0, -551.5236, 696.4314, -313.485, 0, "Gnome Face - On OOC (Phase 1) - Summon Walking Bomb Every 10 Secs"),
(@face2, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gnome Face - On Active - Set Event Phase to 1"),
(@face2, 1, 1, 0, 70, 0, 100, 0, 1, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gnome Face - On Ready - Set Event Phase to 2"),
(@face2, 1, 2, 0, 1, 1, 100, 0, 2000, 2000, 12000, 12000, 12, @bomb, 6, 3000, 0, 0, 0, 8, 0, 0, 0, -522.8271, 702.2149, -313.485, 0, "Gnome Face - On OOC (Phase 1) - Summon Walking Bomb Every 10 Secs"),
(@face3, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gnome Face - On Active - Set Event Phase to 1"),
(@face3, 1, 1, 0, 70, 0, 100, 0, 1, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gnome Face - On Ready - Set Event Phase to 2"),
(@face3, 1, 2, 0, 1, 1, 100, 0, 2000, 2000, 12000, 12000, 12, @bomb, 6, 3000, 0, 0, 0, 8, 0, 0, 0, -500.3557, 683.8286, -313.485, 0, "Gnome Face - On OOC (Phase 1) - Summon Walking Bomb Every 10 Secs"),
(@face4, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gnome Face - On Active - Set Event Phase to 1"),
(@face4, 1, 1, 0, 70, 0, 100, 0, 1, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gnome Face - On Ready - Set Event Phase to 2"),
(@face4, 1, 2, 0, 1, 1, 100, 0, 2000, 2000, 12000, 12000, 12, @bomb, 6, 3000, 0, 0, 0, 8, 0, 0, 0, -501.5658, 655.2450, -313.485, 0, "Gnome Face - On OOC (Phase 1) - Summon Walking Bomb Every 10 Secs"),
(@face5, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gnome Face - On Active - Set Event Phase to 1"),
(@face5, 1, 1, 0, 70, 0, 100, 0, 1, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gnome Face - On Ready - Set Event Phase to 2"),
(@face5, 1, 2, 0, 1, 1, 100, 0, 2000, 2000, 12000, 12000, 12, @bomb, 6, 3000, 0, 0, 0, 8, 0, 0, 0, -524.2534, 637.6658, -313.485, 0, "Gnome Face - On OOC (Phase 1) - Summon Walking Bomb Every 10 Secs"),
(@face6, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gnome Face - On Active - Set Event Phase to 1"),
(@face6, 1, 1, 0, 70, 0, 100, 0, 1, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Gnome Face - On Ready - Set Event Phase to 2"),
(@face6, 1, 2, 0, 1, 1, 100, 0, 2000, 2000, 12000, 12000, 12, @bomb, 6, 3000, 0, 0, 0, 8, 0, 0, 0, -552.0858, 645.5737, -313.485, 0, "Gnome Face - On OOC (Phase 1) - Summon Walking Bomb Every 10 Secs"),
-- Walking Bomb:
(@bomb, 0, 0, 0, 60, 0, 100, 1, 2000, 2000, 0, 0, 49, 0, 0, 0, 0, 0, 0, 18, 200, 0, 0, 0, 0, 0, 0, "Walking Bomb - On Update - Attack Start"),
(@bomb, 0, 2, 0, 9, 0, 100, 0, 0, 3, 0, 0, 11, @detonate, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Walking Bomb - On Target in Range - Detonate"),
-- Buttons:
(@button1, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 32, 0, 0, 0, 0, 0, 0, 20, @face1, 100, 0, 0, 0, 0, 0, "Button - On Active - Deactivate Dispenser"),
(@button2, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 32, 0, 0, 0, 0, 0, 0, 20, @face2, 100, 0, 0, 0, 0, 0, "Button - On Active - Deactivate Dispenser"),
(@button3, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 32, 0, 0, 0, 0, 0, 0, 20, @face3, 100, 0, 0, 0, 0, 0, "Button - On Active - Deactivate Dispenser"),
(@button4, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 32, 0, 0, 0, 0, 0, 0, 20, @face4, 100, 0, 0, 0, 0, 0, "Button - On Active - Deactivate Dispenser"),
(@button5, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 32, 0, 0, 0, 0, 0, 0, 20, @face5, 100, 0, 0, 0, 0, 0, "Button - On Active - Deactivate Dispenser"),
(@button6, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 32, 0, 0, 0, 0, 0, 0, 20, @face6, 100, 0, 0, 0, 0, 0, "Button - On Active - Deactivate Dispenser");



-- A Fine Mess (2904) - Quest - Gnomeregan

/*
	The quest was marked "Not Doable" in the report, but I couldn't find a reason why.
*/

SET @npc	:= 7850; -- Kernobee.
SET @quest	:= 2904;
SET @trig	:= 1105;


-- -- ArearTrigger:

DELETE FROM `areatrigger_scripts` WHERE `entry` = @trig;

INSERT INTO `areatrigger_scripts`
(`entry`, `ScriptName`)
VALUES
(@trig, "at_gnomeregan_entrance_quest_trig");


-- -- SAI:

UPDATE `creature_template` SET `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @trig AND `source_type` = 2;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
-- Kernobee
(@npc, 0, 0, 1, 19, 0, 100, 0, @quest, 0, 0, 0, 29, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Kernobee - On Quest Accepted - Follow"),
(@npc, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 91, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Kernobee - On Link - Remove bytes_1");



-- Irradiated Slime
SET @ENTRY := 6218;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=2.5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,2,0,0,0,0,11,10341,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Irradiated Slime - In Combat - Add Aura 'Radiation Cloud'"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,2000,9000,11000,14000,11,9459,0,0,0,0,0,17,0,50,0,0.0,0.0,0.0,0.0,"Irradiated Slime - In Combat - Cast 'Corrosive Ooze'"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,4000,6000,8000,9000,11,1604,64,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Irradiated Slime - In Combat CMC - Cast 'Dazed'");

-- Irradiated Horror
SET @ENTRY := 6220;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=2.5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,2,0,0,0,0,11,10341,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Irradiated Horror - In Combat - Add Aura 'Radiation Cloud' (No Repeat)"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,4000,5000,10000,12000,11,8211,0,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Irradiated Horror - In Combat - Cast 'Chain Burn'"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,2000,9000,11000,14000,11,9459,0,0,0,0,0,17,0,50,0,0.0,0.0,0.0,0.0,"Irradiated Horror - In Combat - Cast 'Corrosive Ooze'"),
(@ENTRY,@SOURCETYPE,3,0,0,0,100,0,4000,6000,8000,9000,11,1604,64,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Irradiated Horror - In Combat CMC - Cast 'Dazed'");

-- Corrosive Lurker
SET @ENTRY := 6219;
SET @SOURCETYPE := 0;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=2.5 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,4,0,100,2,0,0,0,0,11,10341,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Corrosive Lurker - In Combat - Add Aura 'Radiation Cloud' (No Repeat)"),
(@ENTRY,@SOURCETYPE,1,0,0,0,100,0,2000,9000,11000,14000,11,9459,0,0,0,0,0,17,0,50,0,0.0,0.0,0.0,0.0,"Corrosive Lurker - In Combat - Cast 'Corrosive Ooze'"),
(@ENTRY,@SOURCETYPE,2,0,0,0,100,0,4000,6000,8000,9000,11,1604,64,0,0,0,0,2,0,0,0,0.0,0.0,0.0,0.0,"Corrosive Lurker - In Combat CMC - Cast 'Dazed'");

-- Leprous Assistant
UPDATE `creature_template` SET `DamageModifier`=0.8 WHERE `entry`=7603;

-- Mechanized Guardian
UPDATE `creature_template` SET `DamageModifier`=4 WHERE `entry`=6234;

-- Dark Iron Agent
SET @ENTRY := 6212;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI", `DamageModifier`=4 WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,0,0,100,2,1000,1000,60000,60000,11,11802,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Dark Iron Agent - In Combat - Cast 'Dark Iron Land Mine'");

-- Leprous Machinesmith
UPDATE `creature_template` SET `DamageModifier`=0.7 WHERE `entry`=6224;

-- Mechano-Frostwalker
UPDATE `creature_template` SET `DamageModifier`=4 WHERE `entry`=6227;

-- Crowd Pummeler 9-60
UPDATE `creature_template` SET `DamageModifier`=4 WHERE `entry`=6229;

-- Mechano-Flamewalker
UPDATE `creature_template` SET `DamageModifier`=4 WHERE `entry`=6226;

-- Mechano-Tank
UPDATE `creature_template` SET `DamageModifier`=3 WHERE `entry`=6225;

-- Electrocutioner 600
UPDATE `creature_template` SET `DamageModifier`=4 WHERE `entry`=6235;

-- Peacekeeper Security Suit
UPDATE `creature_template` SET `DamageModifier`=4 WHERE `entry`=6230;

-- Arcane Nullifier X-21
UPDATE `creature_template` SET `DamageModifier`=4 WHERE `entry`=6232;

-- Leprous Technician
UPDATE `creature_template` SET `DamageModifier`=0.8 WHERE `entry`=6222;

-- Mekgineer Thermaplugg
UPDATE `creature_template` SET `DamageModifier`=4 WHERE `entry`=7800;

-- Leprous Defender
UPDATE `creature_template` SET `DamageModifier`=3 WHERE `entry`=6223;

-- Mechanized Sentry
UPDATE `creature_template` SET `DamageModifier`=3 WHERE `entry`=6233;

-- Mobile Alert System
UPDATE `creature_template` SET `DamageModifier`=0.4 WHERE `entry`=7849;

-- Ember
UPDATE `creature_template` SET `DamageModifier`=1.5 WHERE `entry`=7266;

-- Holdout Warrior
UPDATE `creature_template` SET `DamageModifier`=3.5 WHERE `entry`=6391;

-- Holdout Medic
UPDATE `creature_template` SET `DamageModifier`=3 WHERE `entry`=6392;

-- Caverndeep Reaver
UPDATE `creature_template` SET `DamageModifier`=3.5 WHERE `entry`=6211;

-- Burning Servant
UPDATE `creature_template` SET `DamageModifier`=1.5 WHERE `entry`=7738;


/*
	Holdout Technician:
	Does not use Shoot.
*/

SET @npc	:= 6407;
SET @shoot	:= 6660;

UPDATE `creature_template` SET `DamageModifier` = 3, `AIName` = "SmartAI" WHERE `entry` = @npc;

DELETE FROM `smart_scripts` WHERE `entryorguid` = @npc AND `source_type` = 0;

INSERT INTO `smart_scripts` 
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
(@npc, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3000, 3000, 11, @shoot, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Holdout Technician - In Combat - Cast Shoot");


/*
	Holdout Medic:
	Combat move disabled.
*/

SET @npc	:= 6392;
SET @renew	:= 22168;

UPDATE `smart_scripts` SET `action_param2` = 0 WHERE `entryorguid` = @npc AND `event_type` = 4 AND `action_param1` = @renew;


/*
	Dark Iron Land Mine:
*/

SET @ENTRY := 8035;
SET @SOURCETYPE := 0;

DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=@SOURCETYPE;
UPDATE `creature_template` SET `AIName`="SmartAI" WHERE `entry`=@ENTRY LIMIT 1;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES 
(@ENTRY,@SOURCETYPE,0,0,1,0,100,3,0,0,0,0,75,58768,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Dark Iron Land Mine - Out of Combat - Add freeze aura"),
(@ENTRY,@SOURCETYPE,1,2,9,0,100,3,0,5,1000,1000,28,58768,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Dark Iron Land Mine - Within 0-8 Range - Delete Freeze aura"),
(@ENTRY,@SOURCETYPE,2,3,61,0,100,3,0,0,0,0,11,4043,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Dark Iron Land Mine - Within 0-8 Range - Cast 'Detonation'"),
(@ENTRY,@SOURCETYPE,3,0,61,0,100,3,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Dark Iron Land Mine - Within 0-8 Range - Despawn Instant"),
(@ENTRY,@SOURCETYPE,4,0,1,0,100,3,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Dark Iron Land Mine - Out of Combat - Say Line 0"),
(@ENTRY,@SOURCETYPE,5,0,1,0,100,3,5000,5000,0,0,1,1,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Dark Iron Land Mine - Out of Combat - Say Line 1"),
(@ENTRY,@SOURCETYPE,6,0,1,0,100,3,10000,10000,0,0,1,2,0,0,0,0,0,1,0,0,0,0.0,0.0,0.0,0.0,"Dark Iron Land Mine - Out of Combat - Say Line 2");

/*
	Dark Iron Ambassador
*/

UPDATE `creature_template` SET `DamageModifier` = 3, `MovementType` = 2 WHERE `entry`= 6228;

SET @guid  		:= (SELECT MAX(`guid`) + 1 FROM `creature`);
SET @oldguid	:= (SELECT `guid` FROM `creature` WHERE `id` = 628 LIMIT 1);

DELETE FROM `pool_template` WHERE `entry` IN (SELECT `pool_entry` FROM `pool_creature` WHERE `guid` IN (@guid, @oldguid));

DELETE FROM `pool_creature` WHERE `guid` IN (@guid, @oldguid);

replace INTO `pool_template`
(`entry`, `max_limit`, `description`)
VALUES
(@entry, 1, "Dark Iron Ambassador");

INSERT INTO `pool_creature`
(`guid`, `pool_entry`, `chance`, `description`)
VALUES
(@guid, @entry, 10, "Dark Iron Ambassador");

DELETE FROM `creature` WHERE `id` = 6228;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@guid, 6228, 90, 721, 721, 1, 1, 559, 0, -733.2843, 533.7297, -303.7828, 2.8367, 7200, 0, 0, 0, 0, 2, 0, 0, 0);

DELETE FROM `waypoint_data` WHERE `id` = @guid;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_type`, `delay`, `action`, `action_chance`) VALUES
(@guid, 1, -745.4866, 558.4729, -303.7828, 0, 0, 0, 0, 100),
(@guid, 2, -757.8315, 580.3784, -303.7828, 0, 0, 0, 0, 100),
(@guid, 3, -725.6972, 698.5498, -330.7827, 0, 0, 0, 0, 100),
(@guid, 4, -704.1747, 707.5017, -330.5017, 0, 0, 0, 0, 100),
(@guid, 5, -680.4365, 701.5296, -331.1359, 0, 0, 0, 0, 100),
(@guid, 6, -704.1747, 707.5017, -330.5017, 0, 0, 0, 0, 100),
(@guid, 7, -725.6972, 698.5498, -330.7827, 0, 0, 0, 0, 100),
(@guid, 8, -757.8315, 580.3784, -303.7828, 0, 0, 0, 0, 100),
(@guid, 9, -745.4866, 558.4729, -303.7828, 0, 0, 0, 0, 100),
(@guid, 10, -733.2843, 533.7297, -303.7828, 0, 0, 0, 0, 100);

DELETE FROM `creature_path` WHERE `guid` = @guid;
INSERT INTO `creature_path` (`guid`, `path`) VALUES
(@guid, @guid);

-- Boss Immunities

UPDATE `creature_template` SET `mechanic_immune_mask` = 617299803 WHERE `entry` IN (7079, 7361, 6215, 6235, 6229, 7800);