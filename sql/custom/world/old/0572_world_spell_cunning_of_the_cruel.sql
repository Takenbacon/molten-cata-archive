UPDATE `spell_proc_event` SET `Cooldown`='9' WHERE `entry` IN('109799', '108006', '109801');

DELETE FROM `spell_bonus_data` WHERE `entry` IN('109798', '108005', '109800');

INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `comments`) VALUES
('109798', '0.277', 'Cunning of the Cruel - Raid Finder'),
('108005', '0.313', 'Cunning of the Cruel - Normal'),
('109800', '0.353', 'Cunning of the Cruel - Heroic');
