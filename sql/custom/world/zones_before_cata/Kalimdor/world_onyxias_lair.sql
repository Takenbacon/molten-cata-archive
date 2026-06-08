UPDATE `gameobject_template` SET `data4` = 0 WHERE `entry` = 176511;

INSERT INTO `creature_template` (`entry`, `DamageModifier`) VALUES
(10184, 66.50),
(11262, 2.16),
(12129, 26.23),
(36561, 35.87),
(36538, 133.01),
(36566, 2.16),
(36572, 87.66),
(36571, 87.67)
ON DUPLICATE KEY UPDATE `DamageModifier` = VALUES(`DamageModifier`);

