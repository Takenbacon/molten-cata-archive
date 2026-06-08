-- The Emblazoned Runeblade
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN('28367', '28481', '28483');

DELETE FROM `smart_scripts` WHERE `source_type` = '0' AND `entryorguid` IN('28367', '28481', '28483');
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
('28367', '0', '0', '0', '8', '0', '100', '0', '51769', '0', '0', '0', '11', '51738', '2', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Runeforge - On Spellhit Emblazon Runeblade - Cast Shadow Storm'),
('28481', '0', '0', '0', '8', '0', '100', '0', '51769', '0', '0', '0', '11', '51738', '2', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Runeforge - On Spellhit Emblazon Runeblade - Cast Shadow Storm'),
('28483', '0', '0', '0', '8', '0', '100', '0', '51769', '0', '0', '0', '11', '51738', '2', '0', '0', '0', '0', '1', '0', '0', '0', '0', '0', '0', '0', 'Runeforge - On Spellhit Emblazon Runeblade - Cast Shadow Storm');


DELETE FROM `spell_script_names` WHERE `spell_id` IN('51769', '51770');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
('51769', 'spell_q12619_emblazon_runeblade'),
('51770', 'spell_q12619_emblazon_runeblade_effect');

-- Death Comes From On High
DELETE FROM `spell_script_names` WHERE `spell_id` = '51858';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('51858', 'spell_q12641_death_comes_from_on_high');
