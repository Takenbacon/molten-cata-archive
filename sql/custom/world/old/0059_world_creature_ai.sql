UPDATE `creature_template` SET `AIName`='SmartAI' WHERE (`entry`='6231');

-- Set empty AI for creatures that don't have AI anywhere
UPDATE creature_template ct LEFT JOIN creature_ai_scripts ai ON ct.entry = ai.creature_id SET ct.AIName = '' WHERE ct.AIName = 'EventAI' AND ai.creature_id IS NULL;

-- Set empty AI for creatures that don't have AI anywhere
UPDATE creature_template ct LEFT JOIN smart_scripts ai ON ct.entry = ai.entryorguid SET ct.AIName = '' WHERE ct.AIName = 'SmartAI' AND ai.entryorguid IS NULL;

-- Update AI to EventAI for cratures that have it and don't have Smart AI
UPDATE creature_template ct LEFT JOIN smart_scripts ai ON ct.entry = ai.entryorguid INNER JOIN creature_ai_scripts scr ON scr.creature_id = ct.entry SET ct.AIName = 'EventAI' WHERE ct.AIName = 'SmartAI' AND ai.entryorguid IS NULL AND scr.creature_id IS NOT NULL;

