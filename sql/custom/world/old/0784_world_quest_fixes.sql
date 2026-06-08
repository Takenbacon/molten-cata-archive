-- Ride the Lightning
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='20749');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '20749' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('20749', '1000', '6000', '12000', '12000', '11', '37841', '2', 'Raufen - Scalewing Serpent - Casts Lightning Strike');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('20749', '1', '31', '37841', '33', '21910', '7', 'Raufen - Give Killcredit on hit');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '22' AND `SourceEntry` = '20749';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('22', '2', '20749', '1', '37830', 'Raufen - trigger SAI KC only if target has aura ');

-- Summit of Fate
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='42857');

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '42857';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('42857', '76309', '0');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='42857') AND (`SourceEntry`='76309');

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES
('18', '42857', '76309', '8', '26517', '1', 'Raufen - Forbidden rewarded quest for spellclick'),
('18', '42857', '76309', '8', '26363', '1', 'Raufen - Forbidden rewarded quest for spellclick');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES
('18', '42857', '76309', '9', '26517', 'Raufen - Required active quest for spellclick'),
('18', '42857', '76309', '9', '26363', 'Raufen - Required active quest for spellclick');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '42857';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
('42857', '73', '56', '58228', '1', '7', 'Raufen - Spider Idol on Spellclick');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `target_type`, `comment`) VALUES
('42857', '1', '73', '41', '1', 'Raufen - despawn on spellclick');

UPDATE `conditions` SET `ElseGroup`='1' WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='42857') AND (`SourceEntry`='76309') AND (`SourceId`='0') AND (`ConditionTarget`='0') AND (`ConditionValue1`='26517');

-- A Not-So-Modest Proposal
DELETE FROM `gameobject_loot_template` WHERE (`entry`='184075') AND (`item`='40731');
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='184075') AND (`item`='28969');

UPDATE `gameobject_template` SET `AIName`='', `ScriptName`='go_ethereal_teleport_pad' WHERE (`entry`='184073');

-- Deeprun Rat Roundup
SET @QUEST                 := 6661;  -- Random Comment
SET @NPC_RAT               := 13016; -- Deeprun Rat
SET @NPC_ENTHRALLED_RAT    := 13017; -- Enthralled Deeprun Rat
SET @NPC_MONTY             := 12997; -- Monty <Rat Extermination Specialist>
SET @SPELL_FLUTE           := 21050; -- Melodious Rapture
SET @SPELL_FLUTE_VISUAL    := 21051; -- Melodious Rapture Visual (DND)
SET @SPELL_BASH            := 21052; -- Monty Bashes Rats (DND)

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=@NPC_RAT;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=@NPC_ENTHRALLED_RAT;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=@NPC_MONTY;

