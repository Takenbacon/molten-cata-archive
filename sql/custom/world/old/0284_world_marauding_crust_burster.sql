-- Marauding Crust Burster Script
DELETE FROM `creature_ai_scripts` WHERE `creature_id`=16857;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=16857;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=16857 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(16857, 0, 0, 1, 1, 0, 100, 1, 0, 0, 500, 500, 11, 20567, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - Out Of Combat - Cast Ragnaros Submerge Visual"),
(16857, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 18, 33554434, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - Out Of Combat - Set unit_flag 33554434"),
(16857, 0, 2, 3, 4, 0, 100, 1, 0, 0, 0, 0, 28, 20567, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - On Aggro - Remove Aura Ragnaros Submerge Visual"),
(16857, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 28, 29147, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - On Aggro - Remove Aura Tunnel Bore Passive"),
(16857, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 11, 37752, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - On Aggro - Cast Stand"),
(16857, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - On Aggro - Allow Combat Movement"),
(16857, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 19, 33554434, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - On Aggro - Remove unit_flag 33554434"),
(16857, 0, 7, 0, 61, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - On Aggro - Set Phase 1"),
(16857, 0, 8, 9, 0, 1, 100, 0, 1000, 1000, 2100, 4500, 11, 31747, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - In Combat - Cast Poison"),
(16857, 0, 9, 0, 61, 1, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - In Combat - Allow Combat Movement"),
(16857, 0, 10, 0, 0, 1, 100, 0, 10000, 20000, 45000, 50000, 11, 32738, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - In Combat - Cast Bore"),
(16857, 0, 11, 12, 9, 0, 100, 1, 20, 60, 0, 0, 11, 20567, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - At 20 - 60 Range - Cast Ragnaros Submerge Visual"),
(16857, 0, 12, 13, 61, 0, 100, 0, 0, 0, 0, 0, 11, 29147, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - At 20 - 60 Range - Cast Tunnel Bore Passive"),
(16857, 0, 13, 0, 61, 0, 100, 0, 0, 0, 0, 0, 22, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - At 20 - 60 Range - Set Phase 0"),
(16857, 0, 14, 15, 9, 0, 100, 1, 0, 8, 0, 0, 28, 20567, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - At 0 - 8 Range - Remove Aura Ragnaros Submerge Visual"),
(16857, 0, 15, 16, 61, 0, 100, 0, 0, 0, 0, 0, 28, 29147, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - At 0 - 8 Range - Remove Aura Tunnel Bore Passive"),
(16857, 0, 16, 17, 61, 0, 100, 0, 0, 0, 0, 0, 11, 37752, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - At 0 - 8 Range - Cast Stand"),
(16857, 0, 17, 18, 61, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - At 0 - 8 Range - Allow Combat Movement"),
(16857, 0, 18, 19, 61, 0, 100, 0, 0, 0, 0, 0, 19, 33554434, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - At 0 - 8 Range - Remove unit_flag 33554434"),
(16857, 0, 19, 0, 61, 0, 100, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - At 0 - 8 Range - Set Phase 1"),
(16857, 0, 20, 21, 7, 0, 100, 1, 0, 0, 0, 0, 11, 20567, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - On Evade - Cast Ragnaros Submerge Visual"),
(16857, 0, 21, 22, 61, 0, 100, 0, 0, 0, 0, 0, 22, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - On Evade - Set Phase 0"),
(16857, 0, 22, 23, 61, 0, 100, 0, 0, 0, 0, 0, 11, 29147, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - On Evade - Cast Tunnel Bore Passive"),
(16857, 0, 23, 24, 61, 0, 100, 0, 0, 0, 0, 0, 14, -100, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - On Evade - Remove 100% Threat"),
(16857, 0, 24, 0, 61, 0, 100, 0, 0, 0, 0, 0, 18, 33554434, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - On Evade - Set unit_flag 33554434"),
(16857, 0, 25, 0, 1, 0, 100, 1, 0, 0, 1000, 1000, 11, 29147, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, "Marauding Crust Burster - Out Of Combat - Cast Ragnaros Tunnel Bore Passive");