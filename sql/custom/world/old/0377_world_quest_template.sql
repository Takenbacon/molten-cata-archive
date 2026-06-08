UPDATE quest_template SET StartScript = 0 WHERE id = 24438; -- Exodus
DELETE FROM quest_start_scripts WHERE id = 24438;

UPDATE creature_template SET ScriptName = '' WHERE entry = 35374;
DELETE FROM areatrigger_scripts WHERE entry IN (6687, 6688);
INSERT INTO areatrigger_scripts (entry, ScriptName) VALUES
(6687, 'at_losing_your_tail'),
(6688, 'at_losing_your_tail');