UPDATE `creature_model_info` SET `bounding_radius`=1,`combat_reach`=1,`gender`=2 WHERE `modelid`=1141; -- Deeprun Rat
-- Addon data for creature 13016 (Deeprun Rat)
-- DELETE FROM `creature_template_addon` WHERE `entry`=@NPC_RAT;
-- INSERT INTO `creature_template_addon` (`entry`,`mount`,`bytes1`,`bytes2`,`emote`,`auras`) VALUES
-- (@NPC_RAT,0,0,1,0, ''); -- Deeprun Rat

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_RAT,@NPC_ENTHRALLED_RAT,@NPC_MONTY);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@NPC_RAT,0,0,1,8,0,100,1,@SPELL_FLUTE,0,0,0,12,@NPC_ENTHRALLED_RAT,2,120000,0,0,0,1,0,0,0,0,0,0,0,'Deeprun Rat - On Spellhit - Summon Enthralled Rat'),
(@NPC_RAT,0,1,0,61,0,100,0,0,0,0,0,41,100,1,0,0,0,0,1,0,0,0,0,0,0,0,'Deeprun Rat - On link - Despawn'),
--
(@NPC_ENTHRALLED_RAT,0,0,1,54,0,100,0,0,0,0,0,2,35,0,0,0,0,0,1,0,0,0,0,0,0,0,'Deeprun Rat - Just summoned - Update Faction'),
(@NPC_ENTHRALLED_RAT,0,1,2,61,0,100,0,0,0,0,0,33,@NPC_ENTHRALLED_RAT,0,0,0,0,0,21,5,0,0,0,0,0,0,'Deeprun Rat - On Link - Give Q credit'),
(@NPC_ENTHRALLED_RAT,0,2,3,61,0,100,0,0,0,0,0,11,@SPELL_FLUTE_VISUAL,0,0,0,0,0,1,0,0,0,0,0,0,0,'Deeprun Rat - On Link - Set Flute Visual'),
(@NPC_ENTHRALLED_RAT,0,3,4,61,0,100,0,0,0,0,0,29,0,0,0,0,0,0,21,5,0,0,0,0,0,0,'Deeprun Rat - On Link - Follow Player'),
(@NPC_ENTHRALLED_RAT,0,4,0,61,0,100,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Deeprun Rat - On LInk- Set Phase 1'),
(@NPC_ENTHRALLED_RAT,0,5,0,8,1,100,0,@SPELL_BASH,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Deeprun Rat - On Spellhit - Despawn'),
--
(@NPC_MONTY,0,0,1,20,0,100,0,@QUEST,0,0,0,11,@SPELL_BASH,0,0,0,0,0,1,0,0,0,0,0,0,0,'Monty - On Reward Quest - Cast Bash'),
(@NPC_MONTY,0,1,0,61,0,100,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Monty - On Reward Quest - Talk');

DELETE FROM `creature_text` WHERE `entry`=@NPC_MONTY;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@NPC_MONTY,0,0,'Into the box me pretties! Thats it. One by one ye go.',12,0,0,0,0,0,'Monty');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=@SPELL_BASH;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,@SPELL_BASH,0,0,31,0,3,@NPC_ENTHRALLED_RAT,0,0,0,'','Spell Bash target rats');

UPDATE `quest_template` SET `RequiredNpcOrGo1`= @NPC_ENTHRALLED_RAT WHERE (`Id`='6661');
UPDATE creature set id = @NPC_RAT WHERE id = @NPC_ENTHRALLED_RAT;

-- Danger! Explosives!
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (23974,29881);
UPDATE `gameobject_template` SET `flags`=`flags`|4 WHERE `entry` IN (186403,186404,186466,186467,186468);
UPDATE `gameobject_template` SET `AIName`='SmartGameObjectAI' WHERE `entry` IN (186403,186470);

DELETE FROM `spell_area` WHERE `spell`=27769;
INSERT INTO `spell_area` (`spell`,`area`,`autocast`) VALUES
(27769,4071,1);

DELETE FROM `creature_text` WHERE `entry`=29881;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(29881,0,0,'They are coming for you.',15,0,100,0,0,14376,'An Unknown Voice'),
(29881,0,1,'Give into your fear.',15,0,100,0,0,14377,'An Unknown Voice'),
(29881,0,2,'Kill them all... before they kill you.',15,0,100,0,0,14378,'An Unknown Voice'),
(29881,0,3,'They have turned against you. Now... take your revenge.',15,0,100,0,0,14379,'An Unknown Voice'),
(29881,0,4,'Tell yourself again that these are not truly your friends.',15,0,100,0,0,14380,'An Unknown Voice'),
(29881,0,5,'There is no escape, Not in this life. Not in the next.',15,0,100,0,0,14381,'An Unknown Voice'),
(29881,0,6,'You are a pawn of forces unseen.',15,0,100,0,0,14382,'An Unknown Voice'),
(29881,0,7,'It WAS your fault.',15,0,100,0,0,14383,'An Unknown Voice');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (23974,29881) AND `source_type`=0;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (186403,186470) AND `source_type`=1;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (23974*100+0,23974*100+1,23974*100+2,23974*100+3,186403*100) AND `source_type`=9;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(23974,0,0,0,8,0,100,0,42697,0,0,0,87,23974*100+0,23974*100+1,23974*100+2,23974*100+3,0,0,1,0,0,0,0,0,0,0,'Whisper Gulch Ore Bunny - On spellhit Spell Danger! Explosive!: Ore Trap - Run random script'),

(29881,0,0,0,8,0,100,0,29072,0,0,0,1,0,0,0,0,0,0,7,0,0,0,0,0,0,0,'An Unknown Voice - On spellhit Whisper Gulch: Yogg-Saron Whisper Dummy - Say line'),

(186403,1,0,1,38,0,100,0,0,1,0,0,44,2,0,0,0,0,0,1,0,0,0,0,0,0,0,'Whisper Gulch Ore - On data 0 1 set - Set phasemask 2'),
(186403,1,1,0,61,0,100,0,0,0,0,0,80,186403*100,2,0,0,0,0,1,0,0,0,0,0,0,0,'Whisper Gulch Ore - On data 0 1 set - Run script'),

(186470,1,0,0,70,0,100,0,1,0,0,0,45,0,1,0,0,0,0,20,186403,5,0,0,0,0,0,'Whisper Gulch Ore Trap - On state changed - Set data 0 1 Whisper Gulch Ore'),

(23974*100+0,9,0,0,0,0,100,0,0,0,0,0,50,186404,120000,0,0,0,0,1,0,0,0,0,0,0,0,'Whisper Gulch Ore Bunny script 0 - Summon Whisper Gulch Gem'),
(23974*100+0,9,1,0,0,0,100,0,4000,4000,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Whisper Gulch Ore Bunny script 0 - Despawn'),
(23974*100+1,9,0,0,0,0,100,0,0,0,0,0,50,186466,120000,0,0,0,0,1,0,0,0,0,0,0,0,'Whisper Gulch Ore Bunny script 0 - Summon Whisper Gulch Gem'),
(23974*100+1,9,1,0,0,0,100,0,4000,4000,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Whisper Gulch Ore Bunny script 0 - Despawn'),
(23974*100+2,9,0,0,0,0,100,0,0,0,0,0,50,186467,120000,0,0,0,0,1,0,0,0,0,0,0,0,'Whisper Gulch Ore Bunny script 0 - Summon Whisper Gulch Gem'),
(23974*100+2,9,1,0,0,0,100,0,4000,4000,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Whisper Gulch Ore Bunny script 0 - Despawn'),
(23974*100+3,9,0,0,0,0,100,0,0,0,0,0,50,186468,120000,0,0,0,0,1,0,0,0,0,0,0,0,'Whisper Gulch Ore Bunny script 0 - Summon Whisper Gulch Ore Fragment'),
(23974*100+3,9,1,0,0,0,100,0,4000,4000,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Whisper Gulch Ore Bunny script 0 - Despawn'),

(186403*100,9,0,0,0,0,100,0,300000,300000,0,0,44,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'Whisper Gulch Ore script - Set phasemask 1');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (29072,42697,42703);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13,1,29072,0,0,31,0,3,29881,0,0,0,'','Spell Whisper Gulch: Yogg-Saron Whisper Dummy targets An Unknown Voice'),
(13,1,42697,0,0,31,0,3,23974,0,0,0,'','Spell Danger! Explosive!: Ore Trap targets Whisper Gulch Ore Bunny'),
(13,1,42703,0,0,31,0,5,186470,0,0,0,'','Spell Steelring''s Foolproof Dynamite effect0 targets Whisper Gulch Ore Trap');

DELETE FROM `spell_script_names` WHERE `spell_id`=27769;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(27769,'spell_gen_whisper_gulch_yogg_saron_whisper');

UPDATE `gameobject_template` SET `displayId`='299' WHERE (`entry`='186470');

DELETE FROM `gameobject` WHERE `id` = '186470';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(2201, 186470, 571, 1, 1, 1787.430, -3342.430, 82.924, -0.908, 0, 0, 0, 1, 3600, 100, 1, 0),
(2202, 186470, 571, 1, 1, 1692.050, -3281.440, 74.425, 2.967, 0, 0, 0, 1, 3600, 100, 1, 0),
(2203, 186470, 571, 1, 1, 1775.830, -3307.740, 87.153, -1.920, 0, 0, 0, 1, 3600, 100, 1, 0),
(2204, 186470, 571, 1, 1, 1505.620, -3466.520, 78.916, -1.728, 0, 0, 0, 1, 3600, 100, 1, 0),
(2205, 186470, 571, 1, 1, 1518.430, -3441.240, 75.290, -0.576, 0, 0, 0, 1, 3600, 100, 1, 0),
(2206, 186470, 571, 1, 1, 1491.960, -3413.200, 92.305, 2.164, 0, 0, 0, 1, 3600, 100, 1, 0),
(2207, 186470, 571, 1, 1, 1497.770, -3438.400, 87.323, 1.117, 0, 0, 0, 1, 3600, 100, 1, 0),
(2208, 186470, 571, 1, 1, 1544.590, -3436.410, 100.152, -2.182, 0, 0, 0, 1, 3600, 100, 1, 0),
(2209, 186470, 571, 1, 1, 1542.510, -3411.310, 100.970, 2.042, 0, 0, 0, 1, 3600, 100, 1, 0),
(2210, 186470, 571, 1, 1, 1522.410, -3423.460, 96.983, -1.361, 0, 0, 0, 1, 3600, 100, 1, 0),
(2211, 186470, 571, 1, 1, 1646.520, -3263.360, 3.266, -0.035, 0, 0, 0, 1, 3600, 100, 1, 0),
(2212, 186470, 571, 1, 1, 1623.050, -3304.410, 6.192, -0.750, 0, 0, 0, 1, 3600, 100, 1, 0),
(2213, 186470, 571, 1, 1, 1590.120, -3328.210, 6.203, 1.623, 0, 0, 0, 1, 3600, 100, 1, 0),
(2214, 186470, 571, 1, 1, 1638.640, -3383.840, 20.490, -0.052, 0, 0, 0, 1, 3600, 100, 1, 0),
(2215, 186470, 571, 1, 1, 1624.950, -3462.660, 30.376, 1.920, 0, 0, 0, 1, 3600, 100, 1, 0),
(2216, 186470, 571, 1, 1, 1670.820, -3302.360, 81.224, -0.384, 0, 0, 0, 1, 3600, 100, 1, 0),
(2217, 186470, 571, 1, 1, 1685.320, -3299.300, 79.583, -0.785, 0, 0, 0, 1, 3600, 100, 1, 0),
(2218, 186470, 571, 1, 1, 1728.490, -3345.730, 82.035, 0.401, 0, 0, 0, 1, 3600, 100, 1, 0),
(2219, 186470, 571, 1, 1, 1718.890, -3300.630, 80.508, -2.286, 0, 0, 0, 1, 3600, 100, 1, 0),
(2220, 186470, 571, 1, 1, 1696.120, -3311.360, 81.926, -2.862, 0, 0, 0, 1, 3600, 100, 1, 0),
(2221, 186470, 571, 1, 1, 1750.900, -3353.580, 82.001, -2.164, 0, 0, 0, 1, 3600, 100, 1, 0),
(2222, 186470, 571, 1, 1, 1747.230, -3297.190, 81.420, 1.745, 0, 0, 0, 1, 3600, 100, 1, 0),
(2223, 186470, 571, 1, 1, 1560.680, -3470.610, 55.563, -1.850, 0, 0, 0, 1, 3600, 100, 1, 0),
(2224, 186470, 571, 1, 1, 1584.460, -3480.600, 49.438, -2.443, 0, 0, 0, 1, 3600, 100, 1, 0),
(2225, 186470, 571, 1, 1, 1519.580, -3492.660, 58.260, 2.304, 0, 0, 0, 1, 3600, 100, 1, 0),
(2226, 186470, 571, 1, 1, 1529.790, -3474.300, 60.296, -2.827, 0, 0, 0, 1, 3600, 100, 1, 0),
(2227, 186470, 571, 1, 1, 1527.690, -3201.780, 68.766, 0.541, 0, 0, 0, 1, 3600, 100, 1, 0),
(2228, 186470, 571, 1, 1, 1496.190, -3506.010, 60.809, 1.676, 0, 0, 0, 1, 3600, 100, 1, 0),
(2229, 186470, 571, 1, 1, 1535.180, -3605.020, 114.140, 2.653, 0, 0, 0, 1, 3600, 100, 1, 0),
(2230, 186470, 571, 1, 1, 1544.620, -3532.540, 111.502, -3.072, 0, 0, 0, 1, 3600, 100, 1, 0),
(2231, 186470, 571, 1, 1, 1584.300, -3541.110, 108.563, 1.571, 0, 0, 0, 1, 3600, 100, 1, 0),
(2232, 186470, 571, 1, 1, 1537.040, -3478.210, 105.800, 2.950, 0, 0, 0, 1, 3600, 100, 1, 0),
(2233, 186470, 571, 1, 1, 1652.560, -3321.050, 81.023, -0.873, 0, 0, 0, 1, 3600, 100, 1, 0),
(2234, 186470, 571, 1, 1, 1684.830, -3253.790, 73.260, -0.384, 0, 0, 0, 1, 3600, 100, 1, 0),
(2235, 186470, 571, 1, 1, 1535.760, -3217.780, 68.963, 1.047, 0, 0, 0, 1, 3600, 100, 1, 0),
(2236, 186470, 571, 1, 1, 1499.840, -3257.440, 75.440, 2.478, 0, 0, 0, 1, 3600, 100, 1, 0),
(2237, 186470, 571, 1, 1, 1482.240, -3322.380, 65.453, 3.089, 0, 0, 0, 1, 3600, 100, 1, 0),
(2238, 186470, 571, 1, 1, 1537.970, -3331.400, 57.175, 1.815, 0, 0, 0, 1, 3600, 100, 1, 0),
(2239, 186470, 571, 1, 1, 1484.950, -3531.710, 61.530, -2.286, 0, 0, 0, 1, 3600, 100, 1, 0),
(2240, 186470, 571, 1, 1, 1547.030, -3416.830, 60.348, 2.775, 0, 0, 0, 1, 3600, 100, 1, 0),
(2241, 186470, 571, 1, 1, 1507.800, -3529.110, 57.738, -1.798, 0, 0, 0, 1, 3600, 100, 1, 0),
(2242, 186470, 571, 1, 1, 1527.030, -3513.650, 57.942, -0.750, 0, 0, 0, 1, 3600, 100, 1, 0),
(2243, 186470, 571, 1, 1, 1630.480, -3445.490, 77.096, 2.967, 0, 0, 0, 1, 3600, 100, 1, 0),
(2244, 186470, 571, 1, 1, 1662.810, -3421.720, 79.067, 1.606, 0, 0, 0, 1, 3600, 100, 1, 0),
(2245, 186470, 571, 1, 1, 1656.060, -3583.050, 107.724, -1.187, 0, 0, 0, 1, 3600, 100, 1, 0),
(2246, 186470, 571, 1, 1, 1608.940, -3426.620, 74.697, -2.443, 0, 0, 0, 1, 3600, 100, 1, 0),
(2247, 186470, 571, 1, 1, 1649.800, -3377.700, 80.671, -0.122, 0, 0, 0, 1, 3600, 100, 1, 0),
(2248, 186470, 571, 1, 1, 1611.790, -3355.360, 77.236, -1.257, 0, 0, 0, 1, 3600, 100, 1, 0);

DELETE FROM `gameobject_loot_template` WHERE `entry` IN('186467', '186466');
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES
('186467', '33187', '-100'),
('186466', '33187', '-100');

UPDATE `creature` SET `spawntimesecs` = '120' WHERE `id` = '23974';

-- Electro-Shock Goodness!
DELETE FROM `spell_script_names` WHERE `spell_id` = '35686';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('35686', 'spell_q10411_electro_shock');

-- Sniffing Out the Perpetrator
DELETE FROM `quest_template_addon` WHERE `Id` = '12855';
INSERT INTO `quest_template_addon` (`Id`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGoCount2`, `Comment`) VALUES ('12855', '29695', '-1', '1', 'Raufen - Sniffing Out the Perpetrator');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='1') AND (`SourceGroup`='29695') AND (`SourceEntry`='40971') AND (`SourceId`='0') AND (`ElseGroup`='1') AND (`ConditionTypeOrReference`='28') AND (`ConditionTarget`='0') AND (`ConditionValue1`='12855') AND (`ConditionValue2`='0') AND (`ConditionValue3`='0');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES ('1', '29695', '40971', '0', '1', '28', '0', '12855', '0', '0', '0', '0', '0', '', 'Raufen - Tracker Thulin drops Brann\'s Communicator');

-- Razorbeak Friends
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='2657');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '2657' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('2657', '90', '1', '9000', '9000', '8000', '18000', '11', '3147', '1', 'Raufen - Razorbeak Gryphon - Casts Rend Flesh');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('2657', '1', '8', '80782', '33', '43236', '7', 'Raufen - Razorbreak Gryphon - Give KC on spellhit');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('2657', '2', '8', '80782', '41', '2000', '1', 'Raufen - Razorbreak Gryphon despawn on spellhit');

-- Squirrely Clean
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='48457');

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '76309';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('48457', '76309', '0');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='48457') AND (`SourceEntry`='76309');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('18', '48457', '76309', '8', '28361', '1', 'Raufen - Forbidden rewarded quest for spellclick');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '48457', '76309', '9', '28361', 'Raufen - Require active quest for spellclick');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '48457' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES ('48457', '73', '11', '90102', '16', '7', 'Raufen - Squirrel - Set vehicle');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('48457', '1', '73', '11', '90103', '7', 'Raufen - Squirrel - enter vehicle');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('48457', '2', '73', '33', '48457', '7', 'Raufen - Squirrel - Give KC');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('48457', '3', '73', '41', '3500', '1', 'Raufen - Squirrel - Despawn');

-- Torching Sunfury Hold
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (19723,19724) AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(19723, 0, 0, 1, 8, 0, 100, 1, 34526, 0, 0, 0, 80, 1972300, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Invis BE Ballista - On Spellhit - Run Script'),
(19723, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 19723, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Invis BE Ballista - On Spellhit (Link) - Quest Credit'),
(19724, 0, 0, 1, 8, 0, 100, 1, 34526, 0, 0, 0, 80, 1972400, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Invis BE Tent - On Spellhit - Run Script'),
(19724, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 19724, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Invis BE Tent - On Spellhit (Link) - Quest Credit');

UPDATE `smart_scripts` SET `action_param2`='30000' WHERE (`entryorguid`='1972300') AND (`source_type`='9') AND (`id`='0') AND (`link`='0');
UPDATE `smart_scripts` SET `action_param2`='30000' WHERE (`entryorguid`='1972400') AND (`source_type`='9') AND (`id`='0') AND (`link`='0');

UPDATE `creature` SET `spawntimesecs` = '30' WHERE `id` IN(19723, 19724);

-- Laying Waste to the Unwanted
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN(19009, 21236, 21237, 18818);

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN(19009, 21236, 21237, 18818);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(18818, 0, 0, 1, 8, 0, 100, 0, 32979, 0, 60000, 60000, 11, 34386, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Invis Horde Siege Engine - East 02 - On Spellhit - Cast Create Hellfire Fire'),
(18818, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 18818, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Invis Horde Siege Engine - East 02 - On Spellhit - Quest Credit'),
(19009, 0, 0, 1, 8, 0, 100, 0, 32979, 0, 60000, 60000, 11, 34386, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Invis Horde Siege Engine - West - On Spellhit - Cast Create Hellfire Fire'),
(19009, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 19009, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Invis Horde Siege Engine - West - On Spellhit - Quest Credit'),
(21236, 0, 0, 1, 8, 0, 100, 0, 32979, 0, 60000, 60000, 11, 34386, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Invis Horde Siege Engine - West 02 - On Spellhit - Cast Create Hellfire Fire'),
(21236, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 21236, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Invis Horde Siege Engine - West 02 - On Spellhit - Quest Credit'),
(21237, 0, 0, 1, 8, 0, 100, 0, 32979, 0, 60000, 60000, 11, 34386, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Invis Horde Siege Engine - East - On Spellhit - Cast Create Hellfire Fire'),
(21237, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 33, 21237, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Invis Horde Siege Engine - East - On Spellhit - Quest Credit');

UPDATE `gameobject_template` SET `displayId`='299' WHERE (`entry`='183123');

-- A Perfect Costume
UPDATE `gameobject_template` SET `ScriptName`='go_tailors_table' WHERE (`entry`='206947');

UPDATE `creature_template` SET `ScriptName`='npc_thelaron_direneedle' WHERE (`entry`='48001');

-- John J. Keeshan spawned
DELETE FROM `creature` WHERE `id` = '48109';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('318102', '48109', '0', '1', '1', '33239', '0', '-7951.76', '-1926.72', '132.345', '1.16937', '300', '0', '0', '4906', '0', '0', '0');
-- Eitrigg spawned
DELETE FROM `creature` WHERE `id` = '48568';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('318302', '48568', '0', '1', '1', '36191', '0', '-7917.85', '-1868.56', '132.617', '2.63545', '300', '0', '0', '122820', '0', '0', '0');

-- A Growing Threat and Don't Stop Bereavin'
DELETE FROM `creature` WHERE `id` IN('37560', '37661', '37660');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(4410, 37560, 1, 1, 1, 0, 0, -3936.14, -1783.15, 91.7511, 2.09721, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4411, 37560, 1, 1, 1, 0, 0, -3840.41, -1855.18, 91.7917, 1.23662, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4412, 37560, 1, 1, 1, 0, 0, -3785.74, -1872.4, 94.0543, 4.69481, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4413, 37560, 1, 1, 1, 0, 0, -3878.62, -1936.13, 93.6677, 1.69916, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4414, 37560, 1, 1, 1, 0, 0, -4071.96, -1889.38, 93.6521, 3.90573, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4415, 37560, 1, 1, 1, 0, 0, -3878.56, -1704.17, 92.7044, 3.1037, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4416, 37560, 1, 1, 1, 0, 0, -3878.63, -1704.59, 92.6667, 2.89034, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4417, 37560, 1, 1, 1, 0, 0, -3846.63, -1491.4, 120.671, 4.6714, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4418, 37560, 1, 1, 1, 0, 0, -3877.78, -1589.29, 91.8898, 4.52336, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4419, 37560, 1, 1, 1, 0, 0, -3837.32, -1680.04, 93.3297, 0.46454, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4420, 37560, 1, 1, 1, 0, 0, -3751.69, -1723.64, 91.7917, 0.770559, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4421, 37560, 1, 1, 1, 0, 0, -3756.07, -1750.09, 93.3649, 3.67163, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4422, 37560, 1, 1, 1, 0, 0, -3768.19, -1913.56, 93.163, 4.92703, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4423, 37560, 1, 1, 1, 0, 0, -3739.89, -1946.62, 93.6489, 3.76471, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4424, 37660, 1, 1, 1, 0, 0, -3892.76, -1788.26, 93.2626, 4.18403, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4425, 37660, 1, 1, 1, 0, 0, -3884.82, -1874.39, 93.3346, 3.21193, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4426, 37660, 1, 1, 1, 0, 0, -3957.12, -1806.91, 92.9089, 2.67971, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4427, 37660, 1, 1, 1, 0, 0, -4001.47, -1817.3, 92.5469, 0.0390009, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4428, 37660, 1, 1, 1, 0, 0, -4076.69, -1814.1, 93.4594, 1.66352, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4429, 37660, 1, 1, 1, 0, 0, -4026, -1876.18, 91.7917, 2.46265, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4430, 37660, 1, 1, 1, 0, 0, -3951.38, -1750.86, 93.7917, 0.355499, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4431, 37660, 1, 1, 1, 0, 0, -3867.69, -1657.2, 92.0441, 3.09076, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4432, 37660, 1, 1, 1, 0, 0, -3905.74, -1687.33, 93.9859, 5.5641, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4433, 37660, 1, 1, 1, 0, 0, -3945.97, -1676.97, 91.998, 4.74782, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4434, 37660, 1, 1, 1, 0, 0, -3848.67, -1462.43, 132.423, 4.46804, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4435, 37660, 1, 1, 1, 0, 0, -3838.42, -1467.63, 132.49, 4.18879, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4436, 37660, 1, 1, 1, 0, 0, -3819.95, -1555.68, 105.739, 5.25344, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4437, 37660, 1, 1, 1, 0, 0, -3787.13, -1650.27, 92.3969, 5.91222, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4438, 37660, 1, 1, 1, 0, 0, -3696.78, -1743.25, 91.7916, 6.24858, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4439, 37661, 1, 1, 1, 0, 0, -3845.59, -1719.95, 92.6232, 0.155538, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4440, 37661, 1, 1, 1, 0, 0, -3913.76, -1845.6, 92.0183, 3.79476, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4441, 37661, 1, 1, 1, 0, 0, -3988.68, -1856.62, 92.06, 4.47168, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4442, 37661, 1, 1, 1, 0, 0, -3969.24, -1838.09, 92.9054, 0.343717, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4443, 37661, 1, 1, 1, 0, 0, -4039.3, -1788.62, 93.4457, 0.92848, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4444, 37661, 1, 1, 1, 0, 0, -3961.4, -1707.28, 91.8555, 5.66766, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4445, 37661, 1, 1, 1, 0, 0, -3882.72, -1745.15, 91.7917, 1.55002, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4446, 37661, 1, 1, 1, 0, 0, -4011.85, -1735.91, 98.8524, 3.82883, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4447, 37661, 1, 1, 1, 0, 0, -4017.36, -1773.12, 96.8571, 1.02734, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4448, 37661, 1, 1, 1, 0, 0, -3898.97, -1646.18, 91.7917, 5.96946, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4449, 37661, 1, 1, 1, 0, 0, -3803.01, -1581.27, 93.1827, 0.474385, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4450, 37661, 1, 1, 1, 0, 0, -3759.37, -1586.44, 93.6255, 2.64931, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4451, 37661, 1, 1, 1, 0, 0, -3815.05, -1680.93, 92.2651, 3.59263, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(4452, 37661, 1, 1, 1, 0, 0, -3819.23, -1748.75, 93.7865, 3.76696, 120, 0, 0, 1, 0, 0, 0, 0, 0);

-- Ogre Abduction
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceEntry`='74415');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceEntry`='74415');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES ('13', '1', '74415', '0', '0', '31', '0', '3', '11443', '0', '0', '0', '0', '', '');

DELETE FROM `spell_script_names` WHERE `spell_id` = '74415';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('74415', 'spell_q25403_25344_capture_gordok_soul');

-- Naaru Technology
DELETE FROM `gameobject_questender` WHERE `quest` = '10243';
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES ('183770', '10243');

-- Return to Gremlock
UPDATE `creature_questender` SET `id`='1699' WHERE (`id`='1681') AND (`quest`='6392');

-- Into the Totem
UPDATE `creature_template` SET `exp`='3', `mindmg`='1000', `maxdmg`='2000', `attackpower`='600', `baseattacktime`='1800', `ScriptName`='npc_faceless_defiler' WHERE `entry` IN('42051', '41644');

DELETE FROM `creature_template_aura` WHERE `entry` = '42054';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('42054', '78368');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceEntry`='78523');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '78523', '31', '3', '42051', 'Raufen - target Faceless Defiler');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '78523', '1', '31', '3', '41644', 'Raufen - target Faceless Defiler');

-- Forces of Nature: Faerie Dragons
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN(5276, 5278);

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN(5276, 5278);
INSERT INTO `smart_scripts` (`entryorguid`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('5276', '1000', '1000', '11000', '15000', '11', '11981', '1', 'Raufen - cast Mana burn'),
('5278', '1000', '1000', '11000', '15000', '11', '11981', '1', 'Raufen - cast Mana burn');

INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('5276', '1', '8', '80989', '33', '43345', '7', 'Raufen - KC on spellhit'),
('5278', '1', '8', '80989', '33', '43345', '7', 'Raufen - KC on spellhit');

INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('5276', '2', '8', '80989', '41', '2000', '1', 'Raufen - despawn on spellhit'),
('5278', '2', '8', '80989', '41', '2000', '1', 'Raufen - despawn on spellhit');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '13' AND `SourceEntry` = '80989';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '80989', '31', '3', '5276', 'Raufen - target  Sprite Dragon');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '80989', '1', '31', '3', '5278', 'Raufen - target Sprite Darter');

