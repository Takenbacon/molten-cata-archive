DELETE FROM `spell_proc_event` WHERE (`entry`='74434');
DELETE FROM `spell_proc` WHERE (`spellId`='74434');
INSERT INTO `spell_proc` (`spellId`, `charges`) VALUES ('74434', '1');
