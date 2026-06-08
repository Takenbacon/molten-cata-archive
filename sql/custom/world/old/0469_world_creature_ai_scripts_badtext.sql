-- [SQL] [Internal] [Kysio's report] Npcs - Removed all weird npc yells
DELETE FROM `creature_ai_scripts` WHERE `creature_id` IN ('352', '1212', '2918', '25285', '28708', '28714', '28993', '32216', '32329', '32743', 
'1274', '1312', '1341', '1429', '1433', '1444', '3517', '3842', '4091', '4175', '4974', '5124', '5193', '5503', '6175', '6294', '7295', '7798', 
'8026', '11709', '15764', '16709', '16713', '16732', '17519', '18915', '18917', '19171', '20118');
DELETE FROM `creature_ai_texts` WHERE `entry` IN ('-1042', '-160074', '-650000');
DELETE FROM `creature_ai_texts` WHERE `entry` BETWEEN '-20039' AND '-20000';
DELETE FROM `creature_ai_texts` WHERE `entry` BETWEEN '-62' AND '-50';
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN ('1212', '2918', '25285', '28708', '28714', '28993', '32216', '32329', '32743', 
'1274', '1312', '1341', '1429', '1433', '1444', '3517', '3842', '4091', '4175', '4974', '5124', '5193', '5503', '6175', '6294', '7295', '7798', 
'8026', '11709', '15764', '16709', '16713', '16732', '17519', '18915', '18917', '19171', '20118');
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = '352';
DELETE FROM `smart_scripts` WHERE `entryorguid` = '352' AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('352','0','0','1','4','0','100','0','0','0','0','0','12','9526','4','30000','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Dungar Longdrink - On Aggro - Summon Enraged Gryphon"),
('352','0','1','2','61','0','100','0','0','0','0','0','12','9526','4','30000','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Dungar Longdrink - On Aggro - Summon Enraged Gryphon"),
('352','0','2','0','61','0','100','0','0','0','0','0','1','0','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Dungar Longdrink - On Aggro - Say Line 0");
DELETE FROM `creature_text` WHERE `entry` = '352';
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
('352','0','0','Guards!','14','7','100','0','0','0','Dungar Longdrink');