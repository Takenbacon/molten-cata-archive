-- [SQL] Items - Master Pit Fighter internal cooldown added (Fixes #2610)
-- [SQL] Items - Pit Fighter internal cooldown added (Fixes #2609)
DELETE FROM `spell_proc_event` WHERE `entry` IN (109995, 109996);
INSERT INTO `spell_proc_event` (`entry`, `procEx`, `Cooldown`) VALUES
(109996, 1027, 50),
(109995, 1027, 50);