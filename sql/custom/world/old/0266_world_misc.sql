-- Spawn John. J. Keeshan in Burning Steppes
-- Fixes the following quests:
-- 28174, 28177, 28178, 28179, 28180, 28184, 28416
DELETE FROM `creature` WHERE `id`=47811;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES ('15809208','47811','0','1','1','0','0','-8079.33','-1008.72','133.051','5.42797','7200','0','0','1','0','0','0','0','0');

-- Paola Baldwin is now friendly to the Alliance (Also fixed surrounding Alliance NPC faction)
UPDATE `creature_template` SET `faction_A` = 1732, `faction_H` = 1732 WHERE `entry` = 43087;
UPDATE `creature_template` SET `faction_A` = 1732, `faction_H` = 1732 WHERE `entry` = 46164;

-- Rebecca Blackman is now friendly to the Alliance
UPDATE `creature_template` SET `faction_A` = 1732, `faction_H` = 1732 WHERE `entry` = 47363;