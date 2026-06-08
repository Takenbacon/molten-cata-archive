-- [SQL] Death Knight - Acherus: The Ebon Hold portal problems fixed (Feedback #1261)
UPDATE `gameobject` SET `phaseMask` = 300 WHERE `id` = 191538 AND `map` = 609;
UPDATE `gameobject` SET `phaseMask` = 322 WHERE `id` = 191538 AND `map` = 0;