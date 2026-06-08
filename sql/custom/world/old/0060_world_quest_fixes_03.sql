SET foreign_key_checks = 0;

-- 4.1.0+ quests
-- Zul'Aman Quests - The Hex Lord's Fetish fixed
DELETE FROM `creature_loot_template` WHERE `item` = '64318';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `mincountOrRef`, `maxcount`) VALUES
('24239','69264','-100','1','1');

-- Zul'Gurub Quests - Booty Bay's Interests (all versions) fixed
DELETE FROM `creature_loot_template` WHERE `item` = '69774';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `mincountOrRef`, `maxcount`) VALUES
('52148','69774','-100','1','1');
UPDATE `creature_template` SET `lootid` = '52148' WHERE `entry` = '52148';

-- Daily Firelands Quests - The Flame Spider Queen fixed
DELETE FROM `creature_loot_template` WHERE `item` = '69808';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `mincountOrRef`, `maxcount`) VALUES
('52648','69808','-100','1','1');
UPDATE `creature_template` SET `lootid` = '52648' WHERE `entry` = '52648';

-- Daily Firelands Quests - Fire Flowers fixed
DELETE FROM `creature_loot_template` WHERE `item` = '69765';
DELETE FROM `gameobject_loot_template` WHERE `item` = '69765';
INSERT INTO `gameobject_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `mincountOrRef`, `maxcount`) VALUES
('208551','69765','-100','1','1');

-- Daily Firelands Quests - Hounds of Shannox fixed
DELETE FROM `creature_loot_template` WHERE `item` = '69816';
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `mincountOrRef`, `maxcount`) VALUES
('53152','69816','-100','1','1'),
('54339','69816','-100','1','1');
UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` IN ('53152', '53152');

-- Quests - Jin'Zil's Blessing scripted
SET @ENTRY_MARAUDER := 41360;
SET @SPELL_VOODOO_POWER := 78336;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = @ENTRY_MARAUDER;
DELETE FROM `smart_scripts` WHERE `entryorguid`=@ENTRY_MARAUDER AND `source_type`='0';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(@ENTRY_MARAUDER, '0', '0', '1', '8', '0', '100', '1', @SPELL_VOODOO_POWER, '0', '0', '0', '33', @ENTRY_MARAUDER, '0', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', "Nepenthe-Krom'gar Marauder - KC for q26067");
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = '17' AND `SourceEntry` = @SPELL_VOODOO_POWER;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ConditionTarget`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
('17','0',@SPELL_VOODOO_POWER,'1','0','0','31','3',@ENTRY_MARAUDER,'0','0','0','',"Voodoo Power targets Krom'gar Marauder");

SET foreign_key_checks = 1;