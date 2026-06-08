UPDATE `spell_proc_event` SET `CustomChance`='33' WHERE (`entry`='84800');
UPDATE `spell_proc_event` SET `CustomChance`='66' WHERE (`entry`='85511');
UPDATE `spell_proc_event` SET `procFlags`='16384' WHERE `entry` IN ('84800', '85511', '85512');
