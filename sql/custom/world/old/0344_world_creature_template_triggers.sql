-- [SQL] [Kaer's report] Npcs - 307 Trigger creatures are now invisible as intented
UPDATE `creature_template` SET `flags_extra` = `flags_extra`|'128'
WHERE (`name` LIKE '%trigger%' AND `flags_extra` != `flags_extra`|'128')
OR (`name` LIKE '%invis%' AND `flags_extra` != `flags_extra`|'128')
OR (`name` LIKE '%dnd%' AND `flags_extra` != `flags_extra`|'128' AND `name` NOT LIKE '%tar pedestal%')
OR (`name` LIKE '%internal%' AND `flags_extra` != `flags_extra`|'128');

-- [SQL] [Internal] Npcs - Bunny (internal npcs like triggers) now have an invisible model instead of invisibility
UPDATE `creature` SET `modelid` = '11686' WHERE `id` IN (SELECT `entry` FROM `creature_template` WHERE `name` LIKE '%bunny%' AND `type` != '8');

-- [SQL] [Internal] Npcs - Make sure triggers stay where they are spawned and don't fall down
UPDATE `creature_template` SET `InhabitType` = `InhabitType`|'7' WHERE (`flags_extra` = `flags_extra`|'128') OR (`name` LIKE '%bunny%' AND `type` != '8');