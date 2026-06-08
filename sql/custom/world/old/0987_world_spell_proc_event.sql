DELETE FROM `spell_proc_event` WHERE `entry` IN('100309', '102665');
INSERT INTO `spell_proc_event` (`entry`, `Cooldown`) VALUES
('100309', '50'),
('102665', '50');
