DELETE FROM `creature_template` WHERE `entry` IN (32520,45006,45042,51065,45005,51060,43718);
INSERT INTO `creature_template` (`entry`,`difficulty_entry_1`,`difficulty_entry_2`,`difficulty_entry_3`,`KillCredit1`,`KillCredit2`,`modelid1`,`modelid2`,`modelid3`,`modelid4`,`name`,`subname`,`IconName`,`gossip_menu_id`,`minlevel`,`maxlevel`,`exp`,`faction`,`npcflag`,`speed_walk`,`speed_run`,`scale`,`rank`,`dmgschool`,`DamageModifier`,`baseattacktime`,`rangeattacktime`,`unit_class`,`unit_flags`,`unit_flags2`,`dynamicflags`,`family`,`trainer_type`,`trainer_class`,`trainer_race`,`type`,`type_flags`,`lootid`,`pickpocketloot`,`skinloot`,`resistance1`,`resistance2`,`resistance3`,`resistance4`,`resistance5`,`resistance6`,`spell1`,`spell2`,`spell3`,`spell4`,`spell5`,`spell6`,`spell7`,`spell8`,`PetSpellDataId`,`VehicleId`,`mingold`,`maxgold`,`AIName`,`MovementType`,`InhabitType`,`HoverHeight`,`HealthModifier`,`ManaModifier`,`ArmorModifier`,`RacialLeader`,`questItem1`,`questItem2`,`questItem3`,`questItem4`,`questItem5`,`questItem6`,`movementId`,`RegenHealth`,`mechanic_immune_mask`,`flags_extra`,`ScriptName`,`VerifiedBuild`) VALUES
(32520,0,0,0,0,0,16480,21342,0,0,"Totally Generic Bunny All Phase\)","","",0,60,60,1,35,0,1,1.14286,1,0,0,1,2000,2000,1,33554688,2048,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0x80000080,"",15595),
(43718,0,0,0,0,0,20570,11686,0,0,"Generic Trigger LAB (Gigantic AOI\)","","",0,60,60,0,35,0,1,1.14286,1,0,0,1,2000,0,1,33554688,2048,0,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,4,1,1.35,1,1,0,0,0,0,0,0,0,0,1,0,0x80000080,"",1),
(45005,0,0,0,0,0,17699,0,0,0,"Wyvern","","vehichleCursor",0,81,81,3,2167,16777216,1,1.14286,1,0,0,1,2000,2000,1,0,2048,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,3,1,1,1,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"",16048),
(45006,0,0,0,0,0,35825,0,0,0,"Aggra","","",0,82,82,3,2256,0,1,1.14286,1,1,0,7.5,2000,0,2,0,2048,0,0,0,0,0,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,1,1,3,10,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"",1),
(45042,0,0,0,0,0,35571,0,0,0,"Thrall","","",0,88,88,3,2167,2,1,0.992063,1,1,0,7.5,2000,0,2,33536,34816,0,0,0,0,0,7,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,1,1,1200,250,1,0,0,0,0,0,0,0,0,1,0,0x00000040,"",1),
(51060,0,0,0,0,0,36054,0,0,0,"Farseer Nobundo","Earthen Ring","",0,88,88,3,2167,0,1,1,1,1,0,7.5,2000,0,2,33536,2048,0,0,0,0,0,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,1,1,200,100,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"",1),
(51065,0,0,0,0,0,35963,0,0,0,"Muln Earthfury","","",0,88,88,3,2167,0,1,1.14286,1,1,0,7.5,2000,0,2,33536,2048,0,0,0,0,0,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"",0,1,1,200,100,1,0,0,0,0,0,0,0,0,1,0,0x00000000,"",1);

DELETE FROM `creature` WHERE `map` = 730;
SET @GUID = (SELECT MAX(guid) FROM `creature`);
INSERT INTO creature (guid, id, map, spawnMask, phaseMask, modelid, equipment_id, position_x, position_y, position_z, orientation, spawntimesecs, spawndist, currentwaypoint, curhealth, curmana, MovementType, npcflag, unit_flags, dynamicflags) VALUES
(@GUID + 1, 32520, 730, 1, 1, 11686, 2, 533.118, 844.262, 36.240, 0.000, 5000, 0, 0, 4979, 730, 0, 0, 0, 0),
(@GUID + 2, 43718, 730, 1, 1, 0, 1, 896.398, 787.035, 6.134, 0.000, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 3, 43718, 730, 1, 1, 0, 1, 898.788, 784.769, -255.762, 0.000, 7200, 0, 0, 1, 0, 0, 0, 0, 0),
(@GUID + 4, 45005, 730, 1, 1, 17699, 2, 833.590, 1052.810, -7.750, 0.000, 5000, 0, 0, 37187, 730, 0, 0, 0, 0),
(@GUID + 5, 45006, 730, 1, 1, 35825, 2, 836.573, 1054.900, -8.029, 0.524, 5000, 0, 0, 134037, 83380, 0, 0, 0, 0),
(@GUID + 6, 45042, 730, 1, 1, 35571, 2, 852.306, 1038.920, -5.314, 4.887, 5000, 0, 0, 103070400, 2367500, 0, 0, 0, 0),
(@GUID + 7, 51060, 730, 1, 1, 36054, 2, 822.448, 653.031, -8.585, 1.396, 5000, 0, 0, 17178400, 947000, 0, 0, 0, 0),
(@GUID + 8, 51065, 730, 1, 1, 35963, 2, 801.481, 537.939, 81.325, 1.204, 5000, 0, 0, 17178400, 947000, 0, 0, 0, 0);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (45004,45005,45024);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES 
(45005, 84071, 1, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 45005;
INSERT INTO `conditions` (SourceTypeOrReferenceId,SourceGroup,SourceEntry,SourceId,ElseGroup,ConditionTypeOrReference,ConditionTarget,ConditionValue1,ConditionValue2,ConditionValue3,NegativeCondition,ErrorTextId,ScriptName,Comment) VALUES
(18, 45005, 84071, 0, 0, 8, 0, 27203, 0, 0, 0, 0, '', 'npc_spellclick_spells-QuestMustBeRewarded'),
(18, 45005, 84071, 0, 0, 28, 0, 27123, 0, 0, 0, 0, '', 'npc_spellclick_spells-QuestMustBeCompleted');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (84364,84365);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `ConditionTarget`, `SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13, 0, 1, 84364, 0, 31, 3, 43718, 0, 0, '', ''),
(13, 0, 1, 84365, 0, 31, 3, 43718, 0, 0, '', '');

DELETE FROM `spell_target_position` WHERE `id` = 84073;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`) VALUES 
(84073, 1, 646, 1040.91, 544.689, 681.86, 3.97935);