-- Brew of the Month Club
DELETE FROM `creature_questender` WHERE `quest` = '12420';
INSERT INTO `creature_questender` (`id`, `quest`) VALUES ('27478', '12420');

-- Forces of Nature: Wisps
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` = '40079';

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '40079';
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('40079', '0', '8', '74738', '33', '40079', '7', 'Raufen - KC on spellhit');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('40079', '1', '8', '74738', '41', '2000', '1', 'Raufen - despawn on spellhit');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '13' AND `SourceEntry` = '74738';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '74738', '31', '3', '40079', 'Raufen - target Feralas Wisp');

-- Stasis Chambers of Bash'ir
DELETE FROM `gameobject_scripts` WHERE `id`=47301;
UPDATE `gameobject_template` SET `AIName`='SmartGameObjectAI' WHERE `entry`=185512;
DELETE FROM `smart_scripts` WHERE `entryorguid`=185512 AND `source_type`=1;
DELETE FROM `smart_scripts` WHERE `entryorguid`=18551200 AND `source_type`=9;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(185512,1,0,0,70,0,100,0,2,0,0,0,80,18551200,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Stasis Chamber Alpha - On Activate - Start Script'),
(18551200,9,0,0,0,0,100,0,5000,5000,0,0,12,22920,1,300000,0,1,0,8,0,0,0,3989.02,6071.37,266.41,3.72,'Script - After 5s - Summon Thuk the Defiant');

DELETE FROM `creature` WHERE `id` = '22919';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`) VALUES ('49047', '22919', '530', '1', '1', '0', '0', '3866.34', '5978.46', '292.009', '3.92699', '300', '0', '0', '6986', '0', '0', '0');

