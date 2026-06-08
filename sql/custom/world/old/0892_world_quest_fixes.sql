-- Gambling Debt (11464)
SET @ENTRY := 24539;
SET @SCRIPT := @ENTRY * 100;
SET @SCRIPT1 := (@ENTRY * 100) + 1;
SET @GOSSIP_1 := 9010;
SET @GOSSIP_2 := 9011;
SET @QUEST := 11464;
SET @SPELL_SCORCH := 50183;
SET @SPELL_BLAST_WAVE := 15091;

-- SAI support - "Silvermoon" Harry
UPDATE `creature_template` SET `gossip_menu_id`=@GOSSIP_1 WHERE `entry`=@ENTRY;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY AND `source_type`=0;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@SCRIPT,@SCRIPT1) AND `source_type`=9;
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(@ENTRY,0,0,1,62,0,100,0,@GOSSIP_1,0,0,0,2,14,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary - On Gossip Select option 2 - Set Faction Aggressive'),
(@ENTRY,0,1,2,61,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Silvermoon Hary - On Gossip Select - Close Gossip'),
(@ENTRY,0,2,3,61,0,100,0,0,0,0,0,1,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Silvermoon Hary - Linked with previous event - Say Line 0'),
(@ENTRY,0,3,0,61,0,100,0,0,0,0,0,2,14,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary - Linked with previous event - Set faction aggressive'),
(@ENTRY,0,4,0,2,0,100,1,1,50,60000,60000,80,@SCRIPT,2,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary - On hp % between 1/50 - Start acitonlist'),
(@ENTRY,0,5,0,64,1,100,0,0,0,0,0,98,@GOSSIP_2,12175,0,0,0,0,7,0,0,0,0,0,0,0, 'Silvermoon Hary - On gossip hello in phase 1 - Send gossip menu 2'),
(@ENTRY,0,6,0,62,1,100,0,@GOSSIP_2,0,0,0,80,@SCRIPT1,2,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary - On gossip select - Start actionlist 1'),
(@ENTRY,0,7,0,0,0,100,0,3000,6000,15000,22000,11,@SPELL_BLAST_WAVE,1,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary - IC - Cast Blast Wave'),
(@ENTRY,0,8,0,0,0,100,0,2500,4000,4000,5000,11,@SPELL_SCORCH,0,0,0,0,0,2,0,0,0,0,0,0,0, 'Silvermoon Hary - IC - Cast Scorch'),
(@SCRIPT,9,0,0,0,0,100,0,0,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary (script 0) - Action 0 - Say line 1'),
(@SCRIPT,9,1,0,0,0,100,0,0,0,0,0,102,0,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary (script 0) - Action 1 - Set hp reg disabled'),
(@SCRIPT,9,2,0,0,0,100,0,0,0,0,0,101,0,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary (script 0) - Action 2 - Set home position'),
(@SCRIPT,9,3,0,0,0,100,0,0,0,0,0,2,1080,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary (script 0) - Action 3 - Change faction to friendly'),
(@SCRIPT,9,4,0,0,0,100,0,0,0,0,0,24,0,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary (script 0) - Action 4 - Evade (to stop attack)'),
(@SCRIPT,9,5,0,0,0,100,0,0,0,0,0,22,1,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary (script 0) - Action 6 - Set event phase 1'),
(@SCRIPT1,9,0,0,0,0,100,0,0,0,0,0,72,0,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Silvermoon Hary (script 1) - Action 0 - Close gossip window'),
(@SCRIPT1,9,1,0,0,0,100,0,0,0,0,0,56,34115,1,0,0,0,0,7,0,0,0,0,0,0,0, 'Silvermoon Hary (script 1) - Action 1 - Give item to invoker'),
(@SCRIPT1,9,2,0,0,0,100,0,0,0,0,0,102,1,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary (script 1) - Action 2 - Set hp reg enabled'),
(@SCRIPT1,9,3,0,0,0,100,0,0,0,0,0,41,10000,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary (script 1) - Action 3 - Despawn in 10 sec'),
(@SCRIPT1,9,4,0,0,0,100,0,0,0,0,0,22,0,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Silvermoon Hary (script 1) - Action 4 - Set event phase 0');

-- Texts
DELETE FROM `creature_text` WHERE `entry`=@ENTRY;
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`comment`) VALUES
(@ENTRY,0,0,'Do not test me, scurvy dog! I''m trained in the way of Blood Knights!',12,0,100,0,0,0, 'Silvermoon Hary - start to fight'),
(@ENTRY,1,0,"I'll pay! I'll pay! Eeeek! Please don't hurt me!",12,0,100,0,0,0, 'Silvermoon Hary - second gossip');

-- Gossip menu
DELETE FROM `gossip_menu` WHERE `entry` IN (@GOSSIP_1,@GOSSIP_2);
INSERT INTO `gossip_menu` (`entry`,`text_id`) VALUES
(@GOSSIP_1,12174),
(@GOSSIP_2,12175);

-- Gossip option menu
DELETE FROM `gossip_menu_option` WHERE `menu_id`=@GOSSIP_1;
DELETE FROM `gossip_menu_option` WHERE `menu_id`=@GOSSIP_2;
INSERT INTO `gossip_menu_option` (`menu_id`,`id`,`option_id`,`npc_option_npcflag`,`option_icon`,`option_text`,`box_coded`,`box_money`,`box_text`) VALUES
(@GOSSIP_1,0,1,1,0, 'Taruk sent me to collect what you owe.',0,0, ''),
(@GOSSIP_1,1,3,128,1, 'Do you sell any of this stuff?',0,0, ''),
(@GOSSIP_2,0,1,1,0, 'Pay up, Harry!',0,0, ''),
(@GOSSIP_2,1,3,128,1, 'Do you sell any of this stuff?',0,0, '');

-- Condition
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup` IN (@GOSSIP_1,@GOSSIP_2);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(15,@GOSSIP_1,0,0,9,0,@QUEST,0,0,0,'','Only show first gossip (option 0) if player is on quest Gambling Debt'),
(15,@GOSSIP_2,0,0,9,0,@QUEST,0,0,0,'','Only show second gossip (option 0) if player is on quest Gambling Debt');

-- Nature and Nurture (28229)
UPDATE `quest_template` SET `Flags`='2228232' WHERE (`Id`='28229');
DELETE FROM `gameobject` WHERE `id` IN ('301095', '301102');
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('119000', '301095', '1', '1', '1', '6088.918', '-872.279', '411.526', '3.364', '0', '0', '0.993839', '-0.110831', '300', '0', '1', '0'),
('119001', '301102', '1', '1', '1', '6220.804', '-1153.681', '383.547', '3.557', '0', '0', '0.978509', '-0.206205', '300', '0', '1', '0');

DELETE FROM `spell_script_names` WHERE `spell_id` = '89406';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('89406', 'spell_q28229_moonwell_vial');

-- Welcoming the Wolf Spirit (10791)
UPDATE `gameobject_template` SET `displayId`='299' WHERE (`entry`='185139');

-- The Blessing of Zim'Abwa (12565)
DELETE FROM `gameobject_questender` WHERE (`id`='190535') AND (`quest`='12565');
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES ('190535', '12565');

-- Speaking Their Language (24534)
DELETE FROM `gameobject` WHERE `id` = '301033';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('119002', '301033', '1', '1', '1', '-1868.634', '-1835.096', '90.78', '0.243', '0', '0', '0.121285', '0.992618', '300', '0', '1', '0');

DELETE FROM `event_scripts` WHERE `id` = '22771';
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`) VALUES ('22771', '2', '10', '37513', '120000');

UPDATE `creature_template` SET `minlevel`='32', `maxlevel`='32', `faction_A`='111', `faction_H`='111', `mindmg`='32', `maxdmg`='47', `attackpower`='108' WHERE (`entry`='37513');

-- Down In Thelgen Rock (25734)
-- The Floodsurge Core (25736)
DELETE FROM `gameobject_loot_template` WHERE `item` = '55242';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`) VALUES ('203184', '55242', '-100');

DELETE FROM `event_scripts` WHERE `id` = '24668';
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`) VALUES ('24668', '2', '10', '41167', '120000');

UPDATE `creature_template` SET `minlevel`='21', `maxlevel`='21', `faction_A`='91', `faction_H`='91', `mindmg`='31', `maxdmg`='40', `attackpower`='74' WHERE (`entry`='41167');

UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='100' WHERE (`entry`='41167') AND (`item`='55243');

-- Twice Removed (13565)
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceEntry`='64306');

DELETE FROM `spell_script_names` WHERE `spell_id` = '64306';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('64306', 'spell_q13565_petrified_root');

-- Feed of Evil (14461)
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('36727', '37156', '37155');

DELETE FROM `smart_scripts` WHERE (`source_type`='0') AND `entryorguid`IN('36727', '37156', '37155');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('36727', '8', '69228', '33', '36727', '7', 'Raufen - Trough on spellhit - Give KC'),
('37156', '8', '69228', '33', '37156', '7', 'Raufen - Trough on spellhit - Give KC'),
('37155', '8', '69228', '33', '37155', '7', 'Raufen - Trough on spellhit - Give KC');

-- The Restless Earth (14491)
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='36845');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='36845') AND (`source_type`='0');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='3684500') AND (`source_type`='9');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='3684501') AND (`source_type`='9');

INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES ('36845', '8', '69453', '87', '3684500', '3684501', '1', 'Raufen - On SpellHit - Call Random Event');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('3684500', '9', '33', '36845', '7', 'Raufen - Give KC'),
('3684501', '9', '2', '16', '1', 'Raufen - Change faction');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('3684500', '9', '1', '2', '35', '1', 'Raufen - Change faction'),
('3684500', '9', '2', '41', '3000', '1', 'Raufen - Forced Despawn');

-- Verog the Dervish (851)
UPDATE `creature_template` SET `ScriptName`='npc_wyneth' WHERE (`entry`='34846');

-- By Hook Or By Crook (13963)
UPDATE `creature_template` SET `ScriptName`='npc_captured_razormane' WHERE (`entry`='34523');

DELETE FROM `creature_text` WHERE `entry` = '34523';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('34523', '0', '0', 'That all you got?', '12', '0', '100', '0', '0', '0', 'Raufen - Captured Razormane Talk 0'),
('34523', '0', '1', 'Unf. You learn nothing from me!', '12', '0', '100', '0', '0', '0', 'Raufen - Captured Razormane talk 0'),
('34523', '0', '2', 'I not scared of you!', '12', '0', '100', '0', '0', '0', 'Raufen - Captured Razormane talk 0'),
('34523', '0', '3', 'Unf - Not the face!', '12', '0', '100', '0', '0', '0', 'Raufen - Captured Razormane - Talk 0'),
('34523', '0', '4', 'I say nothing! <snort>', '12', '0', '100', '0', '0', '0', 'Raufen - Captured Razormane talk 0'),
('34523', '1', '0', 'Mnn, <snort> why you cook this meat? Tortusk tells us meat taste best when stolen and raw.', '12', '0', '100', '0', '0', '0', 'Raufen - Captured Razormane Talk 1'),
('34523', '2', '0', 'Haha - <snort> ha - heee! <snort> Haha no stop haha <SNORT> <wheeze> Hee hee! Battlemaster Tortusk never prepared us for this!', '12', '0', '100', '0', '0', '0', 'Raufen - Captured Razormane Talk 2'),
('34523', '3', '0', 'You waste your strength! Tortusk train us warriors never to talk.', '12', '0', '100', '0', '0', '0', 'Raufen - Captured Razormane Talk 0'),
('34523', '4', '0', 'Oh - I\'ve said too much!', '12', '0', '100', '0', '0', '0', 'Raufen - Captured Razormane talk 4');

DELETE FROM `creature` WHERE `id` = '34523';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('34500', '34523', '1', '1', '1', '0', '0', '283.427', '-3054.982', '95.85', '2.4', '300', '0', '0', '42', '0', '0', '0', '0', '0', '0');

-- A Growing Problem (13988)
UPDATE `creature_template` SET `ScriptName`='npc_jerrik_highmountain' WHERE (`entry`='34626');

-- Into the Raptor's Den (905)
UPDATE `creature_template` SET `AIName`='SmartAI', `flags_extra`='128' WHERE (`entry`='34964');

DELETE FROM `smart_scripts` WHERE (`source_type`='0') AND (`id`='0') AND `entryorguid` IN('34962', '34963', '34964');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('34962', '8', '5316', '33', '34962', '7', 'Raufen - On Spellhit - Give KC'),
('34963', '8', '5316', '33', '34963', '7', 'Raufen - On Spellhit - Give KC'),
('34964', '8', '5316', '33', '34964', '7', 'Raufen - On Spellhit - Give KC');

DELETE FROM `creature` WHERE `id` IN('34962', '34963', '34964');
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
('34501', '34962', '1', '1', '1', '0', '0', '-1106.43', '-2557.152', '118.278', '3.483', '300', '0', '0', '42', '0', '0', '0', '0', '0', '0'),
('34502', '34963', '1', '1', '1', '0', '0', '-1056.766', '-2588.239', '92.176', '3.482', '300', '0', '0', '42', '0', '0', '0', '33554432', '0', '0'),
('34503', '34964', '1', '1', '1', '0', '0', '-1068.555', '-2651.933', '92.344', '4.982', '300', '0', '0', '42', '0', '0', '0', '33554432', '0', '0');

-- Competition Schmompetition (29086)
UPDATE `creature_loot_template` SET `lootmode`='1', `ChanceOrQuestChance`='-29', `groupid`='0', `mincountOrRef`='1', `maxcount`='1' WHERE (`entry`='3282') AND (`item`='68820');
UPDATE `creature_loot_template` SET `lootmode`='1',`ChanceOrQuestChance`='-30', `groupid`='0', `mincountOrRef`='1', `maxcount`='1' WHERE (`entry`='3284') AND (`item`='68820');
UPDATE `creature_loot_template` SET `lootmode`='1', `ChanceOrQuestChance`='-25', `groupid`='0', `mincountOrRef`='1', `maxcount`='1' WHERE (`entry`='3285') AND (`item`='68820');
UPDATE `creature_loot_template` SET `lootmode`='1', `ChanceOrQuestChance`='-45', `groupid`='0', `mincountOrRef`='1', `maxcount`='1' WHERE (`entry`='52356') AND (`item`='68820');
UPDATE `creature_loot_template` SET `lootmode`='1', `ChanceOrQuestChance`='-55', `groupid`='0', `mincountOrRef`='1', `maxcount`='1' WHERE (`entry`='52357') AND (`item`='68820');

-- Sludge Beast! (29089)
UPDATE `creature_template` SET `minlevel`='17', `maxlevel`='17', `mindmg`='28', `maxdmg`='52', `baseattacktime`='1800' WHERE (`entry`='52165');

DELETE FROM `gameobject` WHERE `id` = '208343';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('119003', '208343', '1', '1', '1', '1069.346', '-3141.529', '66.013', '1.563', '0', '0', '0.704397', '0.709806', '300', '0', '1', '0');

-- Destroy the Legion
UPDATE `creature_template` SET `KillCredit1`='6115' WHERE `entry` IN('6073', '11697');

-- Shadumbra's Head
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='1') AND (`SourceGroup`='12677') AND (`SourceEntry`='16304');
-- Ursangous' Paw
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='1') AND (`SourceGroup`='12678') AND (`SourceEntry`='16303');
-- Sharptalon's Claw
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='1') AND (`SourceGroup`='12676') AND (`SourceEntry`='16305');

-- Simmer Down Now
UPDATE `quest_template` SET `SpecialFlags`='0' WHERE (`Id`='25');

-- Helcular's Rod Giveth... (28331)
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='48269');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='48269') AND (`source_type`='0') AND (`id`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `event_param3`, `event_param4`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES ('48269', '8', '89824', '60000', '60000', '33', '48269', '7', 'Raufen - On Spellhit - Give KC');

-- The Battle Plans (25366)
DELETE FROM `gameobject_queststarter` WHERE `quest` = '25366';
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES ('142195', '25366');

-- Volcanic Activity (24740)
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='6520') AND (`item`='11829');
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='6521') AND (`item`='11829');

-- The Hero's Arms (13049)
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-20' WHERE (`item`='42782');

-- The Missing Tracker (13054)
DELETE FROM `creature` WHERE `id` = '30469';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('34504', '30469', '571', '1', '1', '0', '1', '7620.37', '-1609.42', '969.651', '0.768', '120', '0', '0', '12600', '0', '0', '0', '0', '0', '0');

-- The Low Road (24518)
UPDATE `item_template` SET `FlagsExtra`='8192' WHERE (`entry`='49776');
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='100' WHERE (`entry`='37216') AND (`item`='49776');

-- Warchief's Command: The Hinterlands!
DELETE FROM `gameobject_queststarter` WHERE `quest` = '28574';
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
('207324', '28574'),
('207325', '28574');

-- Jin'Zil's Blessing (26067)
UPDATE `smart_scripts` SET `event_flags`='0', `event_param1`='78337', `event_param3`='60000', `event_param4`='60000' WHERE (`entryorguid`='41360') AND (`source_type`='0') AND (`id`='0') AND (`link`='1');

-- Elune's Fire (13582)
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='34385') AND (`item`='46692');

-- Wanted: Redridge Gnolls (26504)
DELETE FROM `gameobject_queststarter` WHERE `quest` = '26504';
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES ('204344', '26504');

-- Impending Attack (9822)
UPDATE `gameobject_loot_template` SET `ChanceOrQuestChance`='-100' WHERE (`entry`='182166') AND (`item`='24471');

-- Gray Worg Hides (12175)
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='-40' WHERE (`entry`='26592') AND (`item`='37010');

-- Perfect Yeti Hide (25454)
UPDATE `creature_loot_template` SET `ChanceOrQuestChance`='30' WHERE (`entry`='39896') AND (`item`='55167');

-- Suspicious Hoofprints
DELETE FROM `gameobject` WHERE `id` = '187273';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `AreaID`) VALUES ('119004', '187273', '1', '1', '1', '-3700.58', '-2534.09', '68.995', '3.054', '0', '0', '0', '1', '120', '255', '1', '0');

DELETE FROM `gameobject_queststarter` WHERE (`id`='187273');
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
('187273', '27259'),
('187273', '27262');

-- Clear the High Road (24504)
DELETE FROM `creature_bytes` WHERE `guid` BETWEEN '34505' AND '34509';
INSERT INTO `creature_bytes` (`guid`, `index`, `bytes`) VALUES
('34505', '1', '1'),
('34506', '1', '1'),
('34507', '1', '1'),
('34508', '1', '1'),
('34509', '1', '1');

DELETE FROM `creature` WHERE `id` = '37159';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES
('34505', '37159', '1', '1', '1', '30548', '2', '-521.311', '-1273.98', '153.367', '3.697', '120', '0', '0', '905', '0', '0', '0', '0', '0', '0'),
('34506', '37159', '1', '1', '1', '30548', '2', '-444.436', '-1185.92', '176.732', '4.943', '120', '0', '0', '905', '0', '0', '0', '0', '0', '0'),
('34507', '37159', '1', '1', '1', '30548', '2', '-492.843', '-1256.66', '149.845', '3.586', '120', '3', '0', '905', '0', '0', '0', '0', '0', '0'),
('34508', '37159', '1', '1', '1', '30548', '2', '-517.407', '-1262.33', '154.162', '5.859', '120', '0', '0', '905', '0', '0', '0', '0', '0', '0'),
('34509', '37159', '1', '1', '1', '30548', '2', '-424.011', '-1207.36', '180.748', '4.088', '120', '0', '0', '905', '0', '0', '0', '0', '0', '0');

-- The Nightmare Scar (24601)
UPDATE `creature_template` SET `minlevel`='32', `maxlevel`='32', `faction_A`='16', `faction_H`='16', `mindmg`='45', `maxdmg`='60' WHERE (`entry`='37736');
UPDATE `creature_template` SET `minlevel`='32', `maxlevel`='32', `faction_A`='16', `faction_H`='16', `mindmg`='50', `maxdmg`='75' WHERE (`entry`='37753');

DELETE FROM `creature_text` WHERE `entry` = '37570';
INSERT INTO `creature_text` (`entry`, `text`, `type`, `probability`) VALUES ('37570', 'I will attempt to seal the scar, $N. Make sure nothing from the other side makes its way through!', '12', '100');

UPDATE `creature_template` SET `ScriptName`='npc_naralex_sealing' WHERE (`entry`='37570');

DELETE FROM `creature` WHERE `id` = '37570' AND `spawntimesecs` = '300';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `AreaID`) VALUES ('34510', '37570', '1', '1', '1', '0', '1', '-1706.946', '-2212.026', '99.546', '3.322', '300', '0', '0', '1030', '1067', '0', '0', '0', '0', '0');

DELETE FROM `creature_aura` WHERE (`guid`='34510') AND (`aura`='49414');
INSERT INTO `creature_aura` (`guid`, `aura`) VALUES ('34510', '49414');

DELETE FROM `spell_area` WHERE (`spell`='49416') AND (`area`='0') AND (`quest_start`='0') AND (`aura_spell`='0') AND (`racemask`='0') AND (`gender`='2');
DELETE FROM `spell_area` WHERE (`spell`='49416') AND (`area`='4888') AND (`quest_start`='24601') AND (`aura_spell`='0') AND (`racemask`='0') AND (`gender`='2');
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES ('49416', '4888', '24601', '0', '0', '0', '2', '1', '10', '0');

-- Warriors' Redemption (24512)
DELETE FROM `creature` WHERE `id` = '37171';
UPDATE `creature_template` SET `ScriptName`='npc_stonetalon_prisoner' WHERE (`entry`='37167');

DELETE FROM `creature_text` WHERE `entry` = '37167';
INSERT INTO `creature_text` (`entry`, `text`, `type`, `probability`) VALUES ('37167', 'Lok\'tar ogar!', '12', '25');

DELETE FROM `waypoint_data` WHERE `id` = '3716701';
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `delay`) VALUES ('3716701', '1', '-491.218', '-1401.334', '96.9', '2000');
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`) VALUES ('3716701', '2', '-451.53', '-1426.8', '93.85');

-- Bounty on Murlocs
DELETE FROM `gameobject` WHERE `id` = '203733';
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES ('119005', '203733', '0', '1', '1', '-9613.29', '-1034.03', '40.1575', '1.76278', '0', '0', '0', '1', '120', '255', '1');

DELETE FROM `gameobject_queststarter` WHERE `id` = '203733';
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
('203733', '46'),
('203733', '26152');

-- Parts-is-Parts (24619)
UPDATE `conditions` SET `ConditionTarget`='1' WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='70813');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='70813') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='36');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionTarget`, `NegativeCondition`, `Comment`) VALUES ('17', '70813', '36', '1', '1', 'Dismembering - require dead target');

-- A Line in the Dirt
UPDATE `gameobject_template` SET `ScriptName`='go_field_banner' WHERE `entry` IN('201781', '201810');

UPDATE `creature_template` SET `ScriptName`='npc_field_banner_bunny' WHERE (`entry`='37669');

UPDATE `creature_template` SET `minlevel`='32', `maxlevel`='32', `faction_A`='1077', `faction_H`='1077', `mindmg`='45', `maxdmg`='60', `attackpower`='108', `baseattacktime`='2000', `unit_flags`='32768', `mingold`='136', `maxgold`='136' WHERE (`entry`='39040');

-- Wanted: The Demon Hunter
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='47923');

DELETE FROM `gossip_menu_option` WHERE (`menu_id`='12353') AND (`id`='0');
INSERT INTO `gossip_menu_option` (`menu_id`, `option_text`, `option_id`, `npc_option_npcflag`) VALUES ('12353', 'I\'m here to put an end to your killing.', '1', '1');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='47923') AND (`source_type`='0');
DELETE FROM `smart_scripts` WHERE (`entryorguid`='4792300') AND (`source_type`='9');

INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('47923', '0', '0', '0', '62', '0', '100', '0', '12353', '0', '0', '0', '2', '16', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Gossip Select - Change faction'),
('47923', '0', '1', '0', '62', '0', '100', '0', '12353', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Gossip Select - Talk'),
('47923', '0', '2', '0', '62', '0', '100', '0', '12353', '0', '0', '0', '42', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - Set invincibility level'),
('47923', '0', '3', '0', '62', '0', '100', '0', '12353', '0', '0', '0', '19', '33536', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raifem - On Gossip - Remove Unit Flags'),
('47923', '0', '4', '0', '2', '0', '100', '1', '0', '2', '0', '0', '80', '4792300', '2', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On HP 1% - Run Script'),
('4792300', '9', '0', '0', '2', '0', '100', '1', '0', '0', '0', '0', '1', '1', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Script Link - Talk combat end'),
('4792300', '9', '1', '0', '2', '0', '100', '1', '0', '0', '0', '0', '2', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Script Link - Restore faction'),
('4792300', '9', '2', '0', '2', '0', '100', '1', '0', '0', '0', '0', '33', '47923', '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Script Link - Give KC'),
('4792300', '9', '3', '0', '2', '0', '100', '1', '0', '0', '0', '0', '18', '33536', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Script Link - Add Unit Flag'),
('4792300', '9', '4', '0', '2', '0', '100', '1', '0', '0', '0', '0', '24', '0', '0', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Raufen - On Script Link - Evade');

DELETE FROM `creature_text` WHERE (`entry`='47923');
INSERT INTO `creature_text` (`entry`, `text`, `type`, `probability`, `comment`) VALUES ('47923', 'Blind fool! You have no idea what you are doing!', '12', '100', 'Raufen - Talk on combat');
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `comment`) VALUES ('47923', '1', 'Enough! Stay your hand!', '12', '100', 'Raufen - Talk on combat end');

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='15') AND (`SourceGroup`='12353') AND (`SourceEntry`='0');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `NegativeCondition`, `Comment`) VALUES ('15', '12353', '8', '28217', '1', 'Raufen - Quest req for gossip');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `Comment`) VALUES ('15', '12353', '9', '28217', 'Raufen - Quest req for gossip');

-- Mission: The Murketh and Shaadraz Gateways
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('19291', '19292');
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN('19291', '19292');

DELETE FROM `smart_scripts` WHERE (`source_type`='0')AND `entryorguid` IN('19291', '19292');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
('19291', '8', '33655', '33', '19291', '7', 'Raufen - On Spell Hit - Give KC'),
('19292', '8', '33655', '33', '19292', '7', 'Raufen - On Spell Hit - Give KC');

-- The Arcane Storm Within (28841)
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='50291');

DELETE FROM `smart_scripts` WHERE (`entryorguid`='50291') AND (`source_type`='0');
INSERT INTO `smart_scripts` (`entryorguid`, `event_type`, `event_param1`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES ('50291', '8', '93392', '11', '93394', '2', '7', 'Raufen - On Spell Hit - Cast Spell');
INSERT INTO `smart_scripts` (`entryorguid`, `id`, `event_type`, `event_param1`, `action_type`, `target_type`, `comment`) VALUES ('50291', '1', '8', '93392', '37', '1', 'Raufen - On Spell Hit - Die');

-- Mountain Giant Muisek
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='11889');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `Comment`) VALUES ('17', '11889', '31', '1', '3', '40026', 'Raufen - Require Mountain Giant');
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceEntry`, `ConditionTypeOrReference`, `NegativeCondition`, `ConditionTarget`, `Comment`) VALUES ('17', '11889', '36', '1', '1', 'Raufen - Require dead');

-- Dead target requirement for Musiek chain
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='11886') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='36');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='11887') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='36');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='11885') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='36');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`='17') AND (`SourceGroup`='0') AND (`SourceEntry`='11888') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='36');

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceEntry`, `ConditionTypeOrReference`, `ConditionTarget`, `NegativeCondition`) VALUES
('17', '11886', '36', '1', '1'),
('17', '11887', '36', '1', '1'),
('17', '11885', '36', '1', '1'),
('17', '11888', '36', '1', '1');

-- The Demoniac Scryer
UPDATE `creature_template` SET `gossip_menu_id`='8524', `faction_A`='495', `faction_H`='495' WHERE (`entry`='22258');
DELETE FROM `gossip_menu_option` WHERE (`menu_id`='8524') AND (`id`='0');

DELETE FROM `creature_text` WHERE `entry` = '22259';
INSERT INTO `creature_text` (`entry`, `id`, `text`, `type`, `probability`) VALUES
('22259', '0', 'An intruder! Begone!', '12', '100'),
('22259', '1', 'Die!', '12', '100'),
('22259', '2', 'You will burn!', '12', '100'),
('22259', '3', 'Your end has come!', '12', '100');

-- Crusader's Flare
DELETE FROM `gameobject_queststarter` WHERE `id` = '205875';
INSERT INTO `gameobject_queststarter` (`id`, `quest`) VALUES
('205875', '27461'),
('205875', '27462');

-- The Threat of Flame
DELETE FROM `creature` WHERE `id` = '41449';
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
('34514', '41449', '0', '1', '1', '0', '0', '-2821.75', '-2799', '42.8647', '4.39681', '120', '0', '0', '1', '0', '0', '0', '0', '0'),
('34515', '41449', '0', '1', '1', '0', '0', '-3059.71', '-2836.1', '25.8318', '2.20528', '120', '0', '0', '1', '0', '0', '0', '0', '0'),
('34516', '41449', '0', '1', '1', '0', '0', '-3084.8', '-2821.15', '25.9184', '3.55982', '120', '0', '0', '1', '0', '0', '0', '0', '0'),
('34517', '41449', '0', '1', '1', '0', '0', '-3113.75', '-2843.13', '25.8905', '1.58727', '120', '0', '0', '1', '0', '0', '0', '0', '0'),
('34518', '41449', '0', '1', '1', '0', '0', '-2806.44', '-2892.83', '35.6279', '4.88841', '120', '0', '0', '1', '0', '0', '0', '0', '0'),
('34519', '41449', '0', '1', '1', '0', '0', '-2878.89', '-3000.83', '43.6793', '0.604213', '120', '0', '0', '1', '0', '0', '0', '0', '0');
