-- [SQL] [Blue's report] [13140] Quests - Hollowstone Mine fixed
SET @NPC_PETROV := 26932;
UPDATE `creature_template` SET `unit_flags` = 512 WHERE `entry` = @NPC_PETROV;
DELETE FROM `creature` WHERE `id` = @NPC_PETROV;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `spawndist`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`) VALUES
(40268, @NPC_PETROV, 571, 1, 1, 0, 0, 4685.39, -4012.17, 213.272, 0.747691, 120, 0, 0, 8326, 0, 0, 0, 0, 0);
DELETE FROM `creature_template_emote` WHERE `entry` = @NPC_PETROV;
INSERT INTO `creature_template_emote` (`entry`, `emote`) VALUES
(@NPC_PETROV, 333);