-- The Bear's Blessing
DELETE FROM `creature` WHERE `id` = '32997';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('188107', '32997', '1', '1', '1', '0', '0', '4849.3', '118.117', '52.4151', '1.61477', '120', '0', '0', '1', '0', '0', '0', '0', '0');

UPDATE `creature_template` SET `faction_A`='7', `faction_H`='7' WHERE (`entry`='32997');

DELETE FROM `creature_loot_template` WHERE `item` = '44886';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('32997', '44886', '-100');

-- Stunning Defeat at the Ring
UPDATE `smart_scripts` SET `action_type`='11', `action_param1`='43326', `action_param2`='0', `target_type`='1' WHERE (`entryorguid`='23931') AND (`source_type`='0') AND (`id`='5') AND (`link`='0');

-- Allies in Dalaran
UPDATE creature_template SET npcflag = npcflag | 2 WHERE entry = 32413;

-- Eggs for Dubra'Jin
UPDATE `gameobject_template` SET `flags`='0' WHERE (`entry`='194126');
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='194126') AND (`item`='44921');

-- The Rune of Command
DELETE FROM `smart_scripts` WHERE (`entryorguid`='23725') AND (`source_type`='0') AND (`id`='3') AND (`link`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('23725', '3', '8', '49859', '33', '24345', '7', 'Raufen - give KC on spellhit');

-- A New Home
DELETE FROM `gameobject` WHERE `id` = '195043';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('78984', '195043', '1', '1', '1', '4690.85', '695.5', '1.13273', '4.17134', '0', '0', '0', '1', '120', '255', '1');

DELETE FROM `gameobject` WHERE `id` IN('195044', '195045');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('400', '195044', '1', '1', '1', '4695.158', '695.156', '0.893', '4.09', '0', '0', '0.889557', '-0.456823', '-60', '0', '1', '0');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('401', '195045', '1', '1', '1', '4691.954', '698.776', '0.915', '4.077', '0', '0', '0.892661', '-0.450728', '-60', '0', '1', '0');

DELETE FROM `event_scripts` WHERE (`id`='21678');
INSERT INTO `event_scripts` (`id`, `command`, `datalong`) VALUES ('21678', '8', '34349');
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`) VALUES ('21678', '3', '9', '400', '20');
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`) VALUES ('21678', '3', '9', '401', '20');