DELETE FROM `vehicle_template_accessory` WHERE `entry` = 45004;

DELETE FROM `waypoint_spline_data` WHERE `c_entry` IN (45004,45024);
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(45004, 1, 1, 770.34, 949.726, 34.8637),
(45004, 1, 2, 792.222, 737.495, 34.8637),
(45004, 1, 3, 920.221, 698.87, 3.86366),
(45004, 1, 4, 985.457, 788.34, -31.0252),
(45004, 1, 5, 937.471, 883.339, -39.7197),
(45004, 1, 6, 835.682, 853.524, -54.1363),
(45004, 1, 7, 842.057, 757.833, -80.2752),
(45004, 1, 8, 948.002, 751.8, -107.581),
(45004, 1, 9, 947.352, 798.976, -147.995),
(45004, 1, 10, 893.021, 788.55, -245.521),
(45024, 1, 1, 1109.14, 649.396, 413.65),
(45024, 1, 2, 954.589, 657.99, 289.706),
(45024, 1, 3, 875.491, 621.337, 191.761),
(45024, 1, 4, 837.281, 565.34, 122.955),
(45024, 1, 5, 820.571, 487.705, 39.7609),
(45024, 1, 6, 903.094, 501.446, -36.7289),
(45024, 1, 7, 935.057, 506.95, -48.1708);

UPDATE creature_template SET ScriptName = "npc_maelstorm_first_wyvern_qdre", VehicleId = 1071, InhabitType = 4 WHERE entry = 45004;
UPDATE creature_template SET ScriptName = "npc_maelstorm_second_wyvern_qdre", VehicleId = 1073, InhabitType = 4 WHERE entry = 45024;
UPDATE creature_template SET ScriptName = "npc_maelstorm_first_aggra_qdre" WHERE entry = 45028;
UPDATE creature_template SET ScriptName = "npc_maelstorm_second_aggra_qdre" WHERE entry = 45027;

DELETE FROM `creature_template_bytes` WHERE `entry` IN (45004,45024);
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`)VALUES
(45004, 0, 50331648),
(45024, 0, 50331648);

DELETE FROM `spell_script_names` WHERE `spell_id` = 84073;

DELETE FROM `creature_text` WHERE `entry` IN (45027,45028);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(45027, 0, 0, 'You made it!  Good!', 12, 0, 100, 4, 0, 22610, 'Aggra'),
(45027, 1, 0, 'This is the Temple of Earth.  It''s the most important structure in Deepholm.', 12, 0, 100, 0, 0, 22611, 'Aggra'),
(45027, 2, 0, 'There was once a Titan-made stone inside.  It was known as the World Pillar.  The name was literal.  It bore the weight of all the elemental and magnetic forces in Deepholm.', 12, 0, 100, 0, 0, 22612, 'Aggra'),
(45027, 3, 0, 'It was shattered when Deathwing broke through the dome above and created the rift between the two worlds.  All of Deepholm is going to collapse into Azeroth if we do not put the World Pillar back together.', 12, 0, 100, 0, 0, 22613, 'Aggra'),
(45027, 4, 0, 'The first fragment was going to be delivered to us by a Horde gunship known as the Storm''s Fury.  It never made it here.', 12, 0, 100, 0, 0, 22614, 'Aggra'),
(45027, 5, 0, 'We''ve taken control of the temple and we''re containing as much of the damage as we can.  Go inside and speak to Maruut; he''s in charge.', 12, 0, 100, 0, 0, 22615, 'Aggra'),
(45027, 6, 0, 'We are all counting on you.', 12, 0, 100, 0, 0, 22616, 'Aggra'),
(45028, 0, 0, 'I hope you have a strong stomach.  Travelling through the breach is not for the weak.', 12, 0, 100, 0, 0, 22606, 'Aggra'),
(45028, 1, 0, 'We''re at the center of the Maelstrom, the rift between Deepholm and our world.  Watch as it threatens to tear our world apart!', 12, 0, 100, 0, 0, 22607, 'Aggra'),
(45028, 2, 0, 'Let us hope Thrall and the others can contain it while you''re inside.', 12, 0, 100, 0, 0, 22608, 'Aggra'),
(45028, 3, 0, 'This is it!  Brace yourself!', 14, 0, 100, 0, 0, 22609, 'Aggra');
