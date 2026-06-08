-- [SQL] [Implex' report] [11389] Quests - Without a Captain or Crew fixed
SET @GO_BOTTLE_OF_WHISKEY := 204280;
SET @GO_SPOOL_OF_ROPE := 204279;
SET @GO_COIL_OF_ROPE := 203138;
SET @OGUID := 40014;
DELETE FROM `gameobject` WHERE `id` IN (@GO_BOTTLE_OF_WHISKEY, @GO_SPOOL_OF_ROPE, @GO_COIL_OF_ROPE);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(@OGUID+0, @GO_BOTTLE_OF_WHISKEY, 747, 1, 1, -6.397917, -5.667079, 20.452545, 4.243711, 0, 0, 0, 0, 30, 100, 1),
(@OGUID+1, @GO_BOTTLE_OF_WHISKEY, 747, 1, 1, 44.126041, 5.890305, 10.411392, 5.570699, 0, 0, 0, 0, 30, 100, 1),
(@OGUID+2, @GO_BOTTLE_OF_WHISKEY, 747, 1, 1, 1.456112, 25.487198, 25.643394, 3.212247, 0, 0, 0, 0, 30, 100, 1),
(@OGUID+3, @GO_SPOOL_OF_ROPE, 747, 1, 1, -36.571949, -2.006604, 20.447750, 3.420382, 0, 0, 0, 0, 30, 100, 1),
(@OGUID+4, @GO_SPOOL_OF_ROPE, 747, 1, 1, -62.775749, -5.764552, 23.495850, 3.038973, 0, 0, 0, 0, 30, 100, 1);
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `speed_run` = 1, `unit_flags` = 570687488, `dynamicflags` = 32, `WDBVerified` = 15595 WHERE `entry` = 43681;
DELETE FROM `creature_template_aura` WHERE `entry` IN (43082, 43681);
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
(43082, 80523),
(43082, 81742),
(43681, 80661);
DELETE FROM `creature_template_bytes` WHERE `entry` = 43082;
INSERT INTO `creature_template_bytes` (`entry`, `index`, `bytes`) VALUES
(43082, 1, 1);
DELETE FROM `spell_script_names` WHERE `spell_id` = 80661;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(80661, "spell_creature_permanent_feign_death");