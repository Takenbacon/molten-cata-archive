UPDATE creature_template AS t1
JOIN creature_ai_scripts AS t2
ON t1.entry = t2.creature_id
SET t1.AIName = 'EventAI'
WHERE t1.ScriptName = '' OR t1.ScriptName IS NULL;

DELETE t1
FROM creature_ai_scripts AS t1
JOIN creature_template AS t2
ON t1.creature_id = t2.entry
WHERE t2.ScriptName <> '' AND t2.ScriptName IS NOT NULL;
