-- [9291] Worgen - Astrid Langstrump will now sell Worgen racial mounts
-- [9427] Orc - Ogunaro Wolfrunner will now sell Orc racial mounts
UPDATE `creature_template` SET `npcflag` = `npcflag`|'128', `ScriptName` = 'npc_mount_vendor' WHERE `entry` IN ('55285', '3362');
DELETE FROM `npc_vendor` WHERE `entry` IN ('55285', '3362');
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES 
('55285','0','73838','0','0','0'),
('55285','0','73839','0','0','0'),
('3362','0','1132','0','0','0'),
('3362','0','5665','0','0','0'),
('3362','0','5668','0','0','0'),
('3362','0','18796','0','0','0'),
('3362','0','18797','0','0','0'),
('3362','0','18798','0','0','0'),
('3362','0','46099','0','0','0');