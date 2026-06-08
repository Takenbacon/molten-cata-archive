-- [SQL] [Blue's report] Npcs - Nethergarde Defender will no longer appear dead
DELETE FROM `creature_template_aura` WHERE `entry` = 41158;