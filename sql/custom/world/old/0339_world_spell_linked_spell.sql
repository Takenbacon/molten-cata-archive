-- [SQL] [9726] Achievements - Noblegarden: Hard Boiled fixed
DELETE FROM `spell_linked_spell` WHERE `spell_effect` = '61719';
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
('61734','61719','2','Noblegarden Bunny: Lay Egg periodic'),
('61716','61719','2','Rabbit Costume: Lay Egg periodic');