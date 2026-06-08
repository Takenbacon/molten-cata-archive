DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 39592) OR ((`SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 73991));
INSERT INTO `conditions` (SourceTypeOrReferenceId,SourceGroup,SourceEntry,SourceId,ElseGroup,ConditionTypeOrReference,ConditionTarget,ConditionValue1,ConditionValue2,ConditionValue3,NegativeCondition,ErrorTextId,ScriptName,Comment) VALUES
(13, 1, 73991, 0, 0, 31, 0, 3, 39592, 0, 0, 0, '', 'Target for summon vehicle'),
(18, 39592, 73991, 0, 0, 8, 0, 25251, 0, 0, 1, 0, '', 'npc_spellclick_spells-QuestMustNOTBeCompleted'), 
(18, 39592, 73991, 0, 0, 9, 0, 25251, 0, 0, 0, 0, '', 'npc_spellclick_spells-QuestMustBeAccepted');