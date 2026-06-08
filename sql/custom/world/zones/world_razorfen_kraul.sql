-- Enable instance
DELETE FROM `disables` WHERE (`sourceType`='2') AND (`entry`='47');

-- Charlga Razorflank texts and small corrections
UPDATE `smart_scripts` SET `event_type`='2', `event_param2`='20', `comment`='Say Text on 20% HP' WHERE (`entryorguid`='4421') AND (`source_type`='0') AND (`id`='12') AND (`link`='0');

DELETE FROM `creature_text` WHERE `entry` = '4421';
INSERT INTO `creature_text` (`entry`, `groupid`, `text`, `type`, `probability`, `sound`, `comment`) VALUES
('4421', '0', 'Our new allies will avenge us!', '14', '100', '5818', 'Raufen - Charlga Razorflank - 20% HP'),
('4421', '1', 'Bah! My power rules here!', '14', '100', '5816', 'Raufen - Charlga Razorflank - 50% HP'),
('4421', '2', 'Troublesome whelps. I\'ll teach you to interfere!', '14', '100', '5813', 'Raufen - Charlga Razorflank - Aggro'),
('4421', '3', 'You outsiders will pay for encroaching on our land!', '14', '100', '5815', 'Raufen - Charlga Razorflank - 60% HP');

-- Death's Head Ward Keeper fix
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE (`entry`='4625');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` = '4625';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('4625', '0', '0', '0', '1', '0', '100', '3', '0', '1100', '0', '1100', '11', '7083', '2', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Death\'s Head Ward Keeper - Out of Combat - Cast \'Quillboar Channeling\''),
('4625', '0', '1', '0', '6', '0', '100', '2', '0', '0', '0', '0', '34', '1', '1', '0', '0', '0', '0', '7', '0', '0', '0', '0', '0', '0', '0', 'Death\'s Head Ward Keeper - On Just Died - Set Instance Data 1 to 1');

-- Wrong spawns
DELETE FROM `creature` WHERE `guid` IN('291818', '291878', '291938', '291826');
