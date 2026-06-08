-- [SQL] [my Undead report] Quests - The Wakening scripted
SET @ENTRY_LILIAN := 38895;
SET @ENTRY_MARSHAL := 49230;
SET @ENTRY_VALDRED := 49231;
SET @QUEST := 24960;
UPDATE `creature_template` SET `faction_A` = '68', `faction_H` = '68', `mindmg` = '1', `maxdmg` = '2', `baseattacktime` = '2000', `unit_flags` = '33536', `AIName` = 'SmartAI' WHERE `entry` IN (@ENTRY_LILIAN, @ENTRY_MARSHAL, @ENTRY_VALDRED);
UPDATE `creature` SET `spawntimesecs` = '20' WHERE `id` IN (@ENTRY_LILIAN, @ENTRY_MARSHAL, @ENTRY_VALDRED);
DELETE FROM `gossip_menu_option` WHERE `menu_id` BETWEEN '12483' AND '12489';
INSERT INTO `gossip_menu_option` (`menu_id`, `id`, `option_icon`, `option_text`, `option_id`, `npc_option_npcflag`, `action_menu_id`, `action_poi_id`, `box_coded`, `box_money`, `box_text`) VALUES
('12483','0','0',"I'm not an abomination, I'm simply undead.  I just want to speak with you.",'1','1','12484','0','0','0',''),
('12484','0','0',"Lilian, do you realize that you are undead yourself?",'1','1','0','0','0','0',''),
('12485','0','0',"I'm not here to fight.  I've only been asked to speak with you.",'1','1','12486','0','0','0',''),
('12486','0','0',"You are free to do whatever you like.",'1','1','0','0','0','0',''),
('12487','0','0',"Don't you remember?  You died.",'1','1','12488','0','0','0',''),
('12488','0','0',"Calm down, Valdred.  Undertaker Mordo probably sewed some new ones on for you.",'1','1','12489','0','0','0',''),
('12489','0','0',"You talk to Undertaker Mordo.  He'll tell you what to do.  That's all I know.",'1','1','0','0','0','0','');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '15' AND `SourceGroup` BETWEEN '12483' AND '12489';
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('15','12483','0','0','0','9','0',@QUEST,'0','0','0','0','0','',"Show gossip if on quest"),
('15','12485','0','0','0','9','0',@QUEST,'0','0','0','0','0','',"Show gossip if on quest"),
('15','12487','0','0','0','9','0',@QUEST,'0','0','0','0','0','',"Show gossip if on quest");
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (@ENTRY_LILIAN, @ENTRY_MARSHAL, @ENTRY_VALDRED) AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY_LILIAN,'0','0','0','62','0','100','0','12484','0','0','0','33',@ENTRY_LILIAN,'0','0','0','0','0','7','0','0','0','0','0','0','0',"Nepenthe-Lilian Voss - On Gossip Select - KC"),
(@ENTRY_LILIAN,'0','1','0','62','0','100','0','12484','0','0','0','1','1','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Lilian Voss - On Gossip Select - Say Line 1"),
(@ENTRY_LILIAN,'0','2','0','62','0','100','0','12484','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Nepenthe-Lilian Voss - On Gossip Select - Close Gossip"),
(@ENTRY_LILIAN,'0','3','0','52','0','100','0','1',@ENTRY_LILIAN,'0','0','53','1',@ENTRY_LILIAN,'0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Lilian Voss - On Text Over - Waypoint run Start"),
(@ENTRY_LILIAN,'0','4','0','40','0','100','0',@ENTRY_LILIAN,'4','0','0','1','2','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Lilian Voss - On WP - Say Line 2"),
(@ENTRY_LILIAN,'0','5','0','58','0','100','0','8',@ENTRY_LILIAN,'0','0','41','0','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Lilian Voss - On WP end - Despawn"),
(@ENTRY_MARSHAL,'0','0','0','62','0','100','0','12486','0','0','0','33',@ENTRY_MARSHAL,'0','0','0','0','0','7','0','0','0','0','0','0','0',"Nepenthe-Marshal Redpath - On Gossip Select - KC"),
(@ENTRY_MARSHAL,'0','1','0','62','0','100','0','12486','0','0','0','1','1','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Marshal Redpath - On Gossip Select - Say Line 1"),
(@ENTRY_MARSHAL,'0','2','0','62','0','100','0','12486','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Nepenthe-Marshal Redpath - On Gossip Select - Close Gossip"),
(@ENTRY_MARSHAL,'0','3','0','4','0','100','0','0','0','0','0','1','2','0','0','0','0','0','0','0','0','0','0','0','0','0',"Nepenthe-Marshal Redpath - On Aggro - Yell Line 2"),
(@ENTRY_VALDRED,'0','0','0','62','0','100','0','12489','0','0','0','33',@ENTRY_VALDRED,'0','0','0','0','0','7','0','0','0','0','0','0','0',"Nepenthe-Valdred Moray - On Gossip Select - KC"),
(@ENTRY_VALDRED,'0','1','0','62','0','100','0','12489','0','0','0','1','1','0','0','0','0','0','7','0','0','0','0','0','0','0',"Nepenthe-Valdred Moray - On Gossip Select - Say Line 1"),
(@ENTRY_VALDRED,'0','2','0','62','0','100','0','12489','0','0','0','72','0','0','0','0','0','0','7','0','0','0','0','0','0','0',"Nepenthe-Valdred Moray - On Gossip Select - Close Gossip"),
(@ENTRY_VALDRED,'0','3','0','62','0','100','0','12489','0','0','0','91','8','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Valdred Moray - On Gossip Select - Remove bytes to Stand up"),
(@ENTRY_VALDRED,'0','4','0','52','0','100','0','1',@ENTRY_VALDRED,'0','0','53','0',@ENTRY_VALDRED,'0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Valdred Moray - On Text Over - Waypoint walk Start"),
(@ENTRY_VALDRED,'0','5','6','58','0','100','0','5',@ENTRY_VALDRED,'0','0','1','2','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Valdred Moray - On WP end - Say Line 2"),
(@ENTRY_VALDRED,'0','6','0','61','0','100','0','0','0','0','0','41','8000','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Valdred Moray - On WP end - Delayed Despawn");
DELETE FROM `creature_text` WHERE `entry` IN (@ENTRY_LILIAN, @ENTRY_MARSHAL, @ENTRY_VALDRED);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(@ENTRY_LILIAN, '1', '0', "No. You're lying! My father will protect me!", '12', '0', '100', '0', '2000', '0', "Lilian Voss"),
(@ENTRY_LILIAN, '2', '0', "You don't understand... I CAN'T be undead! Not me, not now...", '12', '0', '100', '0', '2000', '0', "Lilian Voss"),
(@ENTRY_MARSHAL, '1', '0', "Who are you calling a monster? You're the monster! I'm just a man who died.", '12', '0', '100', '0', '2000', '0', "Marshal Redpath"),
(@ENTRY_MARSHAL, '2', '0', "BLEEAAAGGHHH! I'm a monster, don't look at me!", '14', '0', '100', '0', '2000', '0', "Marshal Redpath"),
(@ENTRY_VALDRED, '1', '0', "I see. Well then, let's get to work, $N! The Dark Lady needs us, right?", '12', '0', '100', '0', '2000', '0', "Valdred Moray"),
(@ENTRY_VALDRED, '2', '0', "Valdred Moray, reporting for duty, sir!", '14', '0', '100', '66', '2000', '0', "Valdred Moray");
DELETE FROM `creature_template_aura` WHERE `entry` = @ENTRY_LILIAN;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(@ENTRY_LILIAN,'98841'); -- scared
DELETE FROM `creature_template_bytes` WHERE `entry` = @ENTRY_VALDRED;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(@ENTRY_VALDRED,'0','8'); -- kneeling
-- Waypoint made by me
DELETE FROM `waypoints` WHERE `entry` IN (@ENTRY_LILIAN, @ENTRY_VALDRED);
INSERT INTO `waypoints` (`entry`,`pointid`,`position_x`,`position_y`,`position_z`,`point_comment`) VALUES
(@ENTRY_LILIAN,'1','1755.44','1663.9','121.152',"Lilian Voss"),
(@ENTRY_LILIAN,'2','1757.09','1657.58','120.191',"Lilian Voss"),
(@ENTRY_LILIAN,'3','1759.73','1649.13','118.221',"Lilian Voss"),
(@ENTRY_LILIAN,'4','1763.31','1641.32','115.1',"Lilian Voss"),
(@ENTRY_LILIAN,'5','1765.53','1633.57','113.201',"Lilian Voss"),
(@ENTRY_LILIAN,'6','1770.21','1614.08','110.731',"Lilian Voss"),
(@ENTRY_LILIAN,'7','1774.85','1602.09','107.957',"Lilian Voss"),
(@ENTRY_LILIAN,'8','1786.82','1595.48','104.419',"Lilian Voss"),
(@ENTRY_VALDRED,'1','1731.89','1701.1','127.576',"Valdred Moray"),
(@ENTRY_VALDRED,'2','1727.14','1697.63','128.291',"Valdred Moray"),
(@ENTRY_VALDRED,'3','1719.05','1691.65','132.077',"Valdred Moray"),
(@ENTRY_VALDRED,'4','1709.29','1685.47','133.62',"Valdred Moray"),
(@ENTRY_VALDRED,'5','1692.49','1675.95','135.023',"Valdred Moray");