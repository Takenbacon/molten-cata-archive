DELETE FROM `smart_scripts` WHERE `entryorguid` = '2617900' AND `source_type` = '9';
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(2617900, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 66, 0, 0, 0, 0, 0, 0, 20, 188252, 20, 0, 0, 0, 0, 0, 'Taunka\'le Refugee script - Turn to Recovered Horde Armaments'),
(2617900, 9, 1, 0, 0, 0, 100, 0, 1100, 1100, 0, 0, 5, 381, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Taunka\'le Refugee script - Play emote'),
(2617900, 9, 2, 0, 0, 0, 100, 0, 2500, 2500, 0, 0, 5, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Taunka\'le Refugee script - Cancel emote'),
(2617900, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, 47024, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Taunka\'le Refugee script - Spellcast Taunka Transform'),
(2617900, 9, 4, 0, 0, 0, 100, 0, 2200, 2200, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Taunka\'le Refugee script - Say line'),
(2617900, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Taunka\'le Refugee script - Set run'),
(2617900, 9, 6, 0, 0, 0, 100, 0, 4700, 4700, 0, 0, 69, 2, 0, 0, 0, 0, 0, 8, 0, 0, 0, 3680.87, 2875.83, 91.5262, 0, 'Taunka\'le Refugee script - Move to position');
