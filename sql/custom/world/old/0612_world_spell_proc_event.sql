-- Improved Steady Shot
DELETE FROM `spell_proc_event` WHERE `entry` IN('53221', '532212', '53224');

-- Hunter T12 2P Bonus
DELETE FROM `spell_proc_event` WHERE `entry` = '99057';
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask1`, `SpellFamilyMask2`) VALUES ('99057', '9', '1', '4194304');
