DELETE FROM `spell_bonus_data` WHERE `entry` IN('109721', '107994', '109724');

INSERT INTO `spell_bonus_data` (`entry`, `ap_bonus`, `comments`) VALUES
('109721', '0.266', 'Vial of Shadows - Raid Finder'),
('107994', '0.300', 'Vial of Shadows - Normal'),
('109724', '0.339', 'Vial of Shadows - Heroic');

DELETE FROM `spell_bonus_data` WHERE `entry` IN('109752', '107997', '109754');

INSERT INTO `spell_bonus_data` (`entry`, `ap_bonus`, `comments`) VALUES
('109752', '0.598', 'Bone-Link Fetish - Raid Finder'),
('107997', '0.675', 'Bone-Link Fetish - Normal'),
('109754', '0.762', 'Bone-Link Fetish - Heroic');
