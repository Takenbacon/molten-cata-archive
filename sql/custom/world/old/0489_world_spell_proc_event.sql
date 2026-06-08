DELETE FROM `spell_proc_event` WHERE `entry` IN('99747', '99749');

INSERT INTO `spell_proc_event` (`entry`, `Cooldown`) VALUES
('99747', '45'),
('99749', '45');
