/*---------------------------------------------------------------------------------------------------------------*/
/*                                             TRIAL OF THE CHAMPION                                             */
/*---------------------------------------------------------------------------------------------------------------*/

DELETE FROM `creature_template_aura` WHERE `entry` IN (35617, 34703);
INSERT INTO `creature_template_aura` VALUES
(35617, 67710),
(34703, 67710);

UPDATE `creature_template` SET `VehicleId` = 477 WHERE `entry` IN (34705, 35572);

DELETE FROM `spell_script_names` WHERE `spell_id` IN (67546, 66903, 67868);
INSERT INTO `spell_script_names` VALUES
(67546, "spell_rolling_throw"),
(66903, "spell_eadric_hammer_of_the_righteous"),
(67868, "spell_toc5_trample");

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (66905, 68197);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(13, 3, 66905, 0, 0, 31, 0, 3, 35119, 0, 0, 0, "", "Hammer of the Righteous - Implicit Target - Entry Condition"),
(13, 3, 68197, 0, 0, 31, 0, 3, 35119, 0, 0, 0, "", "Eadric Achievement - Implicit Target - Entry Condition");

DELETE FROM `creature_text` WHERE `entry` IN (35004);
INSERT INTO `creature_text` (`entry`,`groupid`,`id`,`text`,`type`,`language`,`probability`,`emote`,`duration`,`sound`,`BroadcastTextId`, `TextRange`, `comment`) VALUES
(35004, 0, 0, "Entering the arena, a paladin who is no stranger to the battlefield or tournament ground, the Grand Champion of the Argent Crusade, Eadric the Pure!", 12, 0, 100, 0, 0, 8574, 35542, 0, "Jaeren Sunsworn"),
(35004, 1, 0, "The next combatant is second to none in her passion for upholding the Light. I give you Argent Confessor Paletress!", 14, 0, 100, 0, 0, 8574, 35543, 0, "Jaeren Sunsworn"),
(35004, 2, 0, "The Sunreavers are proud to present their representatives in this trial by combat.", 14, 0, 100, 396, 0, 8574, 35260, 0, "Jaeren Sunsworn"),
(35004, 3, 0, "Here comes the small but deadly Ambrose Boltspark, Grand Champion of Gnomeregan!", 12, 0, 100, 0, 0, 8573, 35248, 0, "Jaeren Sunsworn"),
(35004, 4, 0, "Entering the arena is the Grand Champion of Darnassus, the skilled sentinel Jaelyne Evensong!", 12, 0, 100, 0, 0, 8573, 35249, 0, "Jaeren Sunsworn"),
(35004, 5, 0, "Proud and strong, give a cheer for Marshal Jacob Alerius, the Grand Champion of Stormwind!", 12, 0, 100, 0, 0, 8573, 35245, 0, "Jaeren Sunsworn"),
(35004, 6, 0, "The might of the dwarves is represented today by the Grand Champion of Ironforge, Lana Stouthammer!", 12, 0, 100, 0, 0, 8573, 35246, 0, "Jaeren Sunsworn"),
(35004, 7, 0, "Coming out of the gate is Colosos, the towering Grand Champion of the Exodar!", 12, 0, 100, 0, 0, 8573, 35247, 0, "Jaeren Sunsworn"),
(35004, 8, 0, "What's that, up near the rafters?", 12, 0, 100, 25, 0, 0, 35545, 0, "Jaeren Sunsworn");

DELETE FROM `script_waypoint` WHERE `entry` = 35491;
DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 35491;
INSERT INTO `waypoint_spline_data` (`c_entry`, `path_id`, `wp_id`, `position_x`, `position_y`, `position_z`) VALUES
(35491, 1, 1, 754.709, 646.999, 442.961),
(35491, 1, 2, 738.85, 637.289, 439.134),
(35491, 1, 3, 727.272, 619.164, 438.186),
(35491, 1, 4, 733.524, 608.939, 433.711),
(35491, 1, 5, 745.537, 605.399, 428.795),
(35491, 1, 6, 754.46, 607.124, 426.542),
(35491, 1, 7, 763.48, 616.796, 422.603),
(35491, 1, 8, 761.823, 625.299, 418.482),
(35491, 1, 9, 755.923, 631.506, 413.966),
(35491, 1, 10, 744.841, 634.505, 411.575),
(35491, 2, 1, 744.841, 634.505, 411.575),
(35491, 2, 2, 755.923, 631.506, 413.966),
(35491, 2, 3, 761.823, 625.299, 418.482),
(35491, 2, 4, 763.48, 616.796, 422.603),
(35491, 2, 5, 754.46, 607.124, 426.542),
(35491, 2, 6, 745.537, 605.399, 428.795),
(35491, 2, 7, 733.524, 608.939, 433.711),
(35491, 2, 8, 727.272, 619.164, 438.186);

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_risen_ghoul" WHERE `entry` IN (35564, 35545, 35590);

UPDATE `creature_template` SET `faction` = 14 WHERE `entry` IN (35572, 35569, 35571, 35570, 35617, 34705, 34702, 34701, 34657, 34703);
UPDATE `creature_template` SET `faction` = 14 WHERE `entry` IN (35637, 35633, 35768, 34658, 35636, 35638, 35635, 35640, 35641, 35634);
DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (35637, 35633, 35768, 34658, 35636, 35638, 35635, 35640, 35641, 35634);

DELETE FROM `creature_template_mount` WHERE `entry` IN (35314, 35326, 35325, 35323, 35327, 35328, 35331, 35330, 35332, 35329);
INSERT INTO `creature_template_mount` VALUES
(35314, 29260),
(35323, 29261),
(35325, 29259),
(35326, 29262),
(35327, 29257),
(35328, 28912),
(35329, 29258),
(35330, 29255),
(35331, 28571),
(35332, 29256);

DELETE FROM `creature_template_aura` WHERE `entry` IN 
(
    35314, 35326, 35325, 35323, 35327, 35328, 35331, 35330, 35332, 35329, 35637, 35633, 35768, 34658, 35636, 35638, 35635, 35640, 35641, 35634
);

INSERT INTO `creature_template_aura` VALUES
(35314, 67870),
(35323, 67870),
(35325, 67870),
(35326, 67870),
(35327, 67870),
(35328, 67870),
(35329, 67870),
(35330, 67870),
(35331, 67870),
(35332, 67870),
(35637, 67870),
(35633, 67870),
(35768, 67870),
(34658, 67870),
(35636, 67870),
(35638, 67870),
(35635, 67870),
(35640, 67870),
(35641, 67870),
(35634, 67870);

UPDATE `creature_template` SET `faction` = 14, `AIName` = '', `ScriptName` = "generic_toc_mounted_ai" WHERE `entry` IN (35314, 35326, 35325, 35323, 35327, 35328, 35331, 35330, 35332, 35329);

UPDATE `creature_template` SET `VehicleId` = 349, `ScriptName` = "npc_toc5_player_mount" WHERE `entry` = 35644;
UPDATE `creature_template` SET `VehicleId` = 486, `ScriptName` = "npc_toc5_player_mount" WHERE `entry` = 36558;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceEntry` = 67830;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 67830;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(17, 0, 67830, 0, 0, 3, 0, 46106, 0, 0, 0, 172, 60, "", "Ride Vehicle - Spell Cast - Argent Lance Equipped");

UPDATE `gameobject_template` SET `flags` = 0 WHERE `entry` IN (195709, 195710, 195374, 195375, 195323, 195324);

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = "npc_fountain_of_light" WHERE `entry` = 35311;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 66798;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES 
(13, 1, 66798, 0, 1, 31, 0, 3, 35004, 0, 0, 0, "", "Death's Respite - Implicit Target - Target Entry Condition"),
(13, 1, 66798, 0, 2, 31, 0, 3, 35005, 0, 0, 0, "", "Death's Respite - Implicit Target - Target Entry Condition");

DELETE FROM `vehicle_template_accessory` WHERE `entry` = 35491;

UPDATE `creature_template` SET `mechanic_immune_mask` = 650854399 WHERE `entry` IN 
(
    35637, 35633, 35768, 34658, 35636, 35638, 35635, 35640, 35641, 35634,
    35572, 35569, 35571, 35570, 35617, 34705, 34702, 34701, 34657, 34703,
    35119, 34928, 35451, 36086, 36083, 36082, 36087, 36088, 35517, 35518,
    35490, 36085, 36091, 36090, 36089, 36084
);

INSERT INTO `creature_template` (`entry`, `DamageModifier`) VALUES
(36558, 1.39),
(35768, 47.44),
(35644, 1.39),
(35641, 47.44),
(35640, 47.44),
(35638, 47.44),
(35637, 47.44),
(35636, 47.44),
(35635, 47.44),
(35634, 47.44),
(35633, 47.44),
(35617, 10.16),
(35572, 8.47),
(35571, 10.31),
(35570, 10.16),
(35569, 10.31),
(35564, 1.16),
(35545, 1.39),
(35451, 15.68),
(35332, 4.98),
(35331, 4.98),
(35330, 4.98),
(35329, 4.98),
(35328, 4.98),
(35327, 4.98),
(35326, 4.98),
(35325, 4.98),
(35323, 4.98),
(35314, 4.98),
(35309, 8.43),
(35307, 5.53),
(35305, 7.97),
(35119, 14.57),
(34928, 14.57),
(34705, 10.16),
(34703, 10.16),
(34702, 10.31),
(34701, 10.31),
(34658, 47.44),
(34657, 10.31)
ON DUPLICATE KEY UPDATE `DamageModifier` = VALUES(`DamageModifier`);

INSERT INTO `creature_template` (`entry`, `DamageModifier`) VALUES
(36086, 15.36),
(36083, 1.31),
(36082, 15.36),
(36087, 1.39),
(36088, 1.39),
(35517, 22.50),
(35518, 22.50),
(35306, 11.96),
(35308, 8.53),
(35310, 12.74),
(35490, 23.38),
(35546, 1.39),
(35568, 1.39),
(36085, 1.31),
(36091, 15.14),
(36090, 1.31),
(36089, 1.39),
(36084, 1.39)
ON DUPLICATE KEY UPDATE `DamageModifier` = VALUES(`DamageModifier`);