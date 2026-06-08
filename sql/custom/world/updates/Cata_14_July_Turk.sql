/* Teeming Waterguard (npcID: 39596) will now use its ability */
-- https://www.warmane.com/bugtracker/report/2860
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 39596;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=39596 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(39596, 0, 0, 0, 0, 0, 100, 0, 9000, 11000, 11000, 13000, 11, 78542, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Teeming Waterguard - Cast Splash"),
(39596, 0, 1, 0, 1, 0, 100, 0, 1000, 1000, 1000, 1000, 49, 0, 0, 0, 0, 0, 0, 19, 39595, 50, 0, 0, 0, 0, 0, "Teeming Waterguard - Attack nearby Furious Earthguard");

/* Furious Earthguard (npcID: 39595) will now use its ability */
-- https://www.warmane.com/bugtracker/report/2861
UPDATE `creature_template` SET `unit_flags` = 32768, `AIName` = 'SmartAI' WHERE `entry` = 39595;
DELETE FROM `smart_scripts` WHERE (`entryorguid`=39595 AND `source_type`=0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES 
(39595, 0, 0, 0, 0, 0, 100, 0, 9000, 11000, 11000, 13000, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, "Furious Earthguard - Cast Earth Spike"),
(39595, 0, 1, 0, 1, 0, 100, 0, 1000, 1000, 1000, 1000, 49, 0, 0, 0, 0, 0, 0, 19, 39596, 50, 0, 0, 0, 0, 0, "Furious Earthguard - Attack nearby Teeming Waterguard");

/* Charge (questID: 25147) will now be available for Orcs */
-- https://www.warmane.com/bugtracker/report/2863
UPDATE `quest_template` SET `RequiredRaces` = 946 WHERE `Id` = 25147;

/* Steady Shot (questID: 25139) will now be available for Orcs */
-- https://www.warmane.com/bugtracker/report/2866
UPDATE `quest_template` SET `RequiredRaces` = 946 WHERE `Id` = 25139;

/* Eviscerate (questID: 25141) will now be available for Orcs */
-- https://www.warmane.com/bugtracker/report/2867
UPDATE `quest_template` SET `RequiredRaces` = 946 WHERE `Id` = 25141;

/* Primal Strike (questID: 25143) will now be available for Orcs */
-- https://www.warmane.com/bugtracker/report/2868
UPDATE `quest_template` SET `RequiredRaces` = 946 WHERE `Id` = 25143;

/* Arcane Missiles (questID: 25149) will now be available for Orcs */
-- https://www.warmane.com/bugtracker/report/2869
UPDATE `quest_template` SET `RequiredRaces` = 946 WHERE `Id` = 25149;

/* Immolate (questID: 25145) will now be available for Orcs */
-- https://www.warmane.com/bugtracker/report/2870
UPDATE `quest_template` SET `RequiredRaces` = 946 WHERE `Id` = 25145;

/* The Arts of a Priest (questID: 24784) will now work correctly */
-- https://www.warmane.com/bugtracker/report/2871
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 47057 WHERE `Id` = 24784;

/* The Arts of a Druid (questID: 24766) will now work correctly */
-- https://www.warmane.com/bugtracker/report/2872
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 47057 WHERE `Id` = 24766;

/* Cleanup on Isle E. (questID: 26951) will now be disabled */
-- https://www.warmane.com/bugtracker/report/2873
UPDATE `quest_template` SET `Flags` = 16384 WHERE `Id` = 26951;
DELETE FROM `creature_queststarter` WHERE `quest` = 26951;
DELETE FROM `creature_questender` WHERE `quest` = 26951;

/* Thazz'ril's Pick (questID: 25135) will now follow the correct quest order */
-- https://www.warmane.com/bugtracker/report/2879
UPDATE `quest_template` SET `PrevQuestId` = 25134 WHERE `Id` = 25135;

/* Securing the Lines (questID: 835) will now be available without requirements */
-- https://www.warmane.com/bugtracker/report/2882
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `Id` = 835;

/* Breadcrumb to Northern Barrens (questIDs: 840,871,26642,28494) will now follow the correct quest order */
-- https://www.warmane.com/bugtracker/report/2884
UPDATE `quest_template` SET `ExclusiveGroup` = 840 WHERE `Id` IN (840,26642,28494);
UPDATE `quest_template` SET `PrevQuestId` = 840 WHERE `Id` = 871;

/* Ignoring the Warnings (questID: 25206) will now be available without requirements */
-- https://www.warmane.com/bugtracker/report/2897
UPDATE `quest_template` SET `PrevQuestId` = 0 WHERE `Id` = 25206;