-- War Supplies
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='33056');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='33056') AND (`source_type`='0') AND (`id`='0') AND (`link`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('33056', '8', '62624', '10000', '10000', '33', '33056', '7', 'Raufen - give KC on spellhit');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '13' AND `SourceEntry` = '62624';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('13', '1', '62624', '31', '3', '33056', 'Raufen - target bunny');

-- The Blessing of Zim'Torga and The Blessing of Zim'Rhuk
DELETE FROM `gameobject_questender` WHERE `quest` IN(12615, 12655);
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
('190602', '12615'),
('190657', '12655');

-- Set it Off! and A Short Fuse
DELETE FROM `gameobject_questender` WHERE `quest` IN(13388, 13389);
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES ('193400', '13388'),
('193195', '13389');

-- Sowing a Solution
DELETE FROM `creature_template_aura` WHERE (`entry`='37091') AND (`aura`='69885');
DELETE FROM `creature_template_aura` WHERE (`entry`='37091') AND (`aura`='71205');
DELETE FROM creature_aura WHERE aura = 71205 or aura = 69885;

UPDATE `creature_template` SET `ScriptName`='npc_deviate_creature' WHERE (`entry`='37090') OR (`entry`='37091');

-- Something That Doesn't Melt
DELETE FROM `gameobject` WHERE `id` = '188441';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES
(760, 188441, 571, 1, 1, 4572.980, 645.440, 94.590, -1.169, 0, 0, -0.551937, 0.833886, 120, 100, 1, 0),
(761, 188441, 571, 1, 1, 4607.060, 650.238, 99.332, 0.314, 0, 0, 0.156434, 0.987688, 120, 100, 1, 0),
(762, 188441, 571, 1, 1, 4751.070, 453.679, 126.705, 0.681, 0, 0, 0.333806, 0.942642, 120, 100, 1, 0),
(763, 188441, 571, 1, 1, 4458.160, 127.856, 89.453, -0.401, 0, 0, -0.199368, 0.979925, 120, 100, 1, 0),
(764, 188441, 571, 1, 1, 4673.730, 424.577, 112.654, -1.710, 0, 0, -0.754709, 0.656059, 120, 100, 1, 0),
(765, 188441, 571, 1, 1, 4682.300, 401.202, 113.090, 0.908, 0, 0, 0.438371, 0.898794, 120, 100, 1, 0),
(766, 188441, 571, 1, 1, 4481.180, 127.805, 88.988, -1.239, 0, 0, -0.580703, 0.814116, 120, 100, 1, 0),
(767, 188441, 571, 1, 1, 4633.890, 639.710, 104.126, -0.576, 0, 0, -0.284015, 0.95882, 120, 100, 1, 0),
(768, 188441, 571, 1, 1, 4599.750, 664.471, 97.977, -2.025, 0, 0, -0.848048, 0.52992, 120, 100, 1, 0),
(769, 188441, 571, 1, 1, 4599.190, 760.068, 93.875, -0.628, 0, 0, -0.309016, 0.951057, 120, 100, 1, 0),
(770, 188441, 571, 1, 1, 4603.350, 646.605, 99.394, -3.002, 0, 0, -0.997563, 0.0697646, 120, 100, 1, 0),
(771, 188441, 571, 1, 1, 4574.530, 739.394, 93.138, 0.052, 0, 0, 0.0261765, 0.999657, 120, 100, 1, 0),
(772, 188441, 571, 1, 1, 4626.840, 662.613, 101.606, 1.431, 0, 0, 0.656059, 0.75471, 120, 100, 1, 0),
(773, 188441, 571, 1, 1, 4617.780, 647.229, 100.198, -0.122, 0, 0, -0.0610485, 0.998135, 120, 100, 1, 0),
(774, 188441, 571, 1, 1, 4593.350, 741.484, 95.800, -2.548, 0, 0, -0.956305, 0.292372, 120, 100, 1, 0),
(775, 188441, 571, 1, 1, 4583.760, 661.299, 95.507, 2.007, 0, 0, 0.843392, 0.537299, 120, 100, 1, 0),
(776, 188441, 571, 1, 1, 4505.150, 59.091, 86.132, -1.204, 0, 0, -0.566406, 0.824126, 120, 100, 1, 0),
(777, 188441, 571, 1, 1, 4540.810, 232.438, 93.530, 2.705, 0, 0, 0.976296, 0.21644, 120, 100, 1, 0),
(778, 188441, 571, 1, 1, 4518.540, 226.870, 90.044, -1.309, 0, 0, -0.608761, 0.793354, 120, 100, 1, 0),
(779, 188441, 571, 1, 1, 4516.650, 214.938, 90.174, -1.518, 0, 0, -0.688354, 0.725374, 120, 100, 1, 0),
(780, 188441, 571, 1, 1, 4601.030, 262.573, 94.599, -2.688, 0, 0, -0.97437, 0.224951, 120, 100, 1, 0),
(781, 188441, 571, 1, 1, 4556.100, 231.293, 96.779, 0.454, 0, 0, 0.224951, 0.97437, 120, 100, 1, 0),
(782, 188441, 571, 1, 1, 4476.380, 92.487, 88.964, 2.321, 0, 0, 0.91706, 0.39875, 120, 100, 1, 0),
(783, 188441, 571, 1, 1, 4499.450, 108.052, 89.835, -2.286, 0, 0, -0.909961, 0.414694, 120, 100, 1, 0),
(784, 188441, 571, 1, 1, 4532.680, 221.227, 92.866, -0.942, 0, 0, -0.45399, 0.891007, 120, 100, 1, 0),
(785, 188441, 571, 1, 1, 4510.570, 76.819, 88.445, -2.426, 0, 0, -0.936671, 0.35021, 120, 100, 1, 0),
(786, 188441, 571, 1, 1, 4570.080, 246.232, 90.969, -1.414, 0, 0, -0.649447, 0.760406, 120, 100, 1, 0),
(787, 188441, 571, 1, 1, 4578.880, 274.382, 94.577, 1.257, 0, 0, 0.587785, 0.809017, 120, 100, 1, 0),
(788, 188441, 571, 1, 1, 4599.040, 285.083, 95.238, 0.419, 0, 0, 0.207912, 0.978148, 120, 100, 1, 0),
(789, 188441, 571, 1, 1, 4553.600, 249.401, 91.122, -2.426, 0, 0, -0.936671, 0.350211, 120, 100, 1, 0),
(790, 188441, 571, 1, 1, 4583.660, 232.163, 95.930, -1.553, 0, 0, -0.700909, 0.713251, 120, 100, 1, 0);

-- Galakrond and the Scourge
DELETE FROM `creature_questender` WHERE `quest` = '12497';
INSERT INTO `creature_questender` (`id`, `quest`) VALUES ('26949', '12497');
-- On Ruby Wings
DELETE FROM `creature_queststarter` WHERE `quest` = '12498';
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES ('26949', '12498');

-- Slim Pickings
UPDATE `creature_template` SET `faction_A`='35', `faction_H`='35', `unit_flags`='0', `AIName`='SmartAI' WHERE (`entry`='26809');

DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry`='26809') AND (`spell_id`='76309');
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('26809', '76309', '0');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='26809') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES ('26809', '73', '56', '36765', '1', '7', 'Raufen - give Sample Rock on spellclick');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `target_type`, `comment`) VALUES ('26809', '1', '73', '41', '1', 'Raufen - despawn on spellclick');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='26809') AND (`SourceEntry`='76309');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('18', '26809', '76309', '8', '12075', '1', 'Raufen - Forbidden rewarded quest');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '26809', '76309', '9', '12075', 'Raufen - required active quest');

DELETE FROM `creature_template_aura` WHERE `entry` = '26809';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES ('26809', '31261');

-- Leave Nothing to Chance
-- Lower Wintergarde Mine Shaft and Upper Wintergarde Mine Shaft
UPDATE `creature_template` SET `MovementType`=0,`flags_extra`=`flags_extra`|128 WHERE `entry`IN (27437,27436);
UPDATE `creature` SET `MovementType`=0,`spawndist`=0 WHERE `id` IN (27437,27436);

-- Wintergarde Mine Bomb SAI
SET @ENTRY := 27435;
SET @SPELL_EXPLOSION := 48742;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,1,0,100,1,14000,14000,0,0,11,@SPELL_EXPLOSION,2,0,0,0,0,1,0,0,0,0,0,0,0,"Wintergarde Mine Bomb - Out of Combat - Cast Wintergarde Mine Explosion"),
(@ENTRY,0,1,0,61,0,100,0,0,0,0,0,41,3000,0,0,0,0,0,1,0,0,0,0,0,0,0,"Wintergarde Mine Bomb - On Wintergarde Mine Explosion Cast - Forced Despawn");

-- Spawn missing Upper Wintergarde Mine Shaft
DELETE FROM `creature` WHERE `id`=27436 AND `guid`=42576;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(42576,27436,571,1,1,0,0,3899.86,-883.613,119.536,0.0636665,300,0,0,42,0,0,0,0,0);

-- Spellscriptname
DELETE FROM `spell_script_names` WHERE `spell_id`=@SPELL_EXPLOSION;
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(@SPELL_EXPLOSION,'spell_q12277_wintergarde_mine_explosion');

-- The conditions will make it works exactly like it should. Thanks a lot Josh.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=@SPELL_EXPLOSION;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,@SPELL_EXPLOSION,0,31,3,27437,0,0,'',"Wintergarde Mine Explosion - Lower Wintergarde Mine Shaft"), -- Effect 0 - SPELL_EFFECT_DUMMY
(13,1,@SPELL_EXPLOSION,1,31,3,27436,0,0,'',"Wintergarde Mine Explosion - Upper Wintergarde Mine Shaft"), -- Effect 0 - SPELL_EFFECT_DUMMY
(13,2,@SPELL_EXPLOSION,0,31,4,0,0,0,'',"Wintergarde Mine Explosion - Targets Players"),                          -- Effect 1 - SPELL_EFFECT_KNOCK_BACK
(13,4,@SPELL_EXPLOSION,0,31,5,188712,0,0,'',"Wintergarde Mine Explosion - Wintergarde Mine Cave In (2)");    -- Effect 2 - SPELL_EFFECT_ACTIVATE_OBJECT

UPDATE `gameobject_template` SET `displayId`='299' WHERE (`entry`='188711');

DELETE FROM `gameobject` WHERE `id` = '188711';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
('330', '188711', '571', '1', '1', '3903.78', '-882.829', '121.387', '-2.96704', '0', '0', '-0.996194', '0.0871655', '300', '0', '1'),
('331', '188711', '571', '1', '1', '3882.71', '-868.336', '111.043', '0', '0', '0', '0', '1', '300', '0', '1');

-- Get Them While They're Young
DELETE FROM `creature` WHERE `id` = '51681';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(2300, 51681, 1, 1, 1, 0, 0, 7576.55, -3906.76, 682.729, 4.64804, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2301, 51681, 1, 1, 1, 0, 0, 7600.97, -3989.12, 692.223, 0.224889, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2302, 51681, 1, 1, 1, 0, 0, 7767.24, -4309.91, 699.579, 4.6672, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2303, 51681, 1, 1, 1, 0, 0, 7544.79, -3882.29, 682.201, 4.74754, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2304, 51681, 1, 1, 1, 0, 0, 7503.65, -3872.4, 692.182, 3.91242, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2305, 51681, 1, 1, 1, 0, 0, 7640.12, -3786.09, 693.811, 4.36257, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2306, 51681, 1, 1, 1, 0, 0, 7661.13, -3818.42, 688.237, 4.92334, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2307, 51681, 1, 1, 1, 0, 0, 7636.1, -3788.62, 693.456, 5.18589, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2308, 51681, 1, 1, 1, 0, 0, 7839.44, -3797.67, 703.856, 3.2129, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2309, 51681, 1, 1, 1, 0, 0, 7911.23, -3736.9, 719.096, 5.65628, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2310, 51681, 1, 1, 1, 0, 0, 7995.59, -3791.83, 697.896, 1.38464, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2311, 51681, 1, 1, 1, 0, 0, 7990.94, -3790.33, 697.918, 5.87443, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2312, 51681, 1, 1, 1, 0, 0, 8025.46, -3820.29, 699.083, 1.60801, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2313, 51681, 1, 1, 1, 0, 0, 8111.22, -3839.02, 694.763, 5.57163, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2314, 51681, 1, 1, 1, 0, 0, 8078.03, -3801.53, 696.985, 4.01323, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2315, 51681, 1, 1, 1, 0, 0, 8030.07, -3827.34, 698.745, 0.433534, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2316, 51681, 1, 1, 1, 0, 0, 8115.07, -3836.96, 694.763, 1.74932, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2317, 51681, 1, 1, 1, 0, 0, 8064.96, -3805.24, 696.35, 4.88697, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2318, 51681, 1, 1, 1, 0, 0, 8161.05, -3757.62, 699.978, 3.73436, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2319, 51681, 1, 1, 1, 0, 0, 8157.55, -3759.12, 700.227, 1.58388, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2320, 51681, 1, 1, 1, 0, 0, 8203.65, -3843.23, 708.441, 1.1381, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2321, 51681, 1, 1, 1, 0, 0, 8202.63, -3840.23, 708.434, 1.53684, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2322, 51681, 1, 1, 1, 0, 0, 8093.42, -4007.34, 691.125, 0.161817, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2323, 51681, 1, 1, 1, 0, 0, 8026.52, -4157.56, 692.404, 1.79635, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2324, 51681, 1, 1, 1, 0, 0, 8026.56, -4196.35, 705.091, 3.12209, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2325, 51681, 1, 1, 1, 0, 0, 8024.38, -4198.25, 705.432, 4.89182, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2326, 51681, 1, 1, 1, 0, 0, 8029.69, -4132.81, 690.357, 5.4391, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2327, 51681, 1, 1, 1, 0, 0, 7981.86, -4204.66, 691.926, 4.64254, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2328, 51681, 1, 1, 1, 0, 0, 7969.41, -4260.37, 709.461, 3.38018, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2329, 51681, 1, 1, 1, 0, 0, 7957.65, -4115.61, 688.545, 1.44598, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2330, 51681, 1, 1, 1, 0, 0, 7965.62, -4101.04, 689.27, 3.89159, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2331, 51681, 1, 1, 1, 0, 0, 7995.05, -3984.2, 694.957, 3.05498, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2332, 51681, 1, 1, 1, 0, 0, 7999, -3984.24, 694.395, 0.507964, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2333, 51681, 1, 1, 1, 0, 0, 8093.94, -4000.82, 689.327, 0.115542, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2334, 51681, 1, 1, 1, 0, 0, 7995.25, -3923.55, 689.579, 4.98229, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2335, 51681, 1, 1, 1, 0, 0, 7915.9, -3844.52, 697.423, 1.43884, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2336, 51681, 1, 1, 1, 0, 0, 7899.18, -4049, 688.203, 3.27263, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2337, 51681, 1, 1, 1, 0, 0, 7909.29, -4174.75, 683.72, 4.50097, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2338, 51681, 1, 1, 1, 0, 0, 7886.19, -4281.85, 699.526, 5.97233, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2339, 51681, 1, 1, 1, 0, 0, 7834.64, -4015.66, 695.692, 4.47624, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2340, 51681, 1, 1, 1, 0, 0, 7832.35, -4017.55, 695.311, 0.29035, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2341, 51681, 1, 1, 1, 0, 0, 7832.02, -3969.55, 691.104, 3.80552, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2342, 51681, 1, 1, 1, 0, 0, 7852.48, -3930.92, 699.686, 1.88569, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2343, 51681, 1, 1, 1, 0, 0, 7842.55, -4272, 684.578, 1.98419, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2344, 51681, 1, 1, 1, 0, 0, 7838.14, -4272.28, 684.905, 3.23832, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2345, 51681, 1, 1, 1, 0, 0, 7726.04, -3886.46, 691.212, 2.49653, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2346, 51681, 1, 1, 1, 0, 0, 7729.81, -3880.41, 691.539, 0.426139, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2347, 51681, 1, 1, 1, 0, 0, 7680.89, -3923.33, 695.344, 1.06038, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2348, 51681, 1, 1, 1, 0, 0, 7702.11, -4207.5, 680.709, 5.13584, 120, 0, 0, 1, 0, 0, 0, 0, 0),
(2349, 51681, 1, 1, 1, 0, 0, 7726.32, -4272.35, 686.317, 1.97625, 120, 0, 0, 1, 0, 0, 0, 0, 0);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = '51681';
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`) VALUES ('51681', '97178', '10');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='18') AND (`SourceGroup`='51681') AND (`SourceEntry`='97178');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('18', '51681', '97178', '8', '29032', '1', 'Raufen - Forbidden rewarded quest');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('18', '51681', '97178', '9', '29032', 'Raufen - required active quest');

