-- [SQL] [9518] Quests - Mor'shan Defense scripted
UPDATE `creature_template` SET `unit_flags` = '32768', `dynamicflags` = '0', `AIName` = 'SmartAI' WHERE `entry` IN ('33193', '33195');
DELETE FROM `smart_scripts` WHERE `entryorguid` IN ('33193', '33195') AND `source_type` = '0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
('33193','0','0','0','4','0','100','1','0','0','0','0','11','78894','0','0','0','0','0','2','0','0','0','0','0','0','0',"Nepenthe-Ashenvale Skirmisher - Cast Leaping Cleave on Aggro"),
('33193','0','1','0','0','0','100','0','5000','7000','17000','22000','11','17207','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Ashenvale Skirmisher - Cast Whirlwind"),
('33195','0','0','0','4','0','100','0','0','0','0','0','22','1','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Ashenvale Bowman - Set Phase 1 on Aggro"),
('33195','0','1','0','4','1','100','0','0','0','0','0','21','0','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Ashenvale Bowman - Stop Moving on Aggro"),
('33195','0','2','0','4','1','100','0','0','0','0','0','11','6660','0','0','0','0','0','2','0','0','0','0','0','0','0',"Nepenthe-Ashenvale Bowman - Cast Shoot on Aggro"),
('33195','0','3','0','9','1','100','0','5','30','3500','4100','11','6660','0','0','0','0','0','2','0','0','0','0','0','0','0',"Nepenthe-Ashenvale Bowman - Cast Shoot"),
('33195','0','4','0','9','1','100','0','30','100','0','0','21','1','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Ashenvale Bowman - Start Moving when not in Shoot Range"),
('33195','0','5','0','9','1','100','0','9','15','0','0','21','0','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Ashenvale Bowman - Stop Moving at 15 Yards"),
('33195','0','6','0','9','1','100','0','0','5','0','0','21','1','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Ashenvale Bowman - Start Moving when not in Shoot Range"),
('33195','0','7','0','9','1','100','0','5','30','0','0','21','0','0','0','0','0','0','1','0','0','0','0','0','0','0',"Nepenthe-Ashenvale Bowman - Stop Moving when in Shoot Range"),
('33195','0','8','0','0','1','100','0','13000','18000','24000','29000','11','78841','0','0','0','0','0','2','0','0','0','0','0','0','0',"Nepenthe-Ashenvale Bowman - Cast Aimed Shot"),
('33195','0','11','0','0','1','100','0','7000','9000','9000','13000','11','78754','0','0','0','0','0','2','0','0','0','0','0','0','0',"Nepenthe-Ashenvale Bowman - Cast Arcane Shot");