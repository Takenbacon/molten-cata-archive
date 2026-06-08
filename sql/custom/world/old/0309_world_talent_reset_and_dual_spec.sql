-- [SQL] Generic - ALL class trainers will now offer Talent Reset and Dual Spec (fixed again, tested)
-- set as class trainer, add gossip and normal trainer flag while removing profession trainer flag
UPDATE `creature_template` SET `npcflag` = `npcflag`|'1'|'16'|'32', `npcflag` = `npcflag`&~'64' WHERE `subname` LIKE '%Warrior%%Trainer%'
OR `subname` LIKE '%Paladin%%Trainer%' OR `subname` LIKE '%Hunter%%Trainer%' OR `subname` LIKE '%Rogue%%Trainer%' OR `subname` LIKE '%Priest%%Trainer%' OR `subname` LIKE '%Death%%Trainer%'
OR `subname` LIKE '%Shaman%%Trainer%' OR `subname` LIKE '%Mage%%Trainer%' OR `subname` LIKE '%Warlock%%Trainer%' OR `subname` LIKE '%Druid%%Trainer%';
UPDATE `creature_template` SET `npcflag` = `npcflag`&~'16'&~'32' WHERE `entry` NOT IN (SELECT `entry` FROM `npc_trainer`);
-- set as profession trainer, add normal trainer flag while removing class trainer flag
UPDATE `creature_template` SET `npcflag` = `npcflag`|'16'|'64', `npcflag` = `npcflag`&~'32' WHERE `subname` LIKE '%Archaeology%%Trainer%'
OR `subname` LIKE '%Flying%%Trainer%' OR `subname` LIKE '%Fishing%%Trainer%' OR `subname` LIKE '%First%%Trainer%' OR `subname` LIKE '%Cooking%%Trainer%' OR `subname` LIKE '%Tailoring%%Trainer%'
OR `subname` LIKE '%Skinning%%Trainer%' OR `subname` LIKE '%Mining%%Trainer%' OR `subname` LIKE '%Leatherworking%%Trainer%' OR `subname` LIKE '%Jewelcrafting%%Trainer%'
OR `subname` LIKE '%Inscription%%Trainer%' OR `subname` LIKE '%Herbalism%%Trainer%' OR `subname` LIKE '%Engineering%%Trainer%' OR `subname` LIKE '%smith%%Trainer%' OR `subname` LIKE '%Alchemy%%Trainer%';
UPDATE `creature_template` SET `npcflag` = `npcflag`&~'16'&~'64' WHERE `entry` NOT IN (SELECT `entry` FROM `npc_trainer`);
UPDATE `creature_template` SET `npcflag` = `npcflag`|'1' WHERE `npcflag` = `npcflag`|'32';
UPDATE `creature_template` SET `faction_A` = '1604', `faction_H` = '1604', `npcflag` = '83', `unit_flags` = '512' WHERE `entry` = '16280';
DELETE FROM `creature_questrelation` WHERE `quest` = '14081';
DELETE FROM `creature_involvedrelation` WHERE `quest` = '14081';
INSERT INTO `creature_involvedrelation` (`id`, `quest`) VALUES
('16280', '14081');
UPDATE `gossip_menu_option` SET `action_script_id` = '0' WHERE `menu_id` = '4575' AND `id` < '4';