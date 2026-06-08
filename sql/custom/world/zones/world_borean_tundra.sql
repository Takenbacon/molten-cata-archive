/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Orabus the Helmsman 11661
UPDATE `creature_template` SET `ScriptName` = "npc_borean_tundra_the_helmsmans_ship" WHERE `entry` = 27939;

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 27939;
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(27939, 1, 1, 2811.375, 7094.439, 0.181869),
(27939, 1, 2, 2812.334, 7051.673, 0.126313);

DELETE FROM `creature_text` WHERE `entry` IN (32576,32578,32577,32579,32580);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(32576, 1, 0, "The Helmsman comes for you!", 14, 0, 100, 0, 0, 0, 0, 0, ""),
(32576, 2, 0, "Crewman, tear this land walker apart!", 14, 0, 100, 0, 0, 0, 0, 0, ""),
(32576, 3, 0, "Crewman, tear this land walker apart!", 14, 0, 100, 0, 0, 0, 0, 0, ""),
(32576, 4, 0, "A child has found a new toy! Crewman, take this infant''s toy away!", 14, 0, 100, 0, 0, 0, 0, 0, ""),
(32576, 5, 0, "Crewman, show this ant the might of the Kvaldir!", 14, 0, 100, 0, 0, 0, 0, 0, ""),
(32576, 6, 0, "Now you face Orabus, fool!", 14, 0, 100, 0, 0, 0, 0, 0, ""),
(32578, 1, 0, "Aye, captain!", 14, 0, 100, 15, 0, 0, 0, 0, ""),
(32577, 1, 0, "Aye, captain!", 14, 0, 100, 15, 0, 0, 0, 0, ""),
(32579, 1, 0, "Aye, captain!", 14, 0, 100, 15, 0, 0, 0, 0, ""),
(32580, 1, 0, "Aye, captain!", 14, 0, 100, 15, 0, 0, 0, 0, "");

DELETE FROM `spell_script_names` WHERE `spell_id` = 45703;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(45703, "spell_borean_tundra_call_of_the_ancient_mariner");

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (32576,32578,32577,32579,32580);
INSERT INTO `creature_equip_template` (`CreatureID`,`ID`,`ItemID1`,`ItemID2`,`ItemID3`,`VerifiedBuild`) VALUES
(32576, 1, 34058, 0, 0, 18019),
(32578, 1, 34058, 0, 0, 18019),
(32577, 1, 34058, 0, 0, 18019),
(32579, 1, 34058, 0, 0, 18019),
(32580, 1, 34058, 0, 0, 18019);

DELETE FROM `event_scripts` WHERE `id` = 16889;