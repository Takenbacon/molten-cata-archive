-- [SQL] [Slava's report] Npcs - Dranh will no longer act as a trainer
UPDATE `creature_template` SET `npcflag` = '0', `trainer_type` = '0', `unit_flags` = '537133824' WHERE `entry` = '6387';
DELETE FROM `creature_template_aura` WHERE `entry` = '6387';
INSERT INTO `creature_template_aura` (`entry`, `aura`) VALUES
('6387', '29266');