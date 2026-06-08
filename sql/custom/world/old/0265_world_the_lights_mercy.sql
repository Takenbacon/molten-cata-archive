-- Scripted quest "The Light's Mercy"
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` = 34852; 

DELETE FROM `smart_scripts` WHERE `entryorguid` = 34852 AND `source_type`=0; 
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, 
`event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, 
`action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(34852,0,0,1,8,0,100,1,66390,0,0,0,33,34852,0,0,0,0,0,7,0,0,0,0,0,0,0, 'Slain Tualiq Villager - Gives Quest Credit'),
(34852,0,1,0,61,0,100,1,0,0,0,0,41,2000,0,0,0,0,0,1,0,0,0,0,0,0,0, 'Slain Tualiq Villager - Despawn after 2 seconds'); 


DELETE FROM `conditions` WHERE (`SourceEntry`=66390);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(13, 1, 66390, 0, 0, 31, 0, 3, 34852, 0, 0, 0, "", "Read Last Rites on valid on Slain Tualiq Villager");