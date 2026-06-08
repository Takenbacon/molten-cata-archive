-- [SQL] [Gackt's report] [1] Quests - The Battle For Crusaders' Pinnacle scripted
SET @NPC_BLESSED_BANNER     := 30891; -- Blessed Banner of the Crusade
SET @NPC_CRUSADER_DALFORS   := 31003; -- Crusader Lord Dalfors
SET @NPC_BATTLE_PRIEST      := 30919; -- Argent Battle-priest
SET @NPC_MASON              := 30900; -- Argent Mason
SET @NPC_TORCH_DUMMY        := 31004; -- (Wave 0) Torch Dummy
SET @NPC_LK                 := 31013; -- The Lich King
SET @NPC_CAPTAIN            := 30986;
SET @NPC_DRUDGE             := 30984;
SET @NPC_PLAGEBRINGER       := 30987;
SET @NPC_HALOF              := 30989;
SET @NPC_TIRION_FORDRING    := 30677;
SET @SPELL_ITEM_BANNER      := 58013; -- Plant Blessed Banner
SET @SPELL_TORCH            := 58121;
SET @SPELL_TORCH_EFFECT     := 58125;
SET @EVENT_SCRIPT           := 20082;
SET @CGUID                  := 142488; -- need 147
DELETE FROM `spell_target_position` WHERE `id`=@SPELL_ITEM_BANNER;
INSERT INTO `spell_target_position` (`id`,`target_map`,`target_position_x`,`target_position_y`,`target_position_z`,`target_orientation`) VALUES
(@SPELL_ITEM_BANNER,571,6418.42,422.97,511.11,0);
UPDATE `creature_template` SET `faction_A`=2140,`faction_H`=2140,`ScriptName`='npc_blessed_banner' WHERE `entry`=@NPC_BLESSED_BANNER;
UPDATE `creature_template` SET `faction_A`=2131,`faction_H`=2131,`AIName`='SmartAI',`unit_flags`=32768 WHERE `entry`=@NPC_CRUSADER_DALFORS;
UPDATE `creature_template` SET `faction_A`=2131,`faction_H`=2131,`AIName`='SmartAI',`unit_flags`=32768 WHERE `entry`=@NPC_BATTLE_PRIEST;
UPDATE `creature_template` SET `faction_A`=2070,`faction_H`=2070,`unit_flags`=32768,`AIName`='SmartAI' WHERE `entry`=@NPC_MASON;
UPDATE `creature_template` SET `unit_flags`=33554432,`InhabitType`=4,`AIName`='SmartAI',`flags_extra`=128 WHERE `entry`=@NPC_TORCH_DUMMY;
UPDATE `creature_template` SET `unit_flags`=33554432,`flags_extra`=128 WHERE `entry`=@NPC_LK;
UPDATE `creature_template` SET `faction_A`=2068,`faction_H`=2068,`unit_flags`=32768,`AIName`='SmartAI' WHERE `entry`=@NPC_CAPTAIN;
UPDATE `creature_template` SET `faction_A`=2068,`faction_H`=2068,`unit_flags`=32768,`AIName`='SmartAI' WHERE `entry`=@NPC_DRUDGE;
UPDATE `creature_template` SET `faction_A`=2068,`faction_H`=2068,`unit_flags`=32768,`AIName`='SmartAI' WHERE `entry`=@NPC_PLAGEBRINGER;
UPDATE `creature_template` SET `faction_A`=2068,`faction_H`=2068,`unit_flags`=32768 WHERE `entry`=@NPC_HALOF;
DELETE FROM `creature_template_aura` WHERE `entry` IN (@NPC_BLESSED_BANNER,@NPC_CRUSADER_DALFORS,@NPC_BATTLE_PRIEST,@NPC_MASON,@NPC_TIRION_FORDRING);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@NPC_BLESSED_BANNER,58026), -- Blessing of the Crusade
(@NPC_CRUSADER_DALFORS,58110), -- Threat Pulse
(@NPC_BATTLE_PRIEST,58110); -- Threat Pulse
DELETE FROM `creature_template_mount` WHERE `entry` IN (@NPC_BLESSED_BANNER,@NPC_CRUSADER_DALFORS,@NPC_BATTLE_PRIEST,@NPC_MASON,@NPC_TIRION_FORDRING);
INSERT INTO `creature_template_mount` (`entry`, `mount`) VALUES
(@NPC_CRUSADER_DALFORS,2786),
(@NPC_TIRION_FORDRING,2325); -- Mount for Highlord Tirion Fordring in Argent Vanguard after "the last line of defense"
DELETE FROM `creature_equip_template` WHERE `entry` IN (@NPC_CRUSADER_DALFORS,@NPC_BATTLE_PRIEST,@NPC_MASON);
INSERT INTO `creature_equip_template` (`entry`,`itemEntry1`,`itemEntry2`,`itemEntry3`) VALUES
(@NPC_CRUSADER_DALFORS,39290,40596,0),
(@NPC_BATTLE_PRIEST,42544,42543,0),
(@NPC_MASON,1906,2081,0);
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_BLESSED_BANNER,@NPC_CRUSADER_DALFORS,@NPC_LK);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@NPC_BLESSED_BANNER,0,0,'The Blessed Banner of the Crusade has been planted.\n Defend the banner from all attackers!',41,0,100,0,0,0,'Blessed Banner of the Crusade'),
(@NPC_CRUSADER_DALFORS,0,0,'BY THE LIGHT! Those damned monsters! Look at what they''ve done to our people!',12,0,100,5,0,0,'Crusader Lord Dalfors'),
(@NPC_CRUSADER_DALFORS,1,0,'Burn it down, boys. Burn it all down.',12,0,100,1,0,0,'Crusader Lord Dalfors'),
(@NPC_CRUSADER_DALFORS,2,0,'Let ''em come. They''ll pay for what they''ve done!',12,0,100,1,0,0,'Crusader Lord Dalfors'),
(@NPC_CRUSADER_DALFORS,3,0,'We''ve done it, lads! We''ve taken the pinnacle from the Scourge! Report to Father Gustav at once and tell him the good news! We''re gonna get to buildin'' and settin'' up! Go!',14,0,100,71,0,0,'Crusader Lord Dalfors'),
(@NPC_LK,0,0,'Leave no survivors!',14,0,100,0,0,14793,'The Lich King'),
(@NPC_LK,1,0,'Cower before my terrible creations!',14,0,100,0,0,14800,'The Lich King'),
(@NPC_LK,2,0,'Feast my children! Feast upon the flesh of the living!',14,0,100,0,0,14801,'The Lich King'),
(@NPC_LK,3,0,'Lay down your arms and surrender your souls!',14,0,100,0,0,14802,'The Lich King');
DELETE FROM `event_scripts` WHERE `id`=@EVENT_SCRIPT;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `x`, `y`, `z`, `o`) VALUES
(@EVENT_SCRIPT,0,10,@NPC_BLESSED_BANNER,360000,6418.422,422.9706,511.1964,5.8119);
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`=13 AND `SourceEntry`=@SPELL_TORCH) OR (`SourceTypeOrReferenceId`=17 AND `SourceEntry`=@SPELL_ITEM_BANNER);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,@SPELL_TORCH,0,31,3,@NPC_TORCH_DUMMY,0,0,'','Spell Torch targets Torch Dummy');
-- (17,0,@SPELL_ITEM_BANNER,0,29,@NPC_BLESSED_BANNER,10,0,0,'','Cast Plant Blessed Banner if no banner is already spawned');
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN (@NPC_CRUSADER_DALFORS,@NPC_BATTLE_PRIEST,@NPC_CAPTAIN,@NPC_DRUDGE,@NPC_PLAGEBRINGER,@NPC_TORCH_DUMMY,@NPC_MASON);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (@NPC_CRUSADER_DALFORS,@NPC_BATTLE_PRIEST,@NPC_CAPTAIN,@NPC_DRUDGE,@NPC_PLAGEBRINGER,@NPC_TORCH_DUMMY,@NPC_MASON);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@NPC_TORCH_DUMMY,0,0,0,8,0,100,0,@SPELL_TORCH,0,0,0,11,@SPELL_TORCH_EFFECT,0,0,0,0,0,1,0,0,0,0,0,0,0,'On spellhit - Cast Torch Visual'),
(@NPC_MASON,0,0,0,38,0,100,0,1,1,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0,'On data - Set phase 1'),
(@NPC_MASON,0,1,0,60,1,100,0,0,10000,10000,20000,11,@SPELL_TORCH,0,0,0,0,0,1,0,0,0,0,0,0,0,'On update - Cast spell Torch'),
-- Crusader Lord Dalfors
(@NPC_CRUSADER_DALFORS,0,0,0,2,0,100,1,0,50,0,0,11,58053,0,0,0,0,0,1,0,0,0,0,0,0,0,'Cast Holy Light at 50% HP'),
(@NPC_CRUSADER_DALFORS,0,1,0,0,0,100,0,5000,8000,23000,29000,11,37554,0,0,0,0,0,2,0,0,0,0,0,0,0,'Cast Shield'),
-- Argent Battle-priest
(@NPC_BATTLE_PRIEST,0,0,0,1,0,100,0,500,1000,600000,600000,11,58054,0,0,0,0,0,1,0,0,0,0,0,0,0,'Cast Blessing of Kings on Spawn'),
(@NPC_BATTLE_PRIEST,0,1,0,2,0,100,1,0,50,0,0,11,58053,0,0,0,0,0,1,0,0,0,0,0,0,0,'Cast Holy Light at 50% HP'),
(@NPC_BATTLE_PRIEST,0,2,0,14,0,100,0,50000,10,20000,30000,11,58053,0,0,0,0,0,7,0,0,0,0,0,0,0,'Cast Holy Light on Friendlies'),
-- Reanimated Captain
(@NPC_CAPTAIN,0,0,0,4,0,100,1,0,0,0,0,11,32674,0,0,0,0,0,2,0,0,0,0,0,0,0,'Cast Avenger''s Shield on Aggro'),
(@NPC_CAPTAIN,0,1,0,0,0,100,0,5000,5000,17800,19800,11,58154,0,0,0,0,0,2,0,0,0,0,0,0,0,'Cast Hammer of Injustice'),
(@NPC_CAPTAIN,0,2,0,2,0,100,1,0,45,0,0,11,58153,0,0,0,0,0,1,0,0,0,0,0,0,0,'Cast Unholy Light at 45% HP'),
(@NPC_CAPTAIN,0,3,0,14,0,100,0,4000,10,20000,30000,11,58153,0,0,0,0,0,7,0,0,0,0,0,0,0,'Cast Unholy Light on Friendlies'),
-- Scourge Drudge
(@NPC_DRUDGE,0,0,0,0,0,100,0,5000,5000,11300,14500,11,51917,0,0,0,0,0,2,0,0,0,0,0,0,0,'Cast Cleave'),
(@NPC_DRUDGE,0,1,0,0,0,100,0,7000,9000,17800,20200,11,49678,0,0,0,0,0,2,0,0,0,0,0,0,0,'Cast Flesh Rot'),
-- Hideous Plaguebringer
(@NPC_PLAGEBRINGER,0,0,0,0,0,100,0,3400,4600,11400,16500,11,38761,0,0,0,0,0,2,0,0,0,0,0,0,0,'Cast Arcing Smash');

-- QUEST LINKS
-- Correct Quest chaining and requirements up until the quest "Crusader's Pinnacle", when the Argent Base in the pinnacle phases in
UPDATE `quest_template` SET `PrevQuestId`=13036, `NextQuestId`=13044, `ExclusiveGroup`=-13008 WHERE `Id`=13008; -- Scourge Tactics
UPDATE `quest_template` SET `PrevQuestId`=13036, `NextQuestId`=13044, `ExclusiveGroup`=-13008 WHERE `Id`=13039; -- Defending The Vanguard
UPDATE `quest_template` SET `PrevQuestId`=13036, `NextQuestId`=13044, `ExclusiveGroup`=-13008 WHERE `Id`=13040; -- Curing The Incurable
UPDATE `quest_template` SET `PrevQuestId`=0, `NextQuestId`=13045, `ExclusiveGroup`=0, `NextQuestIdChain`=13045 WHERE `Id`=13044; -- If There Are Survivors
UPDATE `quest_template` SET `PrevQuestId`=13044, `NextQuestId`=13070, `ExclusiveGroup`=0, `NextQuestIdChain`=13070 WHERE `Id`=13045; -- Into The Wild Green Yonder
UPDATE `quest_template` SET `Method`=0, `PrevQuestId`=13045, `NextQuestId`=13086, `ExclusiveGroup`=0, `NextQuestIdChain`=13086 WHERE `Id`=13070; -- A Cold Front Approaches
UPDATE `quest_template` SET `PrevQuestId`=13070, `NextQuestId`=0, `ExclusiveGroup`=0, `NextQuestIdChain`=0 WHERE `Id`=13086; -- The Last Line Of Defense
-- Fix restrictions for DK and all rest classes without DK
UPDATE `quest_template` SET `PrevQuestId`=13086, `RequiredClasses`=32,`NextQuestId`=0, `ExclusiveGroup`=0, `NextQuestIdChain`=0 WHERE `Id`=13104; -- Once More Unto The Breach, Hero /Death Knight's Special/
UPDATE `quest_template` SET `PrevQuestId`=13086, `RequiredClasses`=1502,`NextQuestId`=0, `ExclusiveGroup`=0, `NextQuestIdChain`=0 WHERE `Id`=13105; -- Once More Unto The Breach, Hero
UPDATE `quest_template` SET `PrevQuestId`=13104, `NextQuestId`=13139, `ExclusiveGroup`=-13122, `NextQuestIdChain`=0 WHERE `Id`=13122; -- The Scourgestone
UPDATE `quest_template` SET `PrevQuestId`=13104, `NextQuestId`=13139, `ExclusiveGroup`=-13122, `NextQuestIdChain`=0 WHERE `Id`=13118; -- The Purging of Scourgeholme
UPDATE `quest_template` SET `PrevQuestId`=13104, `NextQuestId`=13139, `ExclusiveGroup`=-13122, `NextQuestIdChain`=0 WHERE `Id`=13110; -- The Restless Dead
UPDATE `quest_template` SET `PrevQuestId`=13104, `NextQuestId`=13139, `ExclusiveGroup`=-13122, `NextQuestIdChain`=0 WHERE `Id`=13125; -- The Air Stands Still
UPDATE `quest_template` SET `PrevQuestId`=13104, `NextQuestId`=13139, `ExclusiveGroup`=-13122, `NextQuestIdChain`=0 WHERE `Id`=13130; -- The Stone That Started a Revolution
UPDATE `quest_template` SET `PrevQuestId`=13104, `NextQuestId`=13139, `ExclusiveGroup`=-13122, `NextQuestIdChain`=0 WHERE `Id`=13135; -- It Could Kill Us All
UPDATE `quest_template` SET `PrevQuestId`=0, `NextQuestId`=13141, `ExclusiveGroup`=0, `NextQuestIdChain`=13141 WHERE `Id`=13139; -- Into The Cold Heart Of Northrend
UPDATE `quest_template` SET `PrevQuestId`=13139, `NextQuestId`=13157, `ExclusiveGroup`=0, `NextQuestIdChain`=13157 WHERE `Id`=13141; -- The Battle For Crusader`s Pinnacle
UPDATE `quest_template` SET `PrevQuestId`=13141, `NextQuestId`=0, `ExclusiveGroup`=0, `NextQuestIdChain`=0 WHERE `Id`=13135; -- The Crusader's Pinnacle

