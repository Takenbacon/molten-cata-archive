DELETE FROM `spell_proc_event` WHERE `entry` = '102658';
INSERT INTO `spell_proc_event` (`entry`, `Cooldown`) VALUES ('102658', '50');

DELETE FROM `spell_proc_event` WHERE `entry` IN('107836', '109848', '109850', '109853', '107832', '109855', '109843', '107805', '109846');
INSERT INTO `spell_proc_event` (`entry`, `Cooldown`) VALUES
('107836', '15'),
('109848', '15'),
('109850', '15'),
('109853', '15'),
('107832', '15'),
('109855', '15'),
('109843', '45'),
('107805', '45'),
('109846', '45');

DELETE FROM `spell_proc_event` WHERE `entry` = '105140';
INSERT INTO `spell_proc_event` (`entry`, `Cooldown`) VALUES ('105140', '45');
