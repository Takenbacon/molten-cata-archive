-- Npcs - Orc Sea Dog will now look dead as intented
UPDATE `creature` SET `spawndist` = '0', `MovementType` = '0' WHERE `id` = '45196';