-- QUEST PHASING
-- Correct Phasing/Quest relation for the Argent Vanguard,Crusader's Pinnacle,Scourgeholme,The Breach,Valley of Echoes and Pit of Fiends (I didn't use Phase IV spell id: 57675 since it sets phase to one,I don't see the point since that's the default phase)
-- The spells are Argent Vanguard Chapter I (id: 57673),Argent Vanguard Chapter II (id: 57569) and Argent Vanguard Chapter III (id: 57674)
DELETE FROM `spell_area` WHERE `spell` IN (57673, 57569, 57674);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(57673, 4501, 0, 13070, 0, 0, 2, 1, 64, 11),
(57673, 4504, 0, 13070, 0, 0, 2, 1, 64, 11),
(57673, 4505, 0, 13086, 0, 0, 2, 1, 64, 11),
(57673, 4506, 0, 13086, 0, 0, 2, 1, 64, 11),
(57673, 4580, 0, 13086, 0, 0, 2, 1, 64, 11),
(57673, 4593, 0, 13086, 0, 0, 2, 1, 64, 11),
(57569, 4501, 13070, 13086, 0, 0, 2, 1, 64, 11),
(57569, 4504, 13070, 13086, 0, 0, 2, 1, 64, 11),
(57674, 4501, 13086, 13141, 0, 0, 2, 1, 64, 11),
(57674, 4504, 13086, 13141, 0, 0, 2, 1, 64, 11),
(57674, 4505, 13086, 13141, 0, 0, 2, 1, 64, 11),
(57674, 4506, 13086, 13141, 0, 0, 2, 1, 64, 11),
(57674, 4580, 13086, 13141, 0, 0, 2, 1, 64, 11),
(57674, 4593, 13086, 13141, 0, 0, 2, 1, 64, 11);
-- Phase for objects in Crusader's Pinnacle (Scourge controlled)
UPDATE `gameobject` SET `phaseMask`=194 WHERE `id` IN (192936,192938,192953,192954,192955,192956,192957,192982,192995,193003,192958,192959,192960,192961,192962,192963,192964,192965,192966,192967,192968,192969,192970,192971,192972,192973,192974,192975,192976,192977,192978,192979,192980,192981,192983,192985,192986,192987,192988,192989,192990,192991,192994,192934,192935,192992,192993,193002,192997,192996,192999,193000,193001,192936,192937);
-- Phase for a few objects in Scourgeholme
UPDATE `gameobject` SET `phaseMask`=195 WHERE `id` IN (192576,192577,192575,192579,192578);
-- Misc Objects in Argent Vanguard to be visible in all phases
-- UPDATE `gameobject` SET `phaseMask`=195 WHERE `guid` IN (62021,62027,62356,62359,62353,62071,62061);
-- Phase for the walls and towers for all phases except during "The last line of defense"
-- UPDATE `gameobject` SET `phaseMask`=131 WHERE `guid` IN (61089,61066,61027,61056,61004,60999,60996,60976);
-- Phase for walls during "The last line of defense",they need a separate object here because they interact directly with the phase
-- UPDATE `gameobject` SET `phaseMask`=64 WHERE `guid` IN (100441,100440,100438,100439,100437,100436,100435,100434);
-- Phase for objects in The Breach after "The last line of defense"
UPDATE `gameobject` SET `phaseMask`=129 WHERE `id` IN (192797,192798,192799,192800,192801,192802,192803,192804,192805);
-- Phase for objects in The Breach before "The last line of defense"
UPDATE `gameobject` SET `phaseMask`=66 WHERE `id` IN (192161,192162,192166,192806,192807,192808,192809,192810,192811,192812,192813,192814,192815,192816,192817); 
-- Phase for NPCs in Argent Vanguard that should be in all phases (except during "The last line of defense)
-- UPDATE `creature` SET `phaseMask`=131 WHERE `guid` IN (121664,124618,124483,121684,121671,121696,121668,121693,121669,121677,121697,121666,121662,121678,121670,121680,121685,121683,121665,121682,121686,121663,121695,124527,124491,124661,123618,124497,124323,124340,124332,207301,207298,207296,207297,207299,207300,124442);
-- Phase for NPCs only present until "The last line of defense"
-- UPDATE `creature` SET `phaseMask`=2 WHERE `guid` IN (207229,207228,207234,207233,207232,207235,207236,207227,207222,207230,207231,207223,202409,207225,207226);
-- Phase for Siegemaster Fezzik (He is the only one present up until and during "the last line of defense")
-- UPDATE `creature` SET `phaseMask`=66 WHERE `guid`=207224;
-- Phase for NPCs in the Valley of Echoes before "The last line of defense"
-- UPDATE `creature` SET `phaseMask`=2 WHERE `guid` IN (207290,207289,207288,207294,207293,207295,207284,207282,207286,207285,207287,207291,207283,207281,207292,207280);
-- Phase for Creatures on the Valley of Echoes before "The last line of defense"
UPDATE `creature` SET `phaseMask`=2 WHERE `id` IN (30206,30273);
-- Phase for mobs and NPCs in the Valley of Echoes and The breach after "The last line of defense"
-- UPDATE `creature` SET `phaseMask`=129 WHERE `guid` IN (124320,124302,124297,124317,124338,124333,124329,124341,124301,124307,124319,124339,124337,124324,124298,124308,124303,124302,124320,124330,124326,124309,124335,124318,124299,124311,124310,124325,124327,124300,124315,124314,124313,124312,124321,124336,124334,124331,124328,121679,121667,121681,121694,121700,121692,203393,121698,121672);
-- Set correct faction for Crusade Architect Silas
UPDATE `creature_template` SET `faction_H`=2070,`faction_A`=2070 WHERE `entry`=30686;
-- Phase for Father Gustav in Valley of Echoes after "the last line of defense"
UPDATE `creature` SET `phaseMask`=128 WHERE `id`=30683;
-- Lich King flag,non attackable unless he engages first
UPDATE `creature_template` SET `unit_flags`=256 WHERE `entry`=30443;
-- Set right exp value and level for Underking Talonox
UPDATE `creature_template` SET `exp`=2,`minlevel`=79,`maxlevel`=79 WHERE `entry`=30830;
-- Set the right phase for the already existing creatures (Including Captured crusaders)
UPDATE `creature` SET `phaseMask`=1 WHERE `id` IN (31037,31039,31043,31040);
UPDATE `creature` SET `phaseMask`=2 WHERE `id` IN (30544,30407);
-- Set flag extra to 64 for creatures in Scourgeholme during the first phase,they should not give XP.
UPDATE `creature_template` SET `flags_extra`=64 WHERE `entry` IN (30544,30407);
-- Set right inhabit type for the second phase version of Wrathstrike Gargoyle (They should be able to fly)
UPDATE `creature_template` SET `InhabitType`=7 WHERE `entry`=30482;
-- Set right faction for previously not spawned creatures
UPDATE `creature_template` SET `faction_H`=2068,`faction_A`=2068 WHERE `entry` IN (30541,30203,30543,30202,30482,30830,30831,30829,30443);

-- SPAWNS
-- Add the right mobs for each phase,they have a different id for each phase. Some mobs are only on 2 phases,not all 3 (Reanimated crusader and Gargoyles). They have the exact same points as their already spawned counterparts which belong to the final phase. 
-- NOTE: The ones with a currentwaypoint set have it simply because that's the waypoint the of their already spawned counterpart. I use it simply as a guideline for me to create the paths for all these new ones and its changed back to 0 after I set the new paths with creature_addon later in this SQL.
DELETE FROM `creature` WHERE `id` IN (30596,30686,30714,30677,30443,30829,30830,30831,30203,30543,30202,30541,30482,30333,30205,@NPC_TORCH_DUMMY,@NPC_LK);
DELETE FROM `creature` WHERE `guid` BETWEEN @CGUID+83 and @CGUID+89 AND `id`=30544;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`MovementType`) VALUES
-- Add missing creatures (Highlord Tirion Fordring in Argent Vanguard after "the last line of defense",The Ebon Watcher,Crusade Architect Silas and Crusade Engineer Spitzpatrick in Valley of Echoes after "the last line of defense")
(@CGUID+0,30596,571,1,128,6376.657227,239.053055,396.047028,4.8044,300,0,0,0),
(@CGUID+1,30686,571,1,128,6370.632324,232.238022,396.046051,1.352186,300,0,0,0),
(@CGUID+2,30714,571,1,128,6371.689941,239.699265,396.899902,4.792617,300,0,0,0),
(@CGUID+3,30677,571,1,128,6259.583496,50.420799,388.508667,0.846391,300,0,0,0),
-- Add missing unique creatures in Scorugeholme (The Lich king,Salranax the Flesh Render,High Priest Yath'amon and Underking Talonox -- One for each phase they are in,since they are hostile mobs)
(@CGUID+4,30443,571,1,2,6697.528809,583.609131,428.332916,4.108414,300,0,0,0),
(@CGUID+5,30829,571,1,2,6838.717285,594.347046,426.230652,4.020655,300,0,0,0),
(@CGUID+6,30831,571,1,2,6869.587891,422.763397,470.783386,1.087875,300,0,0,0),
(@CGUID+7,30830,571,1,2,7211.243652,667.650146,488.187103,2.689305,300,0,0,0),
(@CGUID+8,30829,571,1,128,6838.717285,594.347046,426.230652,4.020655,300,0,0,0),
(@CGUID+9,30831,571,1,128,6869.587891,422.763397,470.783386,1.087875,300,0,0,0),
(@CGUID+10,30830,571,1,128,7211.243652,667.650146,488.187103,2.689305,300,0,0,0),
-- Forgotten Depths High Priest
(@CGUID+11,30203,571,1,2,6879.92,493.899,467.957,1.67552,300,0,0,0),
(@CGUID+12,30203,571,1,2,6916.07,467.629,468.799,0.977384,300,0,0,0),
(@CGUID+13,30203,571,1,2,6858.02,453.902,471.767,4.7822,300,0,0,0),
(@CGUID+14,30203,571,1,2,6835.59,414.643,471.77,0.802851,300,0,0,0),
(@CGUID+15,30203,571,1,2,6903.22,430.778,471.764,3.56047,300,0,0,0),
(@CGUID+16,30203,571,1,2,6881.51,391.672,471.771,1.93731,300,0,0,0),
(@CGUID+17,30203,571,1,2,6877.89,665.768,425.523,1.29154,300,0,0,0),
(@CGUID+18,30203,571,1,2,6553.27,579.069,419.185,3.90954,300,0,0,0),
(@CGUID+19,30203,571,1,2,6560.22,584.094,419.185,0.645772,300,0,0,0),
(@CGUID+20,30203,571,1,2,6747.13,456.848,419.284,1.39626,300,0,0,0),
(@CGUID+21,30203,571,1,2,7062.78,521.156,526.362,5.75959,300,0,0,0),
(@CGUID+22,30203,571,1,2,7068.11,477.927,530.313,0.558505,300,0,0,0),
(@CGUID+23,30203,571,1,2,6689.02,570.998,424.525,3.9968,300,0,0,0),
(@CGUID+24,30203,571,1,2,6745.99,449.016,419.284,4.4855,300,0,0,0),
(@CGUID+25,30203,571,1,2,6809.11,843.341,381.335,3.23154,300,0,1217160,2),
(@CGUID+26,30203,571,1,2,6901.58,727.055,420.546,3.24233,300,0,1217170,2),
(@CGUID+27,30203,571,1,2,7002.27,602.799,476.138,5.93303,300,0,1217200,2),
(@CGUID+28,30543,571,1,128,6879.92,493.899,467.957,1.67552,300,0,0,0),
(@CGUID+29,30543,571,1,128,6916.07,467.629,468.799,0.977384,300,0,0,0),
(@CGUID+30,30543,571,1,128,6858.02,453.902,471.767,4.7822,300,0,0,0),
(@CGUID+31,30543,571,1,128,6835.59,414.643,471.77,0.802851,300,0,0,0),
(@CGUID+32,30543,571,1,128,6903.22,430.778,471.764,3.56047,300,0,0,0),
(@CGUID+33,30543,571,1,128,6881.51,391.672,471.771,1.93731,300,0,0,0),
(@CGUID+34,30543,571,1,128,6877.89,665.768,425.523,1.29154,300,0,0,0),
(@CGUID+35,30543,571,1,128,6553.27,579.069,419.185,3.90954,300,0,0,0),
(@CGUID+36,30543,571,1,128,6560.22,584.094,419.185,0.645772,300,0,0,0),
(@CGUID+37,30543,571,1,128,6747.13,456.848,419.284,1.39626,300,0,0,0),
(@CGUID+38,30543,571,1,128,7062.78,521.156,526.362,5.75959,300,0,0,0),
(@CGUID+39,30543,571,1,128,7068.11,477.927,530.313,0.558505,300,0,0,0),
(@CGUID+40,30543,571,1,128,6689.02,570.998,424.525,3.9968,300,0,0,0),
(@CGUID+41,30543,571,1,128,6745.99,449.016,419.284,4.4855,300,0,0,0),
(@CGUID+42,30543,571,1,128,6809.11,843.341,381.335,3.23154,300,0,1217160,2),
(@CGUID+43,30543,571,1,128,6901.58,727.055,420.546,3.24233,300,0,1217170,2),
(@CGUID+44,30543,571,1,128,7002.27,602.799,476.138,5.93303,300,0,1217200,2),
-- Reanimated Crusader
(@CGUID+45,30202,571,1,128,6770.55,386.311,421.153,2.7317,300,5,0,1),
(@CGUID+46,30202,571,1,128,6655.04,328.894,442.276,0.929563,300,5,0,1),
(@CGUID+47,30202,571,1,128,6448.62,618.154,432.265,2.1122,300,5,0,1),
(@CGUID+48,30202,571,1,128,6471.01,562.99,438.4,3.5549,300,5,0,1),
(@CGUID+49,30202,571,1,128,6448.03,608.829,433.982,1.32629,300,5,0,1),
(@CGUID+50,30202,571,1,128,6526.88,512.588,412.274,2.77181,300,5,0,1),
(@CGUID+51,30202,571,1,128,6513.35,523.34,415.136,0.501217,300,5,0,1),
(@CGUID+52,30202,571,1,128,6556.12,636.946,408.191,1.22528,300,5,0,1),
(@CGUID+53,30202,571,1,128,6697.52,476.907,401.588,2.99677,300,5,0,1),
(@CGUID+54,30202,571,1,128,6704.82,441.489,406.499,3.35221,300,5,0,1),
(@CGUID+55,30202,571,1,128,6723.74,417.997,412.953,4.18409,300,5,0,1),
(@CGUID+56,30202,571,1,128,6644.93,422.78,401.853,3.19711,300,5,0,1),
(@CGUID+57,30202,571,1,128,6654.72,492.468,398.206,2.81552,300,5,0,1),
(@CGUID+58,30202,571,1,128,6630.65,458.047,398.995,5.84132,300,5,0,1),
(@CGUID+59,30202,571,1,128,6661.41,584.323,408.676,0.785398,300,5,0,1),
(@CGUID+60,30202,571,1,128,6518.07,616.422,410.051,2.1325,300,5,0,1),
(@CGUID+61,30202,571,1,128,6514.78,664.2,399.383,0.291176,300,5,0,1),
(@CGUID+62,30202,571,1,128,6563.32,539.29,404.559,0.919091,300,5,0,1),
(@CGUID+63,30202,571,1,128,6617.92,519.797,396.795,1.55615,300,5,0,1),
(@CGUID+64,30202,571,1,128,6643.92,633.926,404.904,1.84373,300,5,0,1),
(@CGUID+65,30202,571,1,128,6592.97,620.213,408.135,1.80125,300,5,0,1),
(@CGUID+66,30202,571,1,128,6707.83,535.834,405.493,5.84095,300,5,0,1),
(@CGUID+67,30202,571,1,128,6758.07,512.831,410.903,2.78648,300,5,0,1),
(@CGUID+68,30202,571,1,128,6764.6,535.115,415.201,3.48219,300,5,0,1),
(@CGUID+69,30202,571,1,128,6669.68,527.603,401.525,5.13205,300,5,0,1),
(@CGUID+70,30202,571,1,128,6613,590.876,403.789,2.88047,300,5,0,1),
(@CGUID+71,30202,571,1,128,6545.45,535.57,407.359,1.50529,300,5,0,1),
(@CGUID+72,30202,571,1,128,6623.12,684.658,405.968,4.4761,300,5,0,1),
(@CGUID+73,30202,571,1,128,6584.43,679.969,406.644,2.11574,300,5,0,1),
(@CGUID+74,30202,571,1,128,6576.55,460.06,408.104,0.763302,300,5,0,1),
(@CGUID+75,30202,571,1,128,6606.58,489.339,398.158,5.60417,300,5,0,1),
(@CGUID+76,30202,571,1,128,6563.66,505.381,403.489,0.430917,300,5,0,1),
(@CGUID+77,30202,571,1,128,6579.71,401.572,416.112,6.10437,300,5,0,1),
(@CGUID+78,30202,571,1,128,6632.51,382.456,412.855,5.91518,300,5,0,1),
(@CGUID+79,30202,571,1,128,6721.48,346.299,424.582,5.91108,300,5,0,1),
(@CGUID+80,30202,571,1,128,6657.63,385.761,411.832,2.05191,300,5,0,1),
(@CGUID+81,30202,571,1,128,6709.57,384.33,414.698,3.57468,300,5,0,1),
(@CGUID+82,30202,571,1,128,6722.58,492.852,405.603,5.6035,300,5,0,1),
-- Forgotten Depths Underking
(@CGUID+83,30544,571,1,2,6962.62,734.955,445.296,4.4855,300,0,0,0),
(@CGUID+84,30544,571,1,2,7056.29,572.491,497.073,2.23402,300,0,0,0),
(@CGUID+85,30544,571,1,2,7005.75,714.752,468.614,3.07178,300,0,0,0),
(@CGUID+86,30544,571,1,2,6809.11,843.341,381.335,5.7554,300,0,1217280,0),
(@CGUID+87,30544,571,1,2,6437.59,604.262,439.155,0.369627,300,0,1217310,2),
(@CGUID+89,30544,571,1,2,7002.27,602.799,476.138,5.7192,300,0,1217350,0),
(@CGUID+90,30541,571,1,128,6962.62,734.955,445.296,4.4855,300,0,0,0),
(@CGUID+91,30541,571,1,128,7056.29,572.491,497.073,2.23402,300,0,0,0),
(@CGUID+92,30541,571,1,128,7005.75,714.752,468.614,3.07178,300,0,0,0),
(@CGUID+93,30541,571,1,128,6760.42,515.039,411.837,3.66099,300,0,1217270,2),
(@CGUID+94,30541,571,1,128,6809.11,843.341,381.335,5.7554,300,0,1217280,0),
(@CGUID+95,30541,571,1,128,7002.27,602.799,476.138,5.7192,300,0,1217350,0),
(@CGUID+96,30541,571,1,128,6769.89,628.623,425.97,-1.65443,300,0,1217290,2),
(@CGUID+97,30541,571,1,128,6697.87,429.598,406.569,1.77104,300,0,1217300,2),
(@CGUID+98,30541,571,1,128,6437.59,604.262,439.155,0.369627,300,0,1217310,2),
(@CGUID+99,30541,571,1,128,6622.62,585.661,402.875,5.61246,300,0,1217320,2),
(@CGUID+100,30541,571,1,128,6710.23,685.938,408.296,3.24837,300,0,1217330,2),
(@CGUID+101,30541,571,1,128,6575.6,465.094,407.446,2.69257,300,0,1217360,2),
(@CGUID+102,30541,571,1,128,6641.92,396.595,408.673,2.55359,300,0,1217370,2),
-- Wrathstrike Gargoyle
(@CGUID+103,30482,571,1,128,7059.52,455.611,581.574,3.35148,300,0,1217550,2),
(@CGUID+104,30482,571,1,128,7009.05,544.408,610.468,3.23607,300,0,1217540,2),
(@CGUID+105,30482,571,1,128,6804.5,702.568,436.191,0.0303077,300,0,1217530,2),
(@CGUID+106,30482,571,1,128,6799.31,642.302,459.819,3.88908,300,0,1217520,2),
(@CGUID+107,30482,571,1,128,6753.66,410.408,446.625,3.19529,300,0,1217510,2),
(@CGUID+108,30482,571,1,128,6597.14,566.743,445.037,1.40898,300,0,1217500,2),
(@CGUID+109,30482,571,1,128,6596.2,564.031,445.111,4.27718,300,0,1217490,2),
(@CGUID+110,30482,571,1,128,6559.29,413.281,462.263,6.13325,300,0,1217480,2),
-- Add missing mobs in the Valley of Echoes during the first phase. The DB has no spawn info on these ones so I added them in a logical number and places,feel free to skip this part if its not "correct" enough. (If anyone has actual sniffs for the location of these mobs feel free to share)
-- Forgotten Depths Slayer for first phase (id:30333,not the same one that should appear during "The last line of defense)
(@CGUID+111,30333,571,1,2,6150.518066,147.111313,372.771057,0.197990,300,7,0,1),
(@CGUID+112,30333,571,1,2,6212.446777,130.204849,377.827118,0.657450,300,7,0,1),
(@CGUID+113,30333,571,1,2,6110.951660,83.364746,371.154419,1.230786,300,7,0,1),
(@CGUID+114,30333,571,1,2,6047.241699,178.537430,353.744293,5.322711,300,7,0,1),
(@CGUID+115,30333,571,1,2,6182.750000,199.942261,380.134705,4.996765,300,7,0,1),
(@CGUID+116,30333,571,1,2,6219.042480,236.113785,388.062317,5.134206,300,7,0,1),
(@CGUID+117,30333,571,1,2,6421.106445,188.232880,395.621826,2.247868,300,7,0,1),
(@CGUID+118,30333,571,1,2,6351.036621,91.049683,392.077698,1.969049,300,7,0,1),
(@CGUID+119,30333,571,1,2,6264.502930,147.837006,383.335876,2.346035,300,7,0,1),
-- Forgotten Depths Acolyte
(@CGUID+120,30205,571,1,2,6278.386230,199.642899,385.989258,5.377527,300,0,0,0),
(@CGUID+121,30205,571,1,2,6229.345703,133.398743,379.961639,3.759608,300,0,0,0),
(@CGUID+122,30205,571,1,2,6087.062012,136.313293,367.117310,4.827752,300,0,0,0),
(@CGUID+123,30205,571,1,2,6127.606445,172.50610,370.652832,6.190416,300,0,0,0),
(@CGUID+124,30205,571,1,2,6149.881836,220.209808,379.919403,5.361032,300,0,0,0),
(@CGUID+125,30205,571,1,2,6422.211426,148.303436,395.890137,1.964183,300,0,0,0),
(@CGUID+126,30205,571,1,2,6375.815918,81.636124,394.968140,2.337249,300,0,0,0),
(@CGUID+127,30205,571,1,2,6333.330566,29.062647,389.581329,1.508653,300,0,0,0),
(@CGUID+128,30205,571,1,2,6130.472656,172.082047,370.962646,5.695776,300,0,0,0),
(@CGUID+129,@NPC_TORCH_DUMMY,571,1,128,6405.316,431.9516,518.2324,0.296706,120,0,0,0),
(@CGUID+130,@NPC_TORCH_DUMMY,571,1,128,6408.057,424.2077,511.3653,1.256637,120,0,0,0),
(@CGUID+131,@NPC_TORCH_DUMMY,571,1,128,6371.181,452.4539,513.5053,1.204277,120,0,0,0),
(@CGUID+132,@NPC_TORCH_DUMMY,571,1,128,6391.331,460.3002,511.3657,1.745329,120,0,0,0),
(@CGUID+133,@NPC_TORCH_DUMMY,571,1,128,6393.723,427.9692,538.7354,1.692969,120,0,0,0),
(@CGUID+134,@NPC_TORCH_DUMMY,571,1,128,6374.808,445.4873,517.7629,4.031711,120,0,0,0),
(@CGUID+135,@NPC_TORCH_DUMMY,571,1,128,6382.271,451.9008,537.9304,1.32645,120,0,0,0),
(@CGUID+136,@NPC_TORCH_DUMMY,571,1,128,6366.836,459.1225,530.3361,0.7330383,120,0,0,0),
(@CGUID+137,@NPC_TORCH_DUMMY,571,1,128,6372.479,447.4598,511.3725,0.2443461,120,0,0,0),
(@CGUID+138,@NPC_TORCH_DUMMY,571,1,128,6394.698,427.4731,523.7177,1.850049,120,0,0,0),
(@CGUID+139,@NPC_TORCH_DUMMY,571,1,128,6367.246,459.7583,518.8009,3.857178,120,0,0,0),
(@CGUID+140,@NPC_TORCH_DUMMY,571,1,128,6396.961,432.8676,533.744,3.176499,120,0,0,0),
(@CGUID+141,@NPC_TORCH_DUMMY,571,1,128,6403.202,464.2955,535.6572,3.857178,120,0,0,0),
(@CGUID+142,@NPC_TORCH_DUMMY,571,1,128,6401.721,464.4387,543.1727,2.199115,120,0,0,0),
(@CGUID+143,@NPC_TORCH_DUMMY,571,1,128,6392.169,475.7449,512.7209,0.6283185,120,0,0,0),
(@CGUID+144,@NPC_TORCH_DUMMY,571,1,128,6397.238,475.2313,529.652,4.328416,120,0,0,0),
(@CGUID+145,@NPC_TORCH_DUMMY,571,1,128,6389.221,474.0008,511.365,1.553343,120,0,0,0),
(@CGUID+146,@NPC_LK,571,1,128,6389.73,451.2743,513.3198,1.32645,120,0,0,0);