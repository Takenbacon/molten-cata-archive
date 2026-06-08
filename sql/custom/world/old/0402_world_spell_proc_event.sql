DELETE FROM `spell_proc_event` WHERE `entry` IN (96947, 97130);
INSERT INTO `spell_proc_event` (`entry`, `Cooldown`)
VALUES
  (96947, 60),
  (97130, 60);
