-- [SQL] [Implex' report] [1152] Quests - Abduction fixed
SET @NPC_BERYL_SORCERER := 25316;
SET @NPC_BERYL_SORCERER_CAPTURED := 25474;
UPDATE `creature_template` SET `AIName` = "", `ScriptName` = "npc_beryl_sorcerer" WHERE `entry` = @NPC_BERYL_SORCERER;
UPDATE `creature_template` SET `speed_run` = 4.5 WHERE `entry` = @NPC_BERYL_SORCERER_CAPTURED;
DELETE FROM `smart_scripts` WHERE `entryorguid` = @NPC_BERYL_SORCERER AND `source_type` = 0;
DELETE FROM `creature_ai_scripts` WHERE `creature_id` = @NPC_BERYL_SORCERER;
UPDATE `creature` SET `spawndist` = 0, `MovementType` = 0 WHERE `id` = 25584;