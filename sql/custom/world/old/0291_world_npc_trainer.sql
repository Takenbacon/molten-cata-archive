-- Optimizations - Shrink mount trainers rows with a reference
DELETE FROM `npc_trainer` WHERE `spell` = '-5026';
DELETE FROM `npc_trainer` WHERE `entry` = '19490';
INSERT INTO `npc_trainer` (`entry`, `spell`, `spellcost`, `reqskill`, `reqskillvalue`, `reqlevel`) VALUES
('19490','33388','40000','762','0','20'),
('19490','33391','500000','762','75','40'),
('19490','34090','2500000','762','150','60'),
('19490','90267','2500000','762','225','60'),
('19490','54197','5000000','762','225','68'),
('19490','34091','50000000','762','225','70'),
('19490','90265','50000000','762','300','80');
UPDATE `creature_template` SET `trainer_type` = '1' WHERE `entry` IN ('5026', '19490');
REPLACE INTO `npc_trainer` SELECT `entry`, '-19490', '0', '0', '0', '0' FROM `creature_template` WHERE `entry` IN
('3690','4732','4752','4753','4772','4773','7953','7954','16280','20500','20511','20914','28746',
'31238','31247','31248','35093','35100','35133','35135','43693','43769','44919','48513');