UPDATE `spell_proc_event` SET `Cooldown`='10' WHERE `entry` IN(56342, 56343);

DELETE FROM `spell_bonus_data` WHERE `entry` IN(1978, 88453, 88466);
