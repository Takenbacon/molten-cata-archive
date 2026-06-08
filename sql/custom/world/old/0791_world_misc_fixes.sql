-- Fixed spellfocus of some misc campfires
UPDATE `gameobject_template` SET `data0`='4' WHERE `entry` IN('151951', '191300');
UPDATE `gameobject_template` SET `data0`='4' WHERE `type` = '8' AND `displayId` = '192' AND `data0` = '2061';

-- Remove invalid spell_ranks
DELETE FROM `spell_ranks` WHERE `first_spell_id` IN('1472', '17254', '24451', '33150', '51789', '53215', '1178', '41635');

-- Fill unit_class to 1 where its set as 0
UPDATE creature_template SET unit_class = 1 WHERE unit_class = 0;

-- Set MovementType = 1 (random) for creatures with spawndist filled
UPDATE `creature` SET `spawndist`='0' WHERE (`guid`='7260912');
UPDATE `creature` SET `MovementType`='1' WHERE `MovementType` = '0' AND `spawndist` <> '0';

-- No random movement for Multiphase Disturbance
UPDATE creature_template SET MovementType = 0 WHERE entry = 25882;
UPDATE creature SET MovementType = 0 WHERE id = 25882;

-- Set default (1 hour) restock time for various items with max count set but no restock time
UPDATE npc_vendor SET incrtime = 3600 WHERE incrtime = 0 AND maxcount <> 0 AND maxcount < 10;

-- Fixed Source Type 13 (spell) effect-masks
UPDATE `conditions` SET `SourceGroup`='1', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='0') AND (`SourceEntry`='45595');
UPDATE `conditions` SET `SourceGroup`='1', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='0') AND (`SourceEntry`='68280') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='18') AND (`ConditionTarget`='0') AND (`ConditionValue1`='1') AND (`ConditionValue2`='37872') AND (`ConditionValue3`='0');
UPDATE `conditions` SET `SourceGroup`='1', `ElseGroup`='1', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='0') AND (`SourceEntry`='68280') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='18') AND (`ConditionTarget`='0') AND (`ConditionValue1`='1') AND (`ConditionValue2`='37895') AND (`ConditionValue3`='0');
UPDATE `conditions` SET `SourceGroup`='1', `ElseGroup`='2', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='0') AND (`SourceEntry`='68280') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='31') AND (`ConditionTarget`='0') AND (`ConditionValue1`='3') AND (`ConditionValue2`='37896') AND (`ConditionValue3`='0');
UPDATE `conditions` SET `SourceGroup`='1', `ElseGroup`='3', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='0') AND (`SourceEntry`='68280') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='18') AND (`ConditionTarget`='0') AND (`ConditionValue1`='1') AND (`ConditionValue2`='37897') AND (`ConditionValue3`='0');
UPDATE `conditions` SET `SourceGroup`='1', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='0') AND (`SourceEntry`='83487') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='18') AND (`ConditionTarget`='0') AND (`ConditionValue1`='1') AND (`ConditionValue2`='44645') AND (`ConditionValue3`='0');
UPDATE `conditions` SET `SourceGroup`='1', `ElseGroup`='1', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='0') AND (`SourceEntry`='83487') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='18') AND (`ConditionTarget`='0') AND (`ConditionValue1`='1') AND (`ConditionValue2`='44650') AND (`ConditionValue3`='0');
UPDATE `conditions` SET `SourceGroup`='1', `ElseGroup`='2', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='0') AND (`SourceEntry`='83487') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='18') AND (`ConditionTarget`='0') AND (`ConditionValue1`='1') AND (`ConditionValue2`='44652') AND (`ConditionValue3`='0');
UPDATE `conditions` SET `SourceGroup`='1', `ElseGroup`='3', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='0') AND (`SourceEntry`='83487') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='18') AND (`ConditionTarget`='0') AND (`ConditionValue1`='1') AND (`ConditionValue2`='44653') AND (`ConditionValue3`='0');
UPDATE `conditions` SET `SourceGroup`='1', `ElseGroup`='4', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='0') AND (`SourceEntry`='83487') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='18') AND (`ConditionTarget`='0') AND (`ConditionValue1`='1') AND (`ConditionValue2`='44797') AND (`ConditionValue3`='0');
UPDATE `conditions` SET `SourceGroup`='1', `ElseGroup`='5', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='0') AND (`SourceEntry`='83487') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='18') AND (`ConditionTarget`='0') AND (`ConditionValue1`='1') AND (`ConditionValue2`='44826') AND (`ConditionValue3`='0');
UPDATE `conditions` SET `SourceGroup`='1', `ElseGroup`='6', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='1') AND (`SourceEntry`='83487') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='18') AND (`ConditionTarget`='0') AND (`ConditionValue1`='1') AND (`ConditionValue2`='44828') AND (`ConditionValue3`='0');
UPDATE `conditions` SET `SourceGroup`='1', `ElseGroup`='7', `ConditionTypeOrReference`='31', `ConditionValue1`='3' WHERE (`SourceTypeOrReferenceId`='13') AND (`SourceGroup`='0') AND (`SourceEntry`='83487') AND (`SourceId`='0') AND (`ElseGroup`='0') AND (`ConditionTypeOrReference`='18') AND (`ConditionTarget`='0') AND (`ConditionValue1`='1') AND (`ConditionValue2`='44829') AND (`ConditionValue3`='0');

-- Remove script names for non-existing spells
DELETE FROM `spell_script_names` WHERE (`ScriptName`='spell_sha_healing_stream_totem');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES ('52041', 'spell_sha_healing_stream_totem');
DELETE FROM `spell_script_names` WHERE  (`ScriptName`='spell_sha_mana_spring_totem');

-- Delete AI scripts using non-existing spell-casts
DELETE ai.* FROM creature_ai_scripts as ai LEFT JOIN dbc_spell as spell ON ai.action1_param1 = spell.id WHERE action1_type = 11 AND spell.id IS NULL;

-- Set no AIName where AIName is EventAI and Event table is empty
UPDATE creature_template ct LEFT JOIN creature_ai_scripts ai ON ct.entry = ai.creature_id SET ct.AIName = '' WHERE ct.AIName = 'EventAI' AND ai.creature_id IS NULL;
