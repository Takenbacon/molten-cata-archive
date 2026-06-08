DELETE FROM `spell_proc_event` WHERE `entry` IN('31825', '85510');
INSERT INTO `spell_proc_event` (`entry`, `SpellFamilyName`, `SpellFamilyMask1`) VALUES
('31825', '10', '2'),
('85510', '10', '2');

UPDATE `spell_proc_event` SET `procEx`='0' WHERE (`entry`='89901');

UPDATE `spell_proc_event` SET `Cooldown`='6' WHERE `entry` IN('86959', '86962');