-- Reclusive Runemaster
SET @Dregmar := 27003;
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=@Dregmar;
UPDATE `creature_template` SET `AIName`= 'SmartAI' WHERE `entry`=@Dregmar;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@Dregmar AND `source_type`=0 AND `id` BETWEEN 0 AND 2;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@Dregmar*100 AND `source_type`=9 AND `id` BETWEEN 0 AND 8;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@Dregmar,0,0,0,4,0,100,1,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Dregmar Runebrand - on aggro - yell text 0'),
(@Dregmar,0,1,0,2,0,100,1,0,50,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Dregmar Runebrand - at 50% HP - yell text 1'),
(@Dregmar,0,2,0,2,0,100,0,0,20,0,0,80,@Dregmar*100,2,0,0,0,0,1,0,0,0,0,0,0,0, 'Dregmar Runebrand - at 20% HP - run script'),
(@Dregmar*100,9,0,0,0,0,100,0,0,0,0,0,23,1,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Dregmar Runebrand - set phase 1'),
(@Dregmar*100,9,1,0,0,0,100,0,0,0,0,0,24,1,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Dregmar Runebrand - evade'),
(@Dregmar*100,9,2,0,0,0,100,0,0,0,0,0,21,0,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Dregmar Runebrand - Stop combat'),
(@Dregmar*100,9,3,0,0,0,100,0,0,0,0,0,18,33346,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Dregmar Runebrand - unitflags OutOfCombat'),
(@Dregmar*100,9,4,0,0,0,100,0,0,0,0,0,75,48325,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Dregmar Runebrand - apply aura RUNE SHIELD'),
(@Dregmar*100,9,5,0,0,0,100,0,0,0,0,0,1,2,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Dregmar Runebrand - yell text 2'),
(@Dregmar*100,9,6,0,0,0,100,0,0,14000,0,0,11,48028,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Dregmar Runebrand - Complete quest on player range'),
(@Dregmar*100,9,7,0,0,0,100,0,0,14000,0,0,19,514,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Dregmar Runebrand - unitflags reseted'),
(@Dregmar*100,9,8,0,0,0,100,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Dregmar Runebrand - force despawn');

-- creature_text
DELETE FROM `creature_ai_texts` WHERE `entry` BETWEEN -894 AND -892;
DELETE FROM `creature_text` WHERE `entry`=@Dregmar AND `groupid` BETWEEN 0 AND 2;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@Dregmar,0,0, 'I know why you''ve come - one of those foolish Magnataur on the plains meddled and managed to get the dragons involved. Do you enjoy serving them like a dog?',14,0,100,0,0,0, 'Dregmar Runebrand - yell'),
(@Dregmar,1,0, 'You seek their leader... little thing, you wage war against the clans of Grom''thar the Thunderbringer himself. Don''t be so eager to rush to your death.',14,0,100,0,0,0, 'Dregmar Runebrand yell'),
(@Dregmar,2,0, 'Hah! So be it. Blow the horn of a magnataur leader at the ring of torches south of the Azure Dragonshrine. Make peace with your gods... Grom''thar will come.',14,0,100,0,0,0, 'Dregmar Runebrand yell');

-- The Horrors of Pollution
DELETE FROM `creature_questender` WHERE `quest` = '10413';
INSERT INTO `creature_questender` (`id`, `quest`) VALUES ('20449', '10413');

-- The Multiphase Survey
UPDATE creature SET spawndist = 0 WHERE id = 25882;

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='25882');
UPDATE `conditions` SET `Comment`='Raufen - target Multiphase Disturbance' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='46281');

DELETE FROM `smart_scripts` WHERE `entryorguid` = '25882' AND source_type = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('25882', '8', '46281', '33', '25882', '7', 'Raufen - KC on spellhit');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('25882', '1', '8', '46281', '41', '2000', '1', 'Raufen - despawn on spellhit');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('25882', '2', '11', '11', '46804', '1', 'Raufen - Multiphase Disturbance cast Dark Fire Shield State');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES ('25882', '3', '11', '11', '46272', '1', 'Raufen - Multiphase Disturbance cast Oshu\'gun Cloud Invisibility');

--  Destroying the Altars
DELETE FROM `creature` WHERE `id` = '30746';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('121173', '30746', '571', '1', '1', '7971', '0', '6468.32', '3077.83', '657.593', '4.88851', '300', '0', '0', '12600', '11982', '2', '0', '0', '0');

-- Whelps of the Wyrmcult
DELETE FROM `disables` WHERE (`sourceType`='0') AND (`entry`='38177');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='38177');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES ('17', '0', '38177', '0', '0', '31', '1', '3', '21387', '0', '0', '0', '0', '', 'Raufen - target Wyrmcult Blackwhelp');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='21387');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '21387';
DELETE FROM `smart_scripts` WHERE `source_type` = '9' AND `entryorguid` = '2138700';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(21387, 0, 0, 1, 54, 0, 100, 1, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - On spawn - Disable combat movement'),
(21387, 0, 1, 0, 61, 0, 100, 1, 0, 0, 0, 0, 22, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - Linked with previous event - Set phase 0'),
(21387, 0, 2, 0, 7, 0, 100, 0, 0, 0, 0, 0, 22, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - On Evade - Set phase 0'),
(21387, 0, 3, 0, 9, 1, 100, 0, 0, 5, 0, 0, 21, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - On In Range /0-5/ - Allow combat movement'),
(21387, 0, 4, 0, 9, 1, 100, 0, 5, 15, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - On In Range /5-15/ - Disable combat movement'),
(21387, 0, 5, 0, 9, 1, 100, 0, 35, 80, 0, 0, 21, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - On In Range /35-80/ - Allow combat movement'),
(21387, 0, 6, 7, 3, 1, 100, 1, 0, 7, 0, 0, 21, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - On mana pct below 7% - Allow combat movement'),
(21387, 0, 7, 0, 61, 1, 100, 0, 0, 0, 0, 0, 23, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - Linked with previous event - Increment phase by 1'),
(21387, 0, 8, 0, 3, 2, 100, 1, 7, 100, 100, 100, 23, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - On mana pct above 7% - Decrement phase by 1'),
(21387, 0, 9, 10, 4, 0, 100, 1, 0, 0, 0, 0, 11, 19816, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - On aggro - Cast Fireball'),
(21387, 0, 10, 0, 61, 0, 100, 0, 0, 0, 0, 0, 23, 1, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - Linked with previous event - Increment phase by 1'),
(21387, 0, 11, 0, 5, 1, 100, 0, 0, 40, 3500, 5200, 11, 19816, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - In range - Cast Fire Ball'),
(21387, 0, 12, 0, 8, 0, 100, 1, 38177, 0, 0, 0, 80, 2138700, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - On spellhit by net - Start actionlist'),
(2138700, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 90, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - Action 1 - SET UNIT FIELD BYTES 1'),
(2138700, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 18, 663552, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - Action 2 - Set unit flags'),
(2138700, 9, 2, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 11, 38178, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - Action 3 - Cast credit spell to invoker'),
(2138700, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 47, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - Action 4 - Set unseen'),
(2138700, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 19, 663552, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - Action 5 - Remove unit flags'),
(2138700, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 91, 7, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - Action 6 - Remove unit field bytes 1'),
(2138700, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 41, 100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Wyrmcult Blackwhelp - Action 7 - Despawn after 100 ms');

-- The Archmage's Staff
UPDATE `gameobject_template` SET `displayId`='299' WHERE (`entry`='184143');
