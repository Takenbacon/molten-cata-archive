-- [SQL] Npcs - Fury will no longer be possible to mount by players (Feedback #7914)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 16 AND `SourceEntry` = 28446;
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 28446; -- hack