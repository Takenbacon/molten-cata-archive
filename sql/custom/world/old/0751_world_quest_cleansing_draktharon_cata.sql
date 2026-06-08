-- [SQL] [41] Quests - Cleansing Drak'tharon scripted
SET @NPC_DRAKURU := 28016;
SET @NPC_LICH_KING := 28498;
SET @NPC_DRAKURUS_BUNNY_01 := 26498;
SET @NPC_DRAKURUS_BUNNY_02 := 26559;
SET @NPC_DRAKURUS_BUNNY_03 := 26700;
SET @NPC_DRAKURUS_BUNNY_04 := 26789;
SET @NPC_DRAKURUS_BUNNY_05 := 28015;
SET @NPC_DRAKURU_EVENT_INVISMAN := 28492;
SET @NPC_DRAKURU_GRIZZLY_HILLS := 26423;
SET @NPC_IMAGE_OF_DRAKURU := 58149; -- 4.3.0
SET @SPELL_SUMMON_DRAKURUS_IMAGE := 47110;
SET @SPELL_SUMMON_IMAGE_OF_DRAKURU_05 := 50439;
SET @SPELL_SUMMON_DRAKURU := 50446;
SET @SPELL_ENVISION_DRAKURU := 50440;
SET @SPELL_REAGENT_CHECK_ZIMBOS_MOJO := 47150;
SET @SPELL_REAGENT_CHECK_FROZEN_MOJO := 47118;
SET @SPELL_REAGENT_CHECK_DESPERATE_MOJO := 47317;
SET @SPELL_REAGENT_CHECK_SACRED_MOJO := 47406;
SET @SPELL_DRAKURU_TRANSFORM := 51834;
SET @SPELL_ARTHAS_SCOURGE_DRAKURU := 51825;
SET @SPELL_RED_LIGHTNING_BOLT := 51802;
SET @SPELL_ARTHAS_PORTAL := 51807;
SET @SPELL_SHADOW_CHANNELING := 51795;
SET @GO_SPELLFOCUS_DRAKURUS_BRAZIER := 300188;
SET @GO_DRAKURUS_BRAZIER := 188287;
SET @GO_DRAKURUS_LAST_WISH := 202357;
SET @GO_EYE_OF_THE_PROPHET := 190597;
SET @GO_HEART_OF_THE_ANCIENTS := 190596;
SET @GO_ANCIENT_DRAKKARI_TABLETS := 190595;
SET @GOSSIP_DRAKURU_GRIZZLY_HILLS := 9615;
SET @GOSSIP_DRAKURU := 9707;
SET @GOSSIP_DRAKURUS_LAST_WISH := 11091;
SET @ITEM_DRAKURUS_ELIXIR := 35797;
SET @ITEM_ZIMBOS_MOJO := 35836;
SET @ITEM_FROZEN_MOJO := 35799;
SET @ITEM_DESPERATE_MOJO := 36743;
SET @ITEM_SACRED_MOJO := 36758;
SET @ITEM_ENDURING_MOJO := 38303;
SET @CGUID := 351390;
SET @OGUID := 45864;
SET @CGUID_DRAKURU_EVENT_INVISMAN_01 := 127493;
SET @CGUID_DRAKURU_EVENT_INVISMAN_02 := 127495;
SET @CGUID_DRAKURU_EVENT_INVISMAN_03 := 127496;
SET @CGUID_DRAKURU_EVENT_INVISMAN_04 := 127497;
SET @QUEST_VIAL_OF_VISIONS := 11990;
SET @QUEST_CLEANSING_DRAK_THARON := 30120;
SET @CORE_STRING_ID := 20001;
UPDATE `creature_template` SET `minlevel` = 70, `maxlevel` = 70, `exp` = 2, `faction_A` = 190, `faction_H` = 190, `npcflag` = 2, `mindmg` = 260, `maxdmg` = 390, `attackpower` = 97, `baseattacktime` = 2000, `unit_flags` = 33024 WHERE `entry` = @NPC_IMAGE_OF_DRAKURU;
DELETE FROM `creature` WHERE `id`=@NPC_IMAGE_OF_DRAKURU;
INSERT INTO `creature` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`spawndist`,`currentwaypoint`,`curhealth`,`curmana`,`MovementType`,`npcflag`,`unit_flags`,`dynamicflags`) VALUES
(@CGUID+0, @NPC_IMAGE_OF_DRAKURU, 600, 3, 1, 27135, 0, -515.714, -537.224, 12.916, 2.32129, 120, 0, 0, 6986, 0, 0, 0, 0, 0);
DELETE FROM `creature_queststarter` WHERE `quest` = @QUEST_CLEANSING_DRAK_THARON;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(@NPC_IMAGE_OF_DRAKURU, @QUEST_CLEANSING_DRAK_THARON);
DELETE FROM `gameobject` WHERE `id`=@GO_DRAKURUS_LAST_WISH;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(@OGUID+0, @GO_DRAKURUS_LAST_WISH, 571, 1, 1, 6185.99, -2029.7, 590.878, 0, 0, 0, 0, 1, 180, 255, 1);
DELETE FROM `gameobject` WHERE `id`=@GO_SPELLFOCUS_DRAKURUS_BRAZIER;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(@OGUID+1, @GO_SPELLFOCUS_DRAKURUS_BRAZIER, 600, 3, 1, -236.766, -614.774, 116.487, 1.5708, 0, 0, 0, 1, 120, 100, 1),
(@OGUID+2, @GO_SPELLFOCUS_DRAKURUS_BRAZIER, 571, 1, 1, 4523.94, -3472.9, 227.501, -0.802851, 0, 0, 0, 1, 120, 100, 1),
(@OGUID+3, @GO_SPELLFOCUS_DRAKURUS_BRAZIER, 571, 1, 1, 3386.26, -1805.32, 114.166, 1.79769, 0, 0, 0, 1, 120, 100, 1),
(@OGUID+4, @GO_SPELLFOCUS_DRAKURUS_BRAZIER, 571, 1, 1, 4242.92, -2036.32, 237.852, 1.43892, 0, 0, 0.65898, 0.752161, 120, 100, 1),
(@OGUID+5, @GO_SPELLFOCUS_DRAKURUS_BRAZIER, 571, 1, 1, 4599.71, -4876.96, 48.0632, -0.034906, 0, 0, 0, 1, 120, 100, 1),
(@OGUID+6, @GO_SPELLFOCUS_DRAKURUS_BRAZIER, 571, 1, 1, 4911.27, -4688.2, 33.5899, 3.93177, 0, 0, 0.922963, -0.38489, 120, 100, 1);
DELETE FROM `gameobject` WHERE `id`=@GO_DRAKURUS_BRAZIER;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(@OGUID+7, @GO_DRAKURUS_BRAZIER, 571, 1, 1, 4242.92, -2036.32, 237.852, 1.43892, 0, 0, 0.65898, 0.752161, 120, 0, 1),
(@OGUID+8, @GO_DRAKURUS_BRAZIER, 571, 1, 1, 4524.08, -3472.94, 227.389, 0.748555, 0, 0, 0.3656, 0.930772, 120, 0, 1),
(@OGUID+9, @GO_DRAKURUS_BRAZIER, 571, 1, 1, 4599.23, -4877.02, 48.0633, 6.27832, 0, 0, 0.922963, -0.38489, 120, 0, 1),
(@OGUID+10, @GO_DRAKURUS_BRAZIER, 571, 1, 1, 3386.26, -1805.32, 114.166, 1.79769, 0, 0, 0.922963, 1, 120, 0, 1);
DELETE FROM `gossip_menu_option` WHERE `menu_id` = @GOSSIP_DRAKURUS_LAST_WISH;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `action_script_id`, `box_coded`, `box_money`, `box_text`) VALUES
(@GOSSIP_DRAKURUS_LAST_WISH, 0, 0, "I'm ready.", 1, 1, 0, 0, 0, 0, 0, "");
DELETE FROM `spell_linked_spell` WHERE spell_trigger = @SPELL_SUMMON_DRAKURUS_IMAGE;
-- Reagent check
DELETE FROM `conditions` WHERE `SourceEntry` IN (@SPELL_REAGENT_CHECK_ZIMBOS_MOJO, @SPELL_REAGENT_CHECK_FROZEN_MOJO, @SPELL_REAGENT_CHECK_DESPERATE_MOJO, @SPELL_REAGENT_CHECK_SACRED_MOJO, @SPELL_ENVISION_DRAKURU) AND `SourceTypeOrReferenceId` = 17;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(17, 0, @SPELL_REAGENT_CHECK_ZIMBOS_MOJO, 0, 2, @ITEM_ZIMBOS_MOJO, 5, 0, @CORE_STRING_ID, "", ""),
(17, 0, @SPELL_REAGENT_CHECK_FROZEN_MOJO, 0, 2, @ITEM_FROZEN_MOJO, 5, 0, @CORE_STRING_ID, "", ""),
(17, 0, @SPELL_REAGENT_CHECK_DESPERATE_MOJO, 0, 2, @ITEM_DESPERATE_MOJO, 5, 0, @CORE_STRING_ID, "", ""),
(17, 0, @SPELL_REAGENT_CHECK_SACRED_MOJO, 0, 2, @ITEM_SACRED_MOJO , 5, 0, @CORE_STRING_ID, "", ""),
(17, 0, @SPELL_ENVISION_DRAKURU, 0, 2, @ITEM_ENDURING_MOJO, 5, 0, @CORE_STRING_ID, "", "");
REPLACE INTO `trinity_string` (`entry`, `content_default`) VALUES
(@CORE_STRING_ID, "You don't have the required Mojos.");
DELETE FROM `creature_loot_template` WHERE `item`=@ITEM_ENDURING_MOJO;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
(26447, @ITEM_ENDURING_MOJO, 100, 1, 0, 1, 1),
(26620, @ITEM_ENDURING_MOJO, 100, 1, 0, 1, 1),
(26639, @ITEM_ENDURING_MOJO, 100, 1, 0, 1, 1),
(27431, @ITEM_ENDURING_MOJO, 15, 1, 0, 1, 1),
(31339, @ITEM_ENDURING_MOJO, 100, 1, 0, 1, 1),
(31345, @ITEM_ENDURING_MOJO, 100, 1, 0, 1, 1);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=@SPELL_SUMMON_DRAKURUS_IMAGE;
-- Npc Drakuru will now have a gossip option to replace Drakuru's Elixir if player lost it
DELETE FROM `conditions` WHERE `SourceGroup` = @NPC_DRAKURU_GRIZZLY_HILLS AND `SourceTypeOrReferenceId` = 15 AND `ConditionTypeOrReference` = 26;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=@GOSSIP_DRAKURU_GRIZZLY_HILLS AND `SourceEntry`=1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,@SPELL_SUMMON_DRAKURUS_IMAGE,0,31,3,@NPC_DRAKURUS_BUNNY_01,0,0,1,'','Spell Summon Drakuru''s Image targets Drakuru''s Bunny 01'),
(13,1,@SPELL_SUMMON_DRAKURUS_IMAGE,1,31,3,@NPC_DRAKURUS_BUNNY_02,0,0,1,'','Spell Summon Drakuru''s Image targets Drakuru''s Bunny 02'),
(13,1,@SPELL_SUMMON_DRAKURUS_IMAGE,2,31,3,@NPC_DRAKURUS_BUNNY_03,0,0,1,'','Spell Summon Drakuru''s Image targets Drakuru''s Bunny 03'),
(13,1,@SPELL_SUMMON_DRAKURUS_IMAGE,3,31,3,@NPC_DRAKURUS_BUNNY_04,0,0,1,'','Spell Summon Drakuru''s Image targets Drakuru''s Bunny 04'),
(13,1,@SPELL_SUMMON_DRAKURUS_IMAGE,4,31,3,@NPC_DRAKURUS_BUNNY_05,0,0,1,'','Spell Summon Drakuru''s Image targets Drakuru''s Bunny 05'),
(15,@GOSSIP_DRAKURU_GRIZZLY_HILLS,1,0,8,@QUEST_VIAL_OF_VISIONS,0,0,0,0,'','Drakuru - Show gossip option if player has rewarded quest 11990'),
(15,@GOSSIP_DRAKURU_GRIZZLY_HILLS,1,0,8,@QUEST_CLEANSING_DRAK_THARON,0,0,1,0,'','Drakuru - Show gossip option if player has not rewarded quest 30120'),
(15,@GOSSIP_DRAKURU_GRIZZLY_HILLS,1,0,2,@ITEM_DRAKURUS_ELIXIR,1,1,1,0,'','Drakuru - Show gossip option if player has not item Drakuru''s Elixir');
DELETE FROM `smart_scripts` WHERE `entryorguid`=@NPC_DRAKURU_GRIZZLY_HILLS AND `source_type`=0 AND `id` IN (2,3);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_DRAKURUS_BUNNY_01,@NPC_DRAKURUS_BUNNY_02,@NPC_DRAKURUS_BUNNY_03,@NPC_DRAKURUS_BUNNY_04) AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@NPC_DRAKURU_GRIZZLY_HILLS,0,2,3,62,0,100,0,@GOSSIP_DRAKURU_GRIZZLY_HILLS,1,0,0,85,50021,0,0,0,0,0,7,0,0,0,0,0,0,0,'Drakuru - On gossip option select - Invoker spellcast Replace Drakuru''s Elixir'),
(@NPC_DRAKURU_GRIZZLY_HILLS,0,3,0,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0,'Drakuru - On gossip option select - Close gossip'),
(@NPC_DRAKURUS_BUNNY_01,0,0,0,8,0,100,0,@SPELL_SUMMON_DRAKURUS_IMAGE,0,0,0,11,47117,0,0,0,0,0,7,0,0,0,0,0,0,0,'Drakuru''s Bunny 01 - On spellhit - Spellcast Script Cast Summon Image of Drakuru'),
(@NPC_DRAKURUS_BUNNY_02,0,0,0,8,0,100,0,@SPELL_SUMMON_DRAKURUS_IMAGE,0,0,0,11,47149,0,0,0,0,0,7,0,0,0,0,0,0,0,'Drakuru''s Bunny 02 - On spellhit - Spellcast Script Cast Summon Image of Drakuru 02'),
(@NPC_DRAKURUS_BUNNY_03,0,0,0,8,0,100,0,@SPELL_SUMMON_DRAKURUS_IMAGE,0,0,0,11,47316,0,0,0,0,0,7,0,0,0,0,0,0,0,'Drakuru''s Bunny 03 - On spellhit - Spellcast Script Cast Summon Image of Drakuru 03'),
(@NPC_DRAKURUS_BUNNY_04,0,0,0,8,0,100,0,@SPELL_SUMMON_DRAKURUS_IMAGE,0,0,0,11,47405,0,0,0,0,0,7,0,0,0,0,0,0,0,'Drakuru''s Bunny 04 - On spellhit - Spellcast Script Cast Summon Image of Drakuru 04');
-- Creature Template update from sniff
UPDATE `creature_template` SET `faction_A`=14, `faction_H`=14, `speed_walk`=2, `speed_run`=0.992062, `unit_flags`=768 WHERE `entry`=@NPC_LICH_KING;
UPDATE `creature_template` SET `gossip_menu_id`=@GOSSIP_DRAKURU, `faction_A`=190, `faction_H`=190, `speed_walk`=2, `npcflag`=`npcflag`|1, `unit_flags`=33024 WHERE `entry`=@NPC_DRAKURU;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (@NPC_DRAKURUS_BUNNY_05,@NPC_DRAKURU,@NPC_LICH_KING);
UPDATE `creature_template` SET `AIName`='SmartAI', `unit_flags` = 33554688, `dynamicflags` = 0, `flags_extra` = 0 WHERE `entry` = @NPC_DRAKURU_EVENT_INVISMAN;
UPDATE `creature` SET `spawntimesecs` = 60, `spawndist` = 0, `MovementType` = 0, `modelid` = 19595 WHERE `id` = @NPC_DRAKURU_EVENT_INVISMAN;
-- Gossip Menu insert from sniff
DELETE FROM `gossip_menu` WHERE `entry`=@GOSSIP_DRAKURU AND `text_id`=13265;
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES
(@GOSSIP_DRAKURU,13265);
DELETE FROM `creature_equip_template` WHERE `entry`=@NPC_LICH_KING;
INSERT INTO `creature_equip_template` (`entry`,`itemEntry1`,`itemEntry2`,`itemEntry3`) VALUES
(@NPC_LICH_KING,33475,0,0);
UPDATE `creature_model_info` SET `bounding_radius`=2.5, `combat_reach`=2.5 WHERE `modelid`=28122;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=@SPELL_ARTHAS_SCOURGE_DRAKURU;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,@SPELL_ARTHAS_SCOURGE_DRAKURU,0,0,31,0,3,@NPC_DRAKURU,0,0,0,'','Spell Arthas Scourge Drakuru targets Drakuru');
-- Creature text insert from sniff
DELETE FROM `creature_text` WHERE `entry` IN (@NPC_DRAKURU,@NPC_LICH_KING);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@NPC_DRAKURU,0,0,'Ahh,  Back in Drak''Tharon at last!',12,0,100,71,0,14006,'Drakuru'),
(@NPC_DRAKURU,1,0,'Drakuru casts his gaze down on Drak''Tharon Keep.',16,0,100,0,0,0,'Drakuru'),
(@NPC_DRAKURU,2,0,'Ya done well, mon....',12,0,100,0,0,14007,'Drakuru'),
(@NPC_DRAKURU,3,0,'Ya surpassed my greatest hopes.',12,0,100,0,0,14008,'Drakuru'),
(@NPC_DRAKURU,4,0,'For your efforts, you be gettin'' da greatest of rewards....',12,0,100,0,0,14009,'Drakuru'),
(@NPC_DRAKURU,5,0,'Revelation!',12,0,100,5,0,14010,'Drakuru'),
(@NPC_DRAKURU,6,0,'Be still, friend, and behold da truth of things!',12,0,100,0,0,14011,'Drakuru'),
(@NPC_DRAKURU,7,0,'Master, my mission be complete.',12,0,100,0,0,14012,'Drakuru'),
(@NPC_DRAKURU,8,0,'With da help of these mortals, dis region been cleansed of all who oppose us.',12,0,100,0,0,14013,'Drakuru'),
(@NPC_DRAKURU,9,0,'As you wish, master.',12,0,100,396,0,14014,'Drakuru'),
(@NPC_DRAKURU,10,0,'Forgive my deception, mon. It all been for your own good.',12,0,100,396,0,14015,'Drakuru'),
(@NPC_DRAKURU,11,0,'Ya needed ta prove yer worthiness....',12,0,100,396,0,14016,'Drakuru'),
(@NPC_DRAKURU,12,0,'I be needin'' worthy underlings in Zul''Drak, mon. Ones ready to wield real power.',12,0,100,396,0,14017,'Drakuru'),
(@NPC_DRAKURU,13,0,'You see for yourself now. Da Lich King be generous to dem who obey.',12,0,100,396,0,14018,'Drakuru'),
(@NPC_DRAKURU,14,0,'Follow dis path, mon, and soon you be tastin'' immortality!',12,0,100,396,0,14019,'Drakuru'),
(@NPC_LICH_KING,0,0,'You have done well, Drakuru.',12,0,100,396,0,14749,'The Lich King'),
(@NPC_LICH_KING,1,0,'Your betrayal of the Drakkari Empire has borne me a new army.',12,0,100,396,0,14750,'The Lich King'),
(@NPC_LICH_KING,2,0,'Your army....',12,0,100,0,0,14751,'The Lich King'),
(@NPC_LICH_KING,3,0,'Arise, and accept my gift.',12,0,100,396,0,14752,'The Lich King'),
(@NPC_LICH_KING,4,0,'I charge you now with the cleansing of Zul''Drak, Drakuru.',12,0,100,397,0,14753,'The Lich King'),
(@NPC_LICH_KING,5,0,'Fail me and it shall be your undoing...',12,0,100,396,0,14754,'The Lich King'),
(@NPC_LICH_KING,6,0,'Succeed, and even greater power shall be yours!',12,0,100,396,0,14755,'The Lich King');
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_DRAKURUS_BUNNY_05,@NPC_DRAKURU,@NPC_LICH_KING,-127497,-127496,-127495,-127493) AND `source_type`=0;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@NPC_DRAKURU_EVENT_INVISMAN*100,@NPC_DRAKURU*100,@NPC_DRAKURU*100+1,@NPC_LICH_KING*100) AND `source_type`=9;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@NPC_DRAKURUS_BUNNY_05,0,0,0,8,0,100,0,@SPELL_SUMMON_DRAKURUS_IMAGE,0,0,0,11,@SPELL_SUMMON_IMAGE_OF_DRAKURU_05,0,0,0,0,0,7,0,0,0,0,0,0,0,'Drakuru''s Bunny 05 - On spellhit - Spellcast Script Cast Summon Image of Drakuru 05'),
(@NPC_DRAKURU,0,0,0,54,0,100,0,0,0,0,0,80,@NPC_DRAKURU*100+1,2,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - On update - Run script'),
(@NPC_DRAKURU,0,1,2,40,0,100,0,1,0,0,0,54,2000,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - On WP 1 - Pause movement 2 seconds'),
(@NPC_DRAKURU,0,2,0,61,0,100,0,0,0,0,0,1,0,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru - On WP 1 - Say line'),
(@NPC_DRAKURU,0,3,4,40,0,100,0,5,0,0,0,54,8000,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - On WP 5 - Pause movement 8 seconds'),
(@NPC_DRAKURU,0,4,5,61,0,100,0,0,0,0,0,1,1,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru - On WP 5 - Say line'),
(@NPC_DRAKURU,0,5,0,61,0,100,0,0,0,0,0,80,@NPC_DRAKURU*100,2,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - On WP 5 - Run script'),
(@NPC_DRAKURU,0,6,7,40,0,100,0,8,0,0,0,54,4000,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - On WP 8 - Pause movement 4 seconds'),
(@NPC_DRAKURU,0,7,8,61,0,100,0,0,0,0,0,1,3,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru - On WP 8 - Say line'),
(@NPC_DRAKURU,0,8,0,61,0,100,0,0,0,0,0,90,8,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - On WP 8 - Set unit_field_bytes1'),
(@NPC_DRAKURU,0,9,10,40,0,100,0,9,0,0,0,54,4000,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - On WP 9 - Pause movement 4 seconds'),
(@NPC_DRAKURU,0,10,0,61,0,100,0,0,0,0,0,90,8,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - On WP 9 - Set unit_field_bytes1'),
(@NPC_DRAKURU,0,11,12,40,0,100,0,10,0,0,0,54,3000,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - On WP 10 - Pause movement 3 seconds'),
(@NPC_DRAKURU,0,12,13,61,0,100,0,0,0,0,0,1,4,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru - On WP 10 - Say line'),
(@NPC_DRAKURU,0,13,0,61,0,100,0,0,0,0,0,90,8,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - On WP 10 - Set unit_field_bytes1'),
(@NPC_DRAKURU,0,14,15,40,0,100,0,12,0,0,0,55,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - On WP 12 - Stop movement'),
(@NPC_DRAKURU,0,15,16,61,0,100,0,0,0,0,0,66,0,0,0,0,0,0,8,0,0,0,0,0,0,4.694936,'Drakuru - On WP 12 - Set orientation'),
(@NPC_DRAKURU,0,16,0,61,0,100,0,0,0,0,0,1,5,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru - On WP 12 - Say line'),
(@NPC_DRAKURU,0,18,0,8,0,100,0,@SPELL_ARTHAS_SCOURGE_DRAKURU,0,0,0,11,@SPELL_DRAKURU_TRANSFORM,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - On spellhit Arthas Scourge Drakuru - Spellcast Drakuru Transform'),
(@NPC_DRAKURU,0,19,0,1,0,100,0,300000,300000,300000,300000,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru - OOC - Delayed Despawn'),
(@NPC_LICH_KING,0,0,0,54,0,100,0,0,0,0,0,53,0,@NPC_LICH_KING,0,0,0,0,1,0,0,0,0,0,0,0,'The Lich King - Just summoned - Start WP movement'),
(@NPC_LICH_KING,0,1,2,40,0,100,0,2,0,0,0,54,83000,0,0,0,0,0,1,0,0,0,0,0,0,0,'The Lich King - On WP 2 - Pause movement 83 seconds'),
(@NPC_LICH_KING,0,2,0,61,0,100,0,0,0,0,0,80,@NPC_LICH_KING*100,2,0,0,0,0,1,0,0,0,0,0,0,0,'The Lich King - On WP 2 - Run script'),
(@NPC_LICH_KING,0,3,4,40,0,100,0,3,0,0,0,45,0,2,0,0,0,0,10,@CGUID_DRAKURU_EVENT_INVISMAN_02,0,0,0,0,0,0,'The Lich King - On WP 3 - Despawn'),
(@NPC_LICH_KING,0,4,0,61,0,100,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'The Lich King - On WP 3 - Despawn'),
(-127497,0,0,1,38,0,100,0,0,1,0,0,11,@SPELL_RED_LIGHTNING_BOLT,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drak''Tharon - Drakuru Event Invisman 00 - On data 0 1 - Spellcast Red Lightning Bolt'),
(-127497,0,1,0,61,0,100,0,0,0,0,0,45,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drak''Tharon - Drakuru Event Invisman 00 - On data 0 1 - Set data 0 0'),
(-127496,0,0,1,38,0,100,0,0,1,0,0,11,@SPELL_RED_LIGHTNING_BOLT,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drak''Tharon - Drakuru Event Invisman 00 - On data 0 1 - Spellcast Red Lightning Bolt'),
(-127496,0,1,0,61,0,100,0,0,0,0,0,45,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drak''Tharon - Drakuru Event Invisman 00 - On data 0 1 - Set data 0 0'),
(-127493,0,0,1,38,0,100,0,0,1,0,0,11,@SPELL_RED_LIGHTNING_BOLT,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drak''Tharon - Drakuru Event Invisman 00 - On data 0 1 - Spellcast Red Lightning Bolt'),
(-127493,0,1,0,61,0,100,0,0,0,0,0,45,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drak''Tharon - Drakuru Event Invisman 00 - On data 0 1 - Set data 0 0'),
(-127495,0,0,0,38,0,100,0,0,1,0,0,11,@SPELL_ARTHAS_PORTAL,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drak''Tharon - Drakuru Event Invisman 00 - On data 0 1 - Spellcast Arthas Portal'),
(-127495,0,1,2,38,0,100,0,0,2,0,0,80,@NPC_DRAKURU_EVENT_INVISMAN*100,2,0,0,0,0,1,0,0,0,0,0,0,0,'Drak''Tharon - Drakuru Event Invisman 00 - On data 0 2 set - Start script'),
(-127495,0,2,0,61,0,100,0,0,0,0,0,45,0,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drak''Tharon - Drakuru Event Invisman 00 - On data 0 2 set - Set data 0 0'),
(@NPC_DRAKURU*100,9,0,0,0,0,100,0,6000,6000,0,0,5,21,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru script - Play emote applaud'),
(@NPC_DRAKURU*100,9,1,0,0,0,100,0,2000,2000,0,0,1,2,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru script - Say line'),
(@NPC_DRAKURU*100,9,2,0,0,0,100,0,6500,6500,0,0,50,@GO_EYE_OF_THE_PROPHET,22.5,0,0,0,0,8,0,0,0,-241.5434,-675.4514,132.2164,-1.029743,'Drakuru script - Summon gameobject'),
(@NPC_DRAKURU*100,9,3,0,0,0,100,0,6000,6000,0,0,50,@GO_HEART_OF_THE_ANCIENTS,15.5,0,0,0,0,8,0,0,0,-235.8484,-680.4561,131.885,-2.792518,'Drakuru script - Summon gameobject'),
(@NPC_DRAKURU*100,9,4,0,0,0,100,0,5000,5000,0,0,50,@GO_ANCIENT_DRAKKARI_TABLETS,11,0,0,0,0,8,0,0,0,-233.977,-673.1368,132.0999,0.7853968,'Drakuru script - Summon gameobject'),
(@NPC_DRAKURU*100,9,5,0,0,0,100,0,6000,6000,0,0,11,@SPELL_SHADOW_CHANNELING,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru script - Spellcast Shadow Channelling (10 sec)'),
(@NPC_DRAKURU*100,9,6,0,0,0,100,0,5000,5000,0,0,45,0,1,0,0,0,0,10,@CGUID_DRAKURU_EVENT_INVISMAN_04,0,0,0,0,0,0,'Drakuru script - Set data 0 1'),
(@NPC_DRAKURU*100,9,7,0,0,0,100,0,0,0,0,0,45,0,1,0,0,0,0,10,@CGUID_DRAKURU_EVENT_INVISMAN_03,0,0,0,0,0,0,'Drakuru script - Set data 0 1'),
(@NPC_DRAKURU*100,9,8,0,0,0,100,0,0,0,0,0,45,0,1,0,0,0,0,10,@CGUID_DRAKURU_EVENT_INVISMAN_01,0,0,0,0,0,0,'Drakuru script - Set data 0 1'),
(@NPC_DRAKURU*100,9,9,0,0,0,100,0,4000,4000,0,0,45,0,1,0,0,0,0,10,@CGUID_DRAKURU_EVENT_INVISMAN_02,0,0,0,0,0,0,'Drakuru script - Set data 0 1'),
(@NPC_DRAKURU*100,9,10,0,0,0,100,0,1000,1000,0,0,1,6,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru script - Say line'),
(@NPC_DRAKURU*100,9,11,0,0,0,100,0,5000,5000,0,0,12,@NPC_LICH_KING,8,0,0,0,0,8,0,0,0,-237.1671,-702.1379,128.8857,1.570796,'Drakuru script - Summon Lich King'),
(@NPC_DRAKURU*100,9,12,0,0,0,100,0,4000,4000,0,0,90,8,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru script - Set unit_field_bytes1'),
(@NPC_DRAKURU*100,9,13,0,0,0,100,0,2000,2000,0,0,1,7,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru script - Say line'),
(@NPC_DRAKURU*100,9,14,0,0,0,100,0,6000,6000,0,0,1,8,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru script - Say line'),
(@NPC_DRAKURU*100,9,15,0,0,0,100,0,33000,33000,0,0,91,8,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru script - Remove unit_field_bytes1'),
(@NPC_DRAKURU*100,9,16,0,0,0,100,0,6000,6000,0,0,5,15,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru script - Play emote roar'),
(@NPC_DRAKURU*100,9,17,0,0,0,100,0,0,0,0,0,4,3326,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru script - Play sound roar'),
(@NPC_DRAKURU*100,9,18,0,0,0,100,0,12000,12000,0,0,1,9,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru script - Say line'),
(@NPC_DRAKURU*100,9,19,0,0,0,100,0,27000,27000,0,0,66,0,0,0,0,0,0,8,0,0,0,0,0,0,2.70526,'Drakuru script - Set orientation'),
(@NPC_DRAKURU*100,9,20,0,0,0,100,0,7000,7000,0,0,1,10,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru script - Say line'),
(@NPC_DRAKURU*100,9,21,0,0,0,100,0,8000,8000,0,0,1,11,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru script - Say line'),
(@NPC_DRAKURU*100,9,22,0,0,0,100,0,8000,8000,0,0,1,12,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru script - Say line'),
(@NPC_DRAKURU*100,9,23,0,0,0,100,0,11000,11000,0,0,1,13,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru script - Say line'),
(@NPC_DRAKURU*100,9,24,0,0,0,100,0,7000,7000,0,0,1,14,0,0,0,0,0,23,0,0,0,0,0,0,0,'Drakuru script - Say line'),
(@NPC_DRAKURU*100,9,25,0,0,0,100,0,0,0,0,0,81,3,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru script - Set npcflag'),
(@NPC_DRAKURU*100+1,9,0,0,0,0,100,0,0,0,0,0,83,3,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru script - Remove npcflag'),
(@NPC_DRAKURU*100+1,9,1,0,0,0,100,0,3000,3000,0,0,53,0,@NPC_DRAKURU,0,0,0,0,1,0,0,0,0,0,0,0,'Drakuru script - Start WP movement'),
(@NPC_DRAKURU_EVENT_INVISMAN*100,9,0,0,0,0,100,0,5000,5000,0,0,28,@SPELL_ARTHAS_PORTAL,0,0,0,0,0,1,0,0,0,0,0,0,0,'Drak''Tharon - Drakuru Event Invisman 00 script - Remove aura Arthas Portal'),
(@NPC_LICH_KING*100,9,0,0,0,0,100,0,15000,15000,0,0,1,0,0,0,0,0,0,23,0,0,0,0,0,0,0,'The Lich King script - Say line'),
(@NPC_LICH_KING*100,9,1,0,0,0,100,0,6000,6000,0,0,1,1,0,0,0,0,0,23,0,0,0,0,0,0,0,'The Lich King script - Say line'),
(@NPC_LICH_KING*100,9,2,0,0,0,100,0,10000,10000,0,0,1,2,0,0,0,0,0,23,0,0,0,0,0,0,0,'The Lich King script - Say line'),
(@NPC_LICH_KING*100,9,3,0,0,0,100,0,6000,6000,0,0,1,3,0,0,0,0,0,23,0,0,0,0,0,0,0,'The Lich King script - Say line'),
(@NPC_LICH_KING*100,9,4,0,0,0,100,0,5000,5000,0,0,11,@SPELL_ARTHAS_SCOURGE_DRAKURU,0,0,0,0,0,9,@NPC_DRAKURU,0,10,0,0,0,0,'The Lich King script - Spellcast Arthas Scourge Drakuru'),
(@NPC_LICH_KING*100,9,5,0,0,0,100,0,8000,8000,0,0,1,4,0,0,0,0,0,23,0,0,0,0,0,0,0,'The Lich King script - Say line'),
(@NPC_LICH_KING*100,9,6,0,0,0,100,0,16000,16000,0,0,1,5,0,0,0,0,0,23,0,0,0,0,0,0,0,'The Lich King script - Say line'),
(@NPC_LICH_KING*100,9,7,0,0,0,100,0,6000,6000,0,0,1,6,0,0,0,0,0,23,0,0,0,0,0,0,0,'The Lich King script - Say line');
DELETE FROM `creature_template_bytes` WHERE `entry` IN (@NPC_DRAKURU,@NPC_LICH_KING,@NPC_IMAGE_OF_DRAKURU);
INSERT INTO `creature_template_bytes` (`entry`,`index`,`bytes`) VALUES
(@NPC_DRAKURU,0,1),
(@NPC_LICH_KING,0,1),
(@NPC_IMAGE_OF_DRAKURU,0,65536),
(@NPC_IMAGE_OF_DRAKURU,1,1);
DELETE FROM `spell_scripts` WHERE `id`=@SPELL_SUMMON_IMAGE_OF_DRAKURU_05;
INSERT INTO `spell_scripts` (`id`,`effIndex`,`delay`,`command`,`datalong`,`datalong2`,`dataint`,`x`,`y`,`z`,`o`) VALUES
(@SPELL_SUMMON_IMAGE_OF_DRAKURU_05,0,0,15,@SPELL_ENVISION_DRAKURU,2,0,0,0,0,0); -- Script Cast Summon Image of Drakuru - Spellcast Envision Drakuru
DELETE FROM `spell_linked_spell` WHERE `spell_trigger`=@SPELL_ENVISION_DRAKURU;
INSERT INTO `spell_linked_spell` (`spell_trigger`,`spell_effect`,`type`,`comment`) VALUES
(@SPELL_ENVISION_DRAKURU,@SPELL_SUMMON_DRAKURU,1,'On Envision Drakuru - Spellcast Summon Drakuru');
DELETE FROM `waypoints` WHERE `entry` IN (@NPC_DRAKURU,@NPC_LICH_KING);
INSERT INTO `waypoints` (`entry`,`pointid`,`position_x`,`position_y`,`position_z`,`point_comment`) VALUES
(@NPC_DRAKURU, 1,-240.1569,-630.3474,116.4973,'pause and text'),
(@NPC_DRAKURU, 2,-237.9522,-652.9613,131.131,''),
(@NPC_DRAKURU, 3,-252.4211,-663.5404,131.2025,''),
(@NPC_DRAKURU, 4,-261.2747,-667.5787,131.1916,''),
(@NPC_DRAKURU, 5,-264.9144,-667.5964,131.1769,'pause and text'),
(@NPC_DRAKURU, 6,-258.2646,-669.388,131.1983,''),
(@NPC_DRAKURU, 7,-248.6646,-674.2229,132.1737,''),
(@NPC_DRAKURU, 8,-243.7752,-674.9374,131.8365,'pause'),
(@NPC_DRAKURU, 9,-236.3793,-678.6719,131.8578,'pause'),
(@NPC_DRAKURU,10,-235.4743,-674.3039,131.8569,'pause'),
(@NPC_DRAKURU,11,-234.869,-674.1355,131.8544,''),
(@NPC_DRAKURU,12,-237.0977,-676.1853,131.8683,''),
(@NPC_LICH_KING,1,-237.4704,-689.8357,129.5296,''),
(@NPC_LICH_KING,2,-237.2737,-686.5334,132.174,'pause'),
(@NPC_LICH_KING,3,-237.0624,-700.3822,130.4357,'');
UPDATE `quest_template` SET `SpecialFlags` = 0 WHERE `Id` = @QUEST_CLEANSING_DRAK_THARON;