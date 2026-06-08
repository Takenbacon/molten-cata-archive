-- [SQL] [Kysio's report] [10299] Quests - My Son, the Prince scripted
SET @ENTRY_ANDUIN := 1747;
SET @GOSSIP := 11874;
SET @NPC_TEXT0 := 16641;
SET @NPC_TEXT1 := 16642;
SET @NPC_TEXT2 := 16682;
SET @QUEST_MY_SON_THE_PRINCE := 26960;
SET @QUEST_RALLYING_THE_FLEET := 26975;
UPDATE `creature_template` SET `AIName` = "SmartAI", `gossip_menu_id` = @GOSSIP, `npcflag` = 3 WHERE `entry` = @ENTRY_ANDUIN;
DELETE FROM `gossip_menu_option` WHERE `menu_id` = @GOSSIP;
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
(@GOSSIP,0,0,"Come with me, your Highness.",1,1,0,0,0,0,""), -- Death Knight
(@GOSSIP,1,0,"Come with me, your Highness.",1,1,0,0,0,0,""), -- Druid
(@GOSSIP,2,0,"Come with me, your Highness.",1,1,0,0,0,0,""), -- Hunter
(@GOSSIP,3,0,"Come with me, your Highness.",1,1,0,0,0,0,""), -- Mage
(@GOSSIP,4,0,"Come with me, your Highness.",1,1,0,0,0,0,""), -- Paladin
(@GOSSIP,5,0,"Come with me, your Highness.",1,1,0,0,0,0,""), -- Priest
(@GOSSIP,6,0,"Come with me, your Highness.",1,1,0,0,0,0,""), -- Rogue
(@GOSSIP,7,0,"Come with me, your Highness.",1,1,0,0,0,0,""), -- Shaman
(@GOSSIP,8,0,"Come with me, your Highness.",1,1,0,0,0,0,""), -- Warlock
(@GOSSIP,9,0,"Come with me, your Highness.",1,1,0,0,0,0,""); -- Warrior
DELETE FROM `smart_scripts` WHERE  `entryorguid` = @ENTRY_ANDUIN AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY_ANDUIN, 0, 0, 0, 62, 0, 100, 0, @GOSSIP, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Say Line 0"), -- Death Knight
(@ENTRY_ANDUIN, 0, 1, 0, 62, 0, 100, 0, @GOSSIP, 0, 0, 0, 33, 44692, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - KC"),
(@ENTRY_ANDUIN, 0, 2, 0, 62, 0, 100, 0, @GOSSIP, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Close Gossip"),
(@ENTRY_ANDUIN, 0, 3, 0, 62, 0, 100, 0, @GOSSIP, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Say Line 0"), -- Druid
(@ENTRY_ANDUIN, 0, 4, 0, 62, 0, 100, 0, @GOSSIP, 1, 0, 0, 33, 44692, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - KC"),
(@ENTRY_ANDUIN, 0, 5, 0, 62, 0, 100, 0, @GOSSIP, 1, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Close Gossip"),
(@ENTRY_ANDUIN, 0, 6, 0, 62, 0, 100, 0, @GOSSIP, 2, 0, 0, 1, 2, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Say Line 0"), -- Hunter
(@ENTRY_ANDUIN, 0, 7, 0, 62, 0, 100, 0, @GOSSIP, 2, 0, 0, 33, 44692, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - KC"),
(@ENTRY_ANDUIN, 0, 8, 0, 62, 0, 100, 0, @GOSSIP, 2, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Close Gossip"),
(@ENTRY_ANDUIN, 0, 9, 0, 62, 0, 100, 0, @GOSSIP, 3, 0, 0, 1, 3, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Say Line 0"), -- Mage
(@ENTRY_ANDUIN, 0, 10, 0, 62, 0, 100, 0, @GOSSIP, 3, 0, 0, 33, 44692, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - KC"),
(@ENTRY_ANDUIN, 0, 11, 0, 62, 0, 100, 0, @GOSSIP, 3, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Close Gossip"),
(@ENTRY_ANDUIN, 0, 12, 0, 62, 0, 100, 0, @GOSSIP, 4, 0, 0, 1, 4, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Say Line 0"), -- Paladin
(@ENTRY_ANDUIN, 0, 13, 0, 62, 0, 100, 0, @GOSSIP, 4, 0, 0, 33, 44692, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - KC"),
(@ENTRY_ANDUIN, 0, 14, 0, 62, 0, 100, 0, @GOSSIP, 4, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Close Gossip"),
(@ENTRY_ANDUIN, 0, 15, 0, 62, 0, 100, 0, @GOSSIP, 5, 0, 0, 1, 5, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Say Line 0"), -- Priest
(@ENTRY_ANDUIN, 0, 16, 0, 62, 0, 100, 0, @GOSSIP, 5, 0, 0, 33, 44692, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - KC"),
(@ENTRY_ANDUIN, 0, 17, 0, 62, 0, 100, 0, @GOSSIP, 5, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Close Gossip"),
(@ENTRY_ANDUIN, 0, 18, 0, 62, 0, 100, 0, @GOSSIP, 6, 0, 0, 1, 6, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Say Line 0"), -- Rogue
(@ENTRY_ANDUIN, 0, 19, 0, 62, 0, 100, 0, @GOSSIP, 6, 0, 0, 33, 44692, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - KC"),
(@ENTRY_ANDUIN, 0, 20, 0, 62, 0, 100, 0, @GOSSIP, 6, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Close Gossip"),
(@ENTRY_ANDUIN, 0, 21, 0, 62, 0, 100, 0, @GOSSIP, 7, 0, 0, 1, 7, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Say Line 0"), -- Shaman
(@ENTRY_ANDUIN, 0, 22, 0, 62, 0, 100, 0, @GOSSIP, 7, 0, 0, 33, 44692, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - KC"),
(@ENTRY_ANDUIN, 0, 23, 0, 62, 0, 100, 0, @GOSSIP, 7, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Close Gossip"),
(@ENTRY_ANDUIN, 0, 24, 0, 62, 0, 100, 0, @GOSSIP, 8, 0, 0, 1, 8, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Say Line 0"), -- Warlock
(@ENTRY_ANDUIN, 0, 25, 0, 62, 0, 100, 0, @GOSSIP, 8, 0, 0, 33, 44692, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - KC"),
(@ENTRY_ANDUIN, 0, 26, 0, 62, 0, 100, 0, @GOSSIP, 8, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Close Gossip"),
(@ENTRY_ANDUIN, 0, 27, 0, 62, 0, 100, 0, @GOSSIP, 9, 0, 0, 1, 9, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Say Line 0"), -- Warrior
(@ENTRY_ANDUIN, 0, 28, 0, 62, 0, 100, 0, @GOSSIP, 9, 0, 0, 33, 44692, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - KC"),
(@ENTRY_ANDUIN, 0, 29, 0, 62, 0, 100, 0, @GOSSIP, 9, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Nepenthe-Anduin Wrynn - On gossip select - Close Gossip");
DELETE FROM `creature_text` WHERE `entry` = @ENTRY_ANDUIN;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY_ANDUIN,0,0,"$N, I remember when you first came to see my father after the battle for Ebon Hold. I'm glad you're still with us.",12,0,100,0,0,0,"Anduin Wrynn"), -- Death Knight
(@ENTRY_ANDUIN,1,0,"I've always wondered what it would be like to be a druid. Where do your clothes go when you change into a bear?",12,0,100,0,0,0,"Anduin Wrynn"), -- Druid
(@ENTRY_ANDUIN,2,0,"So you're a hunter? My father has taught me to be pretty handy with a bow, myself.",12,0,100,0,0,0,"Anduin Wrynn"), -- Hunter
(@ENTRY_ANDUIN,3,0,"You're a mage, like Jaina Proudmoore? How long have you studied the arcane? It seems so difficult to master.",12,0,100,0,0,0,"Anduin Wrynn"), -- Mage
(@ENTRY_ANDUIN,4,0,"You're a paladin? Highlord Fordragon was, as well. He taught me a great deal. I... I still miss him.",12,0,100,0,0,0,"Anduin Wrynn"), -- Paladin
(@ENTRY_ANDUIN,5,0,"I'm training to be a priest, myself. One day I hope I can command as much power as you.",12,0,100,0,0,0,"Anduin Wrynn"), -- Priest
(@ENTRY_ANDUIN,6,0,"This is great, I never get to talk to Stormwind's rogues. They're always so quiet and secretive...",12,0,100,0,0,0,"Anduin Wrynn"), -- Rogue
(@ENTRY_ANDUIN,7,0,"What's it like to be a shaman? I met Thrall once. My father doesn't trust him but he seemed very wise.",12,0,100,0,0,0,"Anduin Wrynn"), -- Shaman
(@ENTRY_ANDUIN,8,0,"Being a powerful warlock must be hard. Do you ever worry you'll lose control of one of your demons?",12,0,100,0,0,0,"Anduin Wrynn"), -- Warlock
(@ENTRY_ANDUIN,9,0,"You're one of the fiercest-looking warriors I've ever seen, $N!",12,0,100,0,0,0,"Anduin Wrynn"), -- Warrior
(@ENTRY_ANDUIN,10,0,"Can I help you with the Twilight's Hammer investigation? We don't have to tell my father...",15,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,11,0,"$N, you did it. It looks like they're fleeing.",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,12,0,"All of our explosives are missing!? $N, something sinister is definitely happening here.",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,13,0,"Are you often sent to gather things for people? I suppose a hero's work is never done.",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,14,0,"Does this feel like a wild goose chase to you? These workers don't know anything!",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,15,0,"Father, watch out!",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,16,0,"Fight them back - I can't hold this shield up much longer!",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,17,0,"Here we go. Nobody here will question it if the Prince wants to glance through some files.",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,18,0,"Hmmmm... no valuable information there.",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,19,0,"Hmmmm....",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,20,0,"Look out - I see another!",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,21,0,"Some sort of rituals were performed at this altar. It looks like a kind of pagan initiation ritual that Velen once told me about. Bloody. Disgusting.",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,22,0,"This is all wrong. There's nothing in here about the Twilight's Hammer. What is Samuelson playing at?",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,23,0,"This is the place. Samuelson's files should be on the third floor, all the way up the spiral staircase.",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,24,0,"What IS this place? Ugh, and that smell...",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,25,0,"Who do you think - wait - $N, look out behind you!",12,0,100,0,0,0,"Anduin Wrynn"),
(@ENTRY_ANDUIN,26,0,"You really have a way with people, $N. They fear and respect you.",12,0,100,0,0,0,"Anduin Wrynn");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (14, 15) AND `SourceGroup` = @GOSSIP;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(14, @GOSSIP, @NPC_TEXT0, 0, 0, 14, 0, @QUEST_MY_SON_THE_PRINCE, 0, 0, 0, 0, "", "Show gossip menu if player doesn't have quest"),
(14, @GOSSIP, @NPC_TEXT1, 0, 0, 9, 0, @QUEST_MY_SON_THE_PRINCE, 0, 0, 0, 0, "", "Show gossip menu if player has quest"),
(14, @GOSSIP, @NPC_TEXT2, 0, 0, 9, 0, @QUEST_RALLYING_THE_FLEET, 0, 0, 0, 0, "", "Show gossip menu if player has quest"),
(15, @GOSSIP, 0, 0, 0, 9, 0, @QUEST_MY_SON_THE_PRINCE, 0, 0, 0, 0, "", "Show gossip if player has quest"), -- Death Knight
(15, @GOSSIP, 0, 0, 0, 15, 0, 32, 0, 0, 0, 0, "", "Show gossip if player is the right class"),
(15, @GOSSIP, 1, 0, 0, 9, 0, @QUEST_MY_SON_THE_PRINCE, 0, 0, 0, 0, "", "Show gossip if player has quest"), -- Druid
(15, @GOSSIP, 1, 0, 0, 15, 0, 1024, 0, 0, 0, 0, "", "Show gossip if player is the right class"),
(15, @GOSSIP, 2, 0, 0, 9, 0, @QUEST_MY_SON_THE_PRINCE, 0, 0, 0, 0, "", "Show gossip if player has quest"), -- Hunter
(15, @GOSSIP, 2, 0, 0, 15, 0, 4, 0, 0, 0, 0, "", "Show gossip if player is the right class"),
(15, @GOSSIP, 3, 0, 0, 9, 0, @QUEST_MY_SON_THE_PRINCE, 0, 0, 0, 0, "", "Show gossip if player has quest"), -- Mage
(15, @GOSSIP, 3, 0, 0, 15, 0, 128, 0, 0, 0, 0, "", "Show gossip if player is the right class"),
(15, @GOSSIP, 4, 0, 0, 9, 0, @QUEST_MY_SON_THE_PRINCE, 0, 0, 0, 0, "", "Show gossip if player has quest"), -- Paladin
(15, @GOSSIP, 4, 0, 0, 15, 0, 2, 0, 0, 0, 0, "", "Show gossip if player is the right class"),
(15, @GOSSIP, 5, 0, 0, 9, 0, @QUEST_MY_SON_THE_PRINCE, 0, 0, 0, 0, "", "Show gossip if player has quest"), -- Priest
(15, @GOSSIP, 5, 0, 0, 15, 0, 16, 0, 0, 0, 0, "", "Show gossip if player is the right class"),
(15, @GOSSIP, 6, 0, 0, 9, 0, @QUEST_MY_SON_THE_PRINCE, 0, 0, 0, 0, "", "Show gossip if player has quest"), -- Rogue
(15, @GOSSIP, 6, 0, 0, 15, 0, 8, 0, 0, 0, 0, "", "Show gossip if player is the right class"),
(15, @GOSSIP, 7, 0, 0, 9, 0, @QUEST_MY_SON_THE_PRINCE, 0, 0, 0, 0, "", "Show gossip if player has quest"), -- Shaman
(15, @GOSSIP, 7, 0, 0, 15, 0, 64, 0, 0, 0, 0, "", "Show gossip if player is the right class"),
(15, @GOSSIP, 8, 0, 0, 9, 0, @QUEST_MY_SON_THE_PRINCE, 0, 0, 0, 0, "", "Show gossip if player has quest"), -- Warlock
(15, @GOSSIP, 8, 0, 0, 15, 0, 256, 0, 0, 0, 0, "", "Show gossip if player is the right class"),
(15, @GOSSIP, 9, 0, 0, 9, 0, @QUEST_MY_SON_THE_PRINCE, 0, 0, 0, 0, "", "Show gossip if player has quest"), -- Warrior
(15, @GOSSIP, 9, 0, 0, 15, 0, 1, 0, 0, 0, 0, "", "Show gossip if player is the right class");
UPDATE `quest_template` SET `SpecialFlags` = 2, `WDBVerified` = 15595 WHERE `Id` = @QUEST_RALLYING_THE_FLEET;