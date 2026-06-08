-- [SQL] [10284] Achievements - Added 35 Dalaran books related to achievement Higher Learning
SET @GOSSIP = 8025;
SET @CGUID_ARCHMAGE := 98174;
SET @GOGUID = 151794;
SET @POOL_ID = 5691;
SET @GO_DESPAWN_TIME = 10800;
-- Spawns
DELETE FROM `gameobject` WHERE `id` IN (192708,192706,192871,192905,192710,192886,192869,192880,192895,192713,192889,192890,192894,
192884,192866,192891,192872,192881,192709,192883,192651,192888,192711,192653,192887,192652,192865,192874,192868,192870,192885,
192867,192882,192707,192896);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
-- Introduction
(@GOGUID+0,192708,571,1,1,5814.522,582.1118,652.7509,0.244345576,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Schools of Arcane Magic - Introduction
(@GOGUID+1,192706,571,1,1,5814.522,582.1118,652.7509,0.244345576,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Worst Mage in Dalaran: A Children's Book
(@GOGUID+2,192871,571,1,1,5814.522,582.1118,652.7509,0.244345576,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Archmage Antonidas - Part II
(@GOGUID+3,192905,571,1,1,5814.522,582.1118,652.7509,0.244345576,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Old Wizard's Almanac
-- Conjuration
(@GOGUID+4,192710,571,1,1,5812.64,797.223,662.57,-2.86234,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Schools of Arcane Magic - Conjuration
(@GOGUID+5,192886,571,1,1,5812.64,797.223,662.57,-2.86234,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- In Time, the Arcane Corrupts All!
(@GOGUID+6,192869,571,1,1,5812.64,797.223,662.57,-2.86234,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- LAVA BLAST - by Pyroco
(@GOGUID+7,192880,571,1,1,5812.64,797.223,662.57,-2.86234,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Journal of Archmage Antonidas
(@GOGUID+8,192895,571,1,1,5812.64,797.223,662.57,-2.86234,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Kirin Tor Monthly (March Issue)
-- Enchantment
(@GOGUID+9,192713,571,1,1,5808.22,691.076,658.715,2.179470,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Schools of Arcane Magic - Enchantment
(@GOGUID+10,192889,571,1,1,5808.22,691.076,658.715,2.179470,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Kirin Tor Monthly (November Issue)
(@GOGUID+11,192890,571,1,1,5808.22,691.076,658.715,2.179470,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- STAY OUT!!!
(@GOGUID+12,192894,571,1,1,5808.22,691.076,658.715,2.179470,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Remedial Magic 101: Tips from the Pros
(@GOGUID+13,192884,571,1,1,5808.22,691.076,658.715,2.179470,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Portals are NOT Garbage Bins!
-- Necromancy
(@GOGUID+14,192866,571,1,1,5850.57,664.754,659.569,-1.93732,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Schools of Arcane Magic - Necromancy
(@GOGUID+15,192891,571,1,1,5850.57,664.754,659.569,-1.93732,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- To Do Today
(@GOGUID+16,192872,571,1,1,5850.57,664.754,659.569,-1.93732,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Archmage Antonidas - Part III
(@GOGUID+17,192881,571,1,1,5850.57,664.754,659.569,-1.93732,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Thinking with Portals - A Memorandum on Proper Portal Usage
-- Abjuration
(@GOGUID+18,192709,571,1,1,5763.5,618.08,650.092,3.49199,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Schools of Arcane Magic - Abjuration
(@GOGUID+19,192883,571,1,1,5763.5,618.08,650.092,3.49199,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Blinking Rules & Regulations
(@GOGUID+20,192651,571,1,1,5763.5,618.08,650.092,3.49199,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Damaged Apprentice Journal
(@GOGUID+21,192888,571,1,1,5763.5,618.08,650.092,3.49199,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Bundle of Romantic Correspondences
-- Divination
(@GOGUID+22,192711,571,1,1,5778.18,832.302,680.268,0.0283899,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Schools of Arcane Magic - Divination
(@GOGUID+23,192653,571,1,1,5778.18,832.302,680.268,0.0283899,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- On the Virtues of Magic
(@GOGUID+24,192887,571,1,1,5778.18,832.302,680.268,0.0283899,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Losses of the Third War
(@GOGUID+25,192652,571,1,1,5778.18,832.302,680.268,0.0283899,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Kirin Tor Monthly (May Issue)
-- Illusion
(@GOGUID+26,192865,571,1,1,5776.88,517.79,653.911,0.401425,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Schools of Arcane Magic - Illusion
(@GOGUID+27,192874,571,1,1,5776.88,517.79,653.911,0.401425,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Fluffy Bunny
(@GOGUID+28,192868,571,1,1,5776.88,517.79,653.911,0.401425,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Dangers of Magic Abuse
(@GOGUID+29,192870,571,1,1,5776.88,517.79,653.911,0.401425,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Archmage Antonidas - Part I
(@GOGUID+30,192885,571,1,1,5776.88,517.79,653.911,0.401425,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Fate of Apprentice Argoly
-- Transmutation
(@GOGUID+31,192867,571,1,1,5844.61328,664.541,649.3733,-0.3316107,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- The Schools of Arcane Magic - Transmutation
(@GOGUID+32,192882,571,1,1,5844.61328,664.541,649.3733,-0.3316107,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Polymorphic Rules & Regulations
(@GOGUID+33,192707,571,1,1,5844.61328,664.541,649.3733,-0.3316107,0,0,0,0,@GO_DESPAWN_TIME,0,1), -- Weathered Diary - Dates from the Third War
(@GOGUID+34,192896,571,1,1,5844.61328,664.541,649.3733,-0.3316107,0,0,0,0,@GO_DESPAWN_TIME,0,1); -- Excerpts from the Journal of Archmage Vargoth

-- Pooling
DELETE FROM `pool_template` WHERE `entry` BETWEEN @POOL_ID+0 AND @POOL_ID+7;
INSERT INTO `pool_template` (`entry`,`max_limit`,`description`) VALUES
(@POOL_ID+0,1, 'Dalaran Books: Violet Gate'),
(@POOL_ID+1,1, 'Dalaran Books: Violet Citadel Lower'),
(@POOL_ID+2,1, 'Dalaran Books: Threads of Fate'),
(@POOL_ID+3,1, 'Dalaran Books: Ledgerdemain Lounge Upstairs'),
(@POOL_ID+4,1, "Dalaran Books: Visitor's Center"),
(@POOL_ID+5,1, 'Dalaran Books: Violet Citadel Upstairs'),
(@POOL_ID+6,1, 'Dalaran Books: Violet Hold'),
(@POOL_ID+7,1, 'Dalaran Books: Ledgerdemain Lounge Lower');

DELETE FROM `pool_gameobject` WHERE `pool_entry` BETWEEN @POOL_ID+0 AND @POOL_ID+7;
INSERT INTO `pool_gameobject` (`guid`,`pool_entry`,`chance`,`description`) VALUES
-- Introduction
(@GOGUID+0,@POOL_ID+0,0, 'The Schools of Arcane Magic - Introduction'),
(@GOGUID+1,@POOL_ID+0,0, 'The Worst Mage in Dalaran: A Children''s Book'),
(@GOGUID+2,@POOL_ID+0,0, 'The Archmage Antonidas - Part II'),
(@GOGUID+3,@POOL_ID+0,0, 'The Old Wizard''s Almanac'),
-- Conjuration
(@GOGUID+4,@POOL_ID+1,0, 'The Schools of Arcane Magic - Conjuration'),
(@GOGUID+5,@POOL_ID+1,0, 'In Time, the Arcane Corrupts All!'),
(@GOGUID+6,@POOL_ID+1,0, 'LAVA BLAST - by Pyroco'),
(@GOGUID+7,@POOL_ID+1,0, 'Journal of Archmage Antonidas'),
(@GOGUID+8,@POOL_ID+1,0, 'Kirin Tor Monthly (March Issue)'),
-- Enchantment
(@GOGUID+9,@POOL_ID+2,0, 'The Schools of Arcane Magic - Enchantment'),
(@GOGUID+10,@POOL_ID+2,0, 'Kirin Tor Monthly (November Issue)'),
(@GOGUID+11,@POOL_ID+2,0, 'STAY OUT!!!'),
(@GOGUID+12,@POOL_ID+2,0, 'Remedial Magic 101: Tips from the Pros'),
(@GOGUID+13,@POOL_ID+2,0, 'Portals are NOT Garbage Bins!'),
-- Necromancy
(@GOGUID+14,@POOL_ID+3,0, 'The Schools of Arcane Magic - Necromancy'),
(@GOGUID+15,@POOL_ID+3,0, 'To Do Today'),
(@GOGUID+16,@POOL_ID+3,0, 'The Archmage Antonidas - Part III'),
(@GOGUID+17,@POOL_ID+3,0, 'Thinking with Portals - A Memorandum on Proper Portal Usage'),
-- Abjuration
(@GOGUID+18,@POOL_ID+4,0, 'The Schools of Arcane Magic - Abjuration'),
(@GOGUID+19,@POOL_ID+4,0, 'Blinking Rules & Regulations'),
(@GOGUID+20,@POOL_ID+4,0, 'Damaged Apprentice Journal'),
(@GOGUID+21,@POOL_ID+4,0, 'Bundle of Romantic Correspondences'),
-- Divination
(@GOGUID+22,@POOL_ID+5,0, 'The Schools of Arcane Magic - Divination'),
(@GOGUID+23,@POOL_ID+5,0, 'On the Virtues of Magic'),
(@GOGUID+24,@POOL_ID+5,0, 'Losses of the Third War'),
(@GOGUID+25,@POOL_ID+5,0, 'Kirin Tor Monthly (May Issue)'),
-- Illusion
(@GOGUID+26,@POOL_ID+6,0, 'The Schools of Arcane Magic - Illusion'),
(@GOGUID+27,@POOL_ID+6,0, 'The Fluffy Bunny'),
(@GOGUID+28,@POOL_ID+6,0, 'The Dangers of Magic Abuse'),
(@GOGUID+29,@POOL_ID+6,0, 'The Archmage Antonidas - Part I'),
(@GOGUID+30,@POOL_ID+6,0, 'The Fate of Apprentice Argoly'),
-- Transmutation
(@GOGUID+31,@POOL_ID+7,0, 'The Schools of Arcane Magic - Transmutation'),
(@GOGUID+32,@POOL_ID+7,0, 'Polymorphic Rules & Regulations'),
(@GOGUID+33,@POOL_ID+7,0, 'Weathered Diary - Dates from the Third War'),
(@GOGUID+34,@POOL_ID+7,0, 'Excerpts from the Journal of Archmage Vargoth');

-- Archmage Vargoth
UPDATE `creature_template` SET `gossip_menu_id`=@GOSSIP+0, `AIName`='SmartAI' WHERE `entry`=19481;
UPDATE `creature_model_info` SET `bounding_radius`=0.306, `combat_reach`=1, `gender`=0 WHERE `modelid`=19284;
UPDATE `creature` SET `npcflag`=1 WHERE `guid`=@CGUID_ARCHMAGE;
DELETE FROM `gossip_menu` WHERE `text_id` IN (14192,14194);
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES
(@GOSSIP+0,14192),
(@GOSSIP+1,14194);
DELETE FROM `gossip_menu_option` WHERE `menu_id` IN (@GOSSIP+0,@GOSSIP+1) AND `id`=0;
INSERT INTO `gossip_menu_option` (`menu_id`,`id`,`option_icon`,`option_text`,`option_id`,`npc_option_npcflag`,`action_menu_id`,`action_poi_id`,`action_script_id`,`box_coded`,`box_money`,`box_text`) VALUES
(@GOSSIP+0,0,0, "I have a book that might interest you. Would you like to take a look?",1,1,@GOSSIP+1,0,0,0,0,''),
(@GOSSIP+1,0,0, "Thank you! I'll be sure to notify you if I find anything else.",1,1,0,0,0,0,0,'');
DELETE FROM `creature_template_aura` WHERE `entry`=32643;
INSERT INTO `creature_template_aura` (`entry`,`aura`) VALUES
(32643,61478); -- companion pet aura (arcane explosions)

DELETE FROM `smart_scripts` WHERE `entryorguid`=-@CGUID_ARCHMAGE AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(-@CGUID_ARCHMAGE,0,0,0,62,0,100,0,@GOSSIP+1,0,0,0,11,61457,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Nepenthe-Archmage Vargoth (Dalaran) - On gossip select cast Kirin Tor Familiar on invoker');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=14 AND `SourceGroup`=@GOSSIP+0 AND `SourceEntry`=14192;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=@GOSSIP+0 AND `SourceEntry`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('14',@GOSSIP+0,'14192','0','0','4','0','4395','0','0','0','0','','Archmage Vargoth - Gossip: zone restriction to Dalaran'),
('15',@GOSSIP+0,'0','0','0','4','0','4395','0','0','0','0','','Archmage Vargoth - Gossip option: zone restriction to Dalaran'),
('15',@GOSSIP+0,'0','0','0','2','0','44738','1','1','1','0','','Archmage Vargoth - Gossip option: player should not have item 44738'),
('15',@GOSSIP+0,'0','0','0','17','0','1956','0','0','0','0','','Archmage Vargoth - Gossip option: player should have achievement 1956'),
('15',@GOSSIP+0,'0','0','0','1','0','61472','0','0','1','0','','Archmage Vargoth - Gossip option: player should not have aura 61472');

-- The Worst Mage In Dalaran - A Children's Book
-- Adding text from Wowhead comments
DELETE FROM `page_text` WHERE `entry` BETWEEN 3345 AND 3353;
INSERT INTO `page_text` (`entry`, `text`, `next_page`, `WDBVerified`) VALUES
(3345, "The Worst Mage in Dalaran: A Children's Book", 3346, 1),
(3346, "Once upon a time there lived a mage who could not cast fireball, polymorph or frostbolt. When he conjured water, it came out as mud. Hist attempts at arcane intellect made the subjects stuipder. Without any doubt, his tutors agreed that their pupil, Bungledorf, was the worst mage in Dalaran.", 3347, 1),
(3347, "Bungledorf had come to learn with great hopes. He guzzled mana potions before class, mistakenly believing they would increase his skill. But all they ever increased was the number of times he accidentally burped during the important invocations, often setting classmates robes ablaze or turning his teacher's beard into sheep's wool in the process.", 3348, 1),
(3348, "At his first exam, Bungledorf was asked to cast frost armor correctly. The other students shifted in their seats fearfully as he began the incantation. A blue fog encompassed the young lad and for a moment it looked as though he had succeeded. But then he began to shiver and sneeze violently, and everyone finally realized: He had given himself frostbite.", 3349, 1),
(3349, "One day Bungledorf was in the park, wondering whether he was cut out to be a mage. He saw some children playing nearby and remembered his dream of being a powerful spellcaster. 'Yes,' he thought. 'I can do it: I just need to try harder!' He looked for something to practice on and noticed an unusual tree before him. Summoning his courage, Bungledorf began casting a spell on it. He shut his eyes, afraid to see the result...", 3350, 1),
(3350, "When he finally looked, the tree was replace with a beautiful night elf. 'It worked!' He cried, 'It's transformed! I am a mage after all!'", 3351, 1),
(3351, "The Night Elf was confused for a moment and then smiled at him gently, 'I am a druid, young one. We take other forms by our own will.'", 3352, 1),
(3352, "Bungledorf blushed and stepped away, only to trip over his robes and fall headfirst into the lawn. A chorus of giggles greeted him as he adjusted his long pointed cap and shuffled off toward the dormitory, his head hanging low.", 3353, 1),
(3353, "The Night Elf Lingered, pondering the boy. When she turned to leave, she caught her foot in something, and nearly lost her balance. Surprised at the unfamiliar obstacle, she looked down to see a glistening crop of mageroyal. It's petals slowly unfurling into full bloom, where moments ago there had been nothing. She wondered at this, and then realizing, turned back in the direction of Bungledorf had been walking, but the young mage was already gone.", 0, 1);
-- Update data in gameobject_template
UPDATE `gameobject_template` SET `type`=9, `data0`=3345, `data1`=0, `data2`=1 WHERE `entry`=192706;