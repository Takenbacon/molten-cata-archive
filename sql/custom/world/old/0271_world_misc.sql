-- Spawned NPC Anchorite Avuun
DELETE FROM `creature` WHERE `id`=17127;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('32101','17127','0','1','1','16868','1','-10106.9','-2813.62','22.0675','3.92699','500','0','0','1747','3801','0','0','0','0');

-- Scripted Quest Mark of the Fallen (Alliance and Horde versions)  27845 and 27856
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN(46164,46166);
DELETE FROM `smart_scripts` WHERE (`entryorguid` IN(46164,46166) AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(46164, 0, 0, 0, 8, 0, 100, 1, 87293, 0, 0, 0, 33, 46909, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, ""), -- Alliance
(46166, 0, 0, 0, 8, 0, 100, 1, 87296, 0, 0, 0, 33, 46913, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, ""); -- Horde

DELETE FROM `conditions` WHERE (`SourceEntry` IN(87293,87296));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(13, 1, 87293, 0, 0, 31, 0, 3, 46164, 0, 0, 0, "", "Marshtide Footman - Give credit on spellhit"),
(13, 1, 87293, 0, 0, 36, 0, 0, 0, 0, 1, 0, "", "Marshtide Footman - Is dead"),
(13, 1, 87296, 0, 0, 31, 0, 3, 46166, 0, 0, 0, "", "Stonard Warrior - Give credit on spellhit"),
(13, 1, 87296, 0, 0, 36, 0, 0, 0, 0, 1, 0, "", "Stonard Warrior - Is dead");

-- Fix Vanishing Powder item from Vendors
DELETE FROM `npc_vendor` WHERE `item`=64670;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `type`) VALUES 
('46718','0','64670','0','0','0','1'),
('49703','0','64670','5','3600','0','1'),
('48860','5','64670','0','0','0','1'),
('48581','0','64670','0','0','0','1'),
('30730','0','64670','0','0','0','1'),
('50248','0','64670','5','3600','0','1'),
('4581','0','64670','0','0','0','1'),
('44322','8937','64670','0','0','0','1'),
('53415','0','64670','0','0','0','1'),
('30733','0','64670','0','0','0','1'),
('30732','0','64670','0','0','0','1'),
('30731','0','64670','0','0','0','1'),
('30729','0','64670','0','0','0','1'),
('30727','0','64670','0','0','0','1'),
('30724','0','64670','0','0','0','1'),
('30723','0','64670','0','0','0','1'),
('26916','0','64670','0','0','0','1'),
('26959','0','64670','0','0','0','1'),
('26977','0','64670','0','0','0','1'),
('26995','0','64670','0','0','0','1'),
('28723','0','64670','0','0','0','1'),
('27143','0','64670','0','0','0','1'),
('30734','0','64670','0','0','0','1'),
('30735','0','64670','0','0','0','1'),
('33638','0','64670','0','0','0','1'),
('33598','0','64670','0','0','0','1'),
('33679','0','64670','0','0','0','1');

-- Set Gamel the Cruel respawn time to 150 seconds (2.5 minutes) instead of 300 seconds (5 minutes)
UPDATE `creature` SET `spawntimesecs`=150 WHERE `id`=26449;