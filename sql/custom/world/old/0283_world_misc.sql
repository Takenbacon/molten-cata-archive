-- Fixed drop of Wolf Skirt Steaks for Quest Seasoned Wolf Kabobs (Now 100%)
DELETE FROM `creature_loot_template` WHERE `item`=60989;
INSERT INTO `creature_loot_template` (`entry`, `item`, `ChanceOrQuestChance`, `lootmode`, `groupid`, `mincountOrRef`, `maxcount`) VALUES
('43704','60989','-100','1','0','1','1'),
('521','60989','-100','1','0','1','1');

-- Quest Take no Chances (11913) fully scripted.
UPDATE `creature_template` SET `unit_flags` = 33554944, `ScriptName`='SmartAI' WHERE `entry` = 26161;

DELETE FROM `conditions` WHERE (`SourceEntry`=46574);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(13, 2, 46574, 0, 0, 31, 0, 3, 26161, 0, 0, 0, "", "Burn Grain - Target Farshire Grain Credit");

DELETE FROM `smart_scripts` WHERE (`entryorguid`=26161 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(26161, 0, 0, 0, 8, 0, 100, 0, 46574, 0, 25000, 25000, 33, 26161, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, "Farshire Grain Credit - Quest Credit on Burn Grain Spellhit (Quest: 11913)");