-- [SQL] [Internal] remove an unneeded SmartAI script where there is already npc_blessed_banner
UPDATE `creature_template` SET `AIName` = "" WHERE `entry` = 30891;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 30891 AND `source_type` = 0;