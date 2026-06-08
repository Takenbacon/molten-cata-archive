/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: The War of Northwatch Aggression
UPDATE `gameobject_template` SET `data1` = 25169 WHERE `entry` IN (3189, 3190, 3192);
UPDATE `quest_template` SET `SpecialFlags` = 32, `RequiredNpcOrGo1` = -3189, `RequiredNpcOrGo2` = -3190, `RequiredNpcOrGo3` = -3192, `RequiredNpcOrGoCount1` = 1, `RequiredNpcOrGoCount2` = 1, `RequiredNpcOrGoCount3` = 1 WHERE `Id` = 25169;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Thunder Down Under
DELETE FROM `creature_aura` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `id` = 39464);

DELETE FROM `creature_template_aura` WHERE `entry` = 39464;
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(39464, 58951);

DELETE FROM `creature_template_bytes` WHERE `entry` = 39464;
INSERT INTO `creature_template_bytes` VALUES
(39464, 0, 50331648),
(39464, 1, 1);

UPDATE `quest_template` SET `SpecialFlags` = 32 WHERE `Id` = 25236;
UPDATE `creature_template` SET `faction` = 35, `unit_flags2` = 2049, `npcflag` = 16777216 WHERE `entry` = 39464;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 39464;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`, `required_seat`) VALUES
(39464, 73945, 1, 0, -1);

DELETE FROM `spell_script_names` WHERE `spell_id` = 73945;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(73945 , "spell_attach_tether");

DELETE FROM `creature` WHERE `id` = 39465;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Lost in the Floods
DELETE FROM `gameobject` WHERE `id` = 301050;
SET @GUID = (SELECT MAX(guid) FROM `gameobject`);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@GUID + 1, 301050, 1, 14, 362, 1, 1, 388.279, -4590.518, 76.641, 1.197, 0, 0, 0, 1, 40, 0, 1);

DELETE FROM `spell_script_names` WHERE `spell_id` = 73817;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(73817 , "spell_thonks_spyglass");

UPDATE `creature_template` SET `VehicleId` = 686, `ScriptName` = "npc_lost_in_the_floods_telescope" WHERE `entry` IN (39320, 39345, 39346, 39347);

DELETE FROM `spell_target_position` WHERE `ID` IN (73741, 73763, 73764, 73765);
INSERT INTO `spell_target_position` VALUES
(73741, 0, 1, 385.281, -4565.53, 76.66824, 2.324011, 1),
(73763, 0, 1, 385.281, -4565.53, 76.66824, 2.324011, 1),
(73764, 0, 1, 385.281, -4565.53, 76.66824, 2.324011, 1),
(73765, 0, 1, 385.281, -4565.53, 76.66824, 2.324011, 1);

DELETE FROM `waypoint_spline_data` WHERE `c_entry` IN (39320, 39345, 39346, 39347);
INSERT INTO `waypoint_spline_data` VALUES
(39320, 1, 1, 350.9115, -4547.554, 78.04166),
(39320, 1, 2, 60.78472, -4232.328, 38.40229),
(39345, 1, 1, 412.066, -4528.226, 78.04166),
(39345, 1, 2, 555.5816, -4146.896, 28.3467),
(39346, 1, 1, 440.6129, -4538.226, 72.09704),
(39346, 1, 2, 721.934, -4260.484, 23.06897),
(39347, 1, 1, 385.1945, -4497.49, 75.37492),
(39347, 1, 2, 349.1458, -3869.01, 25.069);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Watershed Patrol
UPDATE `creature_template` SET `ScriptName` = "npc_watershed_patrol_questgivers" WHERE `entry` IN (39325, 39326, 3193, 39324);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Griswold Hanniston
UPDATE `creature_template` SET `faction` = 190, `ScriptName` = "npc_griswold_hanniston" WHERE `entry` = 39353;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Ghislania
UPDATE `creature_template` SET `faction` = 190, `ScriptName` = "npc_ghislania" WHERE `entry` = 39351;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Gaur Icehorn
UPDATE `creature_template` SET `faction` = 190, `ScriptName` = "npc_gaur_icehorn" WHERE `entry` = 39352;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: A Bundle of Hides
UPDATE `quest_template` SET `RequiredRaces` = 6 WHERE `Id` = 6361;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Loss Reduction
DELETE FROM `creature_queststarter` WHERE `quest` = 25179;
INSERT INTO `creature_queststarter` VALUES
(39270, 25179);

UPDATE `quest_template` SET `PrevQuestId` = 25173 WHERE `Id` = 25179;

UPDATE `creature_template` SET `npcflag` = 1, `unit_flags` = 2, `ScriptName` = "npc_injured_razor_hill_grunt" WHERE `entry` = 39270;

DELETE FROM `creature_text` WHERE `entry` = 39270;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39270, 0, 0, "I'll never see my wife again...", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 0, 1, "Somebody... anybody...", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 0, 2, "H-help me!", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 0, 3, "I can't fight any longer...", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 1, 0, "I'll never see my husband again...", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 1, 1, "Somebody... anybody...", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 1, 2, "H-help me!", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 1, 3, "I can't fight any longer...", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 2, 0, "Thank you, $r... I was close to death.  May I stay by your side for a moment?", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 2, 1, "I was supposed to die in battle... ah well, another day.  I will follow you until I recover.", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 2, 2, "For the Warchief!  You lead, I will follow.", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 3, 0, "I feel much better now.  For the Horde!", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 3, 1, "Thank you again.  I will return to Razor Hill now.", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 3, 2, "It was an honor to watch you fight, $n.", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt'),
(39270, 3, 3, "You fight well.  I will leave you now.  Lok'tar ogar!", 12, 1, 100, 0, 0, 0, 'Injured Razor Hill Grunt');
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Unbidden Visitors
UPDATE `creature_template` SET `KillCredit1` = 39336, `ScriptName` = "npc_wayward_plainstrider" WHERE `entry` = 39337;
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Riding on
UPDATE `creature_template` SET `VehicleId` = 678, `ScriptName` = "npc_durotar_riding_wolf" WHERE `entry` = 39239;
UPDATE `creature_template` SET `ScriptName` = "npc_raider_jhash" WHERE `entry` = 10676;

DELETE FROM `waypoint_spline_data` WHERE `c_entry` = 39239;
INSERT INTO `waypoint_spline_data` VALUES
(39239, 1, 1, -801.162, -4864.257, 19.35861),
(39239, 1, 2, -792.108, -4856.884, 19.20209),
(39239, 1, 3, -759.723, -4835.602, 18.77306),
(39239, 1, 4, -745.286, -4822.304, 20.60610),
(39239, 1, 5, -717.983, -4796.856, 28.94087),
(39239, 1, 6, -697.037, -4778.273, 33.72316),
(39239, 1, 7, -684.222, -4769.733, 33.67789),
(39239, 1, 8, -672.597, -4755.123, 33.67691),
(39239, 1, 9, -664.835, -4748.432, 33.67691),
(39239, 1, 10, -647.442, -4735.085, 33.67691),
(39239, 1, 11, -628.586, -4728.603, 33.83982),
(39239, 1, 12, -606.461, -4727.684, 34.93808),
(39239, 2, 1, -591.6059, -4735.144, 33.66575),
(39239, 2, 2, -555.9184, -4744.068, 33.23407),
(39239, 2, 3, -525.5868, -4756.052, 32.85566),
(39239, 2, 4, -499.2726, -4766.024, 32.30885),
(39239, 2, 5, -469.2396, -4774.019, 32.41078),
(39239, 2, 6, -441.0799, -4780.394, 32.71049),
(39239, 2, 7, -415.9965, -4791.224, 32.33692),
(39239, 2, 8, -392.1528, -4803.285, 32.4044),
(39239, 2, 9, -372.151, -4811.599, 32.27746),
(39239, 2, 10, -347.8438, -4812.674, 31.89145),
(39239, 2, 11, -318.059, -4807.024, 30.27981),
(39239, 2, 12, -292.3368, -4801.085, 29.60891),
(39239, 2, 13, -263.7726, -4795.033, 27.58091),
(39239, 2, 14, -229.8021, -4786.028, 25.21569),
(39239, 2, 15, -198.0781, -4774.978, 23.74368),
(39239, 2, 16, -168.0694, -4764.528, 23.26031),
(39239, 2, 17, -132.8073, -4753.146, 22.50317),
(39239, 2, 18, -105.2535, -4747.005, 21.85313),
(39239, 2, 19, -74.92188, -4746.309, 20.77988),
(39239, 2, 20, -41.08333, -4747.563, 21.10752),
(39239, 2, 21, -17.03819, -4749.406, 21.54498),
(39239, 2, 22, 16.56771, -4746.455, 22.03667),
(39239, 2, 23, 42.1007, -4743.787, 20.90704),
(39239, 2, 24, 58.11111, -4744.434, 19.77512),
(39239, 2, 25, 82.65972, -4743.158, 17.74629),
(39239, 2, 26, 97.86285, -4746.302, 16.80207),
(39239, 2, 27, 122.5764, -4760.184, 13.70351),
(39239, 2, 28, 141.4479, -4767.583, 12.29023),
(39239, 2, 29, 156.2934, -4760.385, 11.83144),
(39239, 2, 30, 182.7309, -4750.922, 11.39944),
(39239, 2, 31, 211.9688, -4745.917, 10.37568),
(39239, 2, 32, 231.3125, -4739.249, 10.10212),
(39239, 2, 33, 241.8403, -4736.721, 10.10212),
(39239, 2, 34, 249.7604, -4737.877, 10.10212);
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: The Wolf and the Kodo
UPDATE `creature_template` SET `VehicleId` = 690, `spell1` = 73851, `ScriptName` = "npc_the_wolf" WHERE `entry` = 39364;
UPDATE `creature_template` SET `ScriptName` = "npc_shin_stonepillar" WHERE `entry` = 39380;
UPDATE `creature_template` SET `ScriptName` = "npc_twatk_kudo" WHERE `entry` = 39365;

DELETE FROM `spell_script_names` WHERE `spell_id` = 73851;
INSERT INTO `spell_script_names` VALUES
(73851, "spell_the_wolf_dash");

DELETE FROM `creature_text` WHERE `entry` = 39364;
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(39364, 0, 0, "One day, The Wolf was very hungry, so he ran east to look for some food.", 41, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 1, 0, "He happened upon a pair of battling kodos.$bClever as he was, The Wolf decided to wait for one to defeat the other.", 41, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 2, 0, "When the weaker Kodo died, The Wolf approached and tried to eat it.", 41, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 3, 0, "The remaining Kodo, angry at The Wolf's impetuousness,$bswiftly killed The Wolf before he had a chance to eat.", 41, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 4, 0, "The Wolf ran and ran, looking for an easy meal.", 41, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 4, 1, "He was hungry for kodo meat.", 41, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 4, 2, "The Wolf was lazy, and didn't want to work for his meal.", 41, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 4, 3, "The more he ran, the more his stomach growled.", 41, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 4, 4, "The Wolf did not care for raptor meat.", 41, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 4, 5, "The Wolf found scorpid meat to be too bitter.", 41, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 4, 6, "The Wolf had grown tired of eating boar meat.", 41, 0, 100, 0, 0, 0, 'The Wolf'),
(39364, 4, 7, "He scoured the sands of Durotar, hunting for his prey.", 41, 0, 100, 0, 0, 0, 'The Wolf');
/*---------------------------------------------------------------------------------------------------------------*/ 

/*---------------------------------------------------------------------------------------------------------------*/
--  Quest: Fizzled
UPDATE `creature_template` SET `faction` = 35, `AIName` = '', `ScriptName` = "npc_fizzle_darkclaw" WHERE `entry` = 3203;

DELETE FROM `creature_template_aura` WHERE `entry` = 3203;
INSERT INTO `creature_template_aura` VALUES
(3203, 87259);

DELETE FROM `creature_template_bytes` WHERE `entry` = 